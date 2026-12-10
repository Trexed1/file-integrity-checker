# File Integrity Checker desktop handoff

I’m James Clarke, working with Tyler Rex on our CS 240 File Integrity Checker. Start from the tested `feature/final-cli` code once Tyler confirms it is on GitHub. Read `AGENTS.md`, `HANDOFF.md`, `README.md`, and `docs/PLAN.md` first. Leave Git operations to the project contributors. [GitHub repository](https://github.com/Trexed1/file-integrity-checker)

## Desktop scope

Build a simple desktop interface and make it easy to run. Start with two local drop zones labeled **Trusted original** and **File to check**, plus a **Compare** button. Keep both files on the computer and open them read-only.

Show match status, both file sizes, the total differing bytes and changed bits at shared offsets, and the count of extra trailing bytes. Show the first 20 changed offsets with old and new byte values in hexadecimal, eight-bit binary, and printable ASCII. Show how many rows were omitted when the count exceeds 20. Label offsets as zero-based positions in the file.

## Existing code

- `src/comparison.hpp` exposes `compareFiles()`, the comparison summary, and details for each changed byte.
- `src/fingerprint.hpp` exposes SHA-256 calculation and saved fingerprint reading.
- `src/file_io.cpp` handles read-only input and publishes output files to new destinations.
- `src/main.cpp` shows how the CLI displays results and exports reports.

Reuse the C++17 code and keep the existing CLI working. Follow the build instructions in [README.md](../README.md).

## Demo checks

Run `sh examples/demo.sh` after building to establish the expected CLI results. Check the desktop interface with the same fixtures.

- Compare `examples/original.txt` and `examples/modified.txt`. Expect one changed byte and one changed bit at offset 5.
- Compare `examples/original.bmp` and `examples/modified.bmp`. Expect one changed byte and one changed bit at offset 56.
