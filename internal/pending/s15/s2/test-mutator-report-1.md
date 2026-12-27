# test-mutator, report 1: Part G1's tests and examples are written; NOTHING has been run on a verifier

**Outcome.** [R] `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/edg-backend-report-1.md` did not exist at 18:01Z, so as the briefing says I hand back without waiting. No verifier run, no build.

- **Step 1 (the four session-1 drafts):** copied unchanged to `tests/memory/const_obj_local_ended.c` and `tests/memory/negative/const_obj_local_ended_{scalar,array,member}_wrong.c`. **Not run.**
- **Steps 3, 4:** 19 positives and 50 negatives, `tests/memory/const_stat_{scalar,fn}_*` and `tests/memory/negative/const_stat_*`, with `tests/memory/headers/const_stat_scalar_header{,_address}.h`. Every expect line is a prediction from record 0078 item 4, 0075 items 9 and 11 and `interface-notes.md`; lines and tags may be corrected after the first run.
- **Step 5:** Part G2 drafts, 6 positives and 18 negatives, in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/test-mutator/drafts-g2/` (not in tests/).
- **Doc examples:** `doc/modules/ROOT/examples/memory/const_static.c`, `const_static_error.c` (a wrong claim about `*&limit`, `error check @ L20`).
- `tests/README.md`: one clause for `const_stat_*` in the memory row.

**Checks run** [R]: `run_tests.py --check-headers`: 14439 of 14439 ok. The new positives and `const_static.c` compile with `-Wall -Wextra -Werror` under gcc-16/g++-16 and clang-21 (the G2 draft positives too; checked before the last G1 regeneration, the `const_stat_fn_*` again after their fix).

**For the orchestrator**
1. `python3 scripts/check_doc_examples.py` is red now: both new examples are orphans until your page includes them (tag `source`).
2. Page draft `rec/pages-g1.md` says "taking it in a contract or a `check`" is refused. [R] `interface-notes.md` table row 1 lets `Deref(K)` stand in a contract, `check` and invariant, so `*&K` there may verify. My twins use `p == &K` and `deref(&K)`; check the sentence against the build. [I]
3. [R] `encode.cpp` `contract_variable` (about line 11242 at 9e83b3fe0d) exempts every named constant from question 841 with the comment "its address is refused", which Part G1 makes false. [I] It stays safe only while `&K` in a contract is refused by another rule. `const_stat_scalar_reject_header_address.c` pins the line, but it cannot tell the two refusals apart: read the diagnostic's text on the first run. For edg-backend and Audit G.
4. Predictions I am least sure of: the tag or line of `const_stat_scalar_reject_{check,contract,old,owns_atom,reads_atom,ptr_global_init,conditional,arithmetic,cpp_local_init,header_address}`, and `error permission` for `const_stat_scalar_{keep,keep_then_call,lend_conflict,loop_store}`.

counsel calls: none.
