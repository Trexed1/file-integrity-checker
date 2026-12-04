# File Integrity Checker

File Integrity Checker is a CS 240 final project for comparing files and verifying their integrity from the terminal. The planned program will read any two readable regular files as raw bytes, including BMP images and text configuration files used in the demo.

## CS 240 and cybersecurity

Binary file I/O reads the original bytes. Byte offsets locate differences, binary and hexadecimal show byte values, and ASCII makes printable characters recognizable. XOR marks the bits that changed at matching offsets so the program can count them.

File integrity checks help determine whether contents changed. Determining intent requires other evidence. SHA-256 verification depends on a fingerprint from a trusted baseline.

## Features

**Implemented.** A C++17 terminal scaffold that prints the project name and detector status.

**Planned.** Compare raw bytes and report whether files match, their sizes, and the offsets and values of differing bytes. Show values in hexadecimal, binary, and readable ASCII, and count changed bits with XOR. Calculate SHA-256 with an established library, check a file against a saved fingerprint, and export a text report. See [the milestone plan](docs/PLAN.md).

## Build and run

From the repository root, run these commands in order. The scaffold was verified with Apple Clang 16.0.0 on macOS and uses only the C++ standard library.

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o build/file-integrity-checker
./build/file-integrity-checker
```

Expected output

```text
File Integrity Checker
The detector is not implemented yet.
```

## Partner workflow

1. Start with a clean working tree. Run `git switch main` and `git pull --ff-only origin main` to start from the shared version.
2. Run `git switch -c feature/short-name` to create and switch to a branch for one milestone or fix.
3. Implement the change, build and run the relevant checks, and update [HANDOFF.md](HANDOFF.md). Review changes with `git status` and `git diff`.
4. Stage the intended files with `git add <paths>`, review with `git diff --staged`, and record the work with `git commit -m "Describe the change"`.
5. Run `git push -u origin feature/short-name` to publish the branch. Open a pull request into `main` on GitHub so your partner can review it.

## Authors and AI assistance

- Tyler Rex
- Partner name TODO

Both students review AI-assisted work and make sure they can explain the important code and decisions.
