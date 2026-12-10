# Test results

Recorded December 10, 2026 on an Apple Silicon Mac with Apple Clang 16.0.0, OpenSSL 4.0.3, and wxWidgets 3.3.4. To repeat every test, build and run:

```sh
sh build.sh
sh tests/run_tests.sh        # 27 terminal program tests
sh tests/run_gui_tests.sh    # 76 desktop window checks
```

Both scripts print `PASS` or `FAIL` for each test and exit with status `1` if anything fails. The test files that are not in `examples/` (block-boundary files, a file with 31 changes, paths with spaces, a 64 MB pair) are generated in a temporary folder and deleted afterward. The last terminal test confirms that every example file still has the exact bytes it started with.

## Final demo examples

### Example 1: a tampered settings file

- **Input:** `examples/json/original.json` is the trusted version and `examples/json/modified.json` is the file to check. Both are 37 bytes. The only edit changes `"retries": 3` to `"retries": 7`.
- **Expected:** the files are different, with exactly one changed byte at offset 33. `'3'` is `0x33` (`00110011`) and `'7'` is `0x37` (`00110111`). Their XOR is `0x04`, so one bit flipped. There are no extra trailing bytes.
- **Actual:**

```text
Offset 33: 0x33 00110011 '3' -> 0x37 00110111 '7' | XOR 0x04 | Changed bits 1
First file (examples/json/original.json): 37 bytes
Second file (examples/json/modified.json): 37 bytes
Contents: different
Differing bytes in shared range: 1
Extra trailing bytes: 0
Changed bits in shared range: 1
```

The desktop window shows the same details under a red banner: "Different: 1 changed byte, 1 flipped bit, first at offset 33."

### Example 2: an image that looks the same but isn't

- **Input:** `examples/bmp/original.bmp` and `examples/bmp/modified.bmp` are 102-byte, 4×4 images that look identical. One pixel's red value changes from `0x80` to `0x81`. We first save a SHA-256 fingerprint of the trusted image, then verify both images against it.
- **Expected:** one changed byte and one flipped bit at offset 56, and completely different SHA-256 values. Verification matches the original (exit status `0`) and reports a mismatch for the modified image (exit status `3`).
- **Actual:**

```text
Offset 56: 0x80 10000000 [nonprintable] -> 0x81 10000001 [nonprintable] | XOR 0x01 | Changed bits 1
First file (examples/bmp/original.bmp): 102 bytes
Second file (examples/bmp/modified.bmp): 102 bytes
Contents: different
Differing bytes in shared range: 1
Extra trailing bytes: 0
Changed bits in shared range: 1

original.bmp SHA-256: f1f678213df923ea2020fa1f2730659246067c87bfe8eb9d351426f08215856b
modified.bmp SHA-256: e391920fe90bc372c88e60e6dc46ac252fd75f85cdd88d45414a78dbe7147f9a
verify original.bmp -> Fingerprint: match     (exit status 0)
verify modified.bmp -> Fingerprint: mismatch  (exit status 3)
```

## Terminal program tests (27 of 27 passed)

