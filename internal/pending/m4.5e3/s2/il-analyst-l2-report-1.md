# il-analyst-l2 report 1 (M4.5e3 session 2): the lowering's holder

W = the worktree m4.5e3; S = W/build/m4.5e3/s2; my scratch S/il-analyst-l2/ (probe/, t/ lowered Viper, run/all.log, split/).

## Changed
Only `src/vir/lower.cpp`: `fq_has_leaf` removed (never called; a leftover of the first way to test a leaf, the sites do it by
exact type and path). Build `-Werror` ok, `format.sh --check` 177 conform. No self-test run by me after it (dead code only).
No counsel call. **Nothing unsound found. No fix of the lowering is asked for by anything I ran.**

## For the orchestrator / test-mutator (3 new tests would fail; none is a lowering defect)
1. `tests/memory/forall_struct_facts.c`: exit 1, `facts.c:54 division-by-zero` (`same_block`), expected `verified`.
   Case error: only `q` is quantified, so `p`'s leaf has no ghost and record 0082 item 5 (b) ties `p[0].x` to nothing.
   The scalar form fails the same way on the frozen baseline (probe/scalar_c.c:10). This also means no test emits a
   fact (c) over a leaf. Fix that does both (probe/alias_c.c, run): replace `100 / p[0].x >= 0` by
   `cerastes_forall(x_div, p, n)` with `x_div` = `!(0 <= i && i < n) || 100 / p[i].x >= 0`: verifies with `q == p`,
   its twin without `q == p` gives `division-by-zero: in x_div`.
2. `tests/memory/forall_struct_two_leaves.c`: exit 3, Silicon over 300 s. **Cause is not the quantifier and is older than this
   part:** a call of a function with `reads_range` over structures emits the minimum of the block's permissions as nested
   `?:` that doubles per cell (8 members: one line of 13,172,650 characters in `caller_eight`). The frozen baseline emits
   the same line with no quantifier (probe/minperm.c, minperm.base.vpr:333). With a parameter pointer as the actual it is
   25 MB (probe/two_leaves_param.c: no verdict). The other methods verify in 4 to 9 s each (split/). Options:
   (a) drop `caller_eight` (my choice: the callee alone shows the 8 sets are admitted); (b) `owns_range` on
   `last_of_eight` (probe/two_leaves_owns.c: verified, but 126 s). Repairing the emitter changes the Viper of existing
   programs (V-0) and belongs in a row of its own, not here. The orchestrator's `orch/e2e` run of this file will time out.
3. `tests/memory/negative/forall_struct_types_unframed.c`: besides the expected `permission @ L25` it reports
   `lifetime ... L27` (`(void)p;` of a pointer no atom holds), which the runner counts as unexpected. Remove `(void)p;`.

## Question (rule text; not unsound)
Record 0082 item 11 (3): the leaf table is written "only in a file with a leaf class". The lowering and the lint also write
and require it for a method whose quantifier reads a member the binder does not index, in a file with no leaf class
(probe/arrow.c: `a[i] < s->n` gives `cerastes:struct-leaves struct_0_S=0:int`). Such programs were rejected at the baseline
(`forall_function`), so no existing Viper changes. I would reword the record to "a method with a member read under a
quantifier" (no code change); the other way needs the lowering and `lint_viper.py` both changed.

## Item 2: the adversarial read (code, then probes; runs are build/cerastes, one at a time, through memrun)
| Suspect | Finding | Evidence |
|---|---|---|
| suffix match in `fq_leaf_cell` | the structure at the prefix must be exactly the read's, so `u.x`/`w.x` never cross; a longer path ending in the leaf gives the slot test of that object, which is the right object | code only: C cannot state `q == &p->u` (address-of refused, probe/adv1.c) |
| slot test by `block_of`/`offset_of` | the object is `loc(X, o)` or a formal with `p == loc(block_of(p), offset_of(p))`: equality, else fail closed | code |
| atom through a load | frames `q == p->a`; `q == p->b` gives `permission` | probe/adv2.c |
| atom through an element | `owns(p[1].x)` refused; `owns(p[1])` is a range at offset 1 (range branch) | probe/elem_atom*.c |
| argument `p + 1` | ties and keeps use absolute slots; an unindexed `p->x` under it is refused by check.cpp | probe/off.c |
| tie (b) index reading memory (wrong state) | refused: "an index that reads memory in a contract" | probe/tieidx.c |
| fact (c) over a leaf | holds with `q == p`, not without; two structure types excluded by pointer of type | probe/alias_c.c, code |
| fact (d) over a leaf | `reads(p->x)` keeps `x`; `reads(p->y)` does not keep `x` | probe/adv3.c |
| by-value `&s.one`, references, base class, member/global array, loaded pointer, `p->next->x` | each refused with a diagnostic; no internal error | probe/refs.c, refs.cpp, next.c |
| two methods lowered / results dropped | `fq_leaf_types_` cleared at each of the three builders; only a head comment | code |

## Item 3
All 28 new tests and doc examples lower with no internal error (hook). I then ran all 28 with Silicon (run/all.log):
25 end as their `expect:` lines say (rejections: tags and lines equal), 3 are the ones above. No must-fail verified.
`two_leaves` Viper: one `forall q0` with the two sets `loc(member(..,0),0)` and `loc(member(..,1),0)` in `requires` and call
rows; ghosts `_m0_pre`, `_m1_pre` in `upper__wf` and `flagged__wf`; a row's sets are its own leaf plus the leaves its path
reads: as record items 3 and 5 say. `facts`: tie (b) `hvq(offset_of(p) + 0) == hv` as item 5 (b); no (c) (see 1).
(The test's "fact (d) from a cell atom" is the older scalar keep of `p->y`; fact (d) over a leaf is emitted only by
`forall_struct_types.c`; probe/adv3.c adds the two-leaf case if a test is wanted.)

NOT run: run_tests.py (mutator-78's runner was live), the lint, the regeneration.
