# test-mutator-H, instance 3, report 3 (M4.8 session 1)

**Verdict: done, no soundness finding. The two doc examples, three of the four pairs, the refusal pin for `keeps`, the three 1020 tests and the extra mend are in and pass, both modes.**

W = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8`; verifier runs on `frozen/p1` except the extra (base).

## Files (new, unstaged)
- Doc (Part P): `doc/modules/ROOT/examples/memory/pointer_order_members.c` (verified, native-ok), `pointer_order_members_error.c` (`check` @ L19 and L29, one function each, since a failed check is assumed afterwards).
  `scripts/check_doc_examples.py`: 0 problems.
- Pairs (Part P), under `tests/memory/` and `negative/`:
  - `ptr_order_member_lemma.c`; `_body_wrong.c` (`check` @ L17), `_contract_wrong.c` (`precondition` @ L24): two twins, one for the body, one for the contract.
  - `ptr_order_member_fnptr_type.c` (type `p <= q`, function `!!(p <= q)`); `_wrong.c` (`precondition` @ L30).
  - `ptr_order_member_do_once.c`; `_stated_wrong.c`, `_negated_wrong.c` (both `invariant-entry` @ L19).
- (d) `keeps`: `negative/pred_walk_reject_keeps_ordering.c` (`rejected cerastes-unsupported_annotation` @ L39). It does not rest on Part P (not run on the base).
- `scripts/test_run_tests.py`: class `TwoReadingsFailurePathTests` (3 tests) before `TwoReadingsTokenBoundaryTests`; the commented 300 s test stays out (a two-line note says so). `scripts/run_tests.py` not edited by me.

## Extra (orchestrator's message)
`negative/array_rows_param_depth3_bool_cells_wrong.c` L40: `(void)q;` is now `(void)!q;` (no line moved, no `expect:` line touched). The partner had no such warning. Both files on the base env (`base-wt/build/env.sh`), 1 job: all pass, c23 and c++20, partner native-ok with clang and GCC.

## `keeps` (probes S/tmh3/keeps, no Silicon)
No ordering of pointers reaches lowering in a `keeps` clause:
- another pointer variable in the loop: `unsupported_statement` (record 0070 item 11); giving it a second instance makes it no walk: `unsupported_annotation` (0077 item 1);
- two members of the walked node (`&n->value < &n->other`), or `n + 1 > n`: "a part of `CERASTES_KEEPS` that it does not take" (0077 item 11). This is the pin.
So 1c's `keeps` sentence (condition C, kept statement one array) is exercised by no program; a session that lifts the refusal owes the pair (the pin's `Pins:` line says so).

## Outcomes against pre-registration
- All as pre-registered except the function-pointer pair's first run: my writing error, `cerastes_reads(p)` (the parameter's own cell, refused) for `cerastes_reads(*p)`. Corrected in both new files; no line moved, no expect line changed. It says nothing about 1c.
- One change to the lane-a patch: the class is also gated to Linux (`e2e_gate(..., require=False)`), since it reads the driver's children under `/proc` and CI runs on macOS.

## Ran
- `rt.py env-p1.sh` on the 13 new test and example files, both modes, native-ok with clang and GCC: all pass.
- `TwoReadingsFailurePathTests` against p1: 3 of 3 (7.7 s). RealDocTree, Documentation, DriverCategoryDocs, VerifyDocExample, ErrorMessagesPage, E2EGate, IncludeLint, OrphanLint classes: pass (1 skip, by design).
- `run_tests.py --check-headers`: 16767 of 16767 (before the extra's one-line mend).

## Not run
- The new tests on the base binary; `lint_viper.py`, `viper_mutate.py`; the whole of `test_run_tests.py`; check.sh; the new class on the live build or on macOS.

## To know
- My first run started while `pgrep -c java` read 37 (other work on the machine), over the limit of 20: the same command printed the count and started the run, so the count did not stop it. One verifier at a time, through memrun; later readings were 2 and 3.
- No counsel call. No commit.

## Added: Audit N, S1 and N3 (orchestrator's second message, for Commit 2)
- `scripts/rejections.py`, `evaluate_verify_run`: a run with an internal note is now `res.failure` ("exit status N with an internal note (a tool failure)"). The check stands before the status split, so it also covers a note with status 0 (the driver never prints one; only status 1 has a test).
- `scripts/test_run_tests.py`: `RejectionsFailureTests.test_an_internal_note_beside_an_error_fails` (fake driver: one error, one note, status 1). It fails with the branch disabled.
- `tests/README.md`, "Internal notes": one sentence, a note at a line of a user header cannot be listed. Checked first: `@ inc/h.h:L7` is a header error, and a note printed at a header's line matches no listed `@ L7`.
- Ran: all `Rejections*` classes 47 of 47, `VerifyHeaderTests` 14 of 14.

## Added: third message
- `scripts/test_run_tests.py`: `DRIVER_SELFTEST_MIN` 2319 -> 2321 (and its comment). `build/cerastes --selftest` said 2321; `RealDriverTests`' self-test and driver-note tests pass on the main worktree's build.
- `tests/memory/ptr_order_member_contract.c`: not touched; waiting for the orchestrator's split.

## Added: fourth and fifth messages (Commit 1; the README line is Commit 2's)
- `tests/README.md`, "Internal notes": `scripts/rejections.py` named as a reader (a run with a note is a failure, never a record).
- `tests/memory/ptr_order_member_contract.c`: `callers` split into `callers_members` (4 calls) and `callers_apart` (3), arguments unchanged, no `expect:` line changed. p1, both modes, native-ok: all pass, 49 s for both modes (22:45:59 to 22:46:48, `java` at 3 when it started).
  Its four `_wrong` twins still have their own `callers`, with no comment about mirroring the twin: not edited.
- New pair from il-analyst-P-3 item 3: `tests/memory/ptr_order_member_keeps.c` (verified, native-ok) and `negative/ptr_order_member_keeps_wrong.c` (`invariant-entry` @ L39); each `Pins:` line states the limit (the pair separates neither meaning).
  This replaces the "exercised by no program" statement in "`keeps`" above: my probes did not try the `?:` self-comparison.
- `negative/pred_walk_reject_keeps_ordering.c`: `Pins:` line mended (the refusal is of that form only); no line moved, no `expect:` line changed.
- The pair and the pin on p1, both modes: all pass (51 s). `S/mine.py partp` now also lists the pin and the two doc examples (the pairs match its glob).
