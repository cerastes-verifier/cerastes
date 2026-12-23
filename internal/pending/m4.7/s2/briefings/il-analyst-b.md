# il-analyst-b (M4.7 session 2, Part A): the trusted method's implicit atoms; then the fixes of Audit A

You replace this session's il-analyst (its context is full). Read first: `$S/briefings/common.md`, record 0076 items 5,
7, 8, `$S/il-analyst-report-2.md`, `$S/interface-notes.md`, `$S/briefings/interface.md`, then the `FnRules` section of
`src/vir/check.cpp` and the `fnptr`/`in_dispatcher` sites of `src/vir/lower.cpp`. Role `il-analyst-b`: report
`$S/il-analyst-b-report-<k>.md`, state `$S/il-analyst-b-state.md`, scratch `$S/il-analyst-b/`. Your files: `src/vir/*`,
`src/viper/*`; you are the one holder of `lower.cpp`. **Machine share: 1 verifier run.**

1. **The implicit atoms of `fnptr_ext_<k>`** (record item 8, first two bullets, built now, not in Part X: the advisor's
   answer in `$S/advisor-report-1.md`; the encoder's half is the edg-backend-b's): the trusted method carries, in its
   `requires` and its `ensures`, the implicit `owns` atoms of `static` locals of the escaped functions; the dispatcher
   carries the same ones. `check.cpp` compares the two methods' implicit clauses node for node (same set, each block
   once, `static` locals' `owns` only: a literal's or read-only object's group on the bodiless method is an internal
   error), in place of today's refusal. `lower.cpp`: whatever the two need so that the caller through K learns no more
   than the atoms' type facts after the call (the value of the local is unknown), and the ghost amounts agree.
2. Self-test cases: an ext with the atoms (lowering), one with an atom twice, one with an atom the dispatcher lacks and
   the reverse, one with a read-only group (rejections); the advisor's program in VIR (must fail at the `check`).
3. Proofs: the build, the VIR self-test (0 problems; the files that existed in `$S/base/st` byte-identical), Silicon on
   the new cases, the lint on the `fnptr_*` files.
Hand back with report 1; I resume you for Audit A's fixes.
