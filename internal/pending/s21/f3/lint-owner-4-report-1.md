# lint-owner-4, report 1: the lint of the `hdb_` and `nul_` ghosts (record 0087 item 2)

## Outcome
The rule stands (`lint_closure_ghosts`), with mutant classes `hd-`/`nu-` and two test classes; 0 mutant survivors.
**One thing blocks the batch's check:** the Viper lint fails on 6 files of the corpus (3 new tests of Commit 2, both
modes: `owning_field_loop_root_array`, `negative/..._use`, `negative/..._leak`; 7 findings each). Not my rule and not
S21's lowering: the base (6a648313a2, emitted with `silicon_timeout`) gives the same 7 findings on the same source.
The `abp_` rule (record 0064 item 15) does not admit (a) an array block reached through a member of an owning local
(`abp := ((v != null) && ..) ? v.f : null`) or (b) a retake under a conjunction guard; the 5 `forall` findings are on
the clauses over that ghost and likely follow (not shown). I did not widen an existing rule: your call. I would admit
both shapes, with mutants.

One fix to lint-owner-3's `lint_carried_places`, which was too strict: the row of an invariant's read names the carried
cell as a disjunct, `assert .. (.. || (lob && ((A == B) && true)))` (`..other_struct_member`, 4 files). Now admitted in
an `assert` row only; tests added. It loosens a rule: for the audit.

## The rules
- `hdb_`: a `Bool` local; one assignment, in its loop's block before the `while`, after `nul_` and before
  `lpb_`/`lob_`; `(tB && (tA != null)) ==> C` over the two temporaries of the two lines before; C asks for the token and
  reads no value of a cell of the block; `tB` is not `true` and does not name the ghost; a loop invariant names it.
- The path (the guard without its last conjunct, the closure's own pointer test) stands in no `&&` chain without `hdb_`
  before it (the site's rows and those of closures below); `hdb_` stands nowhere else.
- A back-edge leak row exempts a pointer carried only under `hdb_` under exactly that clause's guard.
- `nul_`: one assignment `!(g && (p != null))` before the loop; exactly one conjunct `nul ==> !(..)` over the same
  texts, and the site's own `g ==> p != null` next; no other use. Neither ghost in an `inhale`/`assume`.

## Measured
| what | how | result |
|---|---|---|
| corpus `p4/vpr` (20099 files), full lint | `corpus.sh`, 6 jobs | 19747 files without ghosts: 0 findings; 352 with: 58, of which 42 are the 6 files above and 16 the carried-row ones (fixed) |
| final code: the 352 plus the 76 self-test files with a ghost | `final.log` | 42 findings, all the 6 files |
| closure rule alone, il-analyst-O4 files (cmp910, cmp89: 3660) | `only.py` | 0 findings |
| the same, O3's files | `only.py`, before the path rule | 168 refused: the earlier form of `hdb` (no temporaries), which p4 does not emit |
| mutants, emitted files (4 self-test, 1 three-level chain) | `mut.py` | 193 mutants, 0 survivors |
| mutants, `cg-`/`ff-` on emitted `other_struct_member` (after the fix) | `cgmut.py` | 42, 0 survivors |
| mutants, fixture `CLOSURE_VPR` | test class | 32, 0 survivors |
| `test_lint_viper.py`: HeapView, PartDHeapView, PartDLoopCarrier, Witness, LoopPlace, HeldGroupLoopRow, CarriedGhostAndFillFlag, ClosureGhost | `CERASTES_JOBS=1` | 140 OK |
| `test_lint_mutate.py`: Witness, Verdict, Lend, GroupLoopRow, CarriedGhost, ClosureGhost classes | `CERASTES_JOBS=1` | 33 OK |

## Which slip could let a wrong program verify
Only one kind: the leak row exempting a block that no invariant carries (an exemption without `hdb_`, or under a wider
guard; `hdb_` assigned again after the row). Refused by the path rule, the exemption binding and the one assignment.
A constant `false` or `true` is refused by the form, but by itself fails closed: what the loop does not carry it cannot
read, free or lose; what it carries is proved at entry and back edge.

## Gaps
| not seen | does it fail closed |
|---|---|
| what `C` lists beyond the token (a separation or a cell permission missing) | yes: the clauses under the ghost must still be proved |
| which sites get `hdb_`/`nul_`, `stmt_member_use`, `path_stays_null` | yes: a closure left out is not accessible in the body; one taken in without a ghost asks its block; a `nul` conjunct is proved |
| an exemption that spells the carried pointer another way AND drops the whole path | **no** (a leak could be missed). It needs two slips at once; the binding is by the pointer's text |
| a closure below whose guard does not hold the parent's path textually | rows: yes (they ask more); its exemption is bound to its own clause |
| an exemption in a row other than the loop's leak row (a `return` in the body) | checked by the path rule only, not bound to a clause |

## Parts (against `lint-1L`, which is Part 1)
Part 1: HEAD to `lint-1L` (`ro_body`, `lint_literals`, the group loop rows, `gl-`, its tests). Part 2: `lint-1L` to now:
`lint_viper.py` about 4288-4830 (carried places, fill flags, closure ghosts), the `wea_` lines in `wea_snapshots`, the
three calls in `_lint_vpr_once`; `lint_mutate.py` `cg-`/`ff-`/`hd-`/`nu-`; the test classes `CarriedGhost*`,
`ClosureGhost*`. The four files are copied to `lint-2L` (SHA256SUMS renewed).

## Not run
The two whole suites; `check.sh`; `run_tests.py`; any verifier run with Silicon (four `--keep-vpr` emissions with a
zero timeout); the full lint over self-test files without a ghost. No counsel call. Nothing of mine is running
(processes named `lint-owner-4` under `worktrees/s19` are S19's).
