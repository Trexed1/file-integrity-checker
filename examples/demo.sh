#!/bin/sh
set -eu
cd "$(dirname "$0")/.."

checker=./build/file-integrity-checker
mkdir -p reports
demo_dir=$(mktemp -d reports/demo.XXXXXX)

echo "Text comparison"
"$checker" compare examples/text/original.txt examples/text/modified.txt

echo
echo "BMP comparison and report export"
"$checker" compare examples/bmp/original.bmp examples/bmp/modified.bmp --report "$demo_dir/bmp.txt" \
    > "$demo_dir/bmp-terminal.txt"
cat "$demo_dir/bmp-terminal.txt"
cmp "$demo_dir/bmp.txt" "$demo_dir/bmp-terminal.txt"

echo
echo "Save the trusted BMP fingerprint"
"$checker" hash examples/bmp/original.bmp --save "$demo_dir/original.sha256"

echo
echo "Verify the trusted BMP"
"$checker" verify examples/bmp/original.bmp "$demo_dir/original.sha256"

echo
echo "Verify the modified BMP"
status=0
"$checker" verify examples/bmp/modified.bmp "$demo_dir/original.sha256" || status=$?
if [ "$status" -ne 3 ]; then
    echo "Expected fingerprint mismatch with exit status 3." >&2
    exit 1
fi

echo
echo "Report and fingerprint saved in $demo_dir"
