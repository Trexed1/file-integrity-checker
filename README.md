# File Integrity Checker

File Integrity Checker is a CS 240 program that compares two regular files byte by byte and verifies a file against a trusted SHA-256 fingerprint. It works with readable regular files regardless of extension. It runs in the terminal, and a desktop window built with wxWidgets adds drag and drop.

## CS 240 and cybersecurity

Binary file I/O preserves every byte, including zero bytes and values above 127. A byte offset is a position measured from the start of a file, with the first byte at offset zero. The checker compares bytes at the same offset and counts any remaining bytes separately when one file is longer.

File integrity checks help determine whether contents changed. Determining intent requires other evidence. SHA-256 verification depends on a fingerprint from a trusted baseline.

## Features

- **Compare.** Show the first 20 changed offsets with both byte values in hexadecimal, binary, and printable ASCII, plus the XOR mask and its bit count. The terminal and exported report show the same rows. The summary counts all differing bytes, all changed bits at shared offsets, and any extra trailing bytes.
- **Hash and verify.** Use OpenSSL to calculate SHA-256, save a baseline, and check a file against that baseline.
- **Export.** Write the comparison output to a new text report. Report and fingerprint destinations need an existing parent directory on a filesystem that supports hard links, such as APFS or ext4. The checker publishes completed files and refuses to overwrite an existing destination.
- **Desktop window.** Drag two files into the window, or choose them with a button, and click **Compare**. A colored banner summarizes the result above the same details the terminal prints.

## Build and run

Install a C++17 compiler, OpenSSL development headers and libraries, and `pkg-config`. On macOS with Homebrew, run `brew install openssl pkg-config` if needed. On Debian or Ubuntu, the packages are `g++ libssl-dev pkg-config`. The build was verified with Apple Clang 16.0.0 and OpenSSL 4.0.3 on arm64 macOS.

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -pedantic \
  src/main.cpp src/comparison.cpp src/file_io.cpp src/fingerprint.cpp src/report_format.cpp \
  $(pkg-config --cflags --libs libcrypto) -o build/file-integrity-checker
./build/file-integrity-checker compare examples/text/original.txt examples/text/modified.txt
```

The example below changes lowercase `o` to uppercase `O` at offset 5.

```text
Offset 5: 0x6F 01101111 'o' -> 0x4F 01001111 'O' | XOR 0x20 | Changed bits 1
First file (examples/text/original.txt): 8 bytes
Second file (examples/text/modified.txt): 8 bytes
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
./build/file-integrity-checker compare examples/bmp/original.bmp examples/bmp/modified.bmp --report "$demo_dir/bmp.txt"
./build/file-integrity-checker hash examples/bmp/original.bmp --save "$demo_dir/original.sha256"
./build/file-integrity-checker verify examples/bmp/original.bmp "$demo_dir/original.sha256"
./build/file-integrity-checker verify examples/bmp/modified.bmp "$demo_dir/original.sha256"
```

## Desktop window

The desktop window is C++17 and uses [wxWidgets](https://www.wxwidgets.org/) 3.2 or later. It was verified with wxWidgets 3.3.4 on macOS. Install it once with `brew install wxwidgets` on macOS or `sudo apt install libwxgtk3.2-dev` on Debian or Ubuntu. Then build and run it from the repository root:

```sh
c++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
  gui/gui_app.cpp gui/main_window.cpp gui/drop_zone.cpp \
  src/comparison.cpp src/file_io.cpp src/fingerprint.cpp src/report_format.cpp \
  $(wx-config --cxxflags --libs) $(pkg-config --cflags --libs libcrypto) \
  -o build/file-integrity-gui
./build/file-integrity-gui
```

The window has two drop zones, **Trusted original** and **File to check**. Drag a file onto each one, or use **Choose File...**, then click **Compare** or press Return. A green banner means the files are identical, red means they differ, and orange means a problem such as a folder or a missing file. The details panel shows the same text the terminal prints. **Clear** empties both zones. Close the window to quit.

The window calls `describeComparison()` from `src/report_format.cpp` directly, the same function the terminal program uses, so the two always agree. It reads the files read-only and never changes them. The comparison runs on the window's thread with a busy cursor. That is instant for the examples, but a very large file pauses the window until it finishes.

Save fingerprints from a known-good file and keep the baseline in a trusted location. A fingerprint file contains 64 hexadecimal digits and may end with a newline. The checker accepts uppercase and lowercase digits.

See the [fixture and verification notes](examples/README.md) and the [project plan](docs/PLAN.md).

## Project layout

```text
src/            C++ core: comparison.*, fingerprint.*, file_io.*, report_format.*, and main.cpp for the terminal
gui/            wxWidgets desktop window: gui_app.cpp, main_window.*, drop_zone.*
examples/       Sample file pairs by type, demo.sh, and make_bmp.py
docs/PLAN.md    Milestone plan
docs/course/    Intermediate submission and prototype record with their editable sources
HANDOFF.md      Current status, checks, and next steps
AGENTS.md       Rules for AI coding assistants
```

`build/` and `reports/` hold generated files and are not tracked by Git.

## Partner workflow

1. Start with a clean working tree. Run `git switch main` and `git pull --ff-only origin main` to start from the shared version.
2. Run `git switch -c feature/short-name` to create and switch to a branch for one milestone or fix.
3. Implement the change, build and run the relevant checks, and update [HANDOFF.md](HANDOFF.md). Review changes with `git status` and `git diff`.
4. Stage the intended files with `git add <paths>`, review with `git diff --staged`, and record the work with `git commit -m "Describe the change"`.
5. Run `git push -u origin feature/short-name` to publish the branch. Open a pull request into `main` on GitHub so your partner can review it.

## Authors and AI assistance

- Tyler Rex
- James Clarke

Both students review AI-assisted work and make sure they can explain the important code and decisions.
