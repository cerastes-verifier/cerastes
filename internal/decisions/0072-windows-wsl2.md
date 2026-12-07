# 0072 — Windows through WSL 2: the build and the tutorial in Ubuntu 26.04, replacing the MSYS2 MINGW64 job

- **Status:** accepted (owner, 2026-12-07): "Github Actions says that mingw is deprecated, so remove that, and replace
  the testing with a WSL2 run for pseudo windows platform testing instead." Asked what the WSL 2 job should run, the
  owner chose the build and a bounded slice of the tests (item 6) over the full `check.sh` and over the checkout
  checks alone. Built on the branch `wsl` (PR #43). The owner then saw the PR skip the job ("The WSL doesn't even
  run: https://github.com/cerastes-verifier/cerastes/pull/43"), and the profile went to `every` (item 8).
- **Milestone:** a side session (2026-12-07), between M4.5f2 and M4.5f4, on the branch `wsl`.
- **Supersedes:** 0068 items 4 to 7 (the `windows-mingw64` profile, the MSYS2 job, what stage 1 claimed, and stages 2
  and 3 under MINGW64). 0068 items 1 to 3 stand: no AppleDouble files, `.gitattributes`' `* text=auto eol=lf`, and
  `scripts/check_paths.py` in `check.sh`'s lint on every platform.
- **Amends:** 0053 (the `windows` platform's fields: `linux_profile` replaces `windows_build`; item 8's guard pins
  the new job and its one `shell` line), 0016 (a CI job that runs part of the tests and not `check.sh`), and the M8
  note "Platforms beyond macOS and x86-64 Linux" (`internal/notes/m8.md`).

## Context

`msys2/setup-msys2` warns, from v2.33.0, when a job uses an environment MSYS2 has deprecated. MSYS2 deprecated
MINGW64 on 2026-03-15 (UCRT64 and CLANG64 replace it) and has been removing its packages since October 2026. Every
run of `check-windows` since then carried the warning: in run 47857177000 (2026-12-07, a push to main),
`##[warning][msystem-mingw64] MINGW64 is deprecated. Migrate to UCRT64 or CLANG64.` 0068's job built nothing either:
it proved a checkout and that the scripts parse.

WSL 2 runs a real Linux kernel in a light VM. Ubuntu under WSL 2 is the route Microsoft documents for Linux tools on
Windows, and cerastes already builds and verifies on Ubuntu 26.04 (decision 0031). A WSL 2 job can therefore test what
a Windows user would run, without a native Windows port (MSVC, or a MinGW build: 0068 item 7, M8).

Facts checked (2026-12-07):
- GitHub's `windows-2025` label is the `win25-vs2026` image, Windows Server 2025 build 26100 (0068's run). Its
  readme lists "Windows Subsystem for Linux (Default, WSLv2): 3.0.5.0" and no distribution. WSL 2 has been on the
  2025 image since runner-images PR #11242 (2024-12-30). GitHub's documentation says nested virtualization on its
  runners "is not officially supported. Any use of nested VMs is experimental". A standard Windows runner of a public
  repository has 4 vCPUs and 16 GB of RAM. WSL 2 gives its VM half of that by default.
