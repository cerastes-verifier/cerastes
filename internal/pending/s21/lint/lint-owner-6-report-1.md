# lint-owner-6, report 1: the audit's should-fix items 1 to 4

## Outcome
All four are built. Final corpus: 26385 emitted files, 0 findings. Exemption mutants on emitted files: 2200, 0 survivors, all refused by the new rule.
No existing assertion, fixture or `expect:` line changed. The four files are in `S/lint-2L` (SHA256SUMS renewed). The held patches apply on top: **yes**.

**Two things for you.**
1. **Loosening, for the audit.** The lint as I got it already refused 4 emitted files (`owning_field_loop_dead_free_member_null_invariant` and
   `negative/..._invariant_set_leak`, c23 and c++20; 4 findings each): the row of an invariant's read stands as a whole consequent,
   `assert G ==> (lob && ((A == B) && true))`. Admitted now: in an `assert` row only, with nothing after the group.
2. **The held patches broke the earlier lint.** `lint-joined.patch` adds `def _conjuncts(text)`, which shadowed this session's `_conjuncts(node)`:
   it applied, and every method with closure ghosts then raised `AttributeError`. Ours is renamed `_node_conjuncts`. `S/lint-held-try/scripts/lint_viper.py`
   holds both definitions, so a result measured there on such a file does not stand (I did not run that copy).

## The rules
1. `lint_bound_exemptions` (every method, not only those with ghosts): each disjunct of a back-edge leak row names a pointer `P` for which a clause
   `G ==> .. acc(loc(block_of(P), (-1)).tok) ..` of that very loop holds the token at `write`, `G` equal to the disjunct's other conjuncts. A `t__<n>` assigned
   once stands for its value. It takes the place of `_lint_closure_exemptions` (the `hdb_` message is kept). Skipped: exactly the terms `carried_binding_problem`
   binds, so a `kt` term with `offset_of(P) == 0`, which that rule passes over, is bound here.
2. Mutants `bx-token-dropped`, `-part`, `-true`, `bx-pointer-other`, `-own` (this iteration's allocation), `bx-respelled`.
3. `held_flag_guard`: a row that is no clause also needs the guard of an invariant `G ==> ..` of its loop.
4. A carried read is `? A.f : d`, `d` = `null` (`v_ptr_`), `false` (`d_`, `v_bool`), `0` (other `v_`). The emitted files also read `v_int : 0` and `d_int : false`.
   `f` must be a field the loop holds at that address **where it holds any there** (the hand fixture holds none; on the final build all 9310 reads are held).

## Measured (D = S/lint-owner-6; 6 jobs at nice unless said)
| what | how | result |
|---|---|---|
| all of `p5/vpr` (20119) and `p5/st` (6266): holds the 288 changed or new files and the 2492 with an exemption | `runlint.py corpus.txt` (`corpus.log`); the `_node_conjuncts` rename came after | 0 findings |
| `scripts/testdata/**.vpr` (1036), old lint against new | `runlint.py testdata.txt`, before item 1 of "Outcome" | 2 files differ: `probes/audit_cl_r08`, `r10` gain the new finding (r10 is a leak that Silicon verifies, by its test's docstring); their test passes |
| `bx-` mutants: 384 emitted files (the 193 changed ones with an exemption, every 12th of the rest) | `mut2.py`, 3 jobs; `resp.py` for `bx-respelled` after its generator was fixed | token-dropped/part/true 423 each, pointer-other 425, own 81, respelled 425: 0 survivors, 0 refused only by another rule |
| each of 10 new conditions removed | `ablate.py` | each fails a test |
| loop owners', `abp_`, row-function and every class whose text has `forperm` and a `while`, one at a time, `CERASTES_JOBS=1` | `classes.sh` (`classes.log`) | 110 classes, 1661 tests, all OK |
| the two held patches on a copy of the four files and `testdata` | `git apply -C1`, `lint-joined.patch` then `lint-e4.patch`; 7 new or loop classes on the result | both apply; 54 tests OK |

## What the rules do not see
- An exemption row whose map entry lacks the back-edge message (the placement and presence rules ask for it).
- Guards are compared as trees: the same guard written otherwise is refused (fails closed).
- Item 4, a read at an address where the loop holds nothing: only the field's kind and `d` are checked (Viper asks for the permission).

## Touched (base `6a648313a2`)
No base line of `lint_viper.py` outside this session's own insertions, but one added call in `_lint_vpr_once`. All new code is inside S21's column (insertions after base
4231 and at 4285): `held_flag_guard`, `_read_else` (new), `_carried_read`, `_lint_carried_site`, `lint_closure_ghosts`, `_lint_hdb`, `_held_tokens` and
`lint_bound_exemptions` (new, at today's 4896 and 4913). `lint_mutate.py`: `bx_mutants` and its helpers, `BX_CLASSES`, 6 names, one dispatch. Tests appended:
`BoundExemptionTests`, `BoundExemptionClassTests`.

## Not run
The two whole suites, `check.sh`, `run_tests.py`, Silicon. No counsel call. Nothing of mine is running.
