#!/usr/bin/env bash
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#
# The script of the `check-windows` job of .github/workflows/ci.yml (decision 0072): `scripts/ci-wsl.sh
# <profile>`, a Windows profile of scripts/ci_toolchains.toml, run as root in the Ubuntu distribution that
# Vampire/setup-wsl installs under WSL 2 on GitHub's Windows runner, from the runner's own checkout (under /mnt).
# Asserts that the machine is WSL 2 on x86-64; installs what GitHub's Ubuntu image has and a new distribution
# lacks; clones the commit under test into the distribution's own file system, because the runner's checkout is
# Git for Windows' (a submodule's text files may be CRLF there, and its symbolic links are text files); and, in
# that clone, runs scripts/ci-linux.sh with the profile's `linux_profile` (that profile's assertions, compilers
# and build), then the slice of decision 0072 item 6: the examples of the installation page and of the tutorial
# through the verifier, with that profile's exclusions, and the lint of the Viper they leave.  The expected values come from
# the profiles, which scripts/ci_profile.py validates; an assertion that fails is never loosened here.

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

ARCH=x86_64
WSL2_KERNEL=microsoft-standard-WSL2
JDK17=/usr/lib/jvm/java-17-openjdk-amd64
CLONE="$HOME/cerastes"

export DEBIAN_FRONTEND=noninteractive

step() { printf '\n==== %s\n' "$*"; }
want() { printf 'ci-wsl.sh: %s\n' "$*" >&2; exit 1; }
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

step "usage"
[[ $# -eq 1 ]] || want "usage: scripts/ci-wsl.sh <profile>, a Windows profile of scripts/ci_toolchains.toml"
PROFILE="$1"
[[ "${CERASTES_CI_PROFILE:-$PROFILE}" == "$PROFILE" ]] || want "CERASTES_CI_PROFILE is $CERASTES_CI_PROFILE, but the profile given is $PROFILE"

# ---- The machine: WSL 2 on x86-64, as root (decision 0072 item 5) ----------------
step "machine"
uname -a
cat /etc/os-release
printf 'image:   %s %s\n' "${ImageOS:-local}" "${ImageVersion:-local}"
printf 'distro:  %s\n' "${WSL_DISTRO_NAME:-<unset>}"
nproc
free -g
df -h /mnt/c "$ROOT"
[[ "$(uname -m)" == "$ARCH" ]] || want "the machine is $(uname -m), expected $ARCH"
[[ "$(uname -r)" == *"$WSL2_KERNEL"* ]] || want "the kernel is $(uname -r), expected WSL 2's (*$WSL2_KERNEL*)"
[[ "$(id -u)" == 0 ]] || want "the user is $(id -un), expected root (the distribution's default user; apt-get runs here)"

step "environment"
for var in CERASTES_EDG_SRC CERASTES_CLANG_MAJOR CERASTES_GCC_MAJOR CERASTES_BUILD_COMPILER CERASTES_CHECK_BASE CERASTES_LONG JAVA_HOME_17_X64; do
  [[ -z "${!var+set}" ]] || want "$var is set; the job must not depend on it (decisions 0053 and 0072)"
done
[[ "${GITHUB_SHA:-}" =~ ^[0-9a-f]{40}$ ]] || want "GITHUB_SHA is '${GITHUB_SHA:-}', not a commit (the job's WSLENV passes it)"
[[ -n "${GITHUB_SERVER_URL:-}" && -n "${GITHUB_REPOSITORY:-}" ]] || want "GITHUB_SERVER_URL or GITHUB_REPOSITORY is not set (the job's WSLENV passes them)"
printf 'CERASTES_JOBS=%s\n' "${CERASTES_JOBS:-<unset>}"

# ---- What GitHub's Ubuntu image has and a new distribution lacks (decision 0072 item 5) ----
# The tools of the Linux section of doc/modules/ROOT/pages/installation.adoc but the compilers and ShellCheck,
# which scripts/ci-linux.sh installs, and sudo, which it runs apt-get with.
step "packages"
apt-get update -q
apt-get install -y -q --no-install-recommends ca-certificates curl git unzip cmake ninja-build python3 nodejs npm \
  openjdk-17-jdk-headless sudo
[[ -x "$JDK17/bin/javac" ]] || want "no JDK 17 at $JDK17 (openjdk-17-jdk-headless)"
ver git --version
ver python3 --version
ver cmake --version
ver ninja --version
ver node --version

# ---- The profile: read from scripts/ci_toolchains.toml, never written here -------
step "profile"
PLATFORM="$(python3 -I scripts/ci_profile.py get "$PROFILE" platform)" || want "no profile $PROFILE (python3 -I scripts/ci_profile.py list)"
[[ "$PLATFORM" == windows ]] || want "$PROFILE is a $PLATFORM profile; scripts/ci-wsl.sh runs on Windows runners"
LINUX_PROFILE="$(python3 -I scripts/ci_profile.py get "$PROFILE" linux_profile)" || want "the profile $PROFILE has no linux_profile"
printf 'profile: %s (under WSL 2, the toolchain of %s)\n' "$PROFILE" "$LINUX_PROFILE"

# ---- The clone: the commit under test, in the distribution's own file system -----
step "clone"
[[ ! -e "$CLONE" ]] || want "$CLONE exists; the clone must be a new one"
git clone --quiet --no-checkout "$GITHUB_SERVER_URL/$GITHUB_REPOSITORY.git" "$CLONE"
git -C "$CLONE" fetch --quiet --no-tags origin "$GITHUB_SHA"
git -C "$CLONE" checkout --quiet --detach "$GITHUB_SHA"
git -C "$CLONE" submodule update --init --recursive --quiet
head="$(git -C "$CLONE" rev-parse HEAD)" || want "the clone has no HEAD"
[[ "$head" == "$GITHUB_SHA" ]] || want "the clone is at $head, expected $GITHUB_SHA"
cd "$CLONE"
python3 -I scripts/check_paths.py --worktree || want "the clone has a path Windows cannot hold or a submodule off its pin (scripts/check_paths.py --worktree)"

# ---- The Linux profile's toolchain and build, then the slice (decision 0072 item 6) ----
step "linux toolchain"
export JAVA_HOME_17_X64="$JDK17"
CERASTES_CI_PROFILE="$LINUX_PROFILE" scripts/ci-linux.sh "$LINUX_PROFILE"

step "tutorial"
# the installation page's examples and the tutorial's: every Silicon run is made (no PR tier), under the exclusions
# of the profile whose toolchain this is
CERASTES_CI_PROFILE="$LINUX_PROFILE" python3 scripts/run_tests.py doc/modules/ROOT/examples/installation doc/modules/ROOT/examples/verifying/midpoint.cpp doc/modules/ROOT/examples/verifying/midpoint_overflow.cpp doc/modules/ROOT/examples/tutorial
python3 scripts/lint_viper.py

printf 'ci-wsl.sh: %s built cerastes under WSL 2 and verified the examples of the installation page and the tutorial (decision 0072)\n' "$PROFILE"
