T=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3/test-mutator-T
printf '#include <%s>\nstatic_assert(0);\n' "$1" > $T/h-$$.cpp
/usr/bin/time -o $T/t-$$ -f %e env -C $T /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cerastes-fe $(cat $T/fe-words.txt) h-$$.cpp >/dev/null 2>&1
echo "$(tail -1 $T/t-$$) $1"
