#!/usr/bin/env bash
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#
# The runner check of the `check-windows` job of .github/workflows/ci.yml (decision 0068,
# stage 1), the counterpart of scripts/ci-linux.sh: `scripts/ci-mingw64.sh <profile>`, a
# Windows profile of scripts/ci_toolchains.toml, run under MSYS2's MINGW64 bash.  Asserts
# that the machine is the MINGW64 environment on x86-64 Windows the profile names (the
# build `uname -s` reports), that no variable a later build would depend on is set, that
# python3 is at least 3.11, that scripts/check_paths.py --worktree finds the checkout
# sound and that every script parses under MSYS2's bash (a CRLF checkout does not).
# It builds nothing and runs no test: cerastes does not build on Windows yet (decision
# 0068 item 7).  The expected values come from the profile, which scripts/ci_profile.py
# validates; an assertion that fails is never loosened here.

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

MSYSTEM_EXPECTED=MINGW64
ARCH=x86_64

step() { printf '\n==== %s\n' "$*"; }
want() { printf 'ci-mingw64.sh: %s\n' "$*" >&2; exit 1; }
# Print "tool: first line of its version output", or say it is missing.
ver() {
  local tool="$1"
  shift
  if command -v "$tool" >/dev/null; then
    printf '%-8s %s\n' "$tool" "$("$tool" "$@" 2>&1 | sed -n 1p)"
  else
    printf '%-8s <missing>\n' "$tool"
  fi
}

# ---- The profile: the expected values (decisions 0053 and 0068) ------------------
step "profile"
[[ $# -eq 1 ]] || want "usage: scripts/ci-mingw64.sh <profile>, a Windows profile of scripts/ci_toolchains.toml"
PROFILE="$1"
[[ "${CERASTES_CI_PROFILE:-$PROFILE}" == "$PROFILE" ]] || want "CERASTES_CI_PROFILE is $CERASTES_CI_PROFILE, but the profile given is $PROFILE"
PLATFORM="$(python3 -I scripts/ci_profile.py get "$PROFILE" platform)" || want "no profile $PROFILE (python3 -I scripts/ci_profile.py list)"
[[ "$PLATFORM" == windows ]] || want "$PROFILE is a $PLATFORM profile; scripts/ci-mingw64.sh checks Windows runners"
WINDOWS_BUILD="$(python3 -I scripts/ci_profile.py get "$PROFILE" windows_build)" || want "the profile $PROFILE has no windows_build"
printf 'profile: %s (Windows build %s)\n' "$PROFILE" "$WINDOWS_BUILD"

step "machine"
uname -a
printf 'image:   %s %s\n' "${ImageOS:-local}" "${ImageVersion:-local}"
[[ "${MSYSTEM:-}" == "$MSYSTEM_EXPECTED" ]] || want "MSYSTEM is '${MSYSTEM:-}', expected $MSYSTEM_EXPECTED"
[[ "$(uname -s)" == "MINGW64_NT-10.0-$WINDOWS_BUILD" ]] || want "the system is $(uname -s), expected MINGW64_NT-10.0-$WINDOWS_BUILD"
[[ "$(uname -m)" == "$ARCH" ]] || want "the machine is $(uname -m), expected $ARCH"

step "environment"
for var in CC CXX CFLAGS CXXFLAGS CPPFLAGS LDFLAGS CPATH C_INCLUDE_PATH CPLUS_INCLUDE_PATH LIBRARY_PATH PYTHONPATH PYTHONHOME CERASTES_EDG_SRC CERASTES_CLANG_MAJOR CERASTES_GCC_MAJOR CERASTES_BUILD_COMPILER; do
  [[ -z "${!var+set}" ]] || want "$var is set; the build must not depend on it (decisions 0016, 0053, 0068)"
done
printf 'CERASTES_JOBS=%s\n' "${CERASTES_JOBS:-<unset>}"

step "tools"
ver bash --version
ver git --version
ver python3 --version
python3 -I -c 'import sys; raise SystemExit(sys.version_info < (3, 11))' || want "python3 is older than 3.11"

step "paths"
python3 -I scripts/check_paths.py --worktree || want "the checkout has a path or a file Windows cannot hold (scripts/check_paths.py --worktree)"

step "scripts"
for script in scripts/*.sh; do
  bash -n "$script" || want "$script does not parse under MSYS2's bash (line endings?)"
done

printf 'ci-mingw64.sh: %s is sound for stage 1 of decision 0068: the checkout, its paths and its scripts (nothing is built)\n' "$PROFILE"
