# edg-backend-g report 2 (M4.5f3 session 3, Part G): forall refusal, frozen/g1 cut, the proofs run

Written 2026-12-11. Nothing of mine running. Tree build green. Frozen build `build/m4.5f3/s3/frozen/g1/` (cut after the last source change; sha256 first 12):
`cerastes` **e963c6bd1de5**, `cerastes-fe` **82e383db91cf**, `cerastes-vir-selftest` **701fa2bc1a32**, `cerastes-fe.sh` f81311c08f31 (base's wrapper). Proof outputs: `build/m4.5f3/s3/g1/run2/` (script `build/m4.5f3/s3/edg-backend-g/proofs.sh`).
Format: `"$CERASTES_CLANG_FORMAT" --dry-run -Werror` clean on encode.cpp, annotation_checks.cpp, annotation_checks.h.

## Changes since report 1 [R: git diff of src/backend]
1. **`cerastes_forall` (your answer 1):** a ghost local named anywhere inside a `cerastes_forall(...)` (an argument, the trailing ones included) is refused in the reader, tag `ghost`, at the use (`Ctx::forall_site`, a counter set around `forall_site`; checked in `variable()`):
   > `the ghost local "g" named in a `cerastes_forall` (an argument or the quantified function: a ghost local in a quantifier has no consumer: M8, record 0074 item 15) (decision 0074)`
   Shape: `probes/a11_forall_use.c` (`CERASTES_GHOST(int g = 0); CERASTES_CHECK(cerastes_forall(ge, a, 3, g));`), error at the `g` (line 12 of that probe).
2. **A ghost statement or variable written in a system header** (EDG's own notion `seq_is_in_system_header`, so a `#pragma GCC system_header` header counts although verify mode takes it for a verified file): `ghost`, text
   `ghost code in a system header (nothing outside the program's own code may carry the mark; a `#pragma GCC system_header` header is one: record 0074 item 18)`. Needed because the encoder's pragma refusal came first and hid the pin `ghost_reject_header_pragma.c` (expects ghost at ghost_sys_pragma.h L5, L6): both lines now report.
3. A placed marked statement that is no simple `g = e` is refused at the IL level before the encoder (lemma call: Part L text; other shapes: "not a simple assignment" text), so `ghost_e_lemma_call.c` reports its call line (L15) beside the lemma (L11).
4. `internal/encoding.md`: Part G section extended (the forall refusal; walk mode refuses all placed ghost code, accepted fail-closed; the system-header and shape refusals).

## The proofs on frozen/g1 [R: outputs in build/m4.5f3/s3/g1/run2/]
| Check | Result |
|---|---|
| `regen_vpr.py --out run2/vpr --cerastes frozen/g1/cerastes -j 4` | 10384 expected, 10380 written, 4 missing: `ghost_goto_past_local.c` and `ghost_switch_past_local.c`, both modes (they still carry `error check`; the program is refused at the jump, exit 2, no Viper: the pending correction) |
| `vprdiff.py base/vpr run2/vpr` | **10308 in both: 10308 identical, 0 differences**; 72 entries only in the new tree (new tests, not compared); exit 0 |
| VIR self-test `frozen/g1/cerastes-vir-selftest run2/selftest` | 4410 lowering cases, 1114 rejection cases, **0 problems**; `diff -rq base/selftest run2/selftest`: only `ghost_*.vpr`/`.map` added (26 cases = 52 files), nothing changed or removed (4410 = 4384 + 26; the rejection count 1114 vs 1086 is the il-analyst's added and retired cases) |
| `cmpwalk.py compare` (7210 files) | **0 existing files differ**; 1 REMOVED (`tests/memory/negative/pred_seq_reject_check_getter.c`, retired); 84 ADDED (new tests, not compared) |
| `rejections.py --base` (3600 runs / 5618 lines vs base 3519 / 5517) | removed from base: `pred_seq_reject_check_getter.c` (c23, c++20) L80 (retired) and **`tests/memory/negative/pred_get_reject_application_positions.c` (c23, c++20) L30** (see below); 105 added lines, all in new `ghost_*` tests; every other line identical |
| `rejtexts.py` -> run2/rej-out | 3600 files, every run `exit 2`; 3517 common files: **bodies identical except `pred_get_reject_application_positions.c` (both modes)**; only in base: the retired pin's two files; 83 new files, all `ghost_*` |
| `run_tests.py --check-headers` | 8948 of 8948 headers ok, 0 orphan golden files, 1 skipped; exit 0 |

**One existing test changes (not on your list of retired pins):** `tests/memory/negative/pred_get_reject_application_positions.c` has `// expect: rejected cerastes-unsupported_annotation @ L30`, the getter in a `check` (`CERASTES_CHECK(cell_value(c) == cell_value(c))`). Item 17 lifts exactly that refusal, so the run now reports only L38 and L51 (2 errors, was 3). The header's L30 line must go (or the check line move to a form that stays refused): a test edit for the test-mutator under your decision (invariant 1: I did not touch it). `rejections.py` lists it as a MISMATCH (exit 1) until then.
Header mismatches `rejections.py` also lists (all the test-mutator's pending corrections, none the build's fault): `ghost_reject_bad_form.c` (EDG tag #1835 is `wrong_entity_for_attribute` at L13), `ghost_reject_throw.cpp` (`annotation_side_effect`), `ghost_reject_two_declarators.c` (EDG's `spec_only_bad_form`).

## "A `ghost` error from `sweep_unread_ghost_code` always stops the run before Silicon" [R]
`verify_encode` (encode.cpp, after `enc.run(collect_entities())`): `if (reported_count() != 0U) { return; }` precedes `vir::check_program`, the lowering and everything else; Silicon is started only by the driver after `verify_encode` leaves a program, and a run with a report ends exit 2 as any rejection (the same path as every `reject()` of the encoder; the `ghost_goto` regen lines show "driver status 2" and no `.vpr` for such rejections).
Observed on a program whose only unread-sweep case is a member function with a ghost local (`probes/c02_member_only.cpp`, besides EDG-level refusals of a struct with a member function): `build/cerastes verify ... --keep-vpr=...` printed the `ghost` error (text "ghost code in a function body that `cerastes verify` does not read"), **exit 2, no `.vpr` written**, no Silicon started. No program of the suite reaches the unread sweep with nothing else wrong (the usual cases are refused earlier); the sweep is the backstop.

## Not done / for you
- `include/cerastes.h` untouched. The fork-pinned numeric EDG tags are the harness's (test-mutator).
- Status of "retired" tests: `ghost_e_assign/local_macro/local_raw` are gone from tests/ already (they appear in no run); `pred_seq_reject_check_getter.c` is the removed one.
- Frozen build g1 is free for the test-mutator's first Part G run; I started nothing after the proofs.
