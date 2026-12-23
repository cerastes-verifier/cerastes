# il-analyst-c, report 1 (S16 session 1, lane C, phase 1): T-C1 (1) and T-C2

## 0. Outcome
- **T-C1 (1): an exact test exists.** `!out_.predicates.empty()` at the time `call_atoms` runs. No STOP.
- **T-C2: a static test is found** (the plan's table row 1, "built"): the call stands in the then-branch of an `if` whose condition
  is, or has as an `&&` conjunct, `<the lent parameter's place> == <a group-rooted pointer>`. Under it w8k reports `permission`
  alone, w8b verifies, and every other correct probe verifies. **The test must be that narrow:** with the restored text, two
  correct programs that verify today end in the internal check (the equality under `||`; after a join).
- Recommendation: build it without the `CERASTES_CHECK` arm of the candidate (section 2.3). It goes to the advisor first.

## 1. T-C1 (1): the predicate test
`W` = the worktree. [R] unless marked.
- `W/src/vir/lower.cpp` 977-983: `run()` calls `predicate_decl` for every `f.predicate` function **before** the loop at 985-988
  lowers any function (`wf_method`, `alloc_methods`, `program_start_method` come later). So nothing is declared after `call_atoms`.
- `lower.cpp` 981 is the only caller of `predicate_decl` (10058); 10136 is the only `out_.predicates.push_back`.
- `W/src/viper/emit.cpp` 622-625 prints every element of `program.predicates`; `predicate()` (491-514) writes the column-0
  `predicate ` line at 504 or 509. No other printer writes one (`grep -n predicate src/viper/prelude.cpp`: nothing).
- The driver's test (`src/driver/silicon.cpp` 56-74, 88-91): a line that starts with `predicate `.
- The early returns of `predicate_decl` (no push) are all `internal_error` paths: no Viper is emitted. So the test is exact in
  both directions, not only safe.
- Probe (frozen base, regeneration hook, no Silicon), `il-analyst-c/tc2/pred_after_used.c`, the predicate declared after `f`:
  `vpr/pred_after_used.vpr:35: predicate P_nodes__3(p: Ref) {`, before `:80: method f_f__1`. An unused predicate is not in the
  file at all (`tc2/pred_after_unused.c`: no `predicate ` line), so the test is about the emitted file, not about the source.
- **Self-test case that pins it** (`selftest_cases79.inc`, only if T-C1 (2) builds a row): `s16c_pred_after_holder` (the VIR
  `Program` adds the holding function **before** the predicate's function and names the predicate; text check: the lend line is
  the pre-668 one), with `s16c_nopred_own` (the same program without the predicate: the line has the subtraction term).

### 1.1 Where C1 goes, by the rows (the table itself waits for test-mutator-c)
`own_param` (18995-19015) returns `-1` for the built rows when `!out_.predicates.empty()`. What it can tell there:
`Owns` / `OwnsRange` / `ReadsRange` from `x.site->atom->atom`; the two `Reads` rows (a group of the field, or the caller owns)
need the loop of 19090-19100 repeated inside `own_param` (`x.cells`, `held_now[..].sfx`); the unbounded `ReadsRange` needs
nothing (a bounded one is plain already, 19028-19043). Kind of group: `held_literals(*fn_.f)` / `held_globals(*fn_.f)`; a
function that holds both kinds cannot be told apart at the call, so by the table it keeps the own amount.

## 2. T-C2: the design

### 2.1 The test (positive identification; anything else keeps today's text)
The lend of parameter `k` keeps the pre-668 text iff the call is lowered inside the then-branch (at any depth) of an `if` such that:
1. its condition, stripped of `ReportAt` and of C's wrapper `ToBool(BoolToInt(x))` (C++ has `x` bare), is `Binary Eq`, or
   `Binary LAnd` with such a condition as a conjunct (recursively);
2. one operand `a` of that `Eq` has `formal_param_of_place(a) == k` (13788);
3. the other operand is **group-rooted**: after `ReportAt` and `ElemAddr`, a `LiteralAddr`, a `GlobalAddr` of a read-only array,
   or a `Local` that is never assigned, never address-taken, not a parameter copy, whose one initializer (`fn_.local_init`) is
   group-rooted (recursive, depth-capped: `const char *s = q;`);
4. the then-branch holds no `Label` statement (a `goto` into the branch is not dominated). A `case` label cannot be there: it is
   a direct statement of its `switch` body (`vir.h`, `Stmt::Kind::Case`).

"Neither assigned between" is met by 2 and 3: both sides are never assigned anywhere. Not identified, by choice: the `else` of
`!=`, an early return, `while (p == q)`, `?:`, `&&` inside one expression, contracts, callee postconditions, invariants.

The C wrapper is real: the base Viper of `tc2/i_and.c` has
`vpr/i_and.vpr:112: if ((((((v_c__1 == 1) ? 1 : 0) != 0) && (((v_p__0 == v_q__2) ? 1 : 0) != 0)) ? 1 : 0) != 0) {`.

### 2.2 The text
`own_param` returns `-1` for the sites of parameter `k`. Every lend of the call is then the pre-668 line. [R] For all probes, the
base `.vpr` with the group terms stripped from the lend (`il-analyst-c/strip.py`) equals the `frozen/pre668` binary's `.vpr`
except redundant parentheses and comment lines (26 files). So the pre-668 binary's outcomes below are the outcomes of the design.

### 2.3 The CHECK arm: recommended out
A correct program passes `CERASTES_CHECK(p == q)` only where an `if` already equated them (or in dead code): a contract cannot
name a body's literal, and `p == K` / `p == &K[0]` in a `requires` is rejected (`tc2/p_reqK.c`, `p_reqK0.c`:
`unsupported_expression`). So the arm only changes wrong programs that already report `check`: `k_check_global_keep` is today
exit 3 (internal check + `check`), restored exit 1 (`check` + `permission`). It costs a second rule (a `Block`'s later
statements; not across a `case` or a label). If the orchestrator wants the plan's candidate whole, it is safe to add.

