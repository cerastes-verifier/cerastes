#!/usr/bin/env bash
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/env.sh >/dev/null 2>&1; export S DR
one() { f=$1; o="$(basename $f .cpp)"; for d in ${DR:-js2}; do for l in libstdc++ libc++; do r=$($S/frozen/$d/cerastes verify --stdlib=$l --cerastes_verify_selftest=silicon_timeout $f 2>&1); if grep -q 'did not finish within 0' <<<"$r"; then m=A; else m="[$(grep -m1 error <<<"$r" | sed 's/.*error[^:]*: //' | cut -c1-230)]"; fi; o="$o $d/$l:$m"; done; done; g=$(g++-16 -std=c++20 -w -I$S/js-wt/include -fsyntax-only $f 2>&1 | grep -m1 error); echo "$o ${g:+GXX-ERR $g}"; }
export -f one; printf '%s\n' "$@" | xargs -P 5 -I{} bash -c 'one {}'
