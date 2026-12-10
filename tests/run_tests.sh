#!/bin/sh
# Runs the terminal program against normal and edge cases and prints PASS or
# FAIL for each one. Build first with: sh build.sh
# Run from anywhere: sh tests/run_tests.sh
set -u
cd "$(dirname "$0")/.."

checker=./build/file-integrity-checker
if [ ! -x "$checker" ]; then
    echo "Build the checker first: sh build.sh" >&2
    exit 1
fi

# Generated test files go in a temporary folder that is removed at the end.
work=$(mktemp -d "${TMPDIR:-/tmp}/fic-tests.XXXXXX")
trap 'rm -rf "$work"' EXIT

number=0
passed=0
failed=0

# contains_all OUTPUT EXPECTED: succeeds when every line of EXPECTED appears in OUTPUT.
contains_all() {
    printf '%s\n' "$2" | while IFS= read -r line; do
        printf '%s\n' "$1" | grep -qF -- "$line" || exit 1
    done
}

# check NAME EXPECTED_STATUS EXPECTED_LINES COMMAND...
# Runs COMMAND, then compares its exit status and output with what we expect.
check() {
    name=$1
    want_status=$2
    want_lines=$3
    shift 3
    number=$((number + 1))
    output=$("$@" 2>&1)
    status=$?
    if [ "$status" -eq "$want_status" ] && contains_all "$output" "$want_lines"; then
        passed=$((passed + 1))
        printf 'PASS %2d  %s\n' "$number" "$name"
    else
        failed=$((failed + 1))
        printf 'FAIL %2d  %s\n' "$number" "$name"
        printf 'expected status %s and these lines:\n%s\n' "$want_status" "$want_lines" | sed 's/^/         /'
        printf 'actual status %s and output:\n%s\n' "$status" "$output" | sed 's/^/         /'
    fi
}

# write_byte FILE OFFSET BYTE_IN_OCTAL: overwrites one byte without changing the size.
write_byte() {
    printf "\\$3" | dd of="$1" bs=1 seek="$2" conv=notrunc 2> /dev/null
}

