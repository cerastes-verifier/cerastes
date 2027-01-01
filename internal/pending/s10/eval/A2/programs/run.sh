#!/bin/zsh
# run.sh <file>... : attack each, print a condensed report (one or two lines per program)
W=/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10
A=$W/build/s10/eval/A2
S10_SHARE=A2 S10_RUNS=2 python3 $W/internal/pending/s10/tools/attack.py "$@" --out $A/out --jobs 2 2>&1 | awk '
/^== /{ n=split($2,a,"/"); name=a[n]; v=""; next }
/^verify c23/{ sub(/^verify c23  : /,""); v="c23: " $0; next }
/^verify c\+\+20/{ sub(/^verify c\+\+20: /,""); v=v " | c++: " $0; next }
/^lint/ && /REFUSED/{ print "   " $0; next }
/^contracts/ && !/clean|not checked|none/{ c=$0; next }
/^native/ && !/clean, exit 0/{ nat=nat " " $0; next }
/INTERNAL NOTE/{ print "   " $0; next }
/SUMMARY/{ print name " :: " v; if (c!="") print "   " c; if (nat!="") print "   " nat; print "   " $0; c=""; nat=""; next }
'
