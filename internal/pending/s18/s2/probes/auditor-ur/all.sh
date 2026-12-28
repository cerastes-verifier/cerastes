#!/bin/bash
T=/tmp/claude-1000/s/969051992920/scratchpad/ur
for f in "$@"; do for b in w0 u1 u2; do case $f in *.c) echo $b $f c23; echo $b $f c++20;; *) echo $b $f c++20;; esac; done; done | xargs -P 8 -L 1 $T/run.sh
