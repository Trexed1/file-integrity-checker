Tyler Rex and TODO (partner), CS 240, File Integrity Checker

Files can change even when they look the same on screen. We propose a terminal tool that compares files directly so a user can tell whether their contents have changed.

Our intermediate C++17 prototype accepts two file paths and reads each regular file in binary mode with read-only access. It reports both sizes, whether the contents match, how many bytes differ at shared positions, and how many extra bytes follow the shorter file. It handles empty files, displays usage help, and gives clear input errors.

The project applies CS 240 concepts including binary file I/O, byte values, and offsets. Comparing bytes at the same offset lets us see changes that a text or image viewer might hide. In cybersecurity, this is a way to check file integrity against a trusted reference. Determining the reason for a change takes other evidence.

We built the prototype and verified all eight required checks. The same-size text edit produced one differing byte, the longer text example produced four trailing bytes, and the binary pair with zero bytes and values above 127 produced one differing byte. Identical and empty inputs produced the expected counts. Missing files and directories produced clear errors. The demo inputs stayed byte-for-byte unchanged.

Next we will show detailed differences, count changed bits with XOR, verify files against a saved SHA-256 fingerprint, and export a text report.

Our project repository is https://github.com/Trexed1/file-integrity-checker.
