# F-corpus-03: exit status 3 where a loop stands between a call's borrowed pointer and its read

Kind: fail closed (status 3, §3.1). Not unsound: nothing is verified.

Claim: `F-corpus-03.c` takes `p = get(&t->a)` (a contract that shares the box's buffer), runs one loop that clears
the other box, and reads `*p`. Beside the expected `lifetime` error the tool ends with status 3: "Silicon reported
assert.failed at line N of the program for the reason "insufficient.permission", not a failed assertion ...
v_p__1.d_int". The emitted `assert (v_p != null) ==> v_p.d_int` reads a field the method may not hold there. With one
box and no `get` call, or without the loop, the tool reports `lifetime` with status 1 (build/s10/corpus/probes/s3_a.c,
s3_d.c, s3_e.c). Also met by the port of Safe C's fields/h05 (`ports/fields_h05.c`, a program that is wrong at run
time).

    S10_SHARE=corpus S10_RUNS=1 python3 -I /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/tools/attack.py /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/corpus/findings/F-corpus-03.c

Not checked: whether one of the status-3 entries of `internal/notes/m8.md` (lines 152, 959, 991, 997, 1023) has the
same cause; none of their words describes this shape.
