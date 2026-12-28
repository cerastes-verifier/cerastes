# il-analyst-l report 1 (M4.5e3 s4, phase 1: F3 and F2 in the lowering, read only)

Table: `S/il-analyst-l/arg-table.md` (helpers; F3 by function; F2 by function; ghost facts; framing by place; calls;
assumptions; refusals; limits; target text).  Base `abeeeb3ef8`.  No src/ edit, no build, no prover run, counsel 0.
Evidence: `lower.cpp` lines in the table; today's single-read text from mutator-ts's probes (`S/mutator-ts/vpr/`:
`k_qa_own.vpr` line 191 `!((1 < 0) || (len(member(v_q__1, 0)) <= 1))`, `l_qa_own.vpr` lines 232, 255 `4 <= 1`).
Silicon on any new form: not run.

Findings that shape phase 2
1. F3 is small and stands alone: ghost root from the root node, `trigger_of` admits `loc(GB_g(),0)`, offsets omitted, and
   four places that take a `Formal` only (`leaf_st` 18629; unindexed `gv[r].x` 18758 and `p->m` leaf-table note 18660;
   ties; fact (d)).  Without the 18758 edit `gv[r].x` under a quantifier is an internal error on a legal program.
   Calls, applications and code modes need no F3 edit (read; a fixture each).
2. F2 needs a member block helper, `fq_base_formals` through a member chain, a new `apply_frame` branch keyed by the
   ARGUMENT NODE (never the lowered shape: a matrix row's decay is also `loc(member(..),0)`; matching by shape would
   change existing programs' text), and the `apply_inv`/`apply_check`/`fq_check_rows` rows (today `lvloc(member(..))`
   would be asked: false `lifetime`).
3. No path by which a non-formal root silently takes a formal's ghost, provided every key goes through the one new root
   function; `p[1].a[e]`, `gv[1].a[e]` get no key, so no tie.
4. V-0: each new branch is keyed on an argument or a key that no accepted program has today.

To the orchestrator (no rule change asked; each fails closed, I will build as written unless told otherwise)
- Item 6 "the array part of an aggregate site": I take CELL atoms of structures only (`owns(*p)`, `(p->t)`, `(p->a)`,
  `gs`); a range over structures or an `owns_block` gives an application nothing (false `permission`).  Limits list.
- Item 10: the lowering carries a callee's quantified clause at these arguments without code of its own; build or pin is
  il-analyst-v's refusal plus a T-S fixture.
- Not probed: an application over a global array in `main`'s own contract (`main__wf` assumes no global length facts).
Commit: F3 first; all edits in `src/vir/lower.cpp` only (`lowered.h`, `emit.cpp` unchanged).
