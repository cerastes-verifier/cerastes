# lint-owner report 1: phase 1 (the rules), M4.5e3 session 4

W = the worktree m4.5e3 (HEAD abeeeb3ef8); S = W/build/m4.5e3/s4. Rules: `S/lint-owner/rules.md` (sections 0, (a) to (f), "Also").

## Run
Read only; no edit under `scripts/`, `src/`, `tests/`; no build. Three probe programs (`S/lint-owner/probe/p1.c` contract single reads, `p2.c` loops and checks, `p3.c` applications) emitted with the frozen
binary of session 3 (`build/m4.5e3/s3/frozen/o2`) and the `silicon_timeout` hook; `lint_viper.py` run on the three: 18 problems (below). The trigger and ghost-name parsers called on the new forms: all refuse
(`loc(GB_g(), q)`, `loc(member(X,k), q)`, a leaf over `loc(GB_g(), q)`, `hvq_..__p_p__0_r0_pre`, `hvq_..__GB_g__1_pre`). No test suite run, no verifier run of the share used, no `counsel` call, no permission
denied, no process of mine left.

## The rules in one paragraph
Two block terms, identified positively: `GB_g()` (declared `unique function`) and `member(C, k)` (C a formal or local, `loc(GB_g(), 0)`, or a nested `loc(member(..), 0)`; member array only with a stated
`len`). Their trigger terms, binder-free receivers, index-from-0 antecedent and ties, field rule, ghost names `_r<k>`/global roots, facts (a) to (d) per item 5 (never (c); (d) only from the block's own
atom rows), the f__wf framing rows of a block root (an exact test against a site), the count of a member (narrowed or widened count in a value guard), applications ((iii) already refuses a block argument;
add twins), global struct array leaf classes, and the battery's mutants with which limits need a carrier.

## For the orchestrator (nothing blocks)
1. Limits that need a must-fail carrier from the test writers (no rule can see them): the same wrong member or global in EVERY place of a clause (two member arrays, one bad; two globals); a tie at another
   index or another member's element scalar (`p[1].a[0]` against `p->a[0]`, and `p->a`/`p->b`); a dropped f__wf framing row of a block root.
2. Older false refusal in the lint that F2 meets: `method_len_facts` reads `len(..)` to 3 levels of parentheses, so a nested member of a global structure (`gs.t.a`, a plain read under `owns(gs)`, accepted
   by the tool) is refused. Fix in my phase 2 (balanced parentheses). Test writers should not add a `gs.t.a` case before it lands.
3. Older, seen on probes, not investigated: an invariant conjunct that holds a quantifier and an application (`p2.vpr:178`), and a contract line with a quantified callee's application (`p3.vpr:90`), are
   refused by `app_guard_quantifier_problem`. Writers of `pure_member_*`/`pure_global_contract_*` should expect it until phase 2 says otherwise.
4. The texts marked [text] in rules.md wait for il-analyst-l's lowering or the T-S fixtures: the count spelling in a value guard (`len(M)` or the constant), the antecedent's index over a block, the shape of
   a framing disjunct against an array part.
