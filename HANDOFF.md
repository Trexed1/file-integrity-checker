# Project handoff

## Current milestone

The intermediate C++17 prototype and submission summary are complete on `feature/intermediate-prototype`. The setup scaffold is already merged into `main`. The prototype, demo checks, and PDF are ready for review. There are no known blockers.

## Latest changes

- `src/main.cpp` handles arguments and terminal output. `src/comparison.hpp` and `src/comparison.cpp` define and implement read-only binary comparison with structured results.
- `examples/` contains eight small fixtures. `examples/README.md` records their exact contents, the demo commands, and expected and observed results.
- `README.md` documents the prototype, build, and demo. `docs/PLAN.md` records milestone status and the final deliverables.
- `docs/INTERMEDIATE.md` and `docs/intermediate_submission.pdf` contain matching one-page submission text. The partner name is recorded as TODO.

## Checks

- `git status --short --branch` showed a clean `feature/intermediate` at the setup merge commit. `git merge-base --is-ancestor setup/project-scaffold main` confirmed the merge. `git branch -m feature/intermediate-prototype` renamed that branch in place.
- `c++ --version` identified Apple Clang 16.0.0 on arm64 macOS. `mkdir -p build` and `c++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/comparison.cpp -o build/file-integrity-checker` succeeded without warnings.
- A `python3` harness ran the eight commands in `examples/README.md`. Each exit code and every line of output matched expectations. Reading all eight fixtures before and after confirmed their byte contents stayed unchanged.
- Seven additional CLI checks passed. Zero, one, and three arguments returned usage and code `2`. A multi-block pair, in both input orders, reported 3 differing and 4,097 trailing bytes. A file with its read permissions removed and a named pipe both returned clear errors and code `1`. The permission check exercised failure to open; a failure after a successful open was not induced in the local filesystem checks.
- Swift with macOS Core Text and Core Graphics generated the PDF. `pdfinfo`, `pdffonts`, and Poppler's text and layout extraction confirmed one Letter page, embedded Times New Roman Regular at 12 points, black text within one-inch margins, and matching Markdown text. A 150 DPI `pdftoppm` render was visually checked for clipping and overflow.
- `git diff --check` passed.

## Decisions and next task

The core opens each file in binary read mode, counts shared-offset differences in two 4,096-byte buffers, and subtracts file sizes to find the trailing count. Input buffering stays constant as file sizes grow. Exit code `0` means a comparison completed, `1` means an input error, and `2` means incorrect arguments.

The next milestone is detailed output. Track each differing byte's offset, show both byte values in hexadecimal, binary, and readable ASCII, and count changed bits with XOR while keeping file processing independent of terminal output.

## Recent work

- 2026-12-05 — Implemented the intermediate comparison, verified 15 CLI scenarios, and created and checked the submission summary and PDF.
- 2026-12-03 — Added the setup scaffold and verified the build, output, and ignore rules. The setup branch later merged into `main` through PR #1.
