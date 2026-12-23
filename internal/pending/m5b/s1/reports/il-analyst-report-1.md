# il-analyst report 1 (T-U, table and findings; complete)

Outcome: the table is in `internal/notes/m5b.md`, section "What upstream changed for cerastes" (not committed): 200
commits, 79 A or I, 121 N. No construct found where a contract, ghost statement or spec-only name is accepted with no
fork rule and no cerastes refusal in C23 or C++20 [I, bounded by reading and probes on tip c7c4769bca]. Nothing found
that blocks the fork merge. Two items block or need the owner at the PIN MOVE:

- F-A (wrong-verify): `#pragma GCC ivdep` is silently accepted by the merged front end (pin: #1675, refused); cerastes
  reads no pragma; g++ -O2 honours it (prints 4 where the sequential program gives 63) [R]. With a CERASTES_INVARIANT
  between pragma and loop EDG drops the pragma (warning #607, no IL entry) while native g++ still honours it [R]: an
  IL-only refusal misses it. Need a textual refusal (#pragma and _Pragma) or #607 on loop pragmas made an error.
- F-B (fail closed): C `int **` -> `const int *const *` now warns (#144/#167/#513 = errors in verify), so
  tests/memory/negative/reject_qualified_pointer_init.c and _arg.c change their expected tag [R warnings; I the tag].

Also owed by the pin move: spec-only error numbers +22 against the pin (annotations.adoc 1954, 1990-1992, 2029, 2051);
`#pragma GCC diagnostic` flips reject_pragma_gcc_diagnostic.c and p3d_diag_pragmas.cpp L17, verifying.adoc 1857,
record 0017 item 2 (known); -Werror -Wswitch may need cases for new enumerators [I].
For Audit M2: expansion statements (C++26 only, unreachable from verify) accept spec-only code and registered loop
attributes in a non-template function (p04, p04b, p04c).
Not run: any cerastes build (none yet); the pin's front end (behaviour from source); the merged tip's 50 commits (probes
written for them: p05, p09, p10, p11 and p01).
Probes: build/m5b/s1/ila/probes/ (header of each says what to look for); ila/run.sh old|tip|new <probe> runs one with
stock cpfe (new = build/m5b/s1/m/stock). Used read only: lane R's stock and pre-e88 builds (one cpfe at a time; R relinked its
stock binary at 02:34Z with its substitution work, so p06 wants a re-run on the merged build).
