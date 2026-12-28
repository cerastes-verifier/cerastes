# il-analyst-l3 report 1 (M4.5e3 s4): Part F2 in the lowering (Commit 6)

W = the worktree, S = W/build/m4.5e3/s4, X = S/f2-wt, M = S/il-analyst-l3.  Counsel calls: 0.
**LOWERING F2 READY.**  One file changed, `X/src/vir/lower.cpp` (+266 / -75; `lowered.h`, `emit.cpp` unchanged), pinned clang-format clean.
W's `src/vir/lower.cpp` still equals the base I started from, so X's file can be taken as it is (copy: M/lower.final.cpp, sha256 5586ce60efc62bd1...).

## For the orchestrator
1. **An older internal error, fixed here; it needs a test and perhaps its own line in the commit message.**  On the base binary (S/frozen/base/cerastes)
   a plain program with `reads(*t)` of a structure in `requires` and `ensures` beside `reads_range(a, 4) && first(a, 4) > 0` ends in `internal_inconsistency:
   a struct has no cell fields of its own` (exit 3): `wf_keep_facts` asked `use_cell_type` of the structure.  Repro M/kf/keep_struct_holder.c.  F2's
   positive drafts hit it (`reads(*t)` is how a member array is framed).  Fix: a structure holder states no keep fact, as a structure range already states
   none (one condition).  V-0 safe: the changed path had no successful output.  Fails closed before and after; no unsoundness.
2. **For the test-mutator** (drafts, not lowering): `negative/forall_member_facts_wrong.c` `second_element` has `reads_range(p, 2)` without `reads(*p)`, so it
   also gives `permission` at L41 (a range over structures frames nothing for a quantifier: limit 8.1) and the tie it is meant to test is not exercised;
   `forall_member_code_wrong.c`'s `any_at` body is refused as `self_comparison`; the positives fail `native-ok` on `-Wunused` and several headers hold `L?`.
3. **For the lint's owner**: the loop bound row of a member array has the literal count (`4 <= q0`), as a single element read has it; mutator-ts's
   `m_loop_pa_fill` wrote `len(member(..))`.  A `check`'s bound row has `len(member(X, k))`.  Other shapes: below.

## What was changed (by function)
- New: `member_array_arg` (a `MemberAddr` of an array of scalars: by NODE), `scalar_field_part`, `fq_block` (`member(X,k)` else `block_of`), `member_first_slot`.
- `fq_base_formals` walks a member chain to its formal; `fq_from_zero` also a member's first slot; `trigger_of`, `contract_read`, `fq_loop_read`,
  `fq_check_rows` use `fq_block`.
- `hvq_root_if`: a member chain over a pointer formal or a global structure gives the key's root path (`member_root` order); any other chain no key.
- `fq_loop_read`: the member's bound obligation, then the pointer read under it.  `fq_check_rows`: no null/liveness rows (the argument's own), the bound,
  the text "a callee may have kept its object" for `s.a`, `gs.a`.
- `apply_frame` (new argument), `apply_conjuncts`, `apply_inv`, `apply_check`; `wf_keep_facts` (point 1).

## The guard that keeps other families out of each fact
- Key: `hvq_root_if` answers only where `member_root` of the node is a `Formal` (pointer) or a struct `GlobalAddr`; `ElemAddr`, `Deref`, `Result`, `AddrOf` give none.
- (a) `has_atom_field`: the site's root, the cell field, and for a member root `member_held`: a cell atom, `via` empty, path a prefix, an array part whose
  first slot is `same_expr` with the member's.
- (b) member branch only on `member_array_arg(*addr.a)`, `leaf.empty()`, a key from `hvq_root_if` (so `p[1].a[e]`, `gv[1].a[e]`, a load: none), no `Sub` form,
  and only where a quantifier made that key; slot `e`.
- (c) unchanged: `formal_root` asks `root_path.empty()`.
- (d) member root: `AtomKind::Reads` only, the key's root, unmarked, `member_held`; `0 <= s < N`, `N` the member's count.  No range atom.
- `apply_frame`: keyed on the application's argument node (never the lowered shape); cell sites only, `via` empty, unmarked, scalar parts of the field.
- (iii) keep fact: unchanged, it asks for a `Var` argument.

## Evidence (outputs under M)
- Self-test with every author's changes in X: 6,048 lowering, 1,946 rejection cases, 0 problems; the 11,938 files of S/base/st identical (st1..st4).
- Regeneration, no prover: 3,149 tests and doc examples (quantifier, `pure`, member array or matrix), 4,366 runs, 8,732 files identical to S/base/vpr, twice
  (M/regen1 after the contract step, M/regen2 after all steps).  `wf_keep_facts` (point 1) came after regen2; the self-test was repeated, not the regeneration.
- Silicon (pinned, one at a time, memrun): il-analyst-v2's `fqa_*` 41 cases all as expected; 58 own raw-lowering probes (M/priv; pst..pst5) all as expected,
  among them: `p->a` beside `q->a`, beside a formal and beside `p[1].a[0]` not tied; `reads(p->n)` keeps nothing of `p->a`; calls with `&p[1]` and a loaded
  pointer as actual; the callee's quantified clause at `p->a` with its twin.  (First runs showed errors of my own probes, corrected.)
- End to end through X's encoder and checker: the five positive member drafts verify in c23 and c++20; the six wrong drafts: every `// <- ` line has an error.
- Not run: the lint (it does not take the F2 forms yet); regeneration of the rest of the corpus; `check.sh`; no run after `wf_keep_facts` of the fqa cases
  (their text is unchanged: st4 equals st3 in the baseline files; the fqa files were not compared again).

## Example texts for the lint's owner (whole files, `.vpr` and `.vpr.map`, under M)
- method + `f__wf` (keep fact, framing row): pst/l3_reads; global structure pst/l3_gs; nested `p->t.a` pst3/l3_nest_part.
- loop: pst/l3_loop_pa, local `s.a` pst/l3_loop_sa, unindexed `a[0]` beside pst2/l3_loop_unindexed.
- check: pst/l3_check; global pst3/l3_gsc_check.  application: pst/l3_app_contract, l3_app_check, l3_app_loop, l3_appq_contract, l3_appq_check, l3_appq_loop.
- Shapes: trigger `loc(member(X,k), q0)`; ghosts `hvq_<m>__p_p__0_r0_<st>`, `__GB_gs__0_r1_<st>`; keep fact `(0 <= s) && (s < 4)`; a class read's framing
  chain also lists the object's other cells of that field (`loc(member(p,1),0) == loc(member(p,0),q0)`); in a loop the part place of `owns(*p)` is a local
  (`block_of(t__0)`).
