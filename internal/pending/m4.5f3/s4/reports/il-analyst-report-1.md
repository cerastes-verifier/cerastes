# il-analyst report 1: Task 0 (GCC 15 build fix)

Outcome: fixed, proved by compile. Two edits, 4 lines; diff in build/m4.5f3/s4/il-analyst/task0.diff.

- src/vir/check.cpp (step_shape): after the switch, `return false;` with a comment (not a step: refused).
- src/vir/lower.cpp (stmt_touches): after the switch, `return true;` with a comment (touches memory: conservative).

Proof [R] (commands = the two check.cpp/lower.cpp lines of build/m4.5f3/s4/gcc15/cmds.txt; clang with /usr/bin/clang++-21, -Wdangling-pointer=1 dropped), outputs in build/m4.5f3/s4/il-analyst/{gcc,clang}-{check,lower}.txt:
  g++-15 check exit 0 / g++-15 lower exit 0 / clang++-21 check exit 0 / clang++-21 lower exit 0, no diagnostic text.
`scripts/format.sh --check`: "122 files conform". Nothing built in build/cmake. Edited after frozen/base held three binaries.
