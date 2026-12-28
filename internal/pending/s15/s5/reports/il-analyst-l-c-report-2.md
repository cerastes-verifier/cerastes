# il-analyst-l-c report 2 (S15 session 5), 19:45Z: Audit M2's two should-fix
**Both fixed.** `lower.cpp` final (sha256 614331a3631ea989..; FIX-READY line), formatted. Counsel calls: none. No process left.
## Changes [R]
1. `says_kept` no longer peels `ToBool` off the two sides (`Convert`, `BoolToInt`, `ReportAt` stay; the condition's own wrappers are still peeled).
2. By the field alone: a heap place (`may_be_const`), a pointer variable's array part, a written atom. A block site's array part (held at `write`) is unchanged.
   So in a loop that lends a `const` leaf, a written `reads(*q)` atom also loses the value row of a MUTABLE member of that field (self-test `const_mem_lend_written`: the `count` row goes; still verifies).
## Cases [R] (`selftest_cases114.inc`, after the accepted ones)
`const_mem_lend_truth`, `_truth_after`, `const_mem_lend_member_ptr`, `_member_ptr_after`. Before the fix the two accepted ones failed in Silicon.
## Proof [R]
- Self-test 0 problems (6017 lowering + 1939 rejection, with edg-backend-d's work as it stood); base/st identical byte for byte, c7/st too (checked on st4, the same `lower.cpp`).
- Silicon: all 18 `const_mem_lend_*` at their expected rows.
- Audit M2 probes (il-analyst-l-c/am2): `r2_bool.c`, `r2_bool_cpp.cpp`, `u1_const_first.c`, `w15_written.c`, `_x.c` now verify; `r3` loses its false `permission` at 26.
  s1 to s5 and the rest report the same lines as on m2. `s17`, `s18`, `u2`, `v2` still exit 3 (issue 3, pinned).
- `w5_getter.c` and `w17_mix.c` are now refused where written (`unsupported_annotation`, edg-backend-d's question 1549 rule, a silent contract type that nothing checks), not by this change.
## Not run
- `regen_vpr` again (no base program has a `const` member, so none reaches the changed conditions [I]); `run_tests.py`.
