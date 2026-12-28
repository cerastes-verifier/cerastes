# lint-owner report 1 (S15 session 5): the three refused texts and the own-place tie are closed, affected classes green; stopped for context at 17:10Z

[R] = read or run this session; [I] = inferred. Counsel calls: none. No Silicon run (probes through the `silicon_timeout` hook). Files (sha256) [R]: lint_viper be6defddb863, lint_mutate 2a087971cb01, test_lint_viper 216e43d00372,
test_lint_mutate 9b9d0d44b426; new fixtures (git add) `scripts/testdata/part_sp/{ro_guard_rows,ro_guard_framed,ro_unknown_gp,wf_own_tie}.vpr(.map)`.

## Closed, with what each rule accepts
1. Guarded range lend, holder to holder (g6) [R: clean]: `ro_assert_block` passes `if (C) {`, one or more `assert` lines (no `:=`, no `;`, no group row), `}`, no `else`; only between a holder's group rows and
   `goto l_end`/`label l_end`, or while rows wait for a call.
2. Guarded `r == K[1]` beside a range atom (g2b) [R: clean]: `ro_other_cover` takes `(G && C)`, `C` a cover it already takes, `G` one parenthesized text with no `GB_`, no `.`, no `old` (`ro_atom_guard`).
3. Pointer global of unknown value beside a `const` array, C++ (g4) [R: clean]: `ro_global_split` passes exactly `if (t == loc(GB_K(), 0)) { }`, `t` loaded from one global's cell and nothing else, `K` a `const`
   array. The tie of `t` to `K` for the store rule is kept (a store through it still wants its full-permission row).
4. Own-place tie (`lint_wf_own_ties`): a `requires hvq_..__N(slot) == hv_..` whose scalar ghost is not `hv_e` must be `offset_of(p_..__N)` [`+ 0`] and `hv_N`; `hv_g`, `hv_r` refused. The lowering ties an own
   ghost only so [R lower.cpp:42743-42811]. Left: a wrong tie of an element's ghost `hv_e<n>` in a file without a `const` tag (n is a sequence number, the slot is the contract's index, held nowhere else as text;
   a rule would compare rows with the base method's clauses, not by exact text). A function of its own: M4.5e3 edits `wf_fact_verdict` [R its diff].
Wrong twins: group rows dropped, weakened, another block, moved INTO the block: refused. Rows standing behind the block and before the `goto` pass, as before this change (asserts only, the same meaning) [I].
Tests: `GuardedRowTests` (7), `OwnTieTests` (3), `RoGuardClassTests`, `WfOwnTieClassTests`; mutant classes `ro-guard-rows-hidden`, `ro-guard-cover`, `wf-own-tie`. The new tests fail on the lint of ref s15-s5-l1 [R].

## Proof [R]
`$S/base/st` 5947 files: 1 report, "no MANIFEST" (`lint-owner/lint-st.log`). test_lint_viper, 39 affected classes: 492 OK. test_lint_mutate, 13 affected classes: 47 + 17 OK.

## Not run, open (successor)
- 0 reports over `$S/base/vpr`: NOT RUN (its regeneration was not done). Whole suites and `--check-headers`: not run.
- Audit L1's four should-fix points and Part M's rows: not started (orchestrator's order). The read-ahead list for Part M (11 rules) is in `lint-owner-state.md`.
- A guarded range lend from a holder of a STRING LITERAL is still refused (`lint-owner/g6s.c`, 3 reports: `_lit_return_rows` has the same follower test, and a `Perm` amount shape) [R]. Older than the session,
  fail closed; a test of that shape would turn the lint stage red.