examples_before=$(cat examples/*/* | shasum -a 256)

echo "Normal cases"
check "Identical text files" 0 "Contents: identical
Differing bytes in shared range: 0
Extra trailing bytes: 0" \
    "$checker" compare examples/text/original.txt examples/text/identical.txt

check "One character changed in a text file (o to O)" 0 "Offset 5: 0x6F 01101111 'o' -> 0x4F 01001111 'O' | XOR 0x20 | Changed bits 1
Differing bytes in shared range: 1
Changed bits in shared range: 1" \
    "$checker" compare examples/text/original.txt examples/text/modified.txt

check "A line added to the end of a text file" 0 "Differing bytes in shared range: 0
Extra trailing bytes: 4
Trailing bytes start at offset: 8" \
    "$checker" compare examples/text/original.txt examples/text/extended.txt

check "JSON setting changed (retries 3 to 7)" 0 "Offset 33: 0x33 00110011 '3' -> 0x37 00110111 '7' | XOR 0x04 | Changed bits 1
Differing bytes in shared range: 1" \
    "$checker" compare examples/json/original.json examples/json/modified.json

check "One BMP pixel value changed (0x80 to 0x81)" 0 "Offset 56: 0x80 10000000 [nonprintable] -> 0x81 10000001 [nonprintable] | XOR 0x01 | Changed bits 1
First file (examples/bmp/original.bmp): 102 bytes" \
    "$checker" compare examples/bmp/original.bmp examples/bmp/modified.bmp

check "One WAV audio sample changed (two bits)" 0 "Offset 44: 0x90 10010000 [nonprintable] -> 0x93 10010011 [nonprintable] | XOR 0x03 | Changed bits 2
Changed bits in shared range: 2" \
    "$checker" compare examples/wav/original.wav examples/wav/modified.wav

cp examples/wav/original.wav "$work/renamed copy.dat"
check "WAV copy renamed to .dat still matches (extension ignored)" 0 "Contents: identical" \
    "$checker" compare examples/wav/original.wav "$work/renamed copy.dat"

check "Paths containing spaces" 0 "Contents: identical" \
    "$checker" compare "$work/renamed copy.dat" examples/wav/original.wav

check "Older two-path form still works" 0 "Offset 5:
Contents: different" \
    "$checker" examples/text/original.txt examples/text/modified.txt

echo
echo "Edge cases"
check "Two empty files" 0 "First file (examples/edge-cases/empty.txt): 0 bytes
Contents: identical" \
    "$checker" compare examples/edge-cases/empty.txt examples/edge-cases/empty.bin

check "Empty file against an 8-byte file" 0 "Differing bytes in shared range: 0
Extra trailing bytes: 8
Trailing bytes start at offset: 0" \
    "$checker" compare examples/edge-cases/empty.txt examples/text/original.txt

check "Binary bytes including zero and values above 127" 0 "Offset 1: 0x80 10000000 [nonprintable] -> 0x81 10000001 [nonprintable] | XOR 0x01 | Changed bits 1
Differing bytes in shared range: 1" \
    "$checker" compare examples/edge-cases/bytes-a.bin examples/edge-cases/bytes-b.bin

head -c 12288 /dev/zero > "$work/blocks-a.bin"
cp "$work/blocks-a.bin" "$work/blocks-b.bin"
for offset in 4095 4096 8191; do
    write_byte "$work/blocks-b.bin" "$offset" 377
done
check "Changes on both sides of the 4,096-byte block boundary" 0 "Offset 4095: 0x00
Offset 4096: 0x00
Offset 8191: 0x00
Differing bytes in shared range: 3
Changed bits in shared range: 24" \
    "$checker" compare "$work/blocks-a.bin" "$work/blocks-b.bin"

head -c 10240 /dev/zero > "$work/many-a.bin"
cp "$work/many-a.bin" "$work/many-b.bin"
offset=7
while [ "$offset" -lt 9300 ]; do
    write_byte "$work/many-b.bin" "$offset" 377
    offset=$((offset + 300))
done
check "31 changed bytes: only 20 rows shown, all counted" 0 "Differing bytes in shared range: 31
Changed bits in shared range: 248
Additional difference rows omitted: 11" \
    "$checker" compare "$work/many-a.bin" "$work/many-b.bin"

echo
echo "Errors"
check "Missing file" 1 "does not exist." \
    "$checker" compare examples/text/original.txt examples/text/missing.txt

check "Folder instead of a file" 1 "is a directory. Choose a regular file." \
    "$checker" compare examples examples/text/original.txt

check "Wrong number of arguments" 2 "Usage:" \
    "$checker" compare examples/text/original.txt

echo
echo "SHA-256 fingerprints and reports"
check "SHA-256 of an empty file matches the known value" 0 \
    "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855" \
    "$checker" hash examples/edge-cases/empty.txt

expected_hash=$(shasum -a 256 examples/bmp/original.bmp | cut -c1-64)
check "SHA-256 of the BMP matches the system shasum tool" 0 "$expected_hash" \
    "$checker" hash examples/bmp/original.bmp

check "Save a fingerprint of the trusted BMP" 0 "$expected_hash" \
    "$checker" hash examples/bmp/original.bmp --save "$work/original.sha256"

check "Trusted BMP matches its saved fingerprint" 0 "Fingerprint: match" \
    "$checker" verify examples/bmp/original.bmp "$work/original.sha256"

check "Modified BMP fails its saved fingerprint (status 3)" 3 "Fingerprint: mismatch" \
    "$checker" verify examples/bmp/modified.bmp "$work/original.sha256"

printf 'not-a-real-hash\n' > "$work/bad.sha256"
check "Malformed fingerprint file is rejected" 1 "must contain exactly 64 hexadecimal digits." \
    "$checker" verify examples/bmp/original.bmp "$work/bad.sha256"

"$checker" compare examples/bmp/original.bmp examples/bmp/modified.bmp > "$work/terminal.txt"
check "Exported report is written" 0 "Offset 56:" \
    "$checker" compare examples/bmp/original.bmp examples/bmp/modified.bmp --report "$work/report.txt"

check "Exported report matches the terminal output exactly" 0 "" \
    cmp "$work/report.txt" "$work/terminal.txt"

check "Report never overwrites an existing file" 1 "(File exists)" \
    "$checker" compare examples/bmp/original.bmp examples/bmp/modified.bmp --report "$work/report.txt"

examples_after=$(cat examples/*/* | shasum -a 256)
check "Example files are unchanged after all tests" 0 "" \
    test "$examples_before" = "$examples_after"

echo
echo "$passed passed, $failed failed, $number total"
[ "$failed" -eq 0 ]
