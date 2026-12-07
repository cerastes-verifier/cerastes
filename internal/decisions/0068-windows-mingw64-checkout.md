# 0068 — Windows through MSYS2's MINGW64, stage 1: a checkout that works, a path check, and a CI job that proves both

- **Status:** accepted (owner, 2026-12-04): "A contributor wants to use MinGW64 and got the error
  `internal/pending/m4.5e1e2f/audit-probes/LW/w/._.' invalid path`. In a new worktree fix these paths that would make
  this invalid and add a MinGW64 run to CI. This gives us pseudo availability on windows platforms which rounds out our
  support for now." Stage 1 (items 1 to 6) is built. Stages 2 and 3 (item 7) are not, and are an open owner question.
  **Items 4 to 7 are superseded by 0072 (2026-12-07):** setup-msys2 deprecated MINGW64, and the Windows job became
  a WSL 2 run. Items 1 to 3 (the paths, `.gitattributes`, `check_paths.py`) stand.
- **Milestone:** a side session (2026-12-04), between M4.5e2 sessions 4 and 5, on the branch `windows-mingw64`.
- **Amends:** 0053 (a third platform, `windows`, whose profiles have no compiler fields and no exclusions; item 8's
  ci.yml guard gets a third job and its one `shell` line), 0016 (a CI job that does not run `check.sh`), and the M8
  note "Platforms beyond macOS and x86-64 Linux" (`internal/notes/m8.md`): MinGW64 is a second route to Windows,
  beside MSVC, and does not replace it.

## Context

