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

- **Git, from Tyler's output on December 10, 2026:** `feature/drag-drop-gui` is at `76a081e` ("Add C++ wxWidgets drag-and-drop GUI with SHA-256 and saved reports"), after `e330dfa`, and both are pushed and tracking `origin/feature/drag-drop-gui`. `feature/final-cli` is at `4168670` and is on GitHub, tracking `origin/feature/final-cli`. The working tree was clean before the final-submission work. Nothing has been merged into `main` yet as far as Tyler's output shows.
- **CLI:** Complete and tested. It handles comparison with byte and bit details, SHA-256 hashing and verification, report export, and the repeatable demo.
- **Desktop GUI:** Feature-complete and passing automated window checks. It has drag and drop, Choose File, Compare on a worker thread with a spinner, a colored banner, SHA-256 for each file, Save Report, Clear, a status bar, and system colors for dark mode. On December 10 Tyler said James was busy and asked for all remaining GUI work to be finished. Only Tyler's hands-on check of real dragging is left. The project stays C++ only. An earlier SwiftUI draft was removed before any commit, and there is no website for now.
- **Cleanup on December 9:** Examples are grouped by file type. Course submissions are in `docs/course/`. The contents of `docs/LLM_HANDOFF.md` and `docs/GUI_HANDOFF.md` were merged into this file. The old copies remain until Tyler approves deleting them. Old generated reports were deleted. `reports/` holds only ignored demo output from December 9. The course records in `docs/course/` keep the example paths that were used when they were written.

## Source layout

- `src/main.cpp` handles command arguments and terminal output. For `compare`, it prints the text from `describeComparison()` and writes the same text to an optional report.
- `src/report_format.*` holds `describeComparison()`, which runs `compareFiles()` and formats the first 20 changed offsets in hexadecimal, eight-bit binary, and printable ASCII, with the XOR mask and changed-bit count, then the summary and any omitted row count. It also records the first changed offset. `oneLineSummary()` produces the GUI banner sentence. It does no terminal or window I/O.
- `src/comparison.*` provides `compareFiles()` without terminal I/O. It reads two 4,096-byte blocks at a time, counts unequal bytes at matching offsets, counts set bits in each XOR mask, and counts extra trailing bytes separately. An optional visitor receives each `ByteDifference`.
- `src/fingerprint.*` streams SHA-256 through OpenSSL EVP and validates saved fingerprints: exactly 64 hex digits in either case, with an optional LF or CRLF line ending.
- `src/file_io.*` shares the regular-file checks and read-only binary open. `NewTextFile` writes to a temporary neighbor, then publishes the finished file with a hard link. It refuses an existing destination.
- `gui/` is the wxWidgets window. `gui_app.cpp` starts the app. `main_window.*` defines `runChecks()`, which has no wxWidgets calls: it runs `describeComparison()`, then `hashFile()` on each file. The window runs it on a `std::thread` and hands the result back with `CallAfter`, because only the window's thread may change controls. While a comparison runs, the zones and buttons are locked. On close, the window joins the worker, and `showOutcome()` ignores a result that arrives after the window began closing. The window also has the Clear, Save Report..., and Compare buttons (Return presses Compare), the colored banner (green identical, red different, orange problem), a read-only monospace details box, and a status bar. `saveReportTo()` writes the last report with `NewTextFile`, so it refuses existing files just like `--report`. `drop_zone.*` is a panel with a `wxFileDropTarget` and a Choose File button using `wxFileDialog`. It shows the file's name, size, and SHA-256 on two lines of 32 digits. It accepts one existing regular file, rejects folders, missing paths, and multi-file drops, and stores paths as UTF-8. It draws its border with system colors.
- `build.sh` builds both programs into `build/`. It skips the GUI with a message when `wx-config` is missing.
- `examples/` contains `text/`, `bmp/`, `json/`, `wav/`, and `edge-cases/`, plus `demo.sh` and `make_bmp.py`. [examples/README.md](examples/README.md) lists the expected results.

