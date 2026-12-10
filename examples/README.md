# Demo and verification

Run `sh examples/demo.sh` from the repository root after building. The script prints the text and BMP comparisons, saves a BMP report, verifies that the report matches the terminal output, and checks both BMPs against the original's saved fingerprint.

These inputs can be recreated from their exact contents. Each line in the nonempty text fixtures ends with a single LF byte.

- `original.txt` and `identical.txt` each contain `mode=on`.
- `modified.txt` contains `mode=On`, with a single uppercase `O`.
- `extended.txt` contains `mode=on` on the first line and `x=1` on the second.
- `empty.txt` and `empty.bin` each contain zero bytes.
- `bytes-a.bin` contains the hexadecimal bytes `00 80 FF 0A 7F`. `bytes-b.bin` contains `00 81 FF 0A 7F`.
- `original.bmp` and `modified.bmp` are 102-byte, 4×4, 24-bit BMPs. The red channel of one pixel changes from `0x80` to `0x81` at file offset 56. One byte and one bit differ, and SHA-256 verification reports a mismatch for the modified BMP.
- `original.json` and `modified.json` are 37-byte settings files. The retry count changes from `3` to `7` at offset 33. One byte and one bit differ.
- `original.wav` and `modified.wav` are 1,644-byte WAV files with 1,600 mono, 8-bit PCM samples at 8,000 Hz. The tone alternates `0x90` and `0x70` every 10 samples. The modified file changes the first sample byte from `0x90` to `0x93` at offset 44. One byte and two bits differ.

To regenerate the BMP fixtures in a fresh directory and check that they match the repository:

```sh
fixture_dir=$(mktemp -d)
python3 examples/make_bmp.py "$fixture_dir"
cmp examples/original.bmp "$fixture_dir/original.bmp"
cmp examples/modified.bmp "$fixture_dir/modified.bmp"
```

## Verified commands

Run these from the repository root after building the checker.

```sh
./build/file-integrity-checker examples/original.txt examples/identical.txt
./build/file-integrity-checker examples/original.txt examples/modified.txt
./build/file-integrity-checker examples/original.txt examples/extended.txt
./build/file-integrity-checker examples/empty.txt examples/empty.bin
./build/file-integrity-checker examples/empty.txt examples/original.txt
./build/file-integrity-checker examples/bytes-a.bin examples/bytes-b.bin
./build/file-integrity-checker examples/original.txt examples/nonexistent.txt
./build/file-integrity-checker examples examples/original.txt
```

## Expected and observed results

1. **Identical text.** Expected and observed sizes of 8 and 8 bytes, identical contents, 0 differing and 0 trailing bytes.
2. **One changed byte.** Expected and observed sizes of 8 and 8 bytes, different contents, 1 differing and 0 trailing bytes.
3. **Trailing bytes.** Expected and observed sizes of 8 and 12 bytes, different contents, 0 differing and 4 trailing bytes.
4. **Two empty files.** Expected and observed sizes of 0 and 0 bytes, identical contents, 0 differing and 0 trailing bytes.
5. **One empty file.** Expected and observed sizes of 0 and 8 bytes, different contents, 0 differing and 8 trailing bytes.
6. **Binary files.** Expected and observed sizes of 5 and 5 bytes, different contents, 1 differing and 0 trailing bytes. The comparison included a zero byte and bytes above 127.
7. **Missing input.** Expected a missing-file error and exit code `1`. Observed `File 'examples/nonexistent.txt' does not exist.` and exit code `1`.
8. **Directory input.** Expected a directory error and exit code `1`. Observed `Path 'examples' is a directory. Choose a regular file.` and exit code `1`.

The first six runs exited with code `0`, as expected. All fixtures still matched their original byte contents after the checks.

## Additional file types

```sh
./build/file-integrity-checker compare examples/original.json examples/modified.json
./build/file-integrity-checker compare examples/original.wav examples/modified.wav
```

Both comparisons completed with the expected offsets, bit counts, and zero trailing bytes. A temporary copy of the original WAV with a `.dat` extension still matched byte for byte. The checker compares file contents directly without interpreting the format.

## Final checks

- The demo reported one changed bit at text offset 5 and BMP offset 56. The BMP report matched the terminal output byte for byte.
- OpenSSL's SHA-256 result matched an independent calculation for the BMP and the known digest for an empty file. Verification returned status `0` for the original and `3` for the modified BMP. Malformed fingerprints returned status `1`.
- A multi-block test reported changes at offsets 4,095, 4,096, and 8,191, with 24 changed bits and 4,097 trailing bytes. Reversing the inputs gave the same counts.
- The display-limit check used 31 shared differences across multiple blocks and three trailing bytes. The terminal and report showed the same first 20 rows, 11 omitted rows, and all 248 changed bits. Checks at 19, 20, and 21 differences also matched expectations.
- Report export refused to overwrite an existing report or a comparison input. A failed comparison left no report. Two concurrent attempts at the same destination produced one complete report and one error.
