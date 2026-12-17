# edg-backend-ci report 1 (2026-12-17): SC2337 in scripts/bootstrap.sh and scripts/format.sh

Outcome: DONE. Nine SC2337 warnings (eight lines; line 519 had two) are fixed in the two files. shellcheck 0.11.0 and 0.12.0
both report nothing on `scripts/*.sh` (exit 0); `bash -n` clean on both. No bootstrap.sh run, no cmake build, no
`build/cerastes` change. Edits were by writing `<file>.new` and `mv` over the old file (modes kept, 0775). [R] all below.

## Baseline (before the edit)
`shellcheck-v0.12.0 -f gcc scripts/*.sh`: exit 1, SC2337 at bootstrap.sh 125, 153, 378, 400, 506, 511, 519 (twice: cols 25
and 64), format.sh 41. 0.11.0: exit 0.

## shellcheck 0.12.0
Downloaded from the project release (`curl -fsSL`, exit 0) into
`build/m4.6/s4/edg-backend-ci/sc012/` (`shellcheck-v0.12.0/shellcheck`, `--version` = 0.12.0); run only on our scripts.

## The diff (each `cmd | grep -q` becomes `grep -q <<<"$(cmd)"`; same command, pattern and die text)
- 125 `grep -q "^Apple clang version $CLANG_MAJOR\." <<<"$(clang --version 2>&1 | head -1)" \`
- 153 `grep -q '"17\.' <<<"$("$JAVA_HOME/bin/java" -version 2>&1 | head -1)" \`
- 378 `grep -q "Z3 version $Z3_VERSION" <<<"$("$Z3_EXE" --version)" || die ...`
- 400 `grep -q "^clang-format version $CLANG_FORMAT_VERSION\$" <<<"$("$CLANG_FORMAT_EXE" --version)" \`
- 506 `grep -q "clang version $CLANG_MAJOR\\." <<<"$("$CLANG_CXX" --version 2>&1 | head -1)" \`
- 511 `grep -q 'Apple clang' <<<"$("$CLANG_CXX" --version 2>&1 | head -1)" || die ...`
- 519 `grep -q 'GCC' <<<"$(sed -n 1p <<<"$out")" || grep -q 'Free Software Foundation' <<<"$(sed -n 2p <<<"$out")"`
- format.sh 41 `grep -q "clang-format version $WANT\$" <<<"$("$CF" --version)" \`
`git diff --stat -- scripts/bootstrap.sh scripts/format.sh`: 2 files, 8 insertions(+), 8 deletions(-) (bootstrap 7+/7-
... format 1+/1-). Whole-tree `git diff --stat` also lists V2's uncommitted files, which are not mine; the two scripts
were unmodified before this task.

## Checks
- `shellcheck scripts/*.sh` (0.11.0, /usr/bin): exit 0, no output. Same with 0.12.0: exit 0, no output.
- `bash -n scripts/bootstrap.sh`, `bash -n scripts/format.sh`: exit 0 each.
- `scripts/format.sh --check`: "130 files conform", exit 0. With `CERASTES_CLANG_FORMAT=/usr/bin/true`: "format.sh: /usr/bin/true
  is not clang-format 23.1.3; run scripts/bootstrap.sh", exit 2 (mismatch still dies).
- Scratch exercise (`build/m4.6/s4/edg-backend-ci/exercise.sh`, `exercise2.sh`; lines copied verbatim, `set -euo pipefail`,
  real tools from build/env.sh): line 378 passes with Z3 4.16.0, dies with `Z3_VERSION=4.15.0`; line 400 passes with 23.1.3,
  dies with 1.0.0; line 153 passes for /usr/lib/jvm/java-17-openjdk-amd64, dies for java-25 ("no JDK 17 at ..."); line 506
  passes with clang 23 (/usr/bin/clang++), dies with major 99; `is_gcc` (extracted from the file) says yes for /usr/bin/g++,
  no for clang++ and /bin/true.
- NOT exercised on Linux (macOS only): lines 125 and 511 (Apple clang); bash -n and shellcheck only. Line 519's second
  alternative (the "Free Software Foundation" line) is only checked by shellcheck/bash -n, since g++ matched on 'GCC'.
- Semantics note [I]: the left side's exit status no longer counts (it never reaches the grep in a pipe); an absent or
  failing tool gives empty text, grep fails, and the same `die` runs.
- Processes started: none left. No `bootstrap.sh`/cmake run.
