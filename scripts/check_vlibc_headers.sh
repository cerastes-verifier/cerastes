#!/usr/bin/env bash
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#
# Decision 0046 item 3 (audit S5): vlibc's headers are system files for the front end in verify mode, where EDG
# drops warnings and downgrades discretionary errors in them, so this compiles every header of the active vlibc's
# include/vlibc once more as an ordinary (non-system) header, in C23 and C++20, and requires no diagnostic at all.
#
# The EDG flags are the driver's own: `cerastes --cerastes_print_edg_command <mode>` prints the arguments
# `cerastes verify` would pass, with the two vlibc directories as plain -I directories in the places where verify mode
# puts them as --sys_include (the shim first, so a bare <stdlib.h> reaches it; <vlibc>/include second, for
# <vlibc/...>).  build/cerastes-fe runs them; it defines __CERASTES__ itself, so that argument is left out.
# Decision 0083 item 4: the C++ compilations run once over every C++ library of the installation (CERASTES_CXX_LIBRARIES,
# the values of --stdlib=), and the shim's forwarder `cstdlib`, which is no *.h header, is compiled like the headers, in
# C++ only.
# Decision 0075 item 15: a file under <vlibc>/src is a vlibc source file, which a test may include through the system
# include directory.  So every *.c file under <vlibc>/src (found by find, any depth, regular files and symlinks) is compiled once
# more the same way, in C23 (libvlibc is C), and the script prints exactly the files it compiled.  A vlibc tree that has
# src/string.c fails unless src/string.c is among them; a tree without src/string.c (an older pin) says so in words.
# Each header is included twice: as the shim (`#include <name.h>`) and as `#include <vlibc/name.h>`.  Needs scripts/bootstrap.sh.

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
[[ -f "$ROOT/build/env.sh" ]] || { echo "check_vlibc_headers.sh: run scripts/bootstrap.sh first" >&2; exit 2; }
# shellcheck source=/dev/null
. "$ROOT/build/env.sh"

shim="$CERASTES_VLIBC_DIR/include/vlibc"
[[ -d "$shim" ]] || { echo "check_vlibc_headers.sh: no $shim" >&2; exit 2; }
# The vlibc source files, relative to the vlibc directory, one per line, in C order.
sources=()
if [[ -d "$CERASTES_VLIBC_DIR/src" ]]; then
  while IFS= read -r line; do
    [[ -n "$line" ]] && sources+=("$line")
  done < <(cd "$CERASTES_VLIBC_DIR" && find src \( -type f -o -type l \) -name '*.c' | LC_ALL=C sort)
fi
if [[ -e "$CERASTES_VLIBC_DIR/src/string.c" ]]; then
  has_string=0
  for src in ${sources[@]+"${sources[@]}"}; do
    [[ "$src" == src/string.c ]] && has_string=1
  done
  if [[ $has_string -eq 0 ]]; then
    echo "check_vlibc_headers.sh: FAIL: $CERASTES_VLIBC_DIR/src/string.c exists but is not among the files to compile (is it a regular file or a symlink?)" >&2
    exit 1
  fi
fi
work="$(mktemp -d "${TMPDIR:-/tmp}/cerastes-vlibc-headers.XXXXXX")"
trap 'rm -rf "$work"' EXIT

