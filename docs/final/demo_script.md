# Demo video script

Target length: about 4 minutes 30 seconds (the limit is 5:00). James introduces the project and shows Example 1. Tyler shows Example 2 and wraps up. Each example shows the input, the expected result, and what actually happens.

## Before recording

Run these once in Terminal, from the project folder:

```sh
cd "/Users/trexed/Desktop/file-integrity-checker"
sh build.sh
mkdir -p reports
rm -f reports/trusted.sha256
```

The `rm` matters when you record more than one take. The checker refuses to overwrite an existing fingerprint, so a file left over from an earlier take makes the save step fail.

- Make the Terminal text large (Command-plus a few times) and clear the screen (Command-K).
- Open two Finder windows: `examples/json/` and `examples/bmp/`.
- Open `./build/file-integrity-gui` and leave it next to the Finder windows.
- Turn on Do Not Disturb so notifications stay out of the recording.
- To record, press Command-Shift-5 and choose **Record Entire Screen**. macOS may ask you to allow screen recording for the app you use. Click **Stop** in the menu bar when you're done.

## 0:00–0:40 — Introduction (James)

**Show:** the desktop window, with both boxes empty.

**Say:** "Hi, I'm James, and this is Tyler. For CS 240 we built a file integrity checker in C++. The question it answers is: did this file change from the version we trust? It compares two files byte by byte, and when something's different, it shows exactly where the change is, the old and new byte values in hex and binary, and how many bits flipped. It also computes SHA-256 fingerprints, so you can save a fingerprint of a trusted file and check a copy against it later. There's a terminal version and a desktop window with drag and drop, and both use the same C++ core."

## 0:40–2:00 — Example 1: a tampered settings file (James)

**Show the input.** In Terminal:

```sh
cat examples/json/original.json
cat examples/json/modified.json
```

**Say:** "Here's a small settings file and a copy where someone changed the retry count from 3 to 7. Both files are 37 bytes, so the size alone wouldn't catch this."

**Say the expected result:** "We expect one changed byte, at offset 33. The character '3' is 0x33 and '7' is 0x37. In binary they differ in one bit, so the XOR should be 0x04, with one changed bit."

**Show what actually happens.** Drag `original.json` from Finder onto **Trusted original** and `modified.json` onto **File to check**. Point out the names and sizes, then click **Compare**.

**Say:** "The banner is red: one changed byte, one flipped bit, first at offset 33. The details show 0x33 to 0x37, XOR 0x04, exactly what we expected. And the two SHA-256 values at the top are completely different, even though only one bit changed."

**Show the same result in the terminal:**

```sh
./build/file-integrity-checker compare examples/json/original.json examples/json/modified.json
```

**Say:** "The terminal version prints the same text, because the window calls the same C++ function."

## 2:00–3:30 — Example 2: an image that looks the same (Tyler)

**Show the input.** In Finder, select `original.bmp` and `modified.bmp` and press Space to preview them, or open both in Preview.

**Say:** "Now I'll show a binary file. These are two tiny 4×4 images, and they look identical. In the modified one, a single pixel's red value went from 0x80 to 0x81."

**Say the expected result:** "We expect one changed byte at offset 56, one flipped bit, different SHA-256 values, and a fingerprint mismatch for the modified image."

**Show what actually happens in the window.** Click **Clear**, drag `original.bmp` and `modified.bmp` into the two boxes, and click **Compare**.

**Say:** "Offset 56: 0x80 to 0x81, XOR 0x01, one bit. Here's the change we couldn't see." Click **Save Report...**, save it as `bmp-report.txt` on the Desktop, and point out the status bar. "Save Report writes the same details to a new file. It never replaces an existing file."

**Show fingerprint checking in Terminal:**

```sh
./build/file-integrity-checker hash examples/bmp/original.bmp --save reports/trusted.sha256
./build/file-integrity-checker verify examples/bmp/original.bmp reports/trusted.sha256
./build/file-integrity-checker verify examples/bmp/modified.bmp reports/trusted.sha256; echo "exit status $?"
```

**Say:** "First we save a fingerprint of the trusted image. The original matches it. The modified image says mismatch and exits with status 3, so a script could detect the change automatically."

## 3:30–4:00 — Testing (Tyler)

```sh
sh tests/run_tests.sh
```

**Say:** "Our test script runs 27 tests on the terminal program, covering normal files, empty files, binary bytes, changes on both sides of the 4,096-byte read boundary, more than 20 differences, missing files, folders, bad fingerprints, and reports. All 27 pass. A separate test drives the desktop window and passes 76 checks. Every test, with its expected and actual result, is listed in docs/TEST_RESULTS.md on GitHub."

## 4:00–4:30 — Wrap-up (Tyler)

**Say:** "There are some limits. The checker compares bytes at the same position, so inserting one byte early in a file shifts everything after it, and every later byte gets reported. It also needs a trusted original or fingerprint to compare against, and a mismatch tells you the file changed, not who changed it or why. Next we'd like to detect inserted bytes and package the app for other computers. The code, tests, and instructions are all on GitHub. Thanks for watching."

## After recording

- Check the length. It must be 5:00 or less.
- Delete `~/Desktop/bmp-report.txt` if you don't want to keep it.
