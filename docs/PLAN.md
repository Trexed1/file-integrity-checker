# Project plan

Complete each milestone in order. Keep file-processing logic independent of terminal input and output so the interface can change later.

1. **Complete — Setup and buildable scaffold.** The project instructions, handoff, README, milestone plan, demo notes, and ignore rules are in place. The starter program was verified with a direct C++17 build.
2. **Complete — Intermediate prototype.** Two regular files can be compared as raw bytes. The program reports both sizes, matching status, differing bytes at shared offsets, and extra trailing bytes. It handles empty input, misuse, and file errors. Small text and binary fixtures reproduce the intermediate checks. The submission summary is in [Markdown](INTERMEDIATE.md) and [PDF](intermediate_submission.pdf).
3. **Complete — Detailed differences and XOR bit counts.** The terminal and report show up to 20 changed offsets in hexadecimal, binary, and readable ASCII. The summary counts all differing bytes and XOR bit changes at shared offsets, and lists trailing bytes separately. Checks cover the display limit and differences across block boundaries.
4. **Planned — SHA-256 and saved-fingerprint verification.** An established library computes SHA-256. A file can be checked against a saved fingerprint from a trusted baseline, with clear match, mismatch, and input error results.
5. **Planned — Text report and reproducible demonstration.** The program exports a text report. Small BMP and text configuration examples have repeatable instructions and expected results for the final working demo.
6. **Planned — Final submission.** Deliver a working, reproducible demo, a GitHub repository with accurate build and run instructions, five slides, a five-page PDF report, and a video no longer than five minutes.
7. **Optional — GUI.** After the main deliverables work, a graphical interface can call the same core logic as the terminal program.