## Build and run

The CLI needs a C++17 compiler, OpenSSL headers and libraries, and `pkg-config`. The GUI also needs wxWidgets. Tyler's Mac uses Apple Clang 16.0.0, OpenSSL 4.0.3, and wxWidgets 3.3.4 from Homebrew, installed December 9.

```sh
cd "/Users/trexed/Desktop/file-integrity-checker"
sh build.sh
sh examples/demo.sh
./build/file-integrity-gui
```

The full manual build commands are in [README.md](README.md).

CLI exit status `0` means a completed comparison, a successful hash, or a matching fingerprint. Status `1` is an input or output error, `2` is a usage error, and `3` is a fingerprint mismatch.

## Checks

### December 10, 2026: finished GUI

- `sh build.sh` built both programs from scratch without warnings.
- A temporary wxWidgets test program created the real `MainWindow` without showing it and ran its event loop. It offered files through `DropZone::acceptFiles()` and pressed buttons with real button events. All 107 checks passed:
  - Compare and Save Report started disabled, and saving before comparing was refused.
  - A folder, two files at once, and a missing file each gave an orange banner.
  - Nine comparisons each gave the expected banner sentence and color: text, BMP, JSON, WAV, identical, trailing bytes, two empty files, paths with spaces, and 31 differences plus 3 trailing bytes. For each one, the details matched `compare` output, both SHA-256 values matched `shasum -a 256`, and the saved report matched the CLI's `--report` file byte for byte.
  - The controls were locked and drops ignored while comparing.
  - Saving over an existing report or onto an input file was refused, and the input was unchanged.
  - Changing a file cleared the banner, the hashes, and Save Report. Clear reset both zones.
  - A file deleted after it was chosen gave an orange problem banner.
  - During a 256 MB comparison, the event loop kept running (254 turns in 1.44 seconds) and the spinner ran and then stopped.
  - Closing the window during a comparison closed cleanly. Before the fix, this case crashed with `thread::join failed`. `showOutcome()` now checks `joinable()` and `IsBeingDeleted()`.
- The 24-case CLI regression still matched the December 9 baseline. `sh examples/demo.sh` passed, and all 14 example files kept their bytes.
- `./build/file-integrity-gui` launched and stayed running with no console output until it was stopped.
- **Not verified:** real drag from Finder, the Choose File and Save Report dialogs, the window's appearance in light and dark mode, and Return pressing Compare. These need a person at the screen.
- **Sync note:** after the assistant deleted and rebuilt the binaries in `build/`, copies named `file-integrity-checker 2` and `file-integrity-gui 2` reappeared. They were the deleted builds, likely restored by something syncing the Desktop folder. They were removed. No duplicates exist elsewhere.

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

## Final submission (CS 240 Part II)

Requirements Tyler pasted on December 10:
- **Repository:** finished source, a README explaining how to run it, and results from at least 10 tests covering normal and edge cases.
- **Demo video:** five minutes or less, showing two nontrivial examples, each with its input, expected result, and actual result (Route 2: scenarios).
- **Slides:** five slides covering the goal, design, implementation, demo results, and lessons learned.
- **Report:** five pages covering what we built, how it works, testing, and limitations. Each contributor describes their contribution, one lesson, and one future improvement, and outside sources are acknowledged.

Status:
- **Tests:** `tests/run_tests.sh` (27 CLI tests, all pass; a deliberately wrong expectation was confirmed to FAIL with exit status 1). `tests/run_gui_tests.sh` builds and runs `tests/gui_test.cpp` (76 checks, all pass). `docs/TEST_RESULTS.md` lists each test's input, expected result, and actual result, and the two demo examples.
- **Report:** `docs/final/report.md` is the source and `docs/final/report.pdf` is generated by `docs/final/make_report_pdf.py` (needs `reportlab`; the assistant used a scratch virtual environment). It is 3,186 words, 5 Letter pages (the fifth about half full), with only Times New Roman 12 pt embedded and one-inch margins, and its text matches the source word for word. Every page was rendered and inspected.
- **Contributions (Tyler confirmed on December 10):**
  - Tyler directed the AI-built code, did the testing and demo, ran the GitHub workflow, and prepared the intermediate submission.
  - James reviewed the CLI code, planned the GUI, helped with the intermediate submission, and works on the video and slides.
