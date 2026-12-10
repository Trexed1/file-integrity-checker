# File Integrity Checker handoff for a new assistant

Updated December 9, 2026. Open the project workspace and read this file first, then read [AGENTS.md](../AGENTS.md), [HANDOFF.md](../HANDOFF.md), [README.md](../README.md), and [the milestone plan](PLAN.md). Check the actual files before changing anything. Use Tyler's supplied terminal output for Git state.

## Project and people

- **Project:** File Integrity Checker, a CS 240 partner project.
- **Students:** Tyler Rex and James Clarke. Tyler has been learning Git and running the CLI. Tyler said James was satisfied with the code, then asked to push it. James plans to work on the desktop interface, cosmetic polish, and final build packaging. Keep actual contributions grounded in what the students confirm.
- **Local workspace:** `/Users/trexed/Desktop/file-integrity-checker` on an Apple Silicon Mac.
- **Repository:** [Trexed1/file-integrity-checker](https://github.com/Trexed1/file-integrity-checker).
- **Immediate goal:** Share the tested CLI with James, then get a minimal Mac drag-and-drop demo working on a separate branch. Tyler's target was the evening of December 9, 2026. The class deadline was not supplied.

## Where work stopped

The local CLI contains working byte comparison, detailed byte and bit differences, SHA-256 calculation and verification, text report export, and a repeatable demo. The build and demo passed on Tyler's Mac. [HANDOFF.md](../HANDOFF.md) and [the example notes](../examples/README.md) record the checks. Some rows in the milestone plan still say planned because their individual reviews were pending when it was last updated.

The last branch switch Tyler confirmed was from `main` to a new local `feature/final-cli` branch. He later pasted Git output showing that a commit saved 21 changed files. The pasted portion did not identify the commit or its branch. His subsequent `git push -u origin main` reported `Everything up-to-date`. That result only confirms the push of `main`. The handoff for James and the JSON and WAV examples were added after the commit output Tyler shared. Current staging, the push of `feature/final-cli`, and creation of `feature/drag-drop-gui` all need confirmation from Tyler's terminal output.

The GUI is at the planning stage. James's brief is in [GUI_HANDOFF.md](GUI_HANDOFF.md). The last instructions asked Tyler to publish the final CLI branch and then create the GUI branch from that commit. Begin by asking for his latest `git status` output unless he has already provided it. If he is already on the GUI branch with the tested CLI files present, proceed with the desktop milestone.

## How Tyler wants to work

- **Tyler runs every Git command himself.** This includes read-only commands. The assistant must never execute Git, use an editor or GitHub API as a substitute, or publish, merge, or submit on Tyler's behalf. [AGENTS.md](../AGENTS.md) is the standing rule.
- Normally give one exact Git command in a copyable block, explain its purpose, arguments, and effect, and wait for Tyler's output before the next dependent step. When Tyler explicitly asks for all commands together, give the sequence with conditions for each step. Only claim a branch, commit, push, or merge when his output or confirmation supports it. Teach GitHub navigation as needed.
- The assistant may read files, edit authorized source and documentation, and run builds, tests, and document-generation commands. Tyler sometimes asks to run the program in his own terminal. In that case, give the exact directory and commands and explain the expected output.
- Work one manageable milestone at a time. Use straightforward code that both students can explain. Preserve existing CLI behavior and unrelated work. Treat inputs as read-only and save reports only when requested.
- Explain meaningful changes, identify verification gaps, and update `HANDOFF.md` with actual checks and the next step before concluding any task that changes project files. Avoid guessing results, contributor roles, Git state, or assignment requirements.
- Tyler prefers short, direct explanations and copyable commands. For course writing, use natural student language, write in “we,” and ground claims in code and recorded tests. For a visual demo, show what the program actually does.

## Source layout and behavior

- [src/main.cpp](../src/main.cpp) handles command arguments and terminal output. It renders the first 20 changed offsets in hexadecimal, eight-bit binary, and printable ASCII. It shows the XOR mask, changed bits, and any omitted row count. Terminal and report text share the same formatting.
- [src/comparison.hpp](../src/comparison.hpp) and [src/comparison.cpp](../src/comparison.cpp) provide `compareFiles()` independently of the terminal. `ComparisonResult` contains sizes, differing bytes, extra trailing bytes, total changed bits, and an error. The optional visitor receives a `ByteDifference` with a zero-based offset, both byte values, the XOR mask, and the bit count. The core computes full totals, including when the UI displays a limited set of rows.
- [src/fingerprint.hpp](../src/fingerprint.hpp) and [src/fingerprint.cpp](../src/fingerprint.cpp) stream SHA-256 through OpenSSL EVP and validate saved fingerprints. Saved fingerprint files contain exactly 64 hexadecimal digits with an optional LF or CRLF line ending. Either hex case is accepted.
- [src/file_io.hpp](../src/file_io.hpp) and [src/file_io.cpp](../src/file_io.cpp) share the regular-file checks and read-only binary open. `NewTextFile` writes to a temporary neighbor and publishes a finished file to a new destination using a hard link. This refuses an existing destination. The output directory must exist and its filesystem must support hard links.
- [examples/README.md](../examples/README.md) explains the sample files and results. [examples/demo.sh](../examples/demo.sh) runs the text and BMP demo and writes to a fresh directory under `reports/`. [examples/make_bmp.py](../examples/make_bmp.py) recreates the tiny BMP pair. The README build produces `build/file-integrity-checker`.

The comparator reads two 4,096-byte blocks at a time. It compares bytes at matching positions, counts differences, and calculates changed bits by counting the set bits in each XOR mask. Extra bytes at the end have a separate count because they have no matching byte. The two input buffers total 8 KiB. Runtime grows with the amount of input. A file offset is a position in a file, starting at zero. On the text demo, offset 5 is the sixth byte. An insertion can shift later comparisons, and comparing raw bytes works across file extensions without decoding their formats. A trusted original or saved hash establishes the baseline. Disagreement establishes a content difference. Determining intent takes other evidence.

## Build, CLI, and verified results

Use a C++17 compiler, OpenSSL development headers and libraries, and `pkg-config`. Tyler's successful build used Apple Clang 16.0.0 and OpenSSL 4.0.3. The exact build and demo commands follow.

```sh
cd "/Users/trexed/Desktop/file-integrity-checker"
mkdir -p build
c++ -std=c++17 -Wall -Wextra -pedantic \
  src/main.cpp src/comparison.cpp src/file_io.cpp src/fingerprint.cpp \
  $(pkg-config --cflags --libs libcrypto) -o build/file-integrity-checker
sh examples/demo.sh
```

The current CLI accepts these forms. Replace the uppercase placeholders with paths.

```text
./build/file-integrity-checker compare ORIGINAL CHECK_FILE
./build/file-integrity-checker compare ORIGINAL CHECK_FILE --report NEW_REPORT
./build/file-integrity-checker hash FILE
./build/file-integrity-checker hash ORIGINAL --save NEW_FINGERPRINT
./build/file-integrity-checker verify CHECK_FILE SAVED_FINGERPRINT
```

The earlier two-path comparison invocation still works. Exit status `0` means a completed comparison, including a valid comparison that finds differences, a successful hash, or a matching fingerprint. Status `1` is an input or output error, `2` is a usage error, and `3` is a valid fingerprint mismatch.

- **Identical:** `original.txt` versus `identical.txt` matches with zero differing and trailing bytes.
- **Text edit:** `original.txt` versus `modified.txt` changes `o` (`0x6F`) to `O` (`0x4F`) at offset 5. Expect one differing byte, XOR `0x20`, one flipped bit, and zero trailing bytes.
- **Trailing text:** `original.txt` versus `extended.txt` matches at the eight shared offsets and adds the four bytes of `x=1` plus newline from offset 8.
- **BMP:** `original.bmp` and `modified.bmp` are 102 bytes each and differ at offset 56. One byte and one bit change. The original matches its saved fingerprint and the modified file returns status `3`. The exported report matches CLI text.
- **JSON and WAV:** The JSON retry count changes from `3` to `7` at offset 33, giving one changed byte and bit. The WAV changes its first sample byte from `0x90` to `0x93` at offset 44, giving one changed byte and two bits. A byte-for-byte WAV copy with a `.dat` extension still matches.

The recorded verification includes nine intermediate cases, 28 final CLI cases plus a concurrent report publication check, and six separate display-limit cases. The checks covered empty files, unequal lengths, bytes above 127, missing paths, directories, block boundaries, fingerprint validation, independent SHA-256 comparison, and overwrite protection. The 31-difference test showed 20 rows, 11 omitted rows, and all 248 changed bits. The checked-in demo script runs its documented text and BMP flow. Broader checks used temporary harnesses. A forced I/O failure after a successful open remains untested.

## Next milestone

1. **Confirm the CLI branch and handoff.** Ask Tyler for `git status` from the repo. If the handoff and additional demo files still need committing, review staged paths and have Tyler commit the intended files. After the intended CLI commit is confirmed, Tyler can run `git push -u origin feature/final-cli`. A CLI pull request uses `main` as base and `feature/final-cli` as compare.
2. **Start the GUI from the tested CLI commit.** After the push and a clean working tree on `feature/final-cli`, Tyler can run `git switch -c feature/drag-drop-gui` if that branch has not been created. Use his output before editing the GUI. Coordinate with James if he already has a GUI branch or work in progress. The GUI can start while the CLI pull request is open.
3. **Build the smallest demo.** On macOS, a SwiftUI window can offer two local drop zones, **Trusted original** and **File to check**, a **Compare** button, and a scrollable result panel. A file picker is a useful fallback. Keep file contents local. The quick approach is to launch the existing executable using Foundation `Process` with `compare` and the two file paths as separate arguments, and display stdout or a clear error. Keep the UI responsive during comparison. Preserve the CLI and use it as the baseline. [Apple’s SwiftUI drag-and-drop guide](https://developer.apple.com/documentation/SwiftUI/Adopting-drag-and-drop-using-SwiftUI) · [Apple’s process documentation](https://developer.apple.com/documentation/foundation/process)
4. **Verify before polishing.** Drop the text pair and check offset 5. Drop the BMP pair and check offset 56. Try identical files, a bad selection, and paths containing spaces. Compare the GUI results with CLI results. Add a polished results table, a save dialog, or standalone packaging after the basic demo works.

Tyler's Mac has Swift 6.0.3 and the macOS 15.2 SDK in Command Line Tools. A demo on a machine that already builds the CLI is the quickest target. A standalone app for another machine needs its own packaging and dependency checks, including how the OpenSSL library will be available.

## Course files and remaining deliverables

- **Intermediate submission:** [docs/intermediate_submission.pdf](intermediate_submission.pdf) is the one-page proposal and progress summary for Tyler Rex and James Clarke. [docs/INTERMEDIATE.md](INTERMEDIATE.md) is its editable source. It references the actual terminal screenshot at `docs/User attachment.png`. The PDF includes the screenshot below the test paragraph and a clickable GitHub link. It was rendered and checked for one page, 12-point Times New Roman Regular, one-inch margins, and a legible screenshot.
- **Earlier prototype record:** [docs/final_project_i_prototype.pdf](final_project_i_prototype.pdf) and [its editable text](final_project_i_prototype.txt) contain selectable checkpoint C++ code and nine captured test runs. The one-page PDF above is the file Tyler selected for the intermediate submission after clarifying the assignment.
- **Final course package:** Working program, GitHub source and examples, reproducible demo, exactly five slides, a five-page PDF report with editable source, and a video no longer than five minutes. The target script is about 4 minutes 30 seconds and should split speaking responsibilities between Tyler and James. A script prepares the demo. The finished recording is a separate deliverable.
- **Final report content:** Design, implementation, testing results, CS 240 concepts, limitations, and each partner's confirmed contributions. Ask for the final CS 240 instructions if the exact requirements matter. Tyler asked to ignore CS 210 wording from a pasted rubric, including its three-data-structures item. Whether a source-code appendix counts toward the final five-page limit is unconfirmed.
- **PDF style:** Actual Times New Roman at 12 points, one-inch margins, single spacing, left-aligned black text on white, modest paragraph spacing, and participant names, course, and project in ordinary text at the top. Use plain paragraphs without section headings, headers, footers, page numbers, a cover page, or decoration. Keep the editable source beside the PDF. Render and inspect each delivered page.
