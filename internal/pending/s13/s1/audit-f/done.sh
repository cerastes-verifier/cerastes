A=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-f
for f in "$@"; do o=$A/out/$(basename $f).c23.f1; [ -e $o ] && [ $o -nt $f ] && grep -q ^exit $o && C=${C:-280} $A/show.sh c23 $f; done | sed "s#/home/matt/.*audit-f/[a-z]/##"
