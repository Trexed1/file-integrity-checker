# File Integrity Checker

File Integrity Checker is a CS 240 final project for checking whether two files have the same contents. The intermediate prototype runs in the terminal and compares any two readable regular files as raw bytes, regardless of extension.

## CS 240 and cybersecurity

Binary file I/O preserves every byte, including zero bytes and values above 127. A byte offset is a position measured from the start of a file, with the first byte at offset zero. The checker compares bytes at the same offset and counts any remaining bytes separately when one file is longer.

File integrity checks help determine whether contents changed. Determining intent requires other evidence. SHA-256 verification depends on a fingerprint from a trusted baseline.

## Features

**Implemented.** The checker opens two input files read-only and reports both sizes, whether the contents match, the count of differing bytes at shared offsets, and the count of extra trailing bytes. It accepts empty files and reports usage and input errors.

**Planned.** Report individual changed offsets and byte values in hexadecimal, binary, and readable ASCII. Count changed bits with XOR, verify a file against a saved SHA-256 fingerprint, and export a text report. See [the milestone plan](docs/PLAN.md).

## Build and run

From the repository root, run these commands in order. The prototype was verified with Apple Clang 16.0.0 on macOS and uses only the C++ standard library.

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/comparison.cpp -o build/file-integrity-checker
./build/file-integrity-checker examples/original.txt examples/modified.txt
```

Expected output

```text
First file (examples/original.txt): 8 bytes
Second file (examples/modified.txt): 8 bytes
Contents: different
Differing bytes in shared range: 1
Extra trailing bytes: 0
```

The program exits with code `0` after a completed comparison, whether the files match or differ. Input errors use `1`, and incorrect arguments use `2`.

The algorithm reads up to 4,096 bytes from each file at a time and uses two fixed buffers totaling 8 KiB, plus standard I/O overhead. Memory for the file contents stays constant as the files grow. The checker reads both inputs through the end, so larger files take longer. Keep the inputs stable during the comparison.

## Short demo

```sh
./build/file-integrity-checker examples/original.txt examples/identical.txt
./build/file-integrity-checker examples/original.txt examples/extended.txt
./build/file-integrity-checker examples/bytes-a.bin examples/bytes-b.bin
```

- The identical text files each have 8 bytes and both difference counts are zero.
- The extended text file has 12 bytes. All 8 shared bytes match, with 4 extra trailing bytes.
- The binary files each have 5 bytes and differ at one shared offset, with zero trailing bytes.

The [example notes](examples/README.md) list fixture contents and expected versus observed results, including empty inputs and errors.

## Partner workflow

1. Start with a clean working tree. Run `git switch main` and `git pull --ff-only origin main` to start from the shared version.
2. Run `git switch -c feature/short-name` to create and switch to a branch for one milestone or fix.
3. Implement the change, build and run the relevant checks, and update [HANDOFF.md](HANDOFF.md). Review changes with `git status` and `git diff`.
4. Stage the intended files with `git add <paths>`, review with `git diff --staged`, and record the work with `git commit -m "Describe the change"`.
5. Run `git push -u origin feature/short-name` to publish the branch. Open a pull request into `main` on GitHub so your partner can review it.

## Authors and AI assistance

- Tyler Rex
- Partner name TODO

Both students review AI-assisted work and make sure they can explain the important code and decisions.
