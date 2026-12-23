# il-analyst-e report 1 (M4.7 session 5): Part N1, the `src/vir` and `src/viper` half, in `n1-wt`

**Outcome.** The half is built and works through the real lowering with edg-backend-e's encoder: all of the pre-registered positives that the record allows verify
(c23 and c++20), no vacuity found, no existing Viper changed. Three points need your decision (below). The lint refuses the new row shapes, as expected
(lint-owner's work). Not done by me: lint, mutation lane, audit, docs.

## Built [R]
Files (all mine, clang-formatted): `src/vir/{check.cpp (+195), lower.cpp (+141), vir.cpp, vir.h}`, `src/viper/selftest_cases85.inc` (new, `git add -N` done),
`src/viper/selftest.cpp` (+2). 
- `vir::place_param` (`vir.cpp:2922`): `Deref(Formal)`, read by both layers.
- `check.cpp`: `instance_argument` (4445), `instance_rules` (5064 to 5195: licensed atom, one instance), `instance_call_rules` with `link_address` (4891 to 4950),
  `old_value_node` (4751), `apply` (12733), `getter_measure_rules` (12989).
- `lower.cpp`: separation row `place_separation` (10384; call 10965, return 11078), snapshot `exm_P<n>__0` (11145), leak rows (25000), getter frame rows.
- Beyond the notes, all fail closed: a second licensing `owns(*n)` is refused; a lemma's contract and a constant argument at a place position are refused.
  Different from the notes: under `cerastes_old_value` the read of `*n` had its own `old` inside the outer one; `old_value_node` now writes one `old(..)`.

## Proof [R]
- Self-test: 10 `place_instance_*` cases pass under Silicon (3 verify, 7 fail at their row); rejection cases 1550, 0 problems.
- No change: the self-test corpus against `k1/st` differs only by the new files; 1230 `pred_*`, `own_list_*`, `verifast/*` Viper files and maps regenerated
  with the no-Silicon hook against `k1/vpr`: 0 differences.
- `part-n-tests` through Silicon (`il-analyst-e/run.txt`): 65 runs, 62 as predicted. Rejection programs through the hook (`il-analyst-e/probe.txt`).
- Vacuity: `check(false)` at the start and end of every by-reference function and after every call of one, 107 programs, all fail at it (`il-analyst-e/vac.txt`;
  `pop`'s end variant had first landed after its `return` and was moved before it).

## Decisions for you
1. **Pre-registered tests against record item 13.** `requires_only.c`, `ensures_only.c` (predicted verified) and their twins, and one extra line each in
   `reject_predicate_loop.c` (L31) and `reject_call_argument.c` (L49), have an `owns(*n)` in a list with no place instance. The record says that is an atom
   beside an instance; both layers refuse it. [R] Recommendation: the record stands, test-mutator changes its own not-yet-committed files. Consequence to
   know: no contract can consume a list at `*n` and hand back the cell, or make one from `owns(*n)` alone (M8, or an amendment).
2. **`nodes(*&*n)` is refused in C++20** ("taking an address in a contract", `passed_on.c` L63/L64 and its twin), accepted in C. [R] Item 13 says it is the
   node "(C probed; C++20 by its test)". Encoder side (edg-backend-e). Fail closed: the record's sentence can say C only.
3. **Twins with more lines than predicted**, both real failures of the same cause (test owner's lines): `byref_folded_stack.c` also
   `null-dereference@L128` (forms `&s->head` of a folded stack); `filter_stale_read.c` also `lifetime@L81` and `pointer-comparison@L81`.
   (`filter_ct_bad_implementer.c`'s DIFF in `run.txt` is my script's parse of `function-type: [postcondition]`: it is as predicted.)

## The two judgment points of the briefing
**(a) The key.** None. `instance_rules` skips a place instance before the `seen_*` keys: a list with one holds no other instance, so no key is needed
(the encoder uses `-2 - n` for its own list). The lowering reports an internal error for a second.

**(b) Item 14's sites** (programs `il-analyst-e/i14/`, results `i14.txt`, `i14loop.txt`) [R]:
| Site | What happens with the cell's atom now | Program |
|---|---|---|
| the atom rule | only the unguarded `Owns(Formal)` earlier in the same list, once | `twice_owns.c` rejected |
| ordinary loop | the cell is carried, the instance stays in the frame | `loop_idle`, `loop_atom` verify; `loop_nulls_cell`, `loop_nulls_cell_atom`, `loop_writes_same` fail `permission`; `loop_false_after` fails `check` |
| lending the pointee's liveness | only after `unfold` | `lend_unfolded` verifies; `lend_folded` fails `permission` (and `null-dereference`) |
| a parameter assigned (`n = &m->next`) | the rows name the entry cell | `assign_n_no_refold` fails `permission`; `assign_n_refold` verifies |
| function end | token and leak rows unchanged | `fn_end_token` fails `leak` |
| `finish_atoms` same-root | encoder's; another atom beside the instance is refused | not exercised beyond the rejections |

One incompleteness, fail closed: `struct node *h = *n;` inside an ordinary loop of such a function is `lifetime` (`loop_reads_cell.c`), since the
pointee's liveness is in the framed unit. [I on the cause; I did not try a plain instance for comparison.]

## For others
- lint-owner: `$S/il-analyst-e/rows.md` (shapes and what the lint says today).
- encoding paragraphs: `$S/il-analyst-e/encoding-text.md` (edg-backend-e has already appended its own section to `n1-wt/internal/encoding.md`).
- Mutation lane: the separation row at a return has no program that fails it (as test-mutator-d says); expect it to survive.

No process of mine is left. State: `$S/il-analyst-e-state.md`.
