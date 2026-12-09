# Audit LL report (M4.5f5 session 2): the lint's Part L rules (SNAP b1c0fe16 against Commit 2 b84b0f66, scripts/)
(saved by the orchestrator from the auditor's hand-back, in substance; auditor ab3966d83f3234d6e, Fable; probes,
mutants and Silicon logs in /tmp/claude-1000/s/480463328446/scratchpad/ (w/m, w/c, w/*.out; harness h.py, q*.py; the
base lint in base/))

About 17 minutes; read-only; no advisor call; no process left. The oracle and snapshot lints byte-identical to
b84b0f66's and b1c0fe16's lint_viper.py; the audit binaries cmp-identical to b3L/bin.

## Verdict
**No regression against the base lint and no blocking issue.** Two should-fix findings, both fail closed.

## Issues
1. **Should fix (in-scope: a new rule and a new emitted form on a pre-existing gap): the lint refuses real Part L
   output for NESTED ordinary loops.** Probe w/c/nested.c (an outer and an inner `while` both loading `s->head` of a
   `requires` block site): verifies on the Part L binary; `lifetime` at both loads on Commit 2's. The encoder gives the
   inner loop its own place with the entry snapshot INSIDE the outer loop's body (nested.vpr:110-115). The snapshot
   lint refuses it three times (lint_viper.py:3185 twice, `lint_ghost_refs`, decision 0045 item 14 "assigned inside a
   loop", the base lint too; :7322 once, the new `lint_leaf_places` "outside every loop"). Older gap: Commit 2's binary
   also emits an in-loop `lb_` for a nested loop over `cerastes_owns(*b)` (w/c/churn2.vpr:243-245), which the base lint
   refuses. Nothing covers the form (0 in-loop `lb_` in b3L/vpr and b3L/selftest). Fail closed for the suite (check.sh
   would go red with such a test). Not determined: which side changes (the lint admits a snapshot assigned in the
   enclosing loop's body right before its own loop, or the encoder gives a nested loop no place).
2. **Should fix (in-scope; the bare-variable form has the same older looseness): item 14 admits the loaded leaf of a
   temporary.** lint_viper.py:7221 uses `mine()` (:7194), whose "declares" arm is `body_local_of` (:7152): any
   identifier mentioned only inside the loop's braces; the encoder admits only a C `Local` pointer variable the loop
   holds or declares. Mutants of the real list_loop_node_site.vpr with the separation row, null fold and block (270-294)
   moved from `v_n__0` to `t__0` (the load temporary) or `t__1` (a cell address): snapshot lint 0 problems, base 2
   (w/m/q4_temp_t0_full.vpr, q4_temp_t1_full.vpr); Silicon on the `t__0` mutant: 1 error (insufficient permission at
   the separation row, 270): fail closed. No twin in LeafPlaceTests (test_lint_viper.py:26901-26929). Suggested: the
   root must be a C local (`v_...`), plus the twin.
3. Note (pre-existing, S9; admission (a) incomplete): the liveness-only restriction is by the ghost's name: a token or
   cell conjunct for the leaf's block passes both lints when the snapshot reads the leaf through a copy of the copy, when
   the conjunct stands on the holder's value snapshot (`vs_h0_m0__0`), or on the load expression itself; identification
   is solid otherwise; not unsound in Viper (the amount is taken with `perm`; the token sits inside the instance).
4. Note (pre-existing, admitted (c)): the not-lost row is not required (deleting leaf_place_loop.vpr:110, weakening it
   to `< none`, inverting its antecedent: both lints clean): `viper_mutate.py`'s; Viper's invariant preservation
   covers the amount.
5. Note (in-scope, fail closed): the amount's position relative to the snapshot is not read (:7333 checks only that
   `kl := ...` stands before the loop; moved above `lb := null`: both lints clean; Silicon 1 error, the load's
   `lifetime` row, 103).
6. Note (admitted (d)): the hand-over's block with no call after it passes the lint (Silicon: the token leak row at the
   back edge, 319); the null fold and block written twice in a row: clean, Silicon verifies (harmless).

## Answers
(1) Ordinary loop only: yes (a `fold`/`unfold` in the body is refused at the loop head); no token, cell or instance:
yes (the snapshot lint refuses each conjunct on `lb_3__0`; the base passes the token and the cell); with its not-lost
row: no (issue 4); too tight for nested loops (issue 1); for-loop with the load in the condition, `return` and `break`
inside, do-while, two sequential loops: verified and lint clean (w/c/forms.c, seq.c).
(2) Both alias guards removed: only Silicon refuses, at the loop's entry, where the places can alias
(partl13_alias_local.vpr with the guards removed: lints clean, Silicon 1 error "might not hold on entry"; in
leaf_place_loop.vpr removing its one guard: lints clean, Silicon verifies, the holder's block provably not the head's:
removing a guard only strengthens the invariant).
(3) No regression: a body local assigned twice, an instance only in an `ensures`, with a token or cell conjunct: base
0, snapshot 0: pre-existing (S9); `lint_leaf_places` only adds refusals; the only widenings are the two item-14 hunks
(:5829-5836, :7218-7222).
(4) Item 14's fold: yes, but issue 2; refused: null fold missing, `!= null`, the guard over another leaf or variable,
unguarded, a statement between, another amount, a non-null fold, a formal's leaf, the pair before the loop; a tree's
hand-over in a loop (two leaves, each its own null fold): verified and clean (w/c/tree14.c).
(5) No other rule widened: 57 real files: snapshot refuses 0, base 19 (every base-only message one of the two item-14
refusals); 58 fixtures: verdicts differ only for list_loop_node_site.vpr.
(6) L6 does not flip, correctly (test_lint_viper.py: 305 insertions, 0 deletions); item 15: 11 maps, 144 lines, field
7 only; the only old-form text left is the 10 loop-row lines of the two stale probes; all 14 fixtures' `.vpr`
byte-identical to fresh b3L output, maps identical or equal in fields 1-3 and 7.

Not reproduced: the lint-owner's suites (read from its log), its weakening run, the token check on the mutants, nested
loops for item 14, the encoder's refusal of a non-Local argument.
