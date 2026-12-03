# Audit round X, short closing read (X2): snapshot refs/tmp/e2-x21 (c80c7ba1)

(Saved by the orchestrator from the auditor's hand-back, 2026-12-03 about 18:05 UTC. The auditor cannot write files.)

**Nothing blocking.** I found no wrong program that verifies and no new exit 3, and every registered test row is the report it names. Item D does not hold in six sentences; all are wording, and no program's verdict is affected.

Everything is marked **ran** (lane `audit` at c80c7ba1, `git status --short` empty before and after every run) or **read**. I made no timing claims and did not re-read the lowering.

## Verdicts

**A. `lower.cpp` unchanged: holds (ran).**
- `git diff --quiet refs/tmp/e2-x20 refs/tmp/e2-x21 -- src/vir/lower.cpp` exits 0 in the audit worktree.
- The only path under `src/` in the diff is `src/viper/selftest.cpp`, so round X's logs and maps from x20 still describe this driver.

**B. `is_struct_pointer_row` as tightened: holds.**
- **Code (read):** `src/viper/selftest.cpp:1643-1649` requires category `permission`, a message starting "passes " or "returns ", and a message ending with the tail.
- **Only two sites match (ran, grep over `src/`):** the tail occurs in the lowering only at `lower.cpp:15650` ("passes " + …) and `:18217` ("returns " + …). Both "a pointer" forms are covered, since `quoted()` at `lower.cpp:4007` only swaps the middle.
- **Self-test (ran):** "3738 lowering cases …, 641 rejection cases checked, 0 problems". Its 7,476 output files are byte-identical to round X's x20 copy (`diff -rq` printed nothing), so round X's counts (431 rows and 13 bindings in 340 older cases) carry over.
- **Read only:** the il-analyst's mutation (start test inverted, 17 older cases report problems). I cannot build a mutant.
- **What an older case can still hide:** nothing beyond round X's note 7. The exclusion is global, so it also applies to an `e2x` expectation with no message; the four `k.fail` lines in `selftest_cases42.inc` (78, 89, 192, 202) all name one (read). `Kit::row_counts` still has no exclusion.

**C. The four test files: holds (ran, driver in both modes; harness 0 failed).**

| File | Printed, both modes | Registered |
|---|---|---|
| `tests/memory/negative/range_struct_past_end_live.c` | L26: "calls `watch`, which needs `&p[n]` to point to a live object" and "passes `&p[n]`, which may point …" | 2 at L26 |
| `tests/memory/negative/range_struct_past_end_cond.c` | L24: "passes a pointer, which may point …" | 1 at L24 |
| `tests/memory/negative/range_struct_past_end_owns_callee.c` | L26: "calls `own`, which needs to own `p[n]`, without owning it" and "passes `&p[n]`, …" | 2 at L26 |
| `tests/memory/range_struct_pass_matrix_member.c` | verified, 6 functions | verified |
| `doc/modules/ROOT/examples/memory/range_struct_past_end_error.c` | L21: "passes `&p[n]`, …" | 1 at L21 |

- **Two rows at one line are not vacuous (read):** `compare_errors` (`scripts/run_tests.py:1205-1211`) consumes each report once.
- **The positive exercises the binding (ran):** its kept Viper has 8 `b__<n> := …` lines per mode: three in `pass_elements` (including `gw(v)`), one in the loop, three in `pass_cond` (L48 and both arms of L51), and `b__0 := null` for `gw(NULL)`. All 10 Part X rows are present. The two `?:` argument rows (L47, L59) are over a temporary and need no binding. `b__0` appears on three lines of its function (declaration, assignment, row), and the assignment has no map entry.
- **Harness count unreconciled:** the first harness run reported "26 passed, 0 failed" for seven files where I count 22, and I saw only its last ten lines. The driver runs above show every row, so C does not depend on it.
- **Read only:** the Pins sentences about the frozen build before Part X (`_live`, `_owns_callee`). They agree with round X's emulated baseline; I had no frozen binary.
- **Failing twin:** `_cond` names the positive as its twin but uses `struct P`, which has no matrix member, so it fails a plain row. No C test and no self-test case fails a bound or quantified row. That matches the record's own sentence and the decision to pin it with Part D; I am not re-opening it.

**D. Documents: does not hold in six sentences (issues 1 to 6 below).** The other sentences I checked hold:
- **Ran:**
  - the page's console block, exact text;
  - the `cerastes_live(q)` and `cerastes_owns(*q)` second reports on the same line;
  - `?:` gives "passes a pointer, …";
  - `&p[1]` under `cerastes_owns(*p)` (`_cell`: "passes `&p[1]`, …" at L22);
  - "returns `&p[n]`, …" (`_return`, L18);
  - the leaf form exits 3 in both modes for the pass (`g02`) and the return (`x01`);
  - `PartXRowTests`, 8 tests OK; `scripts/lint_viper.py` is not in the diff.
- **Read only, not reproduced:** every flip-proof number in the "As built" paragraph (826 / 7,808 / 425 / 1,729 / 1,637 / 92 / 4; 216 files and 422 runs; the six console blocks) and the re-run of 425 files.

**E. Diff contents: holds, with notes 7 to 9.**
- One `expect:` line is removed in the whole diff (ran, grep): `range_struct_past_end_live.c`, `L25` to two rows at `L26`, as the briefing says. The file is new this session (absent from 9b2df1b9). No committed test's `expect:` line changed.
- `internal/il-inventory.md` adds two S52 sections only (ran, hunk headers).

## Issues

**Should fix**

1. **`doc/modules/ROOT/pages/memory.adoc:1144-1145`: "may rely on it pointing at a structure (or being null)" is false for one past the end of an array.**
   - `sink(v + 3); sink(&v[3]);` over `struct P v[3]` verifies (read: round X's `c04_local_array_ok.c` and its log, same driver).
   - The formula allows `offset <= len` and states the member shape only when `offset < len`.
   - Suggested wording: "(or being null, or one past the end of an array)".

2. **"Not written as a name, an element or a sum" is not the rule.** It appears in `memory.adoc:1162-1165`, record 0065 item 11 lines 341-343, and `internal/encoding.md` (the Part X sentence).
   - Also spelled as written (read: round X's kept maps): `q - 1`, `q - n - i`, `&s`, `&g`, `&q->w`, `&s.t`, `&p[n].t`, `h->q`, `h.q`.
   - `gw(v)` over an array prints "passes `&v[0]`, …", not as written (ran: the positive's map, L29).
   - What prints "a pointer" is a `?:`, a comma, a parenthesized or macro-written expression; the record's own parenthesis already says this.

**Notes**

3. **`internal/encoding.md`, "with the same binding" for the return row.** No binding is ever written at a return: `nbind` is used only at `lower.cpp:15658`, and the fixture's row is over `res` (`scripts/testdata/part_x/e2x_return_first_element_ok.vpr:83`) (read). `architecture.adoc`'s sentence also drops "and the argument is not a plain variable".

4. **Order of the two reports.** Record 0064's amendment line ("reports the row and then that one") and the `_live` Pins ("and, after it") give Viper order. The driver sorts by message (`src/driver/report.cpp:212-216`), so "calls `watch`…" prints first (ran).

5. **`memory.adoc:1178-1180`, the narrowed limit.** The internal error holds for the direct form in its parenthesis. Through a named local (`struct H h = {&p[n], 0}; takes(h);`) the store is reported as `lifetime`, exit 1 (read: round X's `g01` log). "Nothing is reported as verified" holds either way.

6. **Record 0065 lines 355-359, "where one error was reported before".** Round X's table has the range callee going from 2 to 3 (`d03`); `free` goes from `invalid-free` alone to `invalid-free` plus `permission` (`g20`) (read).

7. **Three diff entries the briefing does not list, all Part X's and all checked:**
   - `scripts/check.sh`: `VIR_CASES_MIN` 3725 to 3738, which equals what the tool states (ran).
   - `scripts/test_lint_viper.py` (+181, `PartXRowTests`): ran OK.
   - `scripts/testdata/part_x/` (8 files): byte-identical to x21's self-test output of the same names (ran, `cmp`).

8. **The `_live` expect change rests on the advisor (question 498), not the owner.** It is logged in `build/m4.5e2/handoff-q-settled.md:51-52` and is not yet in `internal/handoff.md`. It must reach the owner's review under invariant 1. It adds a row on a wrong program and weakens nothing.

9. **`plan.md` is not in the diff.** Under "Against depth" rule 2 it needs entries for Part X's lint admissions (S9; the record says "S9's"), for the leaf exit 3 and `gw(&v[c ? 1 : 0])` (M4.8), and for the quantified row's failing pin (Part D).

## The briefing's four "decided" statements

- **Issue 2 stays as built, said in the record and on the page: true.** Read in both; ran for the `live` and `owns` callees.
- **Issue 3 listed with a question to the owner: true as a draft.** The record and the page list it (the page with note 5's caveat). Question 499's text is in `build/m4.5e2/owner-questions-draft.md:1`, not yet in `internal/handoff.md`.
- **Issue 4 pinned next session with Part D: true as stated in the record** (lines 378-380); no pin or plan entry exists yet.
- **Issue 5 listed for M4.8, cure not taken: true in the record** (lines 373-375) and in question 500; `plan.md`'s M4.8 row does not have it yet.

## Not read or not determined

- The test-mutator's reports 3 and 4; the il-analyst's report 4 beyond its first 40 lines.
- The 40 `s52_*.vpr` files, the two il-inventory sections' content, and record 0065's amendments to items 1, 7 to 10 and 14.
- The docs build (the new `#ranges-of-structures` xref) and `doc/` rendering.
- The 3,738 self-test cases through Silicon; native-ok output for the positive beyond the harness's "0 failed".
- Whether the session worktree still equals c80c7ba1: not determined; tracked files there have moved on.

## Cleanup

The lane now has `~/cerastes-e1e2/audit/build/audit-X2/` (83M: `out/` with logs and kept Viper, `selftest/` with the regenerable self-test copy), beside round X's `build/audit-X/`. I wrote nothing else.

Paths: sources are under `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-audit/`; the session files cited are under `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2/build/m4.5e2/`.
