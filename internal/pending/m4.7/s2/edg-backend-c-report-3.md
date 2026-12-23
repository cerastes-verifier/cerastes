# edg-backend-c report 3 (M4.7 s2, step 3: the handed-out rule, encoder). Written 05:25Z 22 Dec

## Outcome
[R] Done and built: `refuse_covered_static_without_body` is now `refuse_handed_out_static`, run after the implicit atoms are added, on il-analyst-d's `static_handed_out`, `static_refused_on`, `static_unclear_output`, `atom_pointee`. One report per local, three texts (A: block it owns; B: block the other contract hands over; C: names the method, `owns`/`reads`/`live` and the type), each with the way out. `internal/encoding.md` updated. I no longer call `static_covers_output` / `static_can_cover`. `encode.cpp` conforms; `format.sh --check` names `check.cpp` and `selftest_cases75.inc` (not mine). No process left.

## The advisor's two-unit programs (`edg-backend-c/r2/`; each other unit verifies)
| program | form | frozen x1 | new build |
|---|---|---|---|
| `r1.c` | `reads` result, a nested structure | **verified (wrong)** | refused at `s` |
| `r2.c` | `reads(**r)` whole object through a load | **verified (wrong)** | refused at `s` |
| `l1.c`, `l3.c` | `owns(**r)`, whole / sub-object | error: the contract of `get5` returns `s` and `**r`, may be the same object | refused at `s` |
| `l2.c` | `owns(*r->b)` | same error | refused at `s` |
So the loaded `owns` forms did NOT verify wrongly on x1 (0045's pairwise row on `get5`'s own contract caught them); the two `reads` forms did.

## Probes on the new build (Silicon) [R]
- Refused: `e02`, `e02b`, `e12`, `e02_sub_object_cxx`. Verified: `e05`, `e11`, `e14`, `f02`.
- **`e03` does NOT verify** (briefing expects it): `permission` at L21, "returns without owning the `static` local `n`" (the failing assert is the liveness cell `perm(lv(n)) >= amt_0`, after `put`, which keeps `owns(*p)`). Older than this row: the same program written with a global (`r2/e03g.c`) gives the same error on frozen Commit 1. Lowering's or Silicon's, fail closed; cause [I].
- `e10` (`init_state(&st)`): still an error, with the OLD text ("passes `st` to `init_state` twice ..."); the new message is not the encoder's and is not in this build.

## Part X's tests (Viper against frozen x1: 6 files differ; all other emitted files identical, all other `rejected` lines hold)
Lines that move by the new rule (test-mutator's files):
- `negative/static_local_ext_reject_hidden_block.c`, `..._reject_owning_cover_pointer.c`: now **verified** (nobody hands the local out).
- `negative/static_local_ext_reject_owning_cover_result.c`: now `leak` at L23 (`use` gets `p->data`'s block and drops it: right).
- `negative/static_local_ext_cover_result_aliases.c` (expects `check` L19): now **verified**; `n` is not handed out, so `p != &n`. By the record's sentence.
- `static_local_ext_cover_result.c` still verified, `_wrong.c` still `check` L19.
Not re-run with Silicon by me: the rest of Part X's tests (identical Viper to x1).

## Committed tests [R]
Of the 157 fnptr/function tests (less the 5 flips, moved): no emitted Viper differs from Commit 1 (`frozen/c1`). The full corpus, `rejections.py`, self-test and lint: not run.
