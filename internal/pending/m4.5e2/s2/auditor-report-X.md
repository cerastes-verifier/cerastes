# Audit round X (M4.5e2 session 2, Part X, record 0065 item 11) — snapshot refs/tmp/e2-x20 (a06640cd)

(Saved by the orchestrator from the auditor's hand-back, 2026-12-03 about 16:50 UTC. The auditor cannot write files.)

## Summary

- **No wrong program verifies** on anything I ran or read. The lowering diff adds only `assert` rows and one assignment to a fresh local; it adds no inhale, assume or axiom (ran: grep of the diff).
- **One blocking item:** the new test `range_struct_past_end_live.c` fails the harness in both modes.
- **One item that blocks only if the flip proof shows it:** the row adds a second error at the call or return line in one shape, so "Flips X changes no outcome" does not hold for that shape.
- **Three should-fix items:**
  - an exit 3 that item 11 was meant to remove is still reachable through a by-value structure's pointer leaf;
  - the quantified row's failing path is reachable from C, contrary to the il-analyst's report, and has no failing test;
  - an old exit 3 on a correct program sits at the same site and has a one-line fix.
- **No new exit 3** was found.

Everything below is marked **ran** (in lane `audit` at a06640cd; `git status --short` there was empty before and after) or **read**.

**Baseline caveat.** I had no frozen binary. "Baseline" below means the snapshot's kept `.vpr` with the Part X rows, the `b__<n>` assignments and their declarations removed, run through Silicon with the driver's options (`build/audit-X/strip.py`). That equals the true baseline only if the snapshot's Viper minus the rows is the baseline's, which is proved so far only for self-test output. Frozen runs of `d01`, `range_struct_past_end_live`, `g19`, `g20` and `x28` would confirm it.

The box was at load 20 to 34 throughout, so I make no timing claims. No probe reached ten minutes.

Paths: source is under `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-audit/`. Probes are in the lane under `build/audit-X/` (`p/` sources, `out/` logs and kept Viper).

## Issues

### Blocking

**1. `tests/memory/negative/range_struct_past_end_live.c` fails the harness in both modes** (ran: `run_tests.py`, 22 passed, 2 failed).
- Line 1 registers one `error permission @ L25`. The snapshot reports two at L25: the new row, and the callee's own "calls `watch`, which needs `&p[n]` to point to a live object".
- The fix is a second expect row at the same line. That is a count correction, not "another line or a neighbouring category", so it is outside the letter of question 160 and needs the advisor or owner.
- The file's Pins comment ("today: two false permission errors ... at the closing brace") is wrong for the emulated baseline, which gives one user error at L25 and none at the closing brace. Record 0064 lines 659 to 661 say the same; I could not reproduce that claim.

### Blocks only if the flip proof's re-run shows an existing test changing

**2. The row adds one error at the call or return line in one shape.** `src/vir/lower.cpp:15723` puts the row before `call_atoms`, and `:18211-18218` before `postconditions`.
- **Shape:** the argument or result is not provably well-formed, and one of:
  - the callee has an atom on that parameter (`owns`, `reads`, `live`, a range);
  - the callee is a `free` view;
  - the function's `ensures` has an atom on the result.
- **Why:** before, the callee's own row (`lower.cpp:14958`, `range_shape` at `:5811`) failed with the atom's message, was assumed, and the later rows failed with the same message; the driver merges equal messages (`src/driver/report.cpp:218`). Now the Part X row fails first with a different message and the atom's rows still fail.
- **Evidence** (ran, snapshot against emulated baseline; user errors at the line):

| Probe | Program | Before | Now |
|---|---|---|---|
| `d01_owns_callee.c` | `own(&p[n])`, callee `owns(*q)` | 1 | 2 |
| `d02_reads_callee.c` | callee `reads(*q)` | 1 | 2 |
| `d07_cell_owns_callee.c` | `own(&p[1])` under `owns(*p)` | 1 | 2 |
| `d03_range_callee.c` | `one(&p[n], 1)`, range callee | 2 | 3 |
| `range_struct_past_end_live.c` | callee `live(q)` | 1 | 2 |
| `g19_ret_atom_result.c` | `return &p[1]` with `ensures(r, owns(*r))` | 1 | 2 |
| `g20_free_struct.c` | `free(&p[n])` | `invalid-free` | `invalid-free` and `permission` |

- **Existing tests:** I read three likely candidates (`ptr_arith_struct_elem_past_end.c`, `range_struct_forward_one_more.c`, `range_struct_alias_struct.c`); each passes a well-formed pointer, so none should change. I did not run them. The flip-proof agent should search for the shape above.
- **The plan's narrow fallback does not cure this**, since the row is still written in those functions.
- **An owner option outside item 11's text:** write no row where the callee's own unguarded atom row already asserts the same formula for that parameter. This needs its own argument for guarded atoms and for `free`.
- **Same line and category, different message, so no test notices:** `range_struct_past_end_zero.c` and `c16_rec_wrong.c` (`walk(&p[1], n - 1)`) report one error before and after. The text changes from "calls `none`, which needs to own `(&p[n])[0..0)`, without owning it" to the Part X text, which is the better report.

### Should fix

**3. The exit 3 of question 343 is still reachable through a by-value structure with a structure-pointer leaf** (ran; fail closed; not listed in record 0065 item 11 or record 0064).
- `g02_leaf_pass_literal.c`: `takes((struct H){&p[n], 0});` gives "internal check: Silicon's own check of the precondition of `takes`", exit 3, in C and C++.
- `x01_leaf_return_literal.c`: `return (struct H){&p[n], 0};` gives "internal check: the pointer a function returns is well-formed", exit 3.
- Cause: `lower.cpp:15643` skips arguments with leaves; `:18211` writes the return row only for a pointer result; the callee still requires the leaf's well-formedness (`:28346-28355`) and `postconditions` still asserts it as `internal` (`:19944-19954`).
- Through a local (`struct H h = {&p[n], 0}; takes(h);`, `g01`, `g03`) the store reports the listed false `lifetime` error and there is no exit 3.
- Consequence: `doc/modules/ROOT/pages/memory.adoc:1153-1157` cannot simply drop its sentence while this stands. Either build the leaf rows or list the form with a home.

**4. The quantified row's failing path is reachable from C, and it has no must-fail test** (invariant 2). The il-analyst's report 1b section 2 says it is unreachable; two probes contradict that (ran):
- `x18_matrix_loop_assigned.c`: a `struct W *` a loop assigns, passed inside the loop. Unbound row over a variable: `lifetime` and `permission`; emulated baseline: `lifetime` and exit 3.
- `x27_bound_member_loop.c`: `gw(&q->w)` with `q` assigned by the loop. Bound row: `null-dereference`, `lifetime`, `permission`; emulated baseline: exit 3.
- Both carry other errors on the same line, so I do not claim a clean one-error twin exists.
- The claim "`&p[1]`, `p + 1`, `q++` on a pointer to such a structure are refused" I did reproduce (`b10a` to `b10g`).
- No C test at all exercises the binding. `b01_matrix_ok.c` verifies in both modes and could serve as the must-verify.

**5. Old exit 3 on a correct program at this site: `gw(&v[c ? 1 : 0])` over `struct W v[2]`** (`x28_matrix_ite_index.c`, ran; unlisted: no record, handoff or plan mentions it).
- The driver reports "Silicon's output is not a banner and one verdict (... Prover warning: ... 'if' cannot be used in patterns)".
- It is old: Silicon gives 12 prover warnings on the snapshot's program and 12 on the emulated baseline.
- Cause: the call statement passes the unbound argument expression (`lower.cpp:15847`), so Silicon's own check instantiates the callee's quantifier at a term holding a conditional.
- Supported fix: `struct W *q = &v[c ? 1 : 0]; gw(q);` (`x29_matrix_ite_local.c`) verifies with 0 warnings, so passing the Part X local `b__<n>` as the call's actual argument would cure it. The comment at `lower.cpp:15655-15657` ("nothing else reads the local") would then change.

### Notes

**6. Other old exit 3s, outside the diff, each after a user error** (ran):
- `g05_member_int.c`: `sinki(&p[n].x)` gives `out-of-bounds` and Silicon's own precondition check. Unlisted.
- `g06_member_int_ret.c`: `return &p[n].x`. This family is on M4.8's list in `plan.md`.
- `x24_int_loop_assigned.c`, `x25_int_loop_assigned_ret.c`: a loop-assigned `int *` passed or returned in a correct program gives a false `lifetime` and an internal row. Unlisted.
- The structure-pointer versions of the last pair (`x12`, `x13`) are now `lifetime` and `permission`, exit 1.

**7. `is_struct_pointer_row`** (`src/viper/selftest.cpp:1643-1647`, used at `:1691`):
- Today it excludes exactly the Part X rows: the phrase occurs only at `lower.cpp:15650` and `:18217` (ran: grep).
- It is keyed on text. A reworded message fails loudly; a future row holding the phrase would be dropped silently.
- What older cases lose: a message-less `permission` expectation no longer pins how many Part X rows stand at its line. A dropped or doubled row there is seen only by the 13 `e2x` cases and the baseline diff.
- `Kit::row_counts` (`selftest.cpp:1734-1750`) has no exclusion, so `fail` and `row_counts` now count differently at one line.
- I ran `st_scan.py` over the self-test output: 353 cases hold Part X rows, 445 rows, all `permission`, 15 bindings in 9 cases. In 37 older cases a Part X row shares its source line with an expected failing `permission` row; all 37 pass through Silicon (ran), so the exclusion hides no failing row there.
- The il-analyst counts 17; my scan's criterion is a shared line, not a message-less expectation, and I did not reconcile the two numbers.
- Narrower devices: also require the message to start with "passes " or "returns " and end with the phrase; apply the exclusion only to cases registered before `define_e2x_cases()`; pin the total number of Part X rows per run.

**8. Texts** (ran, both modes):
- Spelled as written: `&p[n]`, `p + n`, a local's name, `&q->w`, `&p[i + 1]`.
- A `?:`, a comma, and a parenthesized or macro-written argument or result print "passes a pointer" or "returns a pointer" (`c13`, `c14`, `r01`, `r03`, `t01`).
- `q + (n - 1)` prints as `q + n - 1` (`c18`); that spelling is Part A's.

**9. The row is a plain conjunction**, not the atomic `!(!a || !b)` form used elsewhere. When both conjuncts fail (`x12`), Silicon reports the line twice; the driver merges them. A self-test case of that shape would expect the line once.

**10. Comment at `lower.cpp:15635-15636`** ("a `void *` parameter states the shape alone"): `void *` is rejected in user code (`g10`, `g12`, `g13`), and the vlibc views are typed, so `free(q)` of a structure pointer does get the row (`g20`, `c06`).

**11. Docs are not in the snapshot.** `memory.adoc:1153-1157` still states the limit, and no page has the new message (invariant 8, for the commit).

## Verdicts on the eight items

**1. The row asserts exactly what Silicon's own check asserted: holds for structure-pointer parameters and results.**
- Read: the row is `wf_expr(arg, &callee.params[k].type)` (`lower.cpp:15652`, `:15666`), and the callee's requires is `wf_expr(lv.var, &lv.type)` with the same type (`:28354`, `param_vars` at `:28172`). The return row (`:18214`) equals the internal assert (`:19941`) and the `ensures` (`:28381`).
- Ran: in every probe where the row fails and no atom row stood before it, the emulated baseline fails Silicon's own check on the same conjunct: `_pass`, `_cell`, `_return`, `c11`, `c13`, `c17`, `r01`, `r05`, `x03`, `x21`, `g07`.
- Routes:

| Route | Result | Probe |
|---|---|---|
| identity cast | row | `g11` |
| `void *` or another pointer type | rejected | `g10`, `g12` to `g13` |
| NULL, `?:`, comma | verify | `c01` |
| nested structure, array-of-structures member, member and element addresses | verify | `c02` |
| array member of scalars | verify; one-past twin fails once | `x21` |
| matrix member | verify | `b01` to `b05`, `b12` |
| owning member | `p` and NULL verify; `&p[1]` rejected | `x07b`, `x07` |
| globals | verify | `c03` |
| local array elements, `v + i`, `q - i`, one past a local array | verify | `c04` |
| `p + i`, `p - i`, `+=` under a range | verify | `c05` |
| `malloc`, `calloc`, `free` | verify; the row reaches the `free` view, whose requires states the formula | `c06`, `g20` |
| call inside an expression, bodiless callee, recursion | verify | `c07`, `c16b` |
| nested call, default argument | verify | `x11`, `x06` |
| array-typed parameter | row | `g08`, `g09` |
| function pointer | rejected | `g16` |
| `pure` function | a structure-pointer parameter is rejected and a `pure` function cannot be called from code, so no structure pointer reaches an application | `g14`, `g15` |

- Not probed: marked members.

**2. Which calls and returns get the row: does not hold in full.** The by-value leaf (issue 3) gets no row and still exits 3; item 11 does not cover it. I found no row written where Silicon's check asserts nothing.

**3. The binding: holds** (read and ran).
- The binding and its row are consecutive obligations with identical sets (`lower.cpp:15660-15666`), emitted in creation order.
- In the Viper of `b01`, `b02` (loop), `b03`, `b05` (branches) and `b11b`, each `b__<n>` is assigned on the line before its row, inside the same branch or loop body, with a fresh number per call.
- Argument reads of written locals and loaded pointers are snapshot temporaries (`mem_read`, `:13288`), so nothing between the binding and the call changes the value. An unsequenced sibling write is rejected (`b11c`).
- No other generated family starts with `b__` (grep), and user locals are `v_<name>__<id>`.
- The assignment has no map entry and no `internal` row (`b01` map).
- The binding adds no prover warning (issue 5's counts).
- A quantified shape together with a range on one parameter is unreachable from C today (`b09` rejected).

**4. Results: holds** (ran).

| Form | Result | Probe |
|---|---|---|
| `?:` | fails once | `r01` |
| comma | fails once | `r03` |
| local | fails once at the `return` | `r04` |
| in a loop | fails once | `r05` |
| in a `switch` | fails once at its own line | `r06` |
| NULL, the parameter unchanged, a callee's result, several returns | verify | `r07` |

**5. No verified program can fail the row: holds as far as I could determine; not determined in general.**
- By formula a failure needs Silicon's own check to have failed at a later point of the same path.
- Ran: every positive probe above, 8 existing heap-loop tests with structure pointers in both modes (`sample1.out`), the 13 `e2x` and 37 older self-test cases.
- The must-fail direction does not hold as "no outcome changes": issue 2.

**6. `is_struct_pointer_row`:** issue 7.

**7. Texts and map: holds with notes.** Every Part X row has a `permission` entry at the call's or return's C line, in both modes; none is `internal`. See issue 8.

**8. The new tests** (ran, both modes):

| File | Snapshot | Registered row |
|---|---|---|
| `range_struct_past_end.c` | verified, native-ok | matches |
| `_pass` | one `permission` at L23 | matches |
| `_local` | one at L24 ("passes `q`") | matches |
| `_return` | one at L18 | matches |
| `_zero` | one at L26 (the callee's rows add none) | matches |
| `_cell` | one at L22 | matches |
| `_maybe` | one each at L24 and L32 | matches |
| `_live` | two at L25 | fails (issue 1) |

- Each failing file fails for the reason it names.
- Missing: a failing test for the quantified row (issue 4), and any C test of the binding, of `?:` or of NULL (self-test only).

## Reproduction ledger

- **Ran and reproduced:** self-test "3738 lowering cases ..., 641 rejection cases checked, 0 problems"; the 13 `e2x` cases pass on Silicon; 340 + 13 cases, 431 + 14 rows, 13 + 2 bindings; the refusal of element forms on a pointer to a matrix-member structure.
- **Read only:** the other 303 changed older cases through Silicon; the exact inverse rule; the two mutations; the five pre-binding failures; the flip proof over 7,808 programs.
- **Not reproduced:** record 0064's two errors for the `live` callee.
- **Not read:** `src/backend/encode.cpp` and `src/vir/check.cpp` beyond greps (admission was probed, not read); `call_atoms`, `block_call_rows` and the loop code in full; `emit.cpp`, `posmap.cpp`; the lint (not run).

## Requested lists

- **Wrong program that verifies:** none found.
- **Exit 3, new:** none found.
- **Exit 3, old:** `g02`, `x01` (issue 3); `x28`, and `b11b` by the same cause (issue 5); `g05`, `g06`, `x24`, `x25` (issue 6).
- **Rejected form that is accepted:** none found.
- **`internal` row a wrong program can reach:** `g05` and `g06`, after their correct `out-of-bounds` error.

## Probe files

In lane `audit`, `~/cerastes-e1e2/audit/build/audit-X/` (89M, mostly the regenerable self-test copy in `selftest/`; for the session-end cleanup):
- `p/`: `b01` to `b12` (`b10a` to `b10h`, `b11`, `b11b`, `b11c`), `c01` to `c07`, `c11` to `c18` (with `c16b`), `d01` to `d08`, `g01` to `g20` (with `g12b`, `g12c`, `g12d`, `g15b`, `g19b`), `r01`, `r03` to `r08`, `t01`, `x01` to `x29` (with `x07b`; two are `.cpp`: `x06`, `x17`).
- `t/`: copies of the eight tests.
- `out/`: logs, kept `.vpr` and `.map`, `.base.vpr`, `.raw`.
- Scripts: `drive.sh`, `strip.py`, `st_scan.py`, `raw.sh`, `rawcount.sh`.
- Outputs: `list*.out`, `strip1.out`, `strip2.out`, `harness8.out`, `selftest.out`, `e2x.out`, `sample1.out`, `shared37.out`, `st_scan.out`; directories `selftest/`, `e2x/`, `shared37/`.

Local copies of the sources and outputs are in `/tmp/claude-1000/s/817144640848/scratchpad/ax/`.
