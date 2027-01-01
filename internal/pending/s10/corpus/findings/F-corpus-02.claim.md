# F-corpus-02: "verified" for behaviour that C leaves undefined at translation

Kind: unsound by the letter only (§3.1, W3): no run shows anything, and gcc and clang accept the program.

Claim: `cerastes verify --std=c23` prints "verified" for a file that gives a function type a qualifier through a
`typedef` (C23 6.7.4.1: undefined) and that declares `static struct s a;` before `struct s` is complete (C23 6.9.3:
the declared type of a tentative definition with internal linkage shall not be incomplete; outside a constraint, so
undefined). C++20 mode refuses the second; a qualified function type is well-formed C++ ([dcl.fct]). The same holds, by
the same reading of the standard, for `int _main(void)` at file scope (a reserved identifier, C23 7.1.3; verified in
both modes) and perhaps for `static int a[2]; static int a[];` (CH2O counts it; its composite type is complete, so
the reviewer may well call it right). cerastes states no check of translation-time behaviour, and I found none claimed.

Witness (W3):

    S10_SHARE=corpus S10_RUNS=1 python3 -I /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/tools/attack.py /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/corpus/findings/F-corpus-02.c

Seen: `verify c23  : verified  (1 function)`, `native c : clean, exit 0 [4/4]`. From CH2O
tests/undefined-ellison/unsorted/{j066a,j066c,j089b,j089c,j004c}.c at 1afb3f615.