### 2.4 Code sites (all in `src/vir/lower.cpp`)
1. the per-function state beside `assigned_params` (2705): `std::multiset<int> equal_params`;
2. `stmt()`, `case Stmt::Kind::If` (about 21879-21900; the only emission of a `then_body` for an `if`, 21895): insert before
   `stmt(*s.then_body, ...)`, erase after;
3. two const helpers beside `formal_param_of_place` (13788): `group_rooted`, `equated_params(cond, out)`;
4. `own_param` (18995-19015): `if (fn_.equal_params.count(k) != 0U) return -1;`.
`own_live_perm`, `own_cell_perm` and both `E m {...}` lines: unchanged. Sites 2 and 3 are outside `own_param` (the plan names
only it for C1) and outside lane A's (9517, 24323-24392) and lane B's (25947-26770) ranges. M4.7's changes to these spots were
not checked.

### 2.5 Why no correct program goes back to the internal check [I, probed below]
In the branch Silicon has `p == q` and `q`'s value, so the group's own chunk is the lent block's. A function that holds a
literal caps the lend at one literal share (`literal_lend_cap`, 13414), over `n + 1`, which that group's chunk (a literal's
`write/(L+1)`, a read-only global's `write/2`) covers. A function that holds only read-only globals has no cap, but the
globals' blocks are `unique` (`prelude.cpp` 225-234), so `perm` adds only the aliased group's share to the place's own, and
both chunks are drawable. A `reads` value or flag amount of a cell outside the group's range is bounded by the `min` over the
place's own cells.

### 2.6 Probes (`il-analyst-c/tc2/`, C, one run at a time; `today` = `frozen/base`, `restored` = `frozen/pre668`; outputs `out/<n>.today`, `.pre668`)
Each shape has a correct callee (`get`, gives the read share back) and a wrong keeping twin `_keep` (`keepr`).

