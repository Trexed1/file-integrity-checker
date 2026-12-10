# Project handoff

Read this file, [AGENTS.md](AGENTS.md), [README.md](README.md), and [the milestone plan](docs/PLAN.md) before editing. Check the actual files. Use Tyler's terminal output for Git state.

## Project and people

- **Project:** File Integrity Checker, a CS 240 partner project by Tyler Rex and James Clarke. [GitHub repository](https://github.com/Trexed1/file-integrity-checker)
- **Workspace:** `/Users/trexed/Desktop/file-integrity-checker` on Tyler's Apple Silicon Mac.
- **Roles:** Tyler is learning Git and runs every Git command. Tyler reports that James was satisfied with the CLI code. James planned to work on the desktop interface, cosmetic polish, and final packaging. Record contributions only as the students confirm them.

## How Tyler works

- Tyler runs every Git command, including read-only ones. Since December 10, 2026, Tyler wants the whole Git sequence for a step in one message. Number the commands, explain each one's purpose, flags, and effect, mark any that depend on earlier output, and ask him to paste all the output afterward. See [AGENTS.md](AGENTS.md).
- Assistants may read and edit project files and run builds, tests, and the programs. When Tyler wants to run something himself, give the directory, commands, and expected output.
- Work one milestone at a time. Keep code straightforward enough for both students to explain. Preserve CLI behavior. Inputs stay read-only.
- Tyler prefers short, direct explanations. Course writing uses natural student language and "we," and every claim matches the code and recorded tests.

## Current state

- **Git, from Tyler's output on December 9, 2026:** He is on `feature/drag-drop-gui`. Before this session's work, `HANDOFF.md` was modified and `docs/LLM_HANDOFF.md` was untracked. His output does not confirm that `feature/final-cli` was pushed to GitHub. Check that before opening the CLI pull request (base `main`, compare `feature/final-cli`).
- **CLI:** Complete and tested. It handles comparison with byte and bit details, SHA-256 hashing and verification, report export, and the repeatable demo.
- **Desktop GUI:** The core C++ wxWidgets window works and passed automated checks. Tyler still needs to try real drag and drop. The remaining features are for James (see Next steps). Tyler decided the project stays C++ only, so an earlier SwiftUI draft was removed before any commit. There is no website for now.
- **Cleanup on December 9:** Examples are grouped by file type. Course submissions are in `docs/course/`. The contents of `docs/LLM_HANDOFF.md` and `docs/GUI_HANDOFF.md` were merged into this file. The old copies remain until Tyler approves deleting them. Old generated reports were deleted. `reports/` holds only ignored demo output from December 9. The course records in `docs/course/` keep the example paths that were used when they were written.

## Source layout

- `src/main.cpp` handles command arguments and terminal output. For `compare`, it prints the text from `describeComparison()` and writes the same text to an optional report.
- `src/report_format.*` holds `describeComparison()`, which runs `compareFiles()` and formats the first 20 changed offsets in hexadecimal, eight-bit binary, and printable ASCII, with the XOR mask and changed-bit count, then the summary and any omitted row count. It also records the first changed offset. `oneLineSummary()` produces the GUI banner sentence. It does no terminal or window I/O.
- `src/comparison.*` provides `compareFiles()` without terminal I/O. It reads two 4,096-byte blocks at a time, counts unequal bytes at matching offsets, counts set bits in each XOR mask, and counts extra trailing bytes separately. An optional visitor receives each `ByteDifference`.
- `src/fingerprint.*` streams SHA-256 through OpenSSL EVP and validates saved fingerprints: exactly 64 hex digits in either case, with an optional LF or CRLF line ending.
- `src/file_io.*` shares the regular-file checks and read-only binary open. `NewTextFile` writes to a temporary neighbor, then publishes the finished file with a hard link. It refuses an existing destination.
- `gui/` is the wxWidgets window. `gui_app.cpp` starts the app. `main_window.*` lays out the two zones, the Clear and Compare buttons (Return presses Compare), the colored banner (green for identical, red for different, orange for a problem), and a read-only monospace details box. It calls `describeComparison()` directly, so it never runs the CLI program. `drop_zone.*` is a panel with a `wxFileDropTarget` and a Choose File button using `wxFileDialog`. It accepts one existing regular file, rejects folders, missing paths, and multi-file drops, and stores paths as UTF-8. The comparison runs on the window's thread under `wxBusyCursor`.
- `examples/` contains `text/`, `bmp/`, `json/`, `wav/`, and `edge-cases/`, plus `demo.sh` and `make_bmp.py`. [examples/README.md](examples/README.md) lists the expected results.

## Build and run

The CLI needs a C++17 compiler, OpenSSL headers and libraries, and `pkg-config`. The GUI also needs wxWidgets. Tyler's Mac uses Apple Clang 16.0.0, OpenSSL 4.0.3, and wxWidgets 3.3.4 from Homebrew, installed December 9.

```sh
cd "/Users/trexed/Desktop/file-integrity-checker"
mkdir -p build
c++ -std=c++17 -Wall -Wextra -pedantic \
  src/main.cpp src/comparison.cpp src/file_io.cpp src/fingerprint.cpp src/report_format.cpp \
  $(pkg-config --cflags --libs libcrypto) -o build/file-integrity-checker
sh examples/demo.sh
c++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
  gui/gui_app.cpp gui/main_window.cpp gui/drop_zone.cpp \
  src/comparison.cpp src/file_io.cpp src/fingerprint.cpp src/report_format.cpp \
  $(wx-config --cxxflags --libs) $(pkg-config --cflags --libs libcrypto) \
  -o build/file-integrity-gui
./build/file-integrity-gui
```

CLI exit status `0` means a completed comparison, a successful hash, or a matching fingerprint. Status `1` is an input or output error, `2` is a usage error, and `3` is a fingerprint mismatch.

## Checks

### December 9, 2026: GUI and cleanup

- Both README build commands, run as written from an empty `build/`, built the CLI and the GUI without warnings.
- **CLI refactor:** before moving the formatting into `report_format.cpp`, a script recorded stdout, stderr, and exit status for 24 CLI cases. The cases covered every example pair, both orders of the 31-difference file, paths with spaces, the old two-path form, a missing file, a folder, bad usage, `--help`, report export, report overwrite refusal, a failed comparison with `--report` (no report left behind), `hash`, and a missing fingerprint. After the refactor, every result was identical except for the scratch folder name inside two error paths.
- `sh examples/demo.sh` passed from the new paths: text offset 5, BMP offset 56, the BMP report matching the terminal, and a fingerprint match then mismatch. The README's manual BMP steps gave the same results. All ten commands in `examples/README.md` matched their documented results and exit statuses.
- A temporary C++ program checked `oneLineSummary()` on all example pairs, the 31-difference file, and a missing file.
- A temporary wxWidgets test program built the real `MainWindow` without showing it, offered files through `DropZone::acceptFiles()`, and pressed Compare and Clear with real button events. All 48 checks passed. Compare started disabled and stayed disabled with one file. A folder, two files at once, and a missing path each gave an orange banner and kept nothing. Eight comparisons gave the expected banner sentence and color: text, BMP, JSON, WAV, identical, trailing bytes, paths with spaces, and 31 differences plus 3 trailing bytes. Each details box matched the CLI output for the same paths byte for byte. Changing a file cleared the old result, and Clear reset everything.
- `./build/file-integrity-gui` launched and stayed running until it was stopped, with no console errors.
- **Not verified:** real drag from Finder, the Choose File dialog, how the window looks, and Return pressing Compare. These need a person at the screen.
- SHA-256 checksums confirmed all 14 example files kept their exact bytes after the move and the checks.

### Earlier CLI checks

- Six display-limit cases covered 19, 20, and 21 differences, 31 differences plus 3 trailing bytes in either order, and trailing bytes alone. The 31-difference case showed 20 rows, 11 omitted, and 248 changed bits. The terminal output and report matched.
- 28 CLI cases plus concurrent report publication covered empty, unequal, and binary inputs, block boundaries, matching and malformed fingerprints, an independent SHA-256 calculation, destination protection, and unchanged inputs.
- JSON, WAV, a WAV copy renamed to `.dat`, identical text, and appended text all matched expectations.
- Earlier prototype checks covered an unreadable file and a named pipe. A forced read failure after a successful open is still untested.
- The intermediate PDF was checked for one Letter page, embedded 12-point Times New Roman, one-inch margins, a clickable repository link, a legible screenshot, and text matching its editable source.

## Course deliverables

- **Done:** `docs/course/intermediate_submission.pdf` with source `intermediate_submission.md` and `intermediate_screenshot.png`. `docs/course/final_project_i_prototype.pdf` with source `.txt`, an earlier, longer prototype record.
- **Remaining:** a working, reproducible demo; a GitHub repo with accurate instructions; exactly five slides; a five-page PDF report with editable source; and a video of five minutes or less. Aim for a script of about 4:30, split between Tyler and James. The recording itself is a separate deliverable.
- **Report content:** design, implementation, testing, CS 240 concepts, limitations, and each partner's confirmed contributions. Ignore CS 210 rubric wording. It is unconfirmed whether a code appendix counts toward the five pages.
- **PDF style:** Times New Roman, 12 point, one-inch margins, single spacing, left-aligned black on white, with names, course, and project as plain text at the top. No headings, headers, footers, page numbers, cover page, or decoration. Keep the editable source beside the PDF, and render and inspect every page.

## Next steps

1. **Tyler:** build and open the GUI. Drag in the text pair (offset 5) and the BMP pair (offset 56), try identical files, a folder, and a file with spaces in its name, and use Choose File once.
2. **Tyler:** commit this work on `feature/drag-drop-gui`, and confirm whether `feature/final-cli` reached GitHub. Delete `docs/LLM_HANDOFF.md` and `docs/GUI_HANDOFF.md` if he approves, since their contents are in this file.
3. **James, GUI features left for him:**
   - Show each file's SHA-256 under its name. Call `hashFile()` from `src/fingerprint.hpp`, which is already linked into the GUI build.
   - Add a **Save Report...** button after a comparison. Use `wxFileDialog` with `wxFD_SAVE`, then `NewTextFile` from `src/file_io.hpp` with `ComparisonReport::text`. That refuses to overwrite and matches `--report`.
   - Visual polish: spacing, an icon in each zone, and colors that also look right in dark mode.
   - Optional: run large comparisons on a worker thread so the window never pauses.
4. Final slides, report, and demo script.
5. Optional: a standalone app for another computer. It needs packaging that bundles wxWidgets and OpenSSL. The same C++ code builds on Windows and Linux with wxWidgets installed.

## Recent work

- 2026-12-09: Built the core C++ wxWidgets drag-and-drop GUI on the shared `describeComparison()` core, and verified it with automated window checks. Confirmed CLI output was unchanged. Reorganized examples and docs, and merged the handoff files. A SwiftUI draft was removed at Tyler's request.
- 2026-12-09: Wrote the full handoff for a new assistant.
- 2026-12-07: Added and verified JSON and WAV example pairs, and wrote James's desktop brief.
- 2026-12-06: Finished and verified the intermediate PDF with Tyler's screenshot, the 20-row display limit, and the SHA-256, report, and demo code. Recorded the manual Git workflow.
- 2026-12-05: Implemented and verified the intermediate comparison prototype.
- 2026-12-03: Added the setup scaffold.
