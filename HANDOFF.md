# Project handoff

## Current milestone

The working C++17 prototype and prototype PDF are present. Detailed comparison is complete and tested locally. Tyler confirmed that he switched to `feature/final-cli`. The SHA-256, report export, and demo drafts are ready for individual milestone reviews.

## Latest changes

- `src/main.cpp` shows the first 20 changed offsets in both terminal output and the exported report. It displays the omitted row count when needed. The comparison core computes all byte, bit, and trailing-byte totals.
- `src/fingerprint.*` drafts SHA-256 calculation and saved fingerprint validation using OpenSSL. `src/file_io.*` shares binary input handling and publishes complete text files to new destinations without overwriting existing paths.
- `examples/demo.sh`, the two BMP fixtures, and `examples/make_bmp.py` provide a repeatable local demo. `README.md` and `examples/README.md` explain the draft build, expected results, and positional offset limitation.
- `docs/intermediate_submission.pdf` is the one-page intermediate submission for Tyler Rex and James Clarke. It includes Tyler's terminal screenshot of the one-byte edit below the written test results. `docs/INTERMEDIATE.md` is the matching editable source and references `docs/User attachment.png`.
- `docs/final_project_i_prototype.pdf` is the longer prototype record with selectable code and captured test output. `docs/final_project_i_prototype.txt` is its editable source.
- `AGENTS.md` records Tyler's manual Git workflow.
- `docs/GUI_HANDOFF.md` gives James's coding assistant the CLI baseline, desktop scope, reusable C++ entry points, and expected demo results.
- `examples/original.json`, `examples/modified.json`, `examples/original.wav`, and `examples/modified.wav` give the CLI two more file types to compare. `examples/README.md` records their commands and expected outputs.

## Checks

- The C++17 build command in `README.md` passed without warnings with Apple Clang 16.0.0 and OpenSSL 4.0.3.
- A temporary `python3` harness verified six display-limit cases. It covered 19, 20, and 21 differing bytes, 31 differences and three trailing bytes in either order, and extra trailing bytes alone. The 31-difference report showed 20 rows, 11 omitted rows, and 248 changed bits. Terminal output and the exported report matched, and the inputs kept their original bytes.
- A temporary `python3` harness checked 28 CLI cases plus concurrent report publication. It covered empty, unequal, and binary inputs, offsets across block boundaries, matching and malformed fingerprints, an independent SHA-256 calculation, destination protection, and preservation of demo input bytes.
- `sh examples/demo.sh` passed. The demo found one changed bit at text offset 5 and BMP offset 56. Saved fingerprint verification matched the trusted BMP and returned a mismatch for the modified one. The exported BMP report matched terminal output.
- The build and demo passed again after adding the new fixtures. Five comparisons covered JSON, WAV, a WAV copy renamed to `.dat`, identical text, and an appended text line. The JSON change was one bit at offset 33. The WAV change was two bits in one byte at offset 44. Byte checks confirmed the inputs stayed unchanged.
- For the revised intermediate submission, the checkpoint source and fixtures supported the implementation and test descriptions. A `python3` replay reproduced all nine recorded test outputs and exit statuses. `pdfinfo`, `pdffonts`, and Poppler extraction confirmed one Letter page, a clickable repository link, embedded 12-point Times New Roman, one-inch margins, single spacing, and matching editable text. The final page was rendered and inspected.
- After adding the terminal screenshot, `pdfimages` confirmed the original image dimensions in the updated PDF. `pdfinfo` and text extraction confirmed one page, a clickable repository link, and matching editable text. The rendered page showed the full, legible screenshot within the margins.
- The three source files extracted from the longer prototype PDF built in a temporary directory and reproduced the same checkpoint results.
- Earlier prototype checks covered a file with read permissions removed and a named pipe. A forced failure after opening a file remains untested.

## Decisions and next task

Review SHA-256 verification next. Walk through binary block hashing, accepted fingerprint formats, match and mismatch exit codes, and what makes a baseline trustworthy. Then review report content and limitations, followed by the reproducible demo. Tyler wants to review with his partner before committing or pushing.

Final materials still need five slides, a five-page report with editable source, and a timed two-person demo script around 4 minutes 30 seconds. A finished recording is a separate deliverable. Whether a code appendix counts toward the five report pages is open.

## Recent work

- 2026-12-07 — Added and verified JSON settings and WAV audio pairs for the CLI demo.
- 2026-12-07 — Saved James's desktop handoff and checked its source and demo references.
- 2026-12-06 — Added Tyler's terminal screenshot to the one-page intermediate PDF and verified the embedded image and rendered layout.
- 2026-12-06 — Expanded the one-page intermediate submission for Tyler Rex and James Clarke with concrete implementation details, test evidence, and limitations. Verified the revised PDF and checkpoint results.
- 2026-12-06 — Updated and verified the plain checkpoint submission for James Clarke and Tyler Rex, and saved its editable source.
- 2026-12-06 — Completed and tested the 20-row detail display limit in the terminal and exported report.
- 2026-12-06 — Drafted and tested detail, fingerprint, report, and demonstration code. Recorded the manual Git workflow and the next milestone.
- 2026-12-06 — Built and verified the Final Project I Prototype PDF with complete selectable source and fresh test evidence.
- 2026-12-05 — Implemented the intermediate comparison, verified 15 CLI scenarios, and created the short submission summary.
- 2026-12-03 — Added the setup scaffold and verified the build, output, and ignore rules.
