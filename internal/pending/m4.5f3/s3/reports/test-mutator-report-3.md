# test-mutator report 3 (M4.5f3 session 3, after Commit 4 = 6cbd327f): drafts moved, four pins retired, Audit E's pins

**Outcome.** Part G's drafts are in `tests/`; the four retired tests are `rm`'d; Audit E's SF1 and SF2 pins are written and pre-registered. `python3 scripts/run_tests.py --check-headers`: **8948 of 8948 ok**, 1 skipped (the differential verifast dir, as before) [R]. Nothing was run on a verifier; no process of mine is running.

## 1. Moved and retired
- `mv_g.sh` copied the 74 drafts into `tests/annotations/`, `tests/annotations/negative/`, `tests/memory/`, `tests/memory/negative/` (the `cp -n` warnings are harmless). `tests/ghost_raw/` does not exist.
- Retired with `rm` (not `git rm`), each replaced by tests of the built form:
  - `tests/memory/negative/pred_seq_reject_check_getter.c` by `tests/memory/ghost_getter_check.c` (the same program, the `check` verifies), with the twin `tests/memory/negative/ghost_getter_check_not_held.c`; item 17's ghost initializer and assignment by `ghost_getter_init.c`, `ghost_getter_assign.c` and their twins.
  - `ghost_e_local_macro.c` by `tests/annotations/ghost_int_earlier_value.c` (macro, integer), `ghost_seq_local.c` (macro, sequence) and `ghost_nested_block.c`.
  - `ghost_e_local_raw.c` by `tests/annotations/negative/ghost_raw_check_wrong.c` (the raw form is read and encoded as the macro: a must-fail twin, no native-ok; the raw verify test was dropped on your word).
  - `ghost_e_assign.c` by `tests/annotations/ghost_int_chain.c` (ghost assignment to a ghost local) and `negative/ghost_raw_assign_check_wrong.c` (raw assignment).
- Left in place: `ghost_e_lemma.c`, `ghost_e_lemma_call.c` (Part L), `ghost_e_global.c` (M8), `ghost_e_macro_define.c` (protected name). Two comments were updated (`ghost_e_global.c`, `ghost_getter_check.c`): no expect line touched.

## 2. Audit E's pins
- **SF1 (system header): one test, one route not expressible.** `tests/annotations/negative/ghost_reject_header_pragma.c` with `tests/annotations/headers/ghost_sys_pragma.h` (a `#pragma GCC system_header` header whose `static inline` function holds a ghost local and a ghost assignment): `rejected cerastes-ghost @ tests/annotations/headers/ghost_sys_pragma.h:L5` and `:L6`, modes c23 and c++20, not native-ok. This is the pin of route 1's statement half (finding 1). UNSURE, in the header: if the driver also reports the pragma (`system_header_pragma_in_verify`; [R] it is reported at encode, `encode.cpp:38539`, which `back_end()` reaches only when nothing was reported, so I expect it is not) a third line at L1 is added by hand. **`--sys_include`/`-isystem` cannot be expressed by a test:** `verify-options` is a closed list (`--strict-init`, `--strict-owner`) and the only system directory the harness gives the front end is vlibc's (third_party's, not editable). A user header WITHOUT the pragma is not a pin: after Part G its function is verified like the file's own, so its ghost local would be built (I wrote that test, saw this, and removed it).
- **SF2 (ghost code not directly in a block of a function's body), five files, all `rejected cerastes-ghost`, UNSURE only in that EDG-side behaviour is read from the auditor's probes:**
  - `ghost_reject_stmt_expr.c` (c23, c++20): a statement expression in an initializer (L15), in a `sizeof` (L21), in an array bound (L27), in a `static` local's initializer (L34).
  - `ghost_reject_case_label.c` (c23): in a `case` label's constant (L12).
  - `ghost_reject_generic_typeof.c` (c23): the unselected `_Generic` arm (L12) and a `typeof` (L13).
  - `ghost_reject_decltype.cpp` (c++20): a `decltype` (L12).
  - `ghost_reject_if_constexpr.cpp` (c++20): the discarded branch of `if constexpr (false)` (L14) and the discarded `else` (L19), in a non-template function.
  Each is native-ok (compiled with gcc-16, g++-16, clang-21, clang++-21; the macro leaves a plain statement expression). Note for the il-analyst and edg-backend: after Part G these must still be refused: the pre-registered verdict is the same `ghost` line. A ghost thing inside a statement expression of a file-scope context (contract, `sizeof` at file scope: auditor's note 4) is not pinned (its text is "ghost global", a message, not an expect).
- **Not done (as the audit's notes, not should-fix):** note 3 (the driver's list lacks `ghost`), note 5 (a lemma's ghost statement reported with the Part G text), notes 6 and 7. The `-Dghost=x` route has no test: the driver refuses it with a message and no line.

## 3. Report 2's open item
The two `RealDriverTests`/`RealFrontEndGoldenTests` classes still need a run on a stable build (report 2 section 3): the full self-test failures were the binaries being relinked during my runs. Name a frozen build or a quiet window and I rerun them (about 70 s).

## 4. Files
New in tests/: `annotations/headers/ghost_sys_pragma.h`; `annotations/negative/ghost_reject_{header_pragma,stmt_expr,case_label,generic_typeof,decltype,if_constexpr}.c(pp)`; the 74 moved drafts. Removed: the four above. Scratch: `build/m4.5f3/s3/test-mutator/g/gen_sf.py`. State file updated.