| # | Test | Input | Expected | Actual |
| --- | --- | --- | --- | --- |
| 1 | Identical text files | `text/original.txt`, `text/identical.txt` | identical, 0 differing, 0 trailing | as expected, status 0 |
| 2 | One character changed | `text/original.txt`, `text/modified.txt` | offset 5, `'o'` 0x6F → `'O'` 0x4F, XOR 0x20, 1 bit | as expected, status 0 |
| 3 | Line added at the end | `text/original.txt`, `text/extended.txt` | 0 differing, 4 trailing bytes from offset 8 | as expected, status 0 |
| 4 | JSON setting changed | `json/original.json`, `json/modified.json` | offset 33, `'3'` → `'7'`, XOR 0x04, 1 bit | as expected, status 0 |
| 5 | BMP pixel changed | `bmp/original.bmp`, `bmp/modified.bmp` | offset 56, 0x80 → 0x81, 1 bit, 102 bytes | as expected, status 0 |
| 6 | WAV sample changed | `wav/original.wav`, `wav/modified.wav` | offset 44, 0x90 → 0x93, XOR 0x03, 2 bits | as expected, status 0 |
| 7 | Extension ignored | WAV and a copy renamed `.dat` | identical | as expected, status 0 |
| 8 | Paths with spaces | `renamed copy.dat` | identical | as expected, status 0 |
| 9 | Older two-path form | `checker FILE1 FILE2` | offset 5, different | as expected, status 0 |
| 10 | Two empty files | `empty.txt`, `empty.bin` | 0 bytes each, identical | as expected, status 0 |
| 11 | Empty against 8 bytes | `empty.txt`, `text/original.txt` | 8 trailing bytes from offset 0 | as expected, status 0 |
| 12 | Zero and high bytes | `bytes-a.bin`, `bytes-b.bin` | offset 1, 0x80 → 0x81, 1 bit | as expected, status 0 |
| 13 | Block boundary | two 12,288-byte files | offsets 4,095, 4,096, 8,191; 3 bytes, 24 bits | as expected, status 0 |
| 14 | Display limit | 31 bytes changed in 10,240 | 20 rows shown, 11 omitted, 248 bits | as expected, status 0 |
| 15 | Missing file | `text/missing.txt` | "does not exist", status 1 | as expected |
| 16 | Folder as input | `examples` | "is a directory", status 1 | as expected |
| 17 | Wrong arguments | `compare` with one path | usage message, status 2 | as expected |
| 18 | SHA-256 of empty file | `empty.txt` | `e3b0c442…7852b855` (known value) | as expected, status 0 |
| 19 | SHA-256 matches `shasum` | `bmp/original.bmp` | same digest as `shasum -a 256` | as expected, status 0 |
| 20 | Save a fingerprint | `hash original.bmp --save` | digest printed and saved | as expected, status 0 |
| 21 | Verify trusted file | `original.bmp` and saved fingerprint | "Fingerprint: match", status 0 | as expected |
| 22 | Verify modified file | `modified.bmp` and saved fingerprint | "Fingerprint: mismatch", status 3 | as expected |
| 23 | Malformed fingerprint | file containing `not-a-real-hash` | "must contain exactly 64 hexadecimal digits", status 1 | as expected |
| 24 | Export a report | BMP compare with `--report` | report written, status 0 | as expected |
| 25 | Report equals terminal | report and terminal output | byte-for-byte identical | as expected |
| 26 | No overwriting | same `--report` path again | "(File exists)", status 1 | as expected |
| 27 | Inputs unchanged | all example files | same bytes before and after | as expected |

## Desktop window checks (76 of 76 passed)

`tests/gui_test.cpp` builds the real window without showing it, offers files the same way a drop does, and presses buttons with real button events.

- **Problems:** a folder, two files dropped at once, a missing file, and a file deleted before Compare each give an orange banner.
- **Comparisons:** nine pairs, the eight from the terminal tests above plus a pair with spaces in their names. Each one checks that:
  - Compare enables only with both files.
  - The controls lock while comparing.
  - The banner shows the right sentence in the right color.
  - The details exactly match the terminal program's text.
  - Both SHA-256 values are shown.
  - Save Report writes the same text.
- **Other behavior:** Save Report refuses to replace a file or to save before any comparison. A new file clears the old result, and Clear empties both zones.
- **Responsiveness:** during a 64 MB comparison, the window kept handling events (62 loop turns) and the spinner ran only while comparing. Closing the window in the middle of a comparison does not crash.

Real dragging from Finder and the Choose File and Save Report dialogs can't be automated this way. The demo video shows them being used by hand.

## Not tested

- A disk read failure after a file has been opened successfully.
- Files that change while they are being read.
- Builds on Windows and Linux. The code uses only standard C++17, OpenSSL, and wxWidgets, which all support those systems, but we only built on macOS.
