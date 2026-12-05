# Project plan

Complete each milestone in order. Keep file-processing logic independent of terminal input and output so the interface can change later.

1. **Setup and buildable scaffold.** The project instructions, handoff, README, milestone plan, demo notes, and ignore rules are in place. The starter program builds with a direct C++17 compiler command and exits successfully after printing its status.
2. **Basic binary comparison and error handling.** Two readable regular files can be compared as raw bytes. The program reports whether they match and gives both sizes. Invalid paths, non-regular files, and read failures produce clear errors.
3. **Detailed differences and XOR bit counts.** The output identifies changed offsets, shows differing bytes in hexadecimal, binary, and readable ASCII, and counts changed bits with XOR at offsets present in both files. Bytes beyond the shorter file are accounted for.
4. **SHA-256 and saved-fingerprint verification.** An established library computes SHA-256. A file can be checked against a saved fingerprint from a trusted baseline, with clear match, mismatch, and input error results.
5. **Text report and reproducible demonstration.** The program exports a text report. Small BMP and text configuration examples have repeatable instructions and expected results.
6. **Documentation, slides, and video.** The GitHub repository contains accurate build, run, and demo instructions. The team completes five slides and a video under five minutes.
7. **Optional GUI.** After the main deliverables work, a graphical interface can call the same core logic as the terminal program.
