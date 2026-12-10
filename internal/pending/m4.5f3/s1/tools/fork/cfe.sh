#!/usr/bin/env bash
# usage: cfe.sh --c23|--c++20 [--cerastes_walk|--il_display] file ; the FP cerastes-fe (fork series, probe attribute cerastes::ghost)
E=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-edg
F=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork
export EDG_BASE=$F/bases/docker/dev-env/clang
CINC=/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include
CXXINC=/usr/lib/llvm-21/include/c++/v1:$CINC
inc=$CXXINC
for a in "$@"; do [[ "$a" =~ ^--c([0-9]+)?$ ]] && inc=$CINC; done
args=()
IFS=: read -r -a dirs <<<"$inc"
for d in "${dirs[@]}"; do args+=("--sys_include=$d"); done
args+=("--sys_include=$E/include")
exec $E/build/override/cerastes-fe --clang_version=210108 "${args[@]}" "$@"
