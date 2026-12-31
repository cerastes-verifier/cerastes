#!/bin/bash
# hook.sh <driver> <tag> <compiler> <prog> <stdlib or -> [ENV=..|-NAME ...]: one hook run, one line
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library; S=$W/build/cxx-library/s4; A=$S/audit-C; D=$S/audit-C2
export PATH=$D/bin:$A/bin:$PATH
b=$1; t=$2; cc=$3; p=$4; l=$5; shift 5; o=(); [ "$l" != - ] && o=(--stdlib=$l)
e=(); for x in "$@"; do case $x in -*) e+=(-u "${x#-}");; *) e+=("$x");; esac; done
r=$(env "${e[@]}" $S/frozen/$b/cerastes verify --compiler="$cc" "${o[@]}" --cerastes_verify_selftest=silicon_timeout $p 2>&1 </dev/null); rc=$?
echo "$b|$t|rc=$rc|$(echo "$r" | head -1 | sed "s|$A/||g;s|$D/||g;s|$W/||g" | cut -c1-230)"
