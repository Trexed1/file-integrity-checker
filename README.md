# File Integrity Checker

File Integrity Checker is a CS 240 terminal program that compares two regular files byte by byte and verifies a file against a trusted SHA-256 fingerprint. It works with readable regular files regardless of extension.

## CS 240 and cybersecurity

Binary file I/O preserves every byte, including zero bytes and values above 127. A byte offset is a position measured from the start of a file, with the first byte at offset zero. The checker compares bytes at the same offset and counts any remaining bytes separately when one file is longer.

File integrity checks help determine whether contents changed. Determining intent requires other evidence. SHA-256 verification depends on a fingerprint from a trusted baseline.

## Features

- **Compare.** Show the first 20 changed offsets with both byte values in hexadecimal, binary, and printable ASCII, plus the XOR mask and its bit count. The terminal and exported report show the same rows. The summary counts all differing bytes, all changed bits at shared offsets, and any extra trailing bytes.
- **Hash and verify.** Use OpenSSL to calculate SHA-256, save a baseline, and check a file against that baseline.
- **Export.** Write the comparison output to a new text report. Report and fingerprint destinations need an existing parent directory on a filesystem that supports hard links, such as APFS or ext4. The checker publishes completed files and refuses to overwrite an existing destination.

## Build and run

Install a C++17 compiler, OpenSSL development headers and libraries, and `pkg-config`. On macOS with Homebrew, run `brew install openssl pkg-config` if needed. On Debian or Ubuntu, the packages are `g++ libssl-dev pkg-config`. The build was verified with Apple Clang 16.0.0 and OpenSSL 4.0.3 on arm64 macOS.

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -pedantic \
  src/main.cpp src/comparison.cpp src/file_io.cpp src/fingerprint.cpp \
  $(pkg-config --cflags --libs libcrypto) -o build/file-integrity-checker
./build/file-integrity-checker compare examples/original.txt examples/modified.txt
```

The example below changes lowercase `o` to uppercase `O` at offset 5.

```text
Offset 5: 0x6F 01101111 'o' -> 0x4F 01001111 'O' | XOR 0x20 | Changed bits 1
First file (examples/original.txt): 8 bytes
Second file (examples/modified.txt): 8 bytes
Contents: different
Differing bytes in shared range: 1
Extra trailing bytes: 0
Changed bits in shared range: 1
```

The original two-path invocation also works. Exit status `0` means a completed comparison, successful hash, or matching fingerprint. Status `1` means an input or output error, `2` means incorrect arguments, and `3` means a valid fingerprint mismatch.

The comparison reads up to 4,096 bytes from each file at a time and uses two fixed input buffers totaling 8 KiB plus I/O overhead. Runtime grows with the total number of input bytes. When more than 20 bytes differ at shared offsets, the output shows how many detail rows were omitted. XOR counts use only offsets shared by both files. Offsets are byte positions within a file, so an insertion in the middle can shift later bytes and produce a run of differences. Keep inputs stable while the program reads them.

## Reproducible demo

```sh
sh examples/demo.sh
```

The demo compares text and BMP inputs, exports a BMP comparison report, saves a fingerprint from the original BMP, and checks both BMPs against it. It prints the directory containing the report and fingerprint. Each run creates a fresh directory under `reports/`.

To run the steps individually, use a new output directory:

```sh
mkdir -p reports
demo_dir=$(mktemp -d reports/manual.XXXXXX)
./build/file-integrity-checker compare examples/original.bmp examples/modified.bmp --report "$demo_dir/bmp.txt"
./build/file-integrity-checker hash examples/original.bmp --save "$demo_dir/original.sha256"
./build/file-integrity-checker verify examples/original.bmp "$demo_dir/original.sha256"
./build/file-integrity-checker verify examples/modified.bmp "$demo_dir/original.sha256"
```

Save fingerprints from a known-good file and keep the baseline in a trusted location. A fingerprint file contains 64 hexadecimal digits and may end with a newline. The checker accepts uppercase and lowercase digits.

See the [fixture and verification notes](examples/README.md) and the [project plan](docs/PLAN.md).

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
