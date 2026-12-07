#!/bin/sh
set -eu
cd "$(dirname "$0")/.."

checker=./build/file-integrity-checker
mkdir -p reports
demo_dir=$(mktemp -d reports/demo.XXXXXX)

echo "Text comparison"
"$checker" compare examples/original.txt examples/modified.txt

echo
echo "BMP comparison and report export"
"$checker" compare examples/original.bmp examples/modified.bmp --report "$demo_dir/bmp.txt" \
    > "$demo_dir/bmp-terminal.txt"
cat "$demo_dir/bmp-terminal.txt"
cmp "$demo_dir/bmp.txt" "$demo_dir/bmp-terminal.txt"

echo
echo "Save the trusted BMP fingerprint"
"$checker" hash examples/original.bmp --save "$demo_dir/original.sha256"

echo
echo "Verify the trusted BMP"
"$checker" verify examples/original.bmp "$demo_dir/original.sha256"

echo
echo "Verify the modified BMP"
status=0
"$checker" verify examples/modified.bmp "$demo_dir/original.sha256" || status=$?
if [ "$status" -ne 3 ]; then
    echo "Expected fingerprint mismatch with exit status 3." >&2
    exit 1
fi

echo
echo "Report and fingerprint saved in $demo_dir"