# The C++ libraries of this installation; C has none, so its one row is the empty word.
libraries=()
read -ra libraries <<< "${CERASTES_CXX_LIBRARIES:-}"
[[ ${#libraries[@]} -gt 0 ]] || { echo "check_vlibc_headers.sh: no CERASTES_CXX_LIBRARIES in build/env.sh: run scripts/bootstrap.sh" >&2; exit 2; }
rows=("c23:")
for library in "${libraries[@]}"; do
  rows+=("c++20:$library")
done

failed=0
checked=0
compiled=()
for row in "${rows[@]}"; do
  mode="${row%%:*}"
  library="${row#*:}"
  what="$mode${library:+, $library}"
  option=()
  [[ -z "$library" ]] || option=("--stdlib=$library")
  # A command that fails must fail the script: a process substitution would hide its status.
  command="$("$CERASTES_VERIFY" --cerastes_print_edg_command "$mode" ${option[@]+"${option[@]}"})" \
    || { echo "check_vlibc_headers.sh: FAIL: no EDG command for $what" >&2; exit 1; }
  args=()
  while IFS= read -r line; do
    # Also the driver's macOS `-D_FORTIFY_SOURCE=0` (decision 0075 item 14, amended in session 8): cerastes-fe refuses a -D of a
    # reserved identifier, and the header check then reads the SDK's default headers, not the unfortified ones verify mode reads.
    [[ -z "$line" || "$line" == -D__CERASTES__=* || "$line" == -D_FORTIFY_SOURCE=* ]] || args+=("$line")
  done <<< "$command"
  [[ ${#args[@]} -gt 0 ]] || { echo "check_vlibc_headers.sh: no EDG arguments for $what" >&2; exit 1; }
  # A vlibc from before question 2144 (no forwarder `cstdlib`) redeclares the functions without the platform's exception
  # specification, and EDG #541 fires on glibc, whose __THROW is `noexcept(true)`: suppressed for that older pin alone.
  [[ "$mode" == c23 || -f "$shim/cstdlib" ]] || args+=(--diag_suppress=541)
  ext=c
  [[ "$mode" == c23 ]] || ext=cpp
  headers=("$shim"/*.h)
  [[ "$mode" == c23 || ! -f "$shim/cstdlib" ]] || headers+=("$shim/cstdlib")
  for header in "${headers[@]}"; do
    [[ -f "$header" ]] || continue
    name="$(basename "$header")"
    for form in "$name" "vlibc/$name"; do
      tu="$work/tu.$ext"
      printf '#include <%s>\n' "$form" > "$tu"
      status=0
      "$CERASTES_FE" "${args[@]}" "$tu" > "$work/out.txt" 2>&1 || status=$?
      checked=$((checked + 1))
      if [[ $status -ne 0 || -s "$work/out.txt" ]]; then
        echo "check_vlibc_headers.sh: FAIL: #include <$form> ($what): exit $status" >&2
        cat "$work/out.txt" >&2
        failed=$((failed + 1))
      fi
    done
  done
  # Decision 0075 item 15: a test includes <vlibc>/src/string.c through the system include directory, where the front end
  # relaxes its warnings; the same file compiled here as an ordinary file must give no diagnostic.  C23 only (libvlibc is C).
  if [[ "$mode" == c23 ]]; then
    for src in ${sources[@]+"${sources[@]}"}; do
      status=0
      "$CERASTES_FE" "${args[@]}" "$CERASTES_VLIBC_DIR/$src" > "$work/out.txt" 2>&1 || status=$?
      checked=$((checked + 1))
      compiled+=("$src")
      if [[ $status -ne 0 || -s "$work/out.txt" ]]; then
        echo "check_vlibc_headers.sh: FAIL: $src ($mode): exit $status" >&2
        cat "$work/out.txt" >&2
        failed=$((failed + 1))
      fi
    done
  fi
done
if [[ $checked -eq 0 ]]; then
  echo "check_vlibc_headers.sh: no header found in $shim" >&2
  exit 1
fi
if [[ $failed -ne 0 ]]; then
  echo "check_vlibc_headers.sh: $failed of $checked compilations had diagnostics (decision 0046 item 3)" >&2
  exit 1
fi
# A vlibc tree with src/string.c must have compiled it: the loop above cannot skip it, and this says so if it ever does.
if [[ -e "$CERASTES_VLIBC_DIR/src/string.c" ]]; then
  found=0
  for src in ${compiled[@]+"${compiled[@]}"}; do
    [[ "$src" == src/string.c ]] && found=1
  done
  if [[ $found -eq 0 ]]; then
    echo "check_vlibc_headers.sh: FAIL: src/string.c exists but no compilation of it ran" >&2
    exit 1
  fi
fi
if [[ ${#compiled[@]} -eq 0 ]]; then
  note="no vlibc source file compiled (no *.c under src/)"
else
  note="vlibc source files compiled: ${compiled[*]}"
fi
[[ -e "$CERASTES_VLIBC_DIR/src/string.c" ]] || note="$note; this vlibc has no src/string.c (an older pin)"
forwarder="no forwarder cstdlib (an older pin)"
[[ ! -f "$shim/cstdlib" ]] || forwarder="its forwarder cstdlib (C++)"
echo "check_vlibc_headers.sh: $checked compilations as non-system files, no diagnostics: vlibc's headers (C23, and C++20 over ${libraries[*]}), $forwarder; $note"
