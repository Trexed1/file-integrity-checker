# Presentation outline (5 slides)

The finished deck is a Claude Slides presentation in Tyler's account. Download it as PowerPoint or PDF for submission. This outline keeps its content with the project.

1. **Goal.** File Integrity Checker, by Tyler Rex and James Clarke. Goal: tell whether a file still matches the version we trust, and show exactly which bytes and bits changed. Shows real output: `Offset 33: 0x33 00110011 '3' -> 0x37 00110111 '7' | XOR 0x04 | Changed bits 1`.
2. **Design: one tested core, two interfaces.** The terminal program and the desktop window both call a shared C++17 core: comparison, fingerprint (SHA-256 through OpenSSL), file_io (read-only inputs, never overwrites), and report_format (the same text for both). It compares bytes, not text, so it works for any file type.
3. **Implementation: XOR shows exactly which bits flipped.** 'o' 0x6F 01101111 against 'O' 0x4F 01001111 gives XOR 0x20 00100000, one bit. It reads fixed 4,096-byte blocks (about 8 KiB for any size), opens files in binary mode, streams SHA-256 through OpenSSL, and runs the window's work on a worker thread.
4. **Demo results: every expected result matched.** Settings file: offset 33, 0x33 to 0x37, XOR 0x04, one bit. BMP image: offset 56, 0x80 to 0x81, one bit, and a fingerprint mismatch with exit status 3. 27 of 27 terminal tests and 76 of 76 window checks pass. Comparing and hashing two 256 MB files took 1.4 seconds, and no test changed any input bytes.
5. **Lessons learned.** James: separate logic from the interface. Tyler: know what each Git step changes. Both: tests find real bugs (a crash when closing during a comparison, fixed). Limits: comparison by position, and the need for a trusted baseline. Next: detect insertions, and package the window as an app for other systems.
