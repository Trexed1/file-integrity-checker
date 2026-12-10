Tyler Rex and James Clarke, CS 240, File Integrity Checker

A configuration file can keep the same name and size after a setting is edited. That matters if a program uses the file to decide how to run. In cybersecurity, comparing the actual contents with a known version is one way to check file integrity. That can reveal changes a quick look misses.

We are building a C++17 program that runs in the terminal. We give it the path to a trusted original and the path to the file we want to check. It compares bytes at matching offsets and reports whether the files match and how large they are. It counts differing bytes at shared positions and counts extra trailing bytes separately.

The checkpoint prototype opens both inputs for reading in binary mode. It reads up to 4,096 bytes from each file at a time, keeps a running total of the bytes it reads, and counts one difference for each unequal pair. Once it reaches the end of both files, it subtracts the smaller size from the larger one to count trailing bytes. Reading in blocks keeps memory use for the file contents steady as the files grow.

In CS 240, we learned how bytes represent data. Binary input lets us work directly with those bytes, and an offset tells us where a byte sits in the file, starting at zero. For the final version, we plan to show differing values in hexadecimal and printable ASCII so users can read the numeric value and any character it represents. Bitwise XOR will mark which bits differ.

We compared two copies of the original and got a match with zero differing bytes. Changing mode=on to mode=On kept both files at eight bytes and produced one differing byte. In another test, we added x=1 followed by a newline. The original eight bytes still matched, and the program counted the four added bytes separately. It also gave clear errors for a missing file and for a directory supplied as input.

![Terminal output showing one differing byte and zero extra trailing bytes](intermediate_screenshot.png)

For the final submission, we plan to report individual differences and total the changed bits. We also plan to verify files against a saved SHA-256 fingerprint and export a text report. An insertion in the middle of a file shifts the later offsets, so one insertion can produce many reported differences. We need a trusted reference to judge whether a file still matches the version we expect. A mismatch shows that contents differ. Determining whether a change was malicious takes other evidence.

https://github.com/Trexed1/file-integrity-checker
