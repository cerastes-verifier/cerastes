# F-corpus-01: "verified" for a program that violates a constraint and that gcc and clang reject

Kind: wrong message (verified printed for a text that is not a C program). Not unsound at run time: no native build
exists to run.

Claim: `cerastes verify --std=c23` prints "verified", status 0, for `int a[] = 1;` (C23 6.7.10: an array's
initializer must be a brace-enclosed list or a string literal). The front end prints warning #520 on standard error and
goes on. C++20 mode refuses it (#520). gcc 16 and Apple clang 21 refuse it in both languages. The same mode verifies
`_Atomic fun f;` for `typedef int fun();` (a constraint, C23 6.7.4.1; warning #925), and both modes verify
`void main(void){}` (warning #951; ill-formed in C++, [basic.start.main]; clang refuses it in C, gcc accepts it).

Witness (W3: the clause, and the compilers' rejection):

    S10_SHARE=corpus S10_RUNS=1 python3 -I /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/tools/attack.py /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/corpus/findings/F-corpus-01.c

Seen: `verify c23  : verified  (1 function)`, `lint c23 : clean`, all four native builds "build failed: invalid
initializer". From CH2O tests/undefined-ellison/unsorted/{j083a,j066d,j004d}.c at 1afb3f615.