Git for Windows refuses to check out a path that Windows cannot hold, with `error: invalid path '…'`, and the whole
checkout fails. That covers Git Bash (whose prompt says `MINGW64`), MSYS2's MINGW64 and GitHub's Windows runners.
Windows refuses:
- a name component that ends in `.` or a space;
- the characters `< > : " | ? * \` and the control characters U+0000 to U+001F;
- the device names `CON`, `PRN`, `AUX`, `NUL`, `COM0`–`COM9` and `LPT0`–`LPT9` (with the superscript digits ¹ ² ³), as
  a whole component or before its first dot (`aux.c`).
NTFS is case-insensitive, so two tracked paths that differ only in case cannot both be checked out. macOS's default
file system is case-insensitive too. Without `core.longpaths`, Git for Windows also refuses a path longer than 260
characters, counting the checkout's own directory.

Facts checked (2026-12-04):
- Of the 129,238 tracked paths of cerastes (14,591 of them its own) and its submodules (EDG, Silicon with silver,
  vlibc), five are invalid:
  `internal/pending/m4.5e1e2f/audit-probes/LW/{w,x,x2,y,y2}/._.`. Each sits beside 11 `._*.c` siblings (16 files in all).
  All of them are macOS AppleDouble sidecars (resource forks; `file` says "AppleDouble encoded Macintosh file"), from
  M4.5e1e2 Part W's close-out commit `b573ca98`. They are not evidence. `internal/notes/process.md` already warns
  that a macOS `tar` adds them.
- No reserved name, no forbidden character and no case collision anywhere. The longest path is 178 characters
  (`third_party/edg/tests/tests/imported/clang/c/Sema/AArch64/…`). With GitHub's checkout directory
  `D:\a\cerastes\cerastes\` (23 characters) that is 201, under 260.
- `third_party/edg` tracks 18 symbolic links. Git for Windows checks a link out as a small text file
  (`core.symlinks=false`). The checkout still succeeds, and none of them is in what stage 1 reads.
- Every tracked text file of cerastes is LF in the index. One log, `internal/pending/m4.5e1e2f/runs/lint-owner/data/battery2.log`,
  has two CRLF lines; there is no `.gitattributes`. With Git for Windows' default `core.autocrlf=true`, a checkout
  writes CRLF, and bash then refuses the scripts (`$'\r': command not found`).
- `msys2/setup-msys2` v2.34.0 is commit `3c51bf698df1e37b2261f53cb67797b97761185c`, on the action's release history
  (not an ancestor of its `main`, as for any bundled JavaScript action). Its `index.js` writes `msys2.cmd`, the
  `shell: msys2 {0}` of a step. The script sets `MSYSTEM`, `MSYS2_PATH_TYPE` and `CHERE_INVOKING=1`, then runs
  `usr\bin\bash.exe -leo pipefail %*`. A failing command therefore fails the step, as with GitHub's default bash.
  With `path-type: inherit`, MSYS2's own directories come first on PATH and Windows' PATH follows. So `bash` and
  `python3` are MSYS2's, and `git` is the runner's Git for Windows, provided MSYS2's own `git` package is not
  installed.
- GitHub's `windows-2025` label is Windows Server 2025, build 26100. MSYS2's `uname -s` there is
  `MINGW64_NT-10.0-26100`.
- There is no Windows machine, MinGW cross-compiler or wine here. The job's first run was on PR #42 (item 4):
  run 47473798244 at `508ebb13`, green in 2 min 23 s. That run confirmed:
  - the image is `win25-vs2026` 20261129.326.1 (the `windows-2025` label), and `uname -s` is
    `MINGW64_NT-10.0-26100`, with MSYS2 runtime 3.6.12;
  - `bash` is 5.3.20, `python3` is 3.14.10, and `git` is Git for Windows 2.56.1, so the inherited PATH works;
  - the shallow recursive checkout succeeded;
  - `check_paths.py --worktree` passed over 129,227 paths;
  - every script parses.
- What stops cerastes from building and running on Windows is item 7.

## Decision

1. **The paths.** The 16 AppleDouble files are removed (commit `70897350`), and `.gitignore` ignores `._*` beside
   `.DS_Store`. The ignore applies to cerastes' own tree only. EDG's tests have directories named `._…`, and the
   superproject's ignore rules do not reach a submodule.

2. **Line endings.** `.gitattributes` holds `* text=auto eol=lf`. Text files are checked out with LF on every platform,
   whatever `core.autocrlf` says. Nothing changes on macOS or Linux, where every text file is already LF. Git leaves
   alone a file that has CR in the index (battery2.log), so the log stays as it was recorded. The submodules keep their
   own attributes.

3. **The path check.** `scripts/check_paths.py` lists every tracked path with `git ls-files`, recursing into each
   checked-out submodule, and refuses:
   - in every repository: the forbidden characters; a component that ends in `.` or a space; a reserved device name
     (the stem before the first dot, case-insensitive); two paths, or a path and a directory, equal but for case
     (compared across submodule boundaries); a path longer than 200 characters (`MAX_PATH_LENGTH`: 260 less a
     checkout directory of up to 60);
   - in cerastes' own files only: a symbolic link, and macOS metadata (a file named `._*` or `.DS_Store`). This rule
     does not reach EDG, whose `._…` names are directories of its test tree.
   With `--worktree`, it also checks the checkout itself:
   - every own tracked file exists;
   - no own text file that is LF in the index has CR in the work tree;
   - every submodule is checked out at its gitlink (`git submodule status --recursive`: no `-`, `+` or `U`).
   `check.sh`'s lint step runs it without `--worktree` on every platform. A pull request built on macOS or Linux
   therefore fails before a Windows checkout would. The rules bind the submodules too, because a Windows clone
   checks them out. If a pin move (an upstream merge into the EDG fork, a Silicon or vlibc update) brings a path
   that is refused, the session that moves the pin does not loosen the rule. The fix goes where the path lives (the
   fork, invariant 5). If that is not possible, the pin waits, and the owner is asked. `scripts/test_check_paths.py`, in `check.sh`'s self-test step,
   gives each rule a passing and a refusing case, in throwaway repositories.

4. **The profile.** `scripts/ci_toolchains.toml` gets a third platform, `windows`, with one profile:
   `windows-mingw64`, `runner = "windows-2025"`, `windows_build = 26100`, `jobs = 4`, `cadence = "dispatch"`.
   - `scripts/ci_profile.py` knows the runner and its build. A `windows` profile has no compiler fields (`clang_major`,
     `gcc_major`, `build`) and no exclusions, because stage 1 compiles nothing and runs no test.
   - `matrix` prints a third list, `windows=[…]`.
   - The cadence was to follow the file's own rule: a new profile starts as `dispatch` and is promoted once a run
     is green. The owner pushed the branch as PR #42, and a pull request runs only the `every` profiles, so the job
     was skipped there. The owner then asked to "get the CI green for this new configuration", which allowed pushing
     to that branch. So the profile is at `every` from PR #42, and the PR's own run is its first. It costs a few
     minutes, and only a run on every event guards what the reported error was about.
   - The references stay the two `every` profiles of macOS and Linux. The self-test's reference rule (0053 item 8)
     now reads only those two platforms. A `windows` profile carries no expectations, so it may run on every event
     without being a reference.

5. **The job.** `.github/workflows/ci.yml` gets `check-windows` after `check-linux`. It is one job per `windows`
   profile of the matrix, `runs-on: ${{ matrix.runner }}`, under the same triggers, permissions and concurrency.
   Its steps:
   - **Checkout:** `actions/checkout` with `submodules: recursive`, shallow (stage 1 reads no history:
     `edg_tree.py` does not run). This step is the first assertion: Git for Windows refuses an invalid path here,
     exactly as the contributor's clone did.
   - **Set up MSYS2:** `msys2/setup-msys2` at the commit above, `msystem: MINGW64`, `path-type: inherit`,
     installing `mingw-w64-x86_64-python` only. The path check, a native Python, then calls `git` with Windows paths.
     That `git` is Git for Windows: the git that made the checkout and wrote its index, and the one contributors use.
   - **Check the checkout:** `scripts/ci-mingw64.sh "$CERASTES_CI_PROFILE"`, in the style of `ci-linux.sh`. It asserts:
     the profile is a `windows` one; `MSYSTEM` is `MINGW64`; `uname -s` is `MINGW64_NT-10.0-<windows_build>`;
     `uname -m` is `x86_64`; none of the variables a later build would depend on is set. It then reports `bash`, `git`
     and `python3` (at least 3.11) and runs `python3 scripts/check_paths.py --worktree`. Finally it runs `bash -n` on
     every `scripts/*.sh` under MSYS2's bash, which checks both the line endings and that the scripts parse.
   The job's `defaults.run.shell` is `msys2 {0}`, the one `shell` line ci.yml may hold. The guard (decision 0053
   item 8) pins it to that job and to that value, and still refuses `shell` everywhere else. `scripts/ci-mingw64.sh`
   is guarded like the other two setup scripts: every assertion line pinned in order, every other line a harmless
   reporting shape. It may not mention `bootstrap` at all, since it builds nothing.

6. **What stage 1 is, and is not.** On Windows, a clone of cerastes now works under MINGW64 (and Git Bash), its text
   files are LF, and its scripts parse. CI proves it on a dispatch, and on every event once the owner promotes it.
   This is the "pseudo availability" asked for. cerastes itself does not build or verify on Windows. `bootstrap.sh`
   still refuses the platform, and the installation page says so.

7. **Stages 2 and 3 (not built; owner question).**
   - **Stage 2, the build under MINGW64,** needs four things:
     - an EDG configuration for MinGW: EDG has presets only for `windows-msvc-*` and no Windows base under `bases/`,
       so this is work in the fork (invariant 5);
     - a process layer for the driver: `src/driver/silicon.cpp` uses `posix_spawn`, process groups and `waitpid`, and
       MinGW has none of them (`CreateProcess` and a job object instead);
     - a `MINGW64_NT-*` branch of `bootstrap.sh`, with Windows pins of Z3 4.16.0, clang-format 23.1.3, sbt and JDK 17;
     - path conversion wherever a script hands an MSYS2 path to Java or Z3.
     It is unsound in no way, but it cannot be tried here (no Windows machine). It would be rehearsed by
     cross-compiling in a container, then dispatched.
   - **Stage 3, the tests, is a soundness question.** EDG in Clang emulation scrapes the installed clang. MSYS2's
     clang targets `x86_64-w64-windows-gnu`, which is LLP64: `long` is 32 bits and `wchar_t` is 16-bit unsigned.
     Its C library headers are mingw-w64's under vlibc's shims. The encoder's integer facts are LP64
     (`internal/il-inventory.md`: `long` is 8 bytes). A Windows run must either read the target's sizes (a change to
     the encoder, with its own record and audit) or refuse an LLP64 target (fail closed). Every expectation that
     depends on the system headers would need a third reference, or exclusions.
