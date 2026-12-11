#!/usr/bin/env bash
# usage: pr.sh file [extra opts]  -- series' cpfe (BIN=... to change), gcc base, std by extension, no code gen unless CG=1
D=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3
F=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork
f=$(readlink -f "$1"); shift
case "$f" in *.c) std=--c23;; *) std=--c++20;; esac
case "$*" in *--g++*|*--gcc*|*--clang*) std="";; esac
cg=--no_code_gen; [ -n "$CG" ] && cg=
export EDG_BASE=$F/bases/docker/dev-env/gcc
if [ -n "$CPP" ]; then bin=$D/s1/edg-fork/stock/bin/cpfe-cp; else bin=$D/s1/edg-fork/stock/bin/cpfe; fi
[ -n "$BIN" ] && bin=$BIN
d=$(mktemp -d -p $D/s2/edg-fork/w)
(cd $d && "$bin" $std $cg "$@" "$f" 2>&1); echo "rc=$?"
rm -rf $d
