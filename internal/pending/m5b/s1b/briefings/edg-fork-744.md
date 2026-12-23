# edg-fork-744: a typedef declared twice whose types differ in a contract behind a pointer (question 744)

Read `$S/briefings/common.md` first (`S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1b`). Worktree: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-744`
(branch `m5b-744`, at the fork's tip `7ca74c058a`). Builds and scratch: `$S/744/`. State file, reports: `$S/edg-fork-744-*`.

**Read:** `$W/internal/pending/m5b/s1/probes/fork-asks/fork-asks.md` part A and its programs (`orch/fp1.c`, `fp2.c`, `al1.c` to `al3.c`) (`$W` = the cerastes worktree `m5b`);
`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/internal/upstream/attribute-registration.md` §5.16 (the typedef series; read only, do not edit: it is another session's worktree); the five commits `f6ef17b29e..0fb5ec0fc8`, above all
`3e793816f6` (`check_typedef_function_type_attributes`, `src/attribute.c`; its call in `decl_typedef`, `src/decls.c`); the type comparison EDG itself uses for a redeclared typedef.

**Why.** cerastes reads a contract from the attributes of a typedef's function type (`typedef int first_fn(int x) CERASTES_REQUIRES(x > 0);`). `typedef int (*FP)(int); typedef first_fn *FP;` is legal C and C++: EDG keeps
the first declaration's type, so the second one's contract is gone without a diagnostic, and nothing in the IL shows it. A *function* typedef declared twice with different contracts is already an error (#3607).

**The rule.** When a typedef is declared again, walk the two declared types in parallel, through pointers, references, pointers to members, arrays (element types), parameter and result types of routine types, qualifiers and typedefs. If at one place both are
routine types and their lists of attributes with `RAF_TYPEDEF_FUNCTION_TYPE` are not equivalent (one with a list and one without is not equivalent; order counts, a parameter is its position: the comparison that the function-typedef check has now), the
later declaration is the same error that a function typedef gets today, at the same kind of position. **Not an error:** two spellings of the same entry (`typedef first_fn *FP; typedef first_fn *FP;`, or through an alias of it, or an equivalent contract written on another typedef),
and any redeclaration without flagged attributes (no cost or change there). Where the walk meets something it cannot compare (two types whose shapes differ although the language calls them the same: a class template specialization's arguments, a structure's members, an old-style function type `int ()`
against a prototype, an `auto` or dependent type), say in the table what happens; the default is the error when either side reaches a flagged list there and the other's place cannot be found, and nothing when neither side does.

**Step 1: a table first** (`$S/744/table.md`, before code): each kind of node, both orders of the two declarations, C23, C17 and C++20: what EDG gives today, what the rule gives, the test case. Include: a pointer to a pointer; an array of pointers; a function taking a callback (`typedef void reg(cb *f); typedef void reg(void (*f)(int));`);
a function returning one; a reference in C++; a pointer to member (`typedef int (S::*M)(int)`); a `const` pointer; an alias-declaration (`using FP = first_fn *;`) on either side; a redeclaration in an inner scope (a new typedef, not a redeclaration) and in a namespace reopened; class scope; a typedef
redeclared through a using-declaration; three declarations (the third against the first: is the first the one that is kept?); a type with a cycle (a structure that holds a pointer to itself is not walked: say why the walk ends). Where else does EDG keep only one of two declared types of one typedef name (the
lookup merges that §5.16 lists)? Name them; do not build them.
**Step 2:** the code and tests, by common rule 6 (small commits; `GH-typedef-ptr-redecl*.sft.c[pp]` with `-ok` companions; fail on the parent, pass on the commit; C23 and C++20; the pending-change note; `ext_intf.rst`; a feature macro `EDG_TYPEDEF_REDECLARATION_ATTRIBUTES`, or say why the existing one is
enough). `$S/744/upstream-section.md` in the style of §5.16. All `GH-*` tests that name `r_` attributes give the same before and after.
Also, one small test commit that session 1's list owes: **a list of typedef declarators under the typedef attribute** (`[[test]] typedef int f(int), g(int);` and the attribute behind one of them): today's refusal, recorded, C23 and C++20.
**Reports:** 1 = the table and any question (go on without waiting unless a row is a soundness question the rule does not settle); 2 = the commits, proofs, what you could not test. About 3 hours in all; the table within 50 minutes.
