#!/usr/bin/env bash
# usage: CPFE_DIR=<build dir>/bin EDG_TREE=<edg worktree> pr.sh file [extra opts]  -- gcc base, std by extension, no code
# generation unless CG=1; CPP=1: cpfe-cp; CM=1: cerastes's mode as near as the stock build gets it (clang 21 emulation,
# template bodies scanned at the definition, instances made: Audit M2 item 1).  (this session's copy)
f=$(readlink -f "$1"); shift
case "$f" in *.c) std=--c23;; *) std=--c++20;; esac
case "$*" in *--g++*|*--gcc*|*--clang*|*--c++*|*--c[0-9]*) std="";; esac
cg=--no_code_gen; [ -n "${CG:-}" ] && cg=
export EDG_BASE=$EDG_TREE/bases/docker/dev-env/gcc
bin=$CPFE_DIR/cpfe; [ -n "${CPP:-}" ] && bin=$CPFE_DIR/cpfe-cp
[ -n "${CM:-}" ] && set -- --clang_version=210108 --no_defer_parse_function_templates --instantiate=used "$@"
d=$(mktemp -d)
(cd "$d" && "$bin" $std $cg "$@" "$f" 2>&1); echo "rc=$?"
rm -rf "$d"
