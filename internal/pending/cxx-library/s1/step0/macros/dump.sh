#!/usr/bin/env bash
# usage: dump.sh <reader> <header>: the macros defined after the one include, as <reader> lists them, into
# dump/<reader>.<header>.txt (no file when the reader fails: dump/<reader>.<header>.fail holds its message).
set -u
M="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
S=$(dirname "$(dirname "$M")")
G=$S/edg-backend-A/g14
r="$1"; h="$2"
f=$h; [[ "$h" == "(none)" ]] && f=none
src=$M/src/$f.cpp
out=$M/dump/$r.$f
w=$M/work
case "$r" in
  fe.libcxx)    cmd=(env NOVLIBC=1 "$S/bin/fe.sh" base-v1 --list_macros) ;;
  fev.libcxx)   cmd=("$S/bin/fe.sh" x-v1 --list_macros) ;;
  fe.s16)       cmd=(env NOVLIBC=1 "$S/bin/fe.sh" x-s16 --list_macros) ;;
  fev.s16)      cmd=("$S/bin/fe.sh" x-s16 --list_macros) ;;
  fe.s15)       cmd=(env NOVLIBC=1 "$S/bin/fe.sh" x-s15 --list_macros) ;;
  fev.s15)      cmd=("$S/bin/fe.sh" x-s15 --list_macros) ;;
  fe.s14)       cmd=(env NOVLIBC=1 "$G/fe14.sh" x-s14c20 --list_macros) ;;
  fev.s14)      cmd=("$G/fe14.sh" x-s14c20 --list_macros) ;;
  clang.libcxx) cmd=(clang++-21 -stdlib=libc++ -std=c++20 -dM -E) ;;
  clang.s16)    cmd=(clang++-21 -std=c++20 -dM -E) ;;
  clang.s15)    cmd=(clang++-21 --gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/15 -std=c++20 -dM -E) ;;
  gxx.s16)      cmd=(g++-16 -std=c++20 -dM -E) ;;
  gxx.s15)      cmd=(g++-15 -std=c++20 -dM -E) ;;
  *) echo "bad reader $r" >&2; exit 9 ;;
esac
if ! env -C "$w" nice -n 19 timeout 600 "${cmd[@]}" "$src" > "$out.part" 2> "$out.err"; then
  mv "$out.err" "$out.fail"; rm -f -- "${out:?}.part"
else
  mv "$out.part" "$out.txt"; rm -f -- "${out:?}.err"
fi
exit 0