- `Vampire/setup-wsl` v7.2.0 (2026-10-14) is the annotated tag `e707f0b6…`, whose commit is
  `4c48163d9f981914dd8caa0fc335fe19cca5bff4`. Read at that commit:
  - `action.yml`: the inputs `distribution` (with `Ubuntu-26.04`), `use-cache`, `wsl-conf`, `set-as-default`,
    `update`, `additional-packages`, `wsl-shell-user`, `wsl-shell-command` and `wsl-version` (default `2`); runs on
    node24.
  - `Distribution.kt`: `Ubuntu-26.04` is `https://releases.ubuntu.com/26.04.1/ubuntu-26.04.1-wsl-amd64.wsl`.
  - `SetupWsl.kt`: the distribution is installed with `wsl --install --from-file … --no-launch --name Ubuntu-26.04`
    when `wsl --help` offers `--from-file`, so WSL puts its virtual disk in its default place on `C:`. The
    `wsl --update` retry runs only on `win22`. The `wsl-bash` wrapper is a `.bat` in `$RUNNER_TEMP`, put on PATH.
    It runs `wsl -u root wslpath`, strips CR from the step's script, and runs
    `wsl bash --noprofile --norc -euo pipefail '<script>'` as the distribution's default user (root for a distribution
    installed this way), from the step's working directory: the workspace, `/mnt/d/a/cerastes/cerastes` in WSL.
  - A Windows environment variable reaches WSL only when `WSLENV` names it (WSL's own rule; the action adds nothing).
- Every repository the clone needs (cerastes, the EDG fork, Silicon, Silver, vlibc) is public over HTTPS, and
  `.gitmodules` names HTTPS URLs. An anonymous `git ls-remote` of each succeeds.
- The native Linux job (run 47857177000) took 4 min 20 s to set up and build, Silicon from the cache, and 4 h 43 min
  in `check.sh` (PR tier): the harness self-test 35 min, the tests 3 h 7 min, the VIR self-test 57 min. That is close
  to GitHub's 360-minute job limit before any WSL overhead. The full check does not fit in a WSL 2 job.
- The documentation examples are tests (invariant 8). Every one of them runs through Silicon even in the PR tier.
  The installation page shows three: `installation/hello.cpp` (the front end), `verifying/midpoint.cpp` and
  `verifying/midpoint_overflow.cpp` ("Verify your first program"). `…/tutorial` holds 85. All the doc examples
  together hold 440 (768 runs).
- The rehearsal (item 9) ran the Linux half of the job in a clean `ubuntu:26.04` container on the x86-64 box, as root.

## Decision

1. **MSYS2 is gone.** The `msys2/setup-msys2` step, `shell: msys2 {0}`, `scripts/ci-mingw64.sh` and the
   `windows-mingw64` profile are removed. `scripts/ci-mingw64.sh` becomes `scripts/ci-wsl.sh` (item 5).

2. **The job.** `check-windows` keeps its id, its output `windows` and its place after `check-linux`. It runs one job
   per `windows` profile, `runs-on: ${{ matrix.runner }}`, `timeout-minutes: 120` (item 9), under the triggers,
   permissions and concurrency of the others. Its `defaults.run.shell` is `wsl-bash {0}`: the one `shell` line of
   ci.yml (0053 item 8), pinned to this job. Its environment: `CERASTES_CI_PROFILE` and `CERASTES_JOBS` from the
   matrix, and `WSLENV` naming exactly those two, `GITHUB_SERVER_URL`, `GITHUB_REPOSITORY`, `GITHUB_SHA`, `ImageOS`
   and `ImageVersion`. No path is passed, so no `/p` flag is needed. Its steps:
   - **Checkout:** `actions/checkout`, shallow, `submodules: recursive`, `persist-credentials: false`, as in 0068.
     It is the first assertion: Git for Windows refuses a path Windows cannot hold, as the contributor's clone did.
   - **Set up WSL:** `Vampire/setup-wsl` at the commit above, `distribution: Ubuntu-26.04`, `wsl-version: 2`,
     `use-cache: false` (the image comes from releases.ubuntu.com on every run, so no cache entry can go stale).
     The guard's ban on the word `shell` also keeps the action's `wsl-shell-*` inputs out of ci.yml.
   - **Build and verify the tutorial:** `scripts/ci-wsl.sh "$CERASTES_CI_PROFILE"`, in WSL (item 5).
   - **Collect the evidence** (`if: ${{ always() }}`): it copies `build/vpr`, `build/env.sh`,
     `build/ci-toolchain.txt` and `build/*.log` of the clone into `build/wsl` of the workspace. The upload, a Windows
     step, cannot see inside the distribution. A run that stopped early has written only part of these, so the copy
     ends in `|| echo …`: it cannot turn a green run red, and a red run is red already.
   - **Upload the evidence** (`if: ${{ always() }}`): `actions/upload-artifact` of `build/wsl`, named as in the
     other jobs.
   No Silicon cache: `actions/cache` would restore into the Windows workspace and not into the clone, and
   `sbt assembly` takes minutes.

3. **The profile.** `scripts/ci_toolchains.toml`: `windows-wsl2`, `platform = "windows"`, `runner =
   "windows-2025"`, `jobs = 4`, `linux_profile = "ubuntu-26.04"`, `cadence = "every"` (item 8).
   - `linux_profile` names the Linux profile whose toolchain, build and exclusions the job uses inside WSL.
     `scripts/ci_profile.py` refuses a name that is not a `linux` profile of the file. Since the distribution is
     `Ubuntu-26.04` and `ci-linux.sh` asserts `/etc/os-release` against the profile's `ubuntu_version`, a
     `linux_profile` of another Ubuntu release fails closed at its first run.
   - `windows_build` is dropped. Nothing inside WSL 2 reads the Windows build: `uname` gives the WSL kernel, and
     interop (`cmd.exe /c ver`) is an extra dependency for a fact that does not change a result.
     `ci_profile.RUNNERS` keeps the build of `windows-2025` as a record. No profile field is compared with it.
   - A `windows` profile has no compiler fields and no exclusions of its own: those of its `linux_profile` apply
     (item 6). It is never a reference (0053 item 8): the references stay the macOS and Linux `every` profiles.

4. **Why a clone inside the distribution.** The workspace is Git for Windows' checkout on `D:`, reached under
   `/mnt/d` through WSL's 9P file system. There, a submodule's text files may be CRLF (Git for Windows'
   `core.autocrlf=true`; `.gitattributes` binds only cerastes' own files, 0068 item 2), EDG's 18 symbolic links are
   text files (`core.symlinks=false`), Linux `git` may refuse the tree as of dubious ownership, and every file
   operation is slow. A Windows user is told to clone inside the distribution (item 7), and the job does the same.
   It uses an anonymous HTTPS clone of `$GITHUB_SERVER_URL/$GITHUB_REPOSITORY` at `$GITHUB_SHA`. That is the commit
   `actions/checkout` checked out: for a pull request, the merge commit, which GitHub serves by its SHA. The
   submodules are full clones, so `third_party/edg` has its history and `origin/cerastes` (decision 0009).

5. **The script.** `scripts/ci-wsl.sh <profile>`, run from the workspace as root, in the style of `ci-linux.sh`.
   - **Machine:** it reports `uname -a`, `/etc/os-release`, the image, `WSL_DISTRO_NAME`, `nproc`, `free -g`, and
     `df -h` of `C:` (which holds the distribution's virtual disk) and of the workspace. It asserts `x86_64`, a kernel
     release containing `microsoft-standard-WSL2` (WSL 1 reports `…-Microsoft`), and root. Inside WSL, `df` sees
     only the virtual disk, so `ci-linux.sh`'s free-space assertion holds trivially there.
   - **Environment:** it asserts that none of `CERASTES_EDG_SRC`, `CERASTES_CLANG_MAJOR`, `CERASTES_GCC_MAJOR`,
     `CERASTES_BUILD_COMPILER`, `CERASTES_CHECK_BASE`, `CERASTES_LONG` and `JAVA_HOME_17_X64` is set. It asserts
     that `GITHUB_SHA` is 40 hex digits and that `GITHUB_SERVER_URL` and `GITHUB_REPOSITORY` are set (`WSLENV`
     dropped is caught here).
   - **Packages:** `apt-get install --no-install-recommends` of what GitHub's Ubuntu image has and a new distribution
     lacks: `ca-certificates curl git unzip cmake ninja-build python3 nodejs npm openjdk-17-jdk-headless sudo`. That
     is the Linux list of the installation page without the compilers and ShellCheck, which `ci-linux.sh` installs,
     plus `sudo`, which it calls apt-get through. It asserts `javac` of the JDK 17.
   - **Profile:** the platform must be `windows`. It reads `linux_profile`.
   - **Clone:** to `$HOME/cerastes`, which must not exist. It fetches `$GITHUB_SHA`, checks it out detached, runs
     `git submodule update --init --recursive`, and asserts that HEAD is `$GITHUB_SHA`. Then
     `scripts/check_paths.py --worktree` checks the clone: every file there, text files LF, submodules at their
     gitlinks.
   - **Toolchain and build:** `export JAVA_HOME_17_X64=/usr/lib/jvm/java-17-openjdk-amd64`, then
     `CERASTES_CI_PROFILE="$LINUX_PROFILE" scripts/ci-linux.sh "$LINUX_PROFILE"` in the clone, exactly once. That
     script's own assertions, compilers, EDG tree check, bootstrap and toolchain report are those of the Linux job.
     `CERASTES_CI_PROFILE` names the Linux profile for it, as its first check requires.
   - **The slice:** item 6.
   The self-test guards the script like the other setup scripts: every assertion line pinned, in order, and every
   other line a harmless reporting shape. It never runs `bootstrap.sh` itself, only through `ci-linux.sh`.

6. **The slice.** `CERASTES_CI_PROFILE="$LINUX_PROFILE" python3 scripts/run_tests.py` over
   `doc/modules/ROOT/examples/installation`, `…/verifying/midpoint.cpp`, `…/verifying/midpoint_overflow.cpp` and
   `…/tutorial`. Then `python3 scripts/lint_viper.py` lints the Viper those runs left (invariant 4).
   - These are the examples a new user meets first: the three the installation page shows, and every chapter of the
     tutorial. They run in both modes, through EDG, the encoder, Silicon and Z3, with the `native-ok` compilations by
     clang and GCC.
   - No `--pr-base`: every Silicon run of the slice is made.
   - The Linux profile's exclusions apply. The reference has none, and a nightly Linux profile named here brings its
     own.
   - The harness self-test, the rest of the tests, the VIR self-test, the walker oracle and the docs build are left
     to the Linux and macOS jobs. They exercise nothing that WSL changes, and with them the job would not fit in 360
     minutes.

7. **What it claims.** The installation page says:
   - Windows is supported through WSL 2 with Ubuntu 26.04;
   - clone inside the distribution, not under `/mnt/c`, and follow the Linux section;
   - a CI job builds cerastes there and verifies every example of the installation page and of the tutorial;
   - the rest of the suite runs on Linux and macOS only.

   The developer guide's CI section (`doc/modules/ROOT/pages/dev/testing.adoc`) describes the job and its
   dispatch.

   Differences between the job and a user's distribution:
   - The job runs as root (setup-wsl's default). A user's distribution has a non-root default user with `sudo`.
     Only `apt-get` needs root.
   - The job's distribution is new on every run.
   - WSL appends the Windows PATH to the Linux one, in the job as for a user. Windows programs need their `.exe`
     suffix, so they shadow no Linux tool.

   Not claimed: native Windows (MSVC, or a MinGW or UCRT64 build), and the rest of the suite under WSL. The M8 note
   keeps native Windows as future work, and 0068 item 7's analysis of it (an EDG configuration for the target, a
   process layer without `posix_spawn`, LLP64) still holds for any native port.

8. **Cadence: `every`.** The profile was first committed at `dispatch`, the file's rule for a new toolchain. A pull
   request runs only the `every` profiles, so PR #43's run skipped the job: an empty matrix is a skipped job, shown as
   `check (${{ matrix.profile }})`. As with 0068's job on PR #42, the owner wants the job on the pull request. So
   the profile is at `every`, and the pull request's own run is its first. It adds one parallel job (item 9), which is
   much shorter than the Linux and macOS jobs and free for a public repository. It also restores 0068's guard on every
   event: a Git for Windows checkout of the change.

9. **The rehearsal and the timeout.** On the x86-64 box, as root in a clean `ubuntu:26.04` container at `66e2201a`,
   with `CERASTES_JOBS=4`. Each phase was timed:

   | Phase | Time |
   | --- | --- |
   | the apt line | 51 s |
   | the anonymous clone with its submodules | 50 s |
   | `ci-linux.sh ubuntu-26.04`: compilers, EDG, `sbt assembly` without a cache, Z3, clang-format, `npm ci`, cerastes | 3 min 7 s |
   | the slice before the two midpoint examples were added: 343 passed, 0 failed; native-ok runs clang 84, GCC 84 | 5 min 37 s |
   | `lint_viper.py`: 170 files clean | 13 s |
   | total | about 10.5 min |

   The only warning was `node v22.22.1 found; doc/.node-version asks for 26`. That is Ubuntu 26.04's `nodejs`, and
   the installation page already says another Node major gives a warning. The slice builds no docs.

   The native Linux job runs its PR tier several times slower than this box runs the full check. Allowing for that,
   for WSL's nesting and for the two downloads (the distribution, about 0.4 GB, and the packages), the job should take
   well under an hour. `timeout-minutes: 120` leaves that margin twice over, far from the 360-minute limit. The first
   run reports its own timings, and they can tighten the limit later.

10. **Risks, all fail-closed.** Nested virtualization is experimental on GitHub's runners. A WSL job can hang the
    runner, and then only the job's timeout ends it. `C:` must hold the distribution's growing virtual disk. An
    image without WSL 2 fails at `setup-wsl` or at the kernel assertion. None of these can turn a red result green.
