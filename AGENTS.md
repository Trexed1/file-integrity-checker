# Project instructions

- Work only on the requested milestone. Preserve unrelated work and keep commits focused.
- At the start of each task or session, read `HANDOFF.md`, `README.md`, and `docs/PLAN.md` before editing. Inspect the actual files and use Tyler's terminal output to confirm Git state.
- Use C++17 and straightforward code that both students can read and explain. Explain important logic and reserve comments for details that need clarification.
- Keep future comparison, hashing, and report logic independent of terminal input and output. Treat files supplied for comparison as read-only.
- Build and run relevant checks after implementation changes. Report any skipped checks and why they were skipped.
- Keep the README build and run instructions accurate.
- Before the final response for any task that changes the project, update `HANDOFF.md` with the actual work, verification results, and next step. Include partial completion or blockers when applicable.

## Manual Git workflow

- Tyler types every Git command. Agents must never execute Git commands, including read-only commands such as `git status`, `git diff`, and `git log`. Do not substitute GitHub API calls, editor actions, or scripts that perform Git operations.
- Begin with `git status` when recovering the current state. Explain the purpose of each Git step, give one exact command in a copyable code block, explain its arguments and flags, and state whether it changes project files, local history, or GitHub.
- Wait for Tyler to run the command and share the output. Use that evidence before giving the next dependent command. Record branch, commit, push, pull, and merge facts only when Tyler's output or confirmation establishes them.
- Teach feature branches, commits, pushes, pull requests, merges, and updating local `main` through this workflow. Explain how to find and use the relevant controls in GitHub. Tyler handles publishing, merging, and submission. Avoid force pushes, destructive resets, and discarding changes as routine fixes.
- Agents may inspect and edit authorized project files and run local builds, tests, and document generation.
