# Examples

Each folder holds a pair of files to compare. Run the commands from the repository root after building the checker. In the desktop app, drag the `original` file into **Trusted original** and the other file into **File to check**.

| Folder | Files | What changed |
| --- | --- | --- |
| `text/` | `original.txt`, `identical.txt`, `modified.txt`, `extended.txt` | `modified.txt` changes `o` to `O` at offset 5. `extended.txt` adds a second line. |
| `bmp/` | `original.bmp`, `modified.bmp` | One pixel's red value changes from `0x80` to `0x81` at offset 56. |
| `json/` | `original.json`, `modified.json` | The retry count changes from `3` to `7` at offset 33. |
| `wav/` | `original.wav`, `modified.wav` | The first audio sample changes from `0x90` to `0x93` at offset 44. |
| `edge-cases/` | `empty.txt`, `empty.bin`, `bytes-a.bin`, `bytes-b.bin` | Empty files, and binary bytes including zero and values above 127. |

`demo.sh` runs the terminal demo. `make_bmp.py` recreates the BMP pair.

## File contents

Each line in the nonempty text files ends with a single LF byte.

- `text/original.txt` and `text/identical.txt` each contain `mode=on`.
- `text/modified.txt` contains `mode=On`, with a single uppercase `O`.
- `text/extended.txt` contains `mode=on` on the first line and `x=1` on the second.
- `edge-cases/empty.txt` and `edge-cases/empty.bin` each contain zero bytes.
- `edge-cases/bytes-a.bin` contains the hexadecimal bytes `00 80 FF 0A 7F`. `edge-cases/bytes-b.bin` contains `00 81 FF 0A 7F`.
- `bmp/original.bmp` and `bmp/modified.bmp` are 102-byte, 4×4, 24-bit BMPs. One byte and one bit differ, and SHA-256 verification reports a mismatch for the modified BMP.
- `json/original.json` and `json/modified.json` are 37-byte settings files. One byte and one bit differ.
- `wav/original.wav` and `wav/modified.wav` are 1,644-byte WAV files with 1,600 mono, 8-bit PCM samples at 8,000 Hz. The tone alternates `0x90` and `0x70` every 10 samples. One byte and two bits differ.

To regenerate the BMP files in a fresh directory and check that they match the repository:

```sh
fixture_dir=$(mktemp -d)
python3 examples/make_bmp.py "$fixture_dir"
cmp examples/bmp/original.bmp "$fixture_dir/original.bmp"
cmp examples/bmp/modified.bmp "$fixture_dir/modified.bmp"
```

## Commands and expected results

```sh
./build/file-integrity-checker compare examples/text/original.txt examples/text/identical.txt
./build/file-integrity-checker compare examples/text/original.txt examples/text/modified.txt
./build/file-integrity-checker compare examples/text/original.txt examples/text/extended.txt
./build/file-integrity-checker compare examples/edge-cases/empty.txt examples/edge-cases/empty.bin
./build/file-integrity-checker compare examples/edge-cases/empty.txt examples/text/original.txt
./build/file-integrity-checker compare examples/edge-cases/bytes-a.bin examples/edge-cases/bytes-b.bin
./build/file-integrity-checker compare examples/json/original.json examples/json/modified.json
./build/file-integrity-checker compare examples/wav/original.wav examples/wav/modified.wav
./build/file-integrity-checker compare examples/text/original.txt examples/text/nonexistent.txt
./build/file-integrity-checker compare examples examples/text/original.txt
```

1. **Identical text.** Sizes of 8 and 8 bytes, identical contents, 0 differing and 0 trailing bytes.
2. **One changed byte.** Sizes of 8 and 8 bytes, 1 differing byte and 1 changed bit at offset 5, 0 trailing bytes.
3. **Trailing bytes.** Sizes of 8 and 12 bytes, 0 differing bytes, and 4 trailing bytes starting at offset 8.
4. **Two empty files.** Sizes of 0 and 0 bytes, identical contents.
5. **One empty file.** Sizes of 0 and 8 bytes, 0 differing and 8 trailing bytes.
6. **Binary files.** Sizes of 5 and 5 bytes, 1 differing byte. The comparison includes a zero byte and bytes above 127.
7. **JSON.** 1 differing byte and 1 changed bit at offset 33.
8. **WAV.** 1 differing byte and 2 changed bits at offset 44. A copy of the original WAV renamed to `.dat` still matches, because the checker compares bytes without reading the format.
9. **Missing input.** `File 'examples/text/nonexistent.txt' does not exist.` and exit status `1`.
10. **Folder input.** `Path 'examples' is a directory. Choose a regular file.` and exit status `1`.

Runs 1 through 8 exit with status `0`.

## Recorded checks

- The demo reported one changed bit at text offset 5 and BMP offset 56. The BMP report matched the terminal output byte for byte.
- OpenSSL's SHA-256 result matched an independent calculation for the BMP and the known digest for an empty file. Verification returned status `0` for the original and `3` for the modified BMP. Malformed fingerprints returned status `1`.
- A multi-block test reported changes at offsets 4,095, 4,096, and 8,191, with 24 changed bits and 4,097 trailing bytes. Reversing the inputs gave the same counts.
- The display-limit check used 31 shared differences across multiple blocks and three trailing bytes. The terminal and report showed the same first 20 rows, 11 omitted rows, and all 248 changed bits. Checks at 19, 20, and 21 differences also matched expectations.
- Report export refused to overwrite an existing report or a comparison input. A failed comparison left no report. Two concurrent attempts at the same destination produced one complete report and one error.