- **Lessons and future improvements:** drafted by the assistant at Tyler's request. Tyler and James must confirm them.
- **Video:** James does the intro and Example 1 (JSON settings file), Tyler does Example 2 (BMP plus fingerprint) and the wrap-up. The script is `docs/final/demo_script.md`, and its terminal commands were run as written.
- **Slides:** a five-slide Claude Slides deck in Tyler's account, "File Integrity Checker final presentation". On December 12, at Tyler's request ("no complicated diagrams in any of the PDFs"), slide 2's boxes-and-arrows diagram was replaced with a short paragraph and a plain table of the four core files. `docs/final/slides.pdf` (5 pages, 16:9) was printed from the deck's source with headless Chrome, and every page was rendered and inspected. `docs/final/slides_outline.md` mirrors its content. The report PDF has no diagrams.
- **Submission folder:** `~/Downloads/CS240_Final_Project_2_Submission/` holds copies of everything to submit: `1_GitHub_Link.txt`, `2_Demo_Video_CS240_Tyler_James.mp4` (a byte-identical copy of Tyler's `~/Downloads/CS240_Tyler_James_Video.mp4`, 4:05, 1662×1080), `3_Presentation_Slides.pdf`, `4_Final_Report.pdf`, and `5_Source_Code_Backup.zip` (the working tree without `.git`, `build`, or `reports`).
- **The report and test results say the demo video shows real dragging and the dialogs.** That is true only once the video is recorded that way.

## Next steps

1. Commit `docs/final/slides.pdf` and these doc updates on a new branch, push, and merge, so the GitHub link has the final slides.
2. Submit the four items from `~/Downloads/CS240_Final_Project_2_Submission/`: the GitHub link, the video, the slides PDF, and the report PDF.
3. If Tyler and James change the drafted lessons, update `docs/final/report.md`, regenerate the PDF with `python3 docs/final/make_report_pdf.py`, update slide 5, and recopy both PDFs into the submission folder.
4. Optional: a standalone app for another computer.

## Recent work

- 2026-12-12: Replaced slide 2's diagram with a plain table, made `docs/final/slides.pdf`, and assembled `~/Downloads/CS240_Final_Project_2_Submission/` with the link, video, slides, report, and a source backup. Tyler's earlier output showed the final-submission pull request merged into `main` (30bbbd0).
- 2026-12-10: Prepared the final submission: CLI test script (27) and repo GUI test (76), `docs/TEST_RESULTS.md`, the README test and credits sections, the five-page report PDF and source, the demo script, and the five-slide deck with its outline.
- 2026-12-10: Finished the GUI: SHA-256 per file, Save Report, worker thread with spinner, status bar, system colors, file sizes, and `build.sh`. Fixed a crash when the window closed during a comparison. Verified with 107 automated window checks.
- 2026-12-09: Built the core C++ wxWidgets drag-and-drop GUI on the shared `describeComparison()` core, and verified it with automated window checks. Confirmed CLI output was unchanged. Reorganized examples and docs, and merged the handoff files. A SwiftUI draft was removed at Tyler's request.
- 2026-12-09: Wrote the full handoff for a new assistant.
- 2026-12-07: Added and verified JSON and WAV example pairs, and wrote James's desktop brief.
- 2026-12-06: Finished and verified the intermediate PDF with Tyler's screenshot, the 20-row display limit, and the SHA-256, report, and demo code. Recorded the manual Git workflow.
- 2026-12-05: Implemented and verified the intermediate comparison prototype.
- 2026-12-03: Added the setup scaffold.
