# File Integrity Checker

File Integrity Checker is a CS 240 program that compares two regular files byte by byte and verifies a file against a trusted SHA-256 fingerprint. It works with readable regular files regardless of extension. It runs in the terminal, and a desktop window built with wxWidgets adds drag and drop.

## CS 240 and cybersecurity

Binary file I/O preserves every byte, including zero bytes and values above 127. A byte offset is a position measured from the start of a file, with the first byte at offset zero. The checker compares bytes at the same offset and counts any remaining bytes separately when one file is longer.

File integrity checks help determine whether contents changed. Determining intent requires other evidence. SHA-256 verification depends on a fingerprint from a trusted baseline.

## Features

- **Compare.** Show the first 20 changed offsets with both byte values in hexadecimal, binary, and printable ASCII, plus the XOR mask and its bit count. The terminal and exported report show the same rows. The summary counts all differing bytes, all changed bits at shared offsets, and any extra trailing bytes.
- **Hash and verify.** Use OpenSSL to calculate SHA-256, save a baseline, and check a file against that baseline.
- **Export.** Write the comparison output to a new text report. Report and fingerprint destinations need an existing parent directory on a filesystem that supports hard links, such as APFS or ext4. The checker publishes completed files and refuses to overwrite an existing destination.
- **Desktop window.** Drag two files into the window or choose them with a button, then click **Compare**. A colored banner summarizes the result above the same details the terminal prints. Each file's SHA-256 appears under its name, and **Save Report...** writes the details to a new file.

## Build and run

Install a C++17 compiler, OpenSSL development headers and libraries, and `pkg-config`. On macOS with Homebrew, run `brew install openssl pkg-config` if needed. On Debian or Ubuntu, the packages are `g++ libssl-dev pkg-config`. The build was verified with Apple Clang 16.0.0 and OpenSSL 4.0.3 on arm64 macOS.

The quickest way to build is `sh build.sh`. It builds the terminal program and, if wxWidgets is installed, the desktop window into `build/`. To build the terminal program by hand:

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

The desktop window is C++17 and uses [wxWidgets](https://www.wxwidgets.org/) 3.2 or later. It was verified with wxWidgets 3.3.4 on macOS. Install wxWidgets once with `brew install wxwidgets` on macOS or `sudo apt install libwxgtk3.2-dev` on Debian or Ubuntu. Then run `sh build.sh`, or build the window by hand from the repository root:

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
  gui/gui_app.cpp gui/main_window.cpp gui/drop_zone.cpp \
  src/comparison.cpp src/file_io.cpp src/fingerprint.cpp src/report_format.cpp \
  $(wx-config --cxxflags --libs) $(pkg-config --cflags --libs libcrypto) \
  -o build/file-integrity-gui
./build/file-integrity-gui
```

1. Drag a file onto **Trusted original** and another onto **File to check**, or use **Choose File...** in either box. Each box shows the file's name and size.
2. Click **Compare** or press Return. A spinner runs while the files are read.
3. The banner shows the result. Green means identical, red means different (with the counts and the first changed offset), and orange means a problem, such as a folder or a missing file. Each box shows its file's SHA-256, and the details panel shows the same text as `compare` in the terminal.
4. **Save Report...** writes those details to a new text file, exactly like `--report`. It never replaces an existing file.
5. **Clear** empties both boxes. Close the window to quit.

The window calls the same C++ functions as the terminal program: `describeComparison()` and `oneLineSummary()` from `src/report_format.cpp`, `hashFile()` from `src/fingerprint.cpp`, and `NewTextFile` from `src/file_io.cpp`. A worker thread does the reading, so the window stays responsive with large files, and the controls stay locked until the result arrives. The files are opened read-only and are never changed.

Save fingerprints from a known-good file and keep the baseline in a trusted location. A fingerprint file contains 64 hexadecimal digits and may end with a newline. The checker accepts uppercase and lowercase digits.

See the [fixture and verification notes](examples/README.md) and the [project plan](docs/PLAN.md).

## Tests

```sh
sh build.sh
sh tests/run_tests.sh        # 27 terminal program tests: normal cases, edge cases, errors, SHA-256, reports
sh tests/run_gui_tests.sh    # 76 automated desktop window checks (needs wxWidgets)
```

Each test prints `PASS` or `FAIL`, and the script exits with status `1` if any test fails. [docs/TEST_RESULTS.md](docs/TEST_RESULTS.md) lists every test with its input, expected result, and actual result. It also covers the two final demo examples: a tampered JSON settings file, and a BMP image that looks unchanged but fails its saved SHA-256 fingerprint.

## Project layout

```text
src/            C++ core: comparison.*, fingerprint.*, file_io.*, report_format.*, and main.cpp for the terminal
gui/            wxWidgets desktop window: gui_app.cpp, main_window.*, drop_zone.*
examples/       Sample file pairs by type, demo.sh, and make_bmp.py
tests/          run_tests.sh for the terminal program, run_gui_tests.sh and gui_test.cpp for the window
docs/PLAN.md    Milestone plan
docs/TEST_RESULTS.md  Recorded test results and the two demo examples
docs/final/     Final report (PDF and editable source), slides PDF and outline, and demo video script
docs/course/    Intermediate submission and prototype record with their editable sources
HANDOFF.md      Current status, checks, and next steps
AGENTS.md       Rules for AI coding assistants
```

`build.sh` builds both programs. `build/` and `reports/` hold generated files and are not tracked by Git.

## Partner workflow

1. Start with a clean working tree. Run `git switch main` and `git pull --ff-only origin main` to start from the shared version.
2. Run `git switch -c feature/short-name` to create and switch to a branch for one milestone or fix.
3. Implement the change, build and run the relevant checks, and update [HANDOFF.md](HANDOFF.md). Review changes with `git status` and `git diff`.
4. Stage the intended files with `git add <paths>`, review with `git diff --staged`, and record the work with `git commit -m "Describe the change"`.
5. Run `git push -u origin feature/short-name` to publish the branch. Open a pull request into `main` on GitHub so your partner can review it.

## Authors, AI assistance, and outside sources

- Tyler Rex
- James Clarke

Much of the code, tests, and documentation was written with Claude Code, an AI coding assistant from Anthropic, under our direction. We chose the features, reviewed the changes, and ran the builds and tests ourselves. Both of us make sure we can explain the important code and decisions.

The program uses [OpenSSL](https://www.openssl.org/) for SHA-256 and [wxWidgets](https://www.wxwidgets.org/) for the desktop window. Both are open-source libraries and are not copied into this repository.
