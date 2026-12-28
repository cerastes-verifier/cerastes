# il-analyst-v report 2 (M4.5e3 session 4, briefing 2: Commit 5's checker, Part F3). CHECKER F3 READY, one self-test problem that needs your word.

## Built (rulings 1 to 5)
- `src/vir/check.cpp`: `array_argument(a, ctx)`, one predicate by positive identification (ordinary function, `requires`/`ensures`, a named global array,
  not `const`, not a `static` local, elements scalar or structure); F2 adds roots to it.  `forall_node` admits it and refuses every other argument over a global
  array in a contract; `forall_shape` takes it as a base and refuses `*a`; `apply` admits it for a parameter the callee names (getters take none), the decay
  included; item 10 is its own rule (`quantified.count(k)`) that can be deleted whole.  `vir.h`/`vir.cpp` unchanged.
- `src/viper/selftest_cases113.inc` (new): 31 lowering cases (`fqg_*`) and 12 refusals; two lines in `selftest.cpp`.
- One rejection TEXT grew (the `apply` message now also names a global array that is not `const`); its pinned substring stays.

## Seen
- Build -Werror clean; `scripts/format.sh --check`: 184 files conform.
- Self-test (tree with il-analyst-l's lower.cpp in progress): 6000 lowering cases, 1929 rejection cases, 1 problem.
- The 11,938 baseline self-test files (`S/base/st`) are byte-identical in my run.
- `scripts/lint_viper.py` (tree's current lint): the 31 `fqg_*.vpr` clean.
- Silicon: NOT RUN on any `fqg_*` case.  Their rows are checked against the position map only; which row fails is by reasoning until a Silicon run.

## Needs your word
`fqm_lower_global_array_argument` (`selftest_cases109.inc`, a Raw lowering backstop of session 2): `requires(all(g))` over a global array of structures, no atom,
"a root that is no formal, past the checker".  F3 makes check_program accept exactly this program, so the case reports "not a backstop case".  It is in none of
common.md's lists.  I did not edit it.  What I would do: keep the name, turn it into a lowering case that fails `permission` at the quantifier (the struct form
of `fqg_no_atom_fail`, which covers scalars only).  Alternative: delete it.  Until then the self-test has 1 problem and check.sh's VIR self-test step is red.

## For others
- edg-backend: the refusal list at the end of `S/il-analyst-v/arg-table.md` (form, position, tag).  Today's tags probed (`S/il-analyst-v/probes/`): `const` array and
  `pure` contract `unsupported_annotation`; `&g[i]`, `g + c` already `unsupported_expression`.  The one easy to miss: a global array passed for a pointer
  parameter the callee does NOT name (`pick(g, 0)`): the checker refuses it, so the encoder must.
- Commit 6, from il-analyst-l's state file: `cerastes_old(a[k])` over a member argument in a loop invariant must be refused by me; for item 10's build only
  `*a` needs refusing besides the bare formal.

No counsel call (0 of 3).  Next on your word: Commit 6's checker (F2) and `fqa_*`.
