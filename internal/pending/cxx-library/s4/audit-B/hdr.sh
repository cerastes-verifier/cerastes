#!/bin/bash
h=$1; t=$(mktemp -p $2 XXXX.cpp); echo "#include <$h>" > $t
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/env.sh
r(){ grep -c "define _GLIBCXX_RELEASE" ; }
g=$(g++-16 -std=c++20 -E -dM $t 2>/dev/null | r); c=$(clang++-21 -std=c++20 -E -dM $t 2>/dev/null | r)
[ "$g" = "$c" ] || echo "$h g++=$g clang=$c"; rm $t
