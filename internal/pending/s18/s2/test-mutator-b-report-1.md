# test-mutator-b report 1: part A on `frozen/u1` (S18 session 2)

**Outcome: the 34 drafts behave as registered in both modes (68/68, no line changed). The new `case` pair waits for the next frozen build. One page sentence is inexact.**
`S` = build/s18/s2. [R] = output read this session.

## Drafts on u1 (ab1a8ba755) [R: `test-mutator-b/u1run.log`, `drafts-u/outputs/u1/results.tsv`]
- 16 must-verify (flip included) verified; 18 must-fail report exactly their lines and categories. All briefed forms were already there (`split`, `statements` L192, `root_alias`).
- `root_null` (`n != NULL && n->next != NULL && ...`): `.vpr` and `.map` u1 == w0 byte for byte, c23 and C++20 (`cmp`).
- All draft Viper, w0 against u1: 16 files identical, 52 differ; every differing line is an `if` with `> none` directly in front of `unfold acc(`.

## Page `memory.adoc` / `orch/page-u.adoc` (probe outputs `drafts-u/outputs/probes-u1`, sources `drafts-u/probes`) [R]
| Sentence | Run |
|---|---|
| written fold / member address "are `permission`" | `limit_written_fold`, `limit_address_stored`, `_passed`. **The two address pins give `null-dereference` at the `&`/call AND `permission`** |
| way out: no fold; "a call, a return or a loop" closes | `fold_mended::no_written_fold` (return), `no_fold_call`, `no_fold_dispose_loop`: verified |
| way out: use under the same `if` | `fold_mended` (2 functions), `address_mended` (4): verified |
| dropped condition: memory, global, address taken, written | `limit_memory`, probe `global_condition`, `limit_address_taken`, `limit_written`, `limit_comma`: `permission` |
| "points to a freed node" | `freed_memory_limit`: `permission` (the older `freed_link*` probes are now mended by `C`) |
| "a written `fold` or `unfold` of another list" | `unfold` shown. **`fold` not shown:** `written_fold_other` verifies; I know no shape where a written fold newly fails [I]. Suggest "a written `unfold`" |
| way outs: copy the flag; own `if`; `= NULL` when made, when freed | `ways_out` (6 functions), `global_condition_mended`, `freed_memory_copy`, `_own_if`, `_null_after_free`: verified |
| root face and its way out | `own_via_limit_root_alias` (+ `root_alias_link`): `permission`; `_mended`: verified |

Aside: a loop whose invariant only keeps the list is `termination`, also on w0 without the flag read (older rule, not Part U).

## The coordinator's addition (Audit UL)
- Drafts `own_via_cond_case.c` (case, default, return under labels) and `negative/own_via_cond_case_negated.c`. On w0: `permission` at the two unfolds; twin as registered. On u1 both are refused as the audit says. **Not run on a fixed build** (none yet). gcc-16/clang-21: the must-verify compiles.
- `viper_mutate.py`: `chain-cond-side` added; skip message now names chain conditions. `test_viper_mutate.py`: `ChainConditionTests` (6) for all four classes; 117 tests without Silicon OK; weakening `merged_sides` or `without_side` fails them. SiliconTests: not run (4 jobs, over my share). Headers 15362/15362 on the mirror.

## Counsel
None.