| probe | shape | test | correct: today / restored | keep: today / restored |
|---|---|---|---|---|
| w8b / w8k (Audit Q's files) | `if (p == q)` | yes | verified / verified | 3: internal check only / **1: `permission` alone** (:18) |
| `a_then` | `if (p == q)` | yes | verified / verified | 3 / 1: permission |
| `e_loop` | the branch holds a loop, the call in it | yes | verified / verified | 3: internal check (loop invariant) / 3: the same |
| `h_copy_p` | `t = p; if (t == q) get(t)` | yes | verified / verified | 3 / 1: permission |
| `g_copy_q` | `s = q; if (p == s)` | yes (rule 3 recursive) | verified / verified | 3 / 1: permission |
| `i_and` | `if (c == 1 && p == q)` | yes | verified / verified | 3 / 1: permission |
| `j_global` | `k = K; if (p == k)` | yes | verified / verified | 3 / 1: permission (the array's share) |
| `l_three_globals` | three read-only globals, no cap | yes | verified / verified | 3 / 1: permission |
| `m_lit_and_global` | a literal and a global, alias to the global | yes | verified / verified | 3 / 1: permission |
| `b_or` | `if (p == q \|\| c == 1)` | **no** | verified / **3: internal check, precondition of `get`** | 3 (+ permission) / 3 |
| `f_join` | `if (p == q) { v = 1; } get(p)` | **no** | verified / **3: internal check, precondition of `get`** | 3 (+ permission) / 3 (+ permission) |
| `c_neg` | `if (p != q) {} else {...}` | no | verified / verified | 3 / 1 |
| `d_early` | `if (p != q) return 0;` | no | verified / verified | 3 / 1 |
| `n_while` | `while (p == q) {...}` | no | verified / verified | not written |
| `o_ternary` | `(p == q) ? get(p) : 0` | no | verified / verified | not written |
| `k_check_global` | `CERASTES_CHECK(p == k)` | no | 1: `check` / 1: `check` | 3 (+ check) / 1: check + permission |

"no" rows keep today's Viper byte for byte (own_param unchanged for them), so they verify as today.

### 2.7 Suite reach (V-C) and what lane C's tests would be
`tests/memory/heldgroup_loop_cell_alias_{check,invariant}.c` and their twins have `if (p == s)`, but no call in the branch: no
line changes [R, read]. Any other program the test reaches shows in the regeneration; not scanned.
Tests: w8b positive, w8k negative (`expect: error permission`), one global-array pair, `b_or` and `f_join` as positives (they
pin the narrowness: with a wider test they end in exit 3). Self-test: `s16c_alias_if` (text: plain line) and `s16c_alias_or`
(text: the term stays). A mapped row at the return is not preferred: nothing for edg-backend to count.

Limits left (fail closed, to list in the record): the alias learned any other way (the "no" rows above, a callee's
postcondition), and a keeping callee inside a loop (`e_loop_keep`: internal check with either text).

## 3. T-C1 (2) per row: preliminary, read from test-mutator-c's batch A and B outputs
`test-mutator-c-report-1.md` was not written at 17:06Z (more of its batches were running). Below: the `: error:` lines of
`$S/test-mutator-c/out/{base,pre668}/*.c23.out` and the exit codes in `batchA.log`, `batchB.log` [R]; **c23 only; its report
wins**. Every `_ok` program verifies with both binaries, and no `_keep` program verifies with either.

| row | groups, types run | keep: own amount (base) | keep: pre-668 | T-C1 gives |
|---|---|---|---|---|
| r1 `Owns` | lit, ro; int, char | 1 error | 2 errors (share not given back + `*p` not owned) | own amount (pre-668 worse) |
| r2 `OwnsRange` | the same | 1 | 2 | own amount |
| r3owns (`Reads` with a group of the field, caller owns) | lit char, ro int | 1 | 2 | own amount |
| r4 (`Reads`, no group of the field, caller owns) | lit int, ro char | 1 | 2 | own amount |
| r5 unbounded `ReadsRange` | lit, ro; int, char | 1 | 2 | own amount |
| **r3reads** (`Reads` with a group of the field, caller holds `reads`) | lit char, ro int | exit 3: internal check + `permission` | 1 error, exit 1 | **pre-668 text** |
| extras `x_rrange`, `x_twolit` | | 1; 2 (exit 3) | 1; 1 | no new row (`x_twolit` is r3reads with two literals) |

So C1 is one row, the same for both kinds of group (so a function holding both needs no split):
`!out_.predicates.empty()`, `x.site->atom->atom == AtomKind::Reads`, a `held_now` group has a cell's suffix, **and the caller
holds the place by `reads`, not `owns`** (the `own_live_cell` loop of 19099-19109 over the caller's sites, read the other way).
In `own_param` that is: the site is `Reads`, a `held_now[..].sfx == cell_suffix(c.type)` for a `c` of `x.cells`, and no
`Owns`/`OwnsRange` site of the caller on parameter `k`; then `-1`.
## 4. Lint note for T-L
`lint_viper.py` accepts the plain amount where an own amount could stand (`a_then_keep`, `j_global_keep`, `h_copy_p`: base and
pre668 `.vpr` both "1 files clean"). So it does not tell the two texts apart: a "texts swapped" mutant will lint clean.

## 5. Files, processes
No file under `src/`, `scripts/` or `tests/` edited. Scratch: `$S/il-analyst-c/`. About 55 verifier runs, one at a time under
`lane-c.slot`, none left running.
