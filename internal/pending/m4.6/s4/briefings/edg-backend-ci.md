# edg-backend-ci, M4.6 session 4: the macOS CI failure of run 50053083070 (shellcheck 0.12.0's SC2337)

Read first: `build/m4.6/s4/briefings/common.md` (rules 1-9 apply; you touch no `src/`, no `tests/`). Role name:
`edg-backend-ci`. **Your files:** `scripts/bootstrap.sh`, `scripts/format.sh` (the build's scripts) and only those.
Machine share: 1 (no verifier run is needed).

**What failed.** CI run 50053083070 (the owner's push of `879d402d`), job `check (macos-27)`, failed in `check.sh`'s lint
stage (`shellcheck scripts/*.sh`, `scripts/check.sh:61`): GitHub's macOS runner installed shellcheck **0.12.0** from
Homebrew (this workstation has 0.11.0), which adds **SC2337** ("In pipefail mode, the exit code of grep -q/-m/-L is
subject to a race"). The log is `build/m4.6/s4/ci/macos-27.log` (lines 578-621). Flagged: `scripts/bootstrap.sh` lines
125, 153, 378, 400, 506, 511, 519 and `scripts/format.sh` line 41, each a `cmd | [head -1 |] grep -q ...` under `set -o
pipefail`. The warning is a real race: `grep -q` exits at its first match, the writer can then die of SIGPIPE, and under
`pipefail` the pipeline fails though the text matched.

**The fix.** Rewrite each flagged line so that `grep -q` reads a here-string or a process substitution of the whole
output (`grep -q 'x' <<<"$(cmd 2>&1 | head -1)"`, or capture into a variable first), keeping each check's meaning
exactly (the same command, the same pattern, the same `die` text). No other change. **Edit by writing a new file and
`mv` over the old one** (another agent may be running `scripts/bootstrap.sh` from this worktree: a running bash keeps
the old inode). Then:
1. Fetch shellcheck 0.12.0 for Linux x86-64 from the project's GitHub release
   (`https://github.com/koalaman/shellcheck/releases/download/v0.12.0/shellcheck-v0.12.0.linux.x86_64.tar.xz`) into a
   new empty directory `build/m4.6/s4/edg-backend-ci/sc012/` (untrusted download: extract there, run the binary only on
   our scripts). If the release does not exist or the download is refused, say so and use 0.11.0 only.
2. `shellcheck scripts/*.sh` with **both** 0.11.0 (`/usr/bin/shellcheck`) and 0.12.0: no output, exit 0. Also
   `bash -n` on both files.
3. Exercise the changed lines that run on Linux: `scripts/format.sh --check` (exit 0, its count), and the version checks
   of `scripts/bootstrap.sh` (`scripts/bootstrap.sh --build-only` if it is cheap and does not rebuild EDG; else run each
   changed check line in a scratch shell against the real tools, and show a mismatch still dies, e.g. a wrong
   `Z3_VERSION`). The macOS-only lines (125, 506, 511, 519's Apple/GCC checks): `bash -n` and shellcheck only; say so.
4. `git diff --stat` must show only the two files.
Write `build/m4.6/s4/edg-backend-ci-report-1.md` (the diff, each command with its exit and output) and hand back.
