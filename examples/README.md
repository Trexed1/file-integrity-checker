# Demo examples

These inputs can be recreated from their exact contents. Each line in the nonempty text fixtures ends with a single LF byte.

- `original.txt` and `identical.txt` each contain `mode=on`.
- `modified.txt` contains `mode=On`, with a single uppercase `O`.
- `extended.txt` contains `mode=on` on the first line and `x=1` on the second.
- `empty.txt` and `empty.bin` each contain zero bytes.
- `bytes-a.bin` contains the hexadecimal bytes `00 80 FF 0A 7F`. `bytes-b.bin` contains `00 81 FF 0A 7F`.

The final demo will also include a small BMP example.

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

The first six runs exited with code `0`, as expected. All eight fixture files still matched their original byte contents after the checks.
