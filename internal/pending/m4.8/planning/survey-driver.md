# The driver rule, and the internal errors around contracts, quantifiers and pure functions (Opus, read-only)

Kept from the planning of M4.8 (2026-12-29); the agent's final report, unedited. Lines are of `6a648313a2`; nothing was built or run.

Nothing was run; sizes are estimates. W = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8`.

## Corrections to the brief
- **Silicon goes on after a failed assertion, assuming it** (0042:165-166). It ends the path after a failed marked permission row (0081:117-118).
- **Silicon's own precondition check does have a row**: `internal`, id `call.precondition` (lower.cpp:24936-24938).
- **The M4.5e1f loops are not covered.** The failing row is the loop's own, with no user error before it (`W/internal/pending/m4.5e1f/s2/il-analyst-4-report-1.md`, F2). They need `q-diag-prototype.diff` (25 lines) and lint work.
- **E8, E12 and E14 are doubtful**, see below.

## A. The driver rule

**Today**
1. An error matches a map row by Viper line and id (report.cpp:163-179).
2. An `internal` row is a failure (210-216).
3. A user row that fails for an unexpected reason is also a failure (235-247). So are unmapped lines (180-185) and solver timeouts (152-156).
4. Nothing knows the method: the map has no such column (posmap.cpp:36-43).
5. Errors are sorted and de-duplicated (259-270).
6. Any failure gives exit 3 (pipeline.cpp:74-78). A wall-clock timeout or signal returns before mapping (54-63).

**Conditions**
- **Same C function, not same Viper method.** `f_x__7` and `f_x__7__wf` are separate methods (lower.cpp:43417). In E11 the user error is in `__wf` and the internal one in the body; `unframed_plain.c` probably likewise (inferred). Take the owner from the nearest `method` head in the `.vpr` and strip `__wf`; no map changes.
- **Only rows of category `internal`.** Timeouts, unknown or unmapped errors, wrong reasons and unclean output stay exit 3.
- **Off when a self-test hook is active.** test_run_tests.py:21953-21955 wants the internal text on stderr.
- **The note goes to stdout, after the errors.** Any stderr output fails a test at exit 1 (tests/README.md:313-317).
- **The harness must reject the note unless the test lists it.** Today it ignores every `note:` after an error (run_tests.py:2108-2112), so 6,282 must-fail files would stop detecting encoder defects. This is the condition that matters most.

**Soundness.** Exit 0 still needs no errors and no failures (pipeline.cpp:74-93). An independent defect returns as exit 3 once the user error is fixed. An ill-formed contract can also fail its callers (il-inventory.md:5415); those stay exit 3. `--exhaleMode=2` applies only to files with predicates (silicon.cpp:88-91) and does not affect the rule.

**Coverage**

| Entry | Covered? |
|---|---|
| E10, E11, E13, `unframed_plain.c`, `formal_no_atom.c`, `g2.c` | yes, from recorded results and row categories |
| E8 | doubtful: `atom_returns` runs before `block_returns` (lower.cpp:31215-31216), so the first failure is probably a user row with reason `insufficient.permission` (inferred). The note says a user `permission` "is right", not that it is printed |
| E12 | probably (section B) |
| E14 | no, as recorded: the internal failure is a call of `fnptr_call_2`, the user error is on the contract (`m4.7/s4/auditor-report-2.md`:27) |

Run E8, E12 and E14 once before fixing the record's text.

**Tests that would flip: 0.** No `expect:` form for exit 3 exists (tests/README.md:62-77), and exit 3 always fails a test (:311; run_tests.py:2181). The 131 files that mention "internal check" do so outside their `expect:` lines.

**Size**
- Driver: 60-80 lines (report.cpp/.h, pipeline.cpp), plus about 100 in selftest.cpp.
- Harness: about 40 lines plus tests, for a new header line naming the note.
- Record: amend 0011 items 8, 9 and 11, about 30 lines.
- C tests: about 8.
- Pages: verifying.adoc:498-508 (row 3 says "never a statement about your program"), error-messages.adoc:14-20, tests/README.md:306-322.

## B. Internal errors on correct-looking programs

| Entry | Site | Cheapest outcome | Changes existing Viper? | Size |
|---|---|---|---|---|
| **E6** | `struct_pointer_rows` (lower.cpp:24583) binds `b__<n>` for its row only; `call` passes the unbound expression (about 24925) | Pass the bound local, only when the value holds a conditional. Or refuse by name ("write a local first"), which should refuse nothing that verifies today (inferred) | No, if limited so | Fix about 15 lines plus a lint rule (I found none for `b__`); refusal about 15 |
| **E7(i)** | `fq_base_formals` (17795) collects only quantifiers written in the `requires`; the error is at 18575-18581 | **Fix:** also collect parameters that an applied `pure` function's clause names; the call loop (24790-24835) then binds them | No, if global and member arrays, accepted unbound at 18575, are skipped | 20-30 lines, one test pair |
| **E7(ii) = N5** | `fq_loop_read` (19092-19096) | **Refusal** at the `check`, by widening the member-array one | No | 20-30 lines, a checker mirror, 3-4 tests |
| **E12** | caller's return, `atom_returns` (29372) | Run it, then probably the driver rule | No | 0 |

**E7(i)** also hits `g(a, 3)`, with no offset at all (0065:624-625), so ordinary calls meet it. That puts it first in this group.

**E7(ii) and N5 are one defect.** The recorded message for `m_r11b.c`, `h_first_ptr.c`, `n_first_global.c` and the `chk0.cpp`/`chkd.cpp` form is the one at 19095.
- The existing refusal is `quantified_parameter_bare_and_indexed` (encode.cpp:20601), used at about 21590-21606: "a whole array as an argument of …; in a `check` any read at no index of the quantified variable, `a[0]`". It covers member arrays only in a `check`.
- **Do not widen it as it stands.** It also refuses a clause that passes the parameter at an offset, which may verify today for a local array or pointer. Widen only its unindexed-read test. That refuses no program that verifies today, because the lowering always stops there.
- Then correct memory.adoc:1446-1450.

**E12.** The claim "no user error first" comes from reading, not a run (triage section 11).
- `f2` alone verifies: `return_pass0_keeps.c` has the same contract and body. So the failure is in the caller `ok2`.
- A call lends 1/(N+1) of the liveness share (lower.cpp:24227). Without the tie, the returned object need not be the old one, so `ok2` cannot show its full share.
- That row is already a user `permission` (29842): "returns without owning `**pp`, which its contract promises". Silicon's own postcondition check then probably fails beside it (inferred).
- If so, E12 is a contract missing its tie, which memory.adoc:151-153 asks for, and the driver rule covers it.
- If the run shows no user error, the candidate is the internal WF row at 29709. Making it `permission` for loaded places, as 29711-29715 does for the block row, changes only the map.

### Critical Files for Implementation
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/driver/report.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/driver/pipeline.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/scripts/run_tests.py
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/vir/lower.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/backend/encode.cpp
