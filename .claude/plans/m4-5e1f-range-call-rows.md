# M4.5e1f Range call rows: the least share over a range, and order D (two sessions, likely three): plan

Planned 2026-12-26, approved by the owner the same day. The planning's one commit is on the branch `m4.5e1f`, cut
from `main` at `437e6667b9`; nothing was committed to `main` (a planning session of MA A2 was live in the main
checkout, with uncommitted edits to the handoff's lines).

## Context

**The row** (`plan.md`, "Any time, blocking nothing"; M4.8, row 9, needs it). Two older questions about the rows a
call writes when it lends a range, both fail closed:
- **238.** A read lend's amount is measured on the range's **first slot** (record 0060 item 6). After a callee kept
  part of another element's share and gave the liveness back (`requires reads(*x)`, `ensures live(x)`), a correct
  later use of the whole range is refused. Pinned by `tests/memory/negative/range_call_reads_unequal_pin.c`,
  `range_call_reads_two_atoms_pin.c`, `range_call_reads_two_atoms_local.c`; the Memory page lists the limit.
- **242.** A function that forwards more than it owns fails the shape row and then a marked row. Over scalars both
  carry one text; over structures and rows the texts differ and the user sees **two** `permission` errors for one
  mistake. "Order D" (an `owns_range`'s marked rows before its shape row) gives one.

**The owner's answers** (2026-12-26, the planning's dialog; they also answer question 1705 of the branch `s18`,
"build it or M8"): **1900** the least share reaches **calls, structure copies and loops**, the loops in a session
after S15 closes; **1901** order D is built; **1902** question 394 is re-run and pinned, its fix is M8's; **1903**
the spikes ran at planning; **1904** the `expect:` changes F1 to F7 and the self-test flips of §2, approved with this plan.

**The cause** (read in `src/vir/lower.cpp`, `main`). `call_atoms` (19478 to 21011) writes per atom: "1." the shape
row, for a read range the first-slot row, the liveness row (20084 to 20145); "2."/"2b." separation; "3." splits;
"4." the amounts (20496 to 20645): for a read range `least = min(perm(F.v), perm(F.d), …)` over the first slot `F`
of every leaf path (20527 to 20553), the same for the array parts of a `reads` site (20608 to 20633); "4b." the
marked rows (20652 on). `perm` cannot stand under a quantifier in an `assert` (S24), so one slot stood for all.
The same stand-in is in `array_copy_stmt` (8396 to 8404: `rd`) and in `loop()`'s heap array parts (32130 to 32133);
a loop's range place takes the function's own `amt_k` (`range_row_amount`, 28097 to 28143), which fails the same way.

**The design.** One new statement, the **least statement** (§3 item 1): two fresh locals declared in place and one
tagged `inhale` that defines the least permission over the range with a witness slot. It is the encoder's first
`inhale` (invariant 4). It is written **only in a function whose body holds a keeping call** (item 2), so no other
program's Viper changes; everywhere else the first slot keeps standing for the least, byte for byte.

**What the planning found** (spikes from the planning session on S15's frozen base `9e83b3fe0d` and its base
regeneration, emitted Viper edited by script; three read-only surveys; all in
`internal/pending/m4.5e1f/planning/`, `spikes.md` first; a cold read and its re-read of the repairs, which found
no way for a wrong program to verify through §3 and whose findings are repaired in this text (self-test cases that
flip, a smoke probe a symbolic count could fool, the loop snapshot's divisor): `cold-read.md`):
- **The pins:** with the least, `…unequal_pin` and `…two_atoms_pin` verify in both modes (7 to 10 s, as the base);
  `…two_atoms_local` reports `lifetime @ L30`, its real error. Two inhales or one conjoined inhale: the same.
- **Consistency:** `assert false` after the statement is reported, at a call, in a loop body, after a loop, after
  a copy (each on a range its `requires` makes non-empty).
- **Loops and copies:** `keep_slot(&p[1])` then a `while` over `p[0..n)`: `permission` at the loop today; verifies
  with the place held at a snapshot `min(amt_0, least)`. The same before `struct B t = *s;`: `permission` at the
  copy today; verifies with `rd` from the least.
- **Order D** (ten tests): four go from two printed errors to one (F4 to F7); the six others keep their one error
  (Silicon's count drops from 2 to 4 to 1). No time cost seen.
- **394** still reproduces (`permission` at the closing brace, also for a plain `int *p`); its twin whose callee
  takes nothing verifies.
- **Sizes:** 1,273 of 17,258 emitted programs have a first-slot row (823 over `char`: strings); about 720 have an
  owned range's marked rows after a shape row (order D's set). Eight tests have a keeping callee; three of them
  lend a range afterwards (the pins).
- **The lowering survey:** no statement kind prints `inhale`; `emit.cpp` has the only `switch` over `LStmt::Kind`
  (294 to 456, no `default`); a call's rows are never written twice on one path; self-test cases pin `t__N`
  numbers (`selftest_cases43.inc`), hence counters of their own (1906).
- **The lint survey:** the token table refuses `inhale` in every file; the text rule at `lint_viper.py` 27275
  accepts **any** tagged `inhale`, `inhale false` included, so the table is the only barrier today; the amount
  grammar pins the first slot (3338 to 3505); `lint_quantified_rows` (18860), `_string_call_problem` (22102), RO4
  (24570), the dispatcher's statement list (28199) and the kept-walk step (26209) refuse the new line;
  `lint_offset_calls` (15441) and `call_mutants` read from the shape row on, which order D would leave behind.

**Settled by the planner, for the owner's review** (each fails closed or has no soundness content; `internal/questions.md`,
"The planning of M4.5e1f"): **1905** the least statement only where the function holds a keeping call; **1906** its
locals are declared in place with counters of their own; **1907** one `inhale` holds bound and witness; **1908** the
first-slot rows stay; **1909** dispatchers and kept-walk steps keep the first slot; **1910** read-only blocks
(`const` arrays, literals) wait for session 2, with the loops (S15 works there); **1911** a keeping call inside a
loop body stays a false alarm (M8); **1912** the base is `main`, beside S15 and the pin move by §1's table, the planning's commit on the branch, the record 0081; **1913**
the allow-list entry and the lint's rule land in the commit that emits the first statement; **1914** literal lends
are unchanged; **1915** the length-fact rows of an aggregate range stay where they are under order D.

§3 is the rule text: the orchestrator files it as record 0081 before code (invariant 6); from then on the record wins.

## 0. Start

- **The owner's command:** `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f && claude --agent
  orchestrator --model opus --effort xhigh`, first message `M4.5e1f, session 1, from Step 0
  (.claude/plans/m4-5e1f-range-call-rows.md)`. Session 2: the same with `session 2`, after S15's close is in `main`.
- **Worktree** `.claude/worktrees/m4.5e1f`, branch `m4.5e1f`, made by the planning; its commit is the branch's tip; no
  submodules and no build yet. `S = build/m4.5e1f/s1`; builds under `flock build/m4.5e1f/build.lock cmake --build
  build/cmake -j 12`; `regen_vpr.py -j 4`. Question numbers **1916 to 1949**; record **0081** (0079 is MA A1's, 0080 MA A2's; if a
  branch has taken 0081 by Commit R, the next free number, and the tag's text with it).
- **Two sessions are live** (the pin move in `.claude/worktrees/m5b`, S15 in `.claude/worktrees/s15`). Nothing of
  theirs is touched; **never `cd`** into a worktree: `git -C`, absolute paths. Session tools under other rows'
  `internal/pending/*/tools/` name their worktrees: edg-backend **copies and re-points** them into `S/tools/`
  (`memrun`, `snap.sh`, `proof.sh`, `boxcheck.sh` from `internal/pending/s15/s1/tools/`; the cut scripts by
  `internal/notes/process.md`). The planning's `tools/` are models only.
  - **This workstation** (handoff §4: 20 verifier runs, 10 heavy, 58 GB) while another orchestrator is live: at most
    **6** runs of ours and never more than 20 minus `pgrep -c java`; every batch after `free -g` shows 12 GB, inside
    a memory slice `e1f` (`memrun`); no local `check.sh`; a watchdog only if none runs (`pgrep -f watchdog.sh`).
  - **The old computer** (`mborland@192.168.1.167`, lane `~/cerastes-lanes/m4.5e1f`): the Silicon sets, by handoff §4's
    rules (load first, a memory limit, 12 runs over all workers).
  - **clang4:** the full check, lane `~/cerastes-e1f`, container `e1f-check` (`docker run --init --memory 160g`, 24
    jobs with the long tier); never beside another session's full check.
- **Merge M** (a merge, never a rebase; a commit of its own): at the start if `main` moved (expected: MA A2's
  planning commit; this row's handoff paragraph, its questions section at the file's end and its status entry at
  the top are placed to merge without a conflict), and before the full check. After one: the build, a regeneration that differs only by what the merged session lists, the V lists cut
  again, the proofs again. A handoff conflict: `main`'s text, with this row's passages put back (handoff §8 names them).
- **Read at start (about 127 KB, of which this plan 48 and the handoff 59):** this plan; `internal/handoff.md` (§4 binds); record 0060 items 6 and 8
  (`internal/decisions/0060-ranges-in-contracts.md` 151 to 236; item 11, 258 to 307, in session 2); record 0067
  items 15 and 17; `internal/pending/m4.5e1f/planning/spikes.md`. To the briefings only: the three surveys and the
  cold read beside it, 0067 items 1, 9, 10 and 16, records 0063 items 8 and 13, 0064 item 7 "Amounts", 0065 item 8,
  `tests/README.md` (headers, twins).
- **Fable** (1401), session 1: the `advisor` reads record 0081's text before Commit R; **Audit A** is the one Fable
  audit. Session 2: Audit P. Every other round is Opus; `counsel` for checkpoints (before Commits R, 1, 2, 3 and the close).

## 1. Beside S15 and the pin move (function level; `main` against `s15` `9604346b7e`; the pin move touches neither `src/vir` nor the lint)

| File | S15 so far, and its later sessions | M4.5e1f, session 1 |
|---|---|---|
| `lower.cpp` | `call_atoms`' lend-or-hold rows (19828 to 19856), `held_group_call_rows`, `held_groups`, `read_only_group_rows`, `program_start_method`, `literal_returns`, `inv_deref`, `contract_read`, `wf_method`; later `loop()`, the start rows of arrays, `elem_leaf_perm`, `row_perm`, `mat_perm`, perhaps `array_copy_stmt` (Part M) and `call_atoms`' string block | `call_atoms` rows "1." (20084 to 20145), "4." (20496 to 20645), "4b." (20652 to 20808); `array_copy_stmt` (8362 to 8404); new functions (`least_stmt`, `keeps_share`, `fn_keeps`) in a block of their own; two counters in `struct Fn` |
| `lowered.h`, `emit.cpp` | nothing | one statement kind, its printer |
| `lint_viper.py` | the `ro_*` family, `_lint_globals_rows`, the comment block at `lint_literals`, `lint_held_snapshots`, `_held_lend_rows`, one message in `_lint_vpr_once`; later `lint_freezes`, `lint_string_atoms` | new `lint_least` and its call; the amount grammar; `lint_quantified_rows`, `_string_call_problem`, `lint_offset_calls`, `array_copy_call_problem` |
| `lint_mutate.py`, the three lint test files | `CLASSES` (its families are slices by index, which S15 has moved), `generate`, the files' ends | new classes **outside every family slice**, checked again after each merge; both add, a merge keeps both |
| `selftest.cpp`, `check.sh` floors, `test_run_tests.py` count pins | `selftest_cases106.inc`; the floors | `selftest_cases108.inc` (107 is left to S15); the floors: at a merge the sum |

**Rules.** No new code within 40 lines of a hunk of `git diff main s15`; **before each cut** edg-backend runs a
trial merge against the tips of `s15` and `m5b` (`git merge-tree --write-tree`): a conflict inside a function body
is a stop, one at an append point is noted for the merger. **Session 1 edits neither `loop()` nor any `ro_*` rule nor
RO lowering** (1910; S15 also holds `held_keys`, `lower.cpp` 28940). Session 2 starts from a `main` that holds
S15's close, and re-surveys first.

## 2. Scope, with each form's consumer

**The consumers:** **(O)** the owner's answers 1900 and 1901; **(I8)** invariant 8.

| Form built | Session | Consumer |
|---|---|---|
| The least statement and the keeping-call rule (items 1, 2) | 1 | O |
| A read lend at a call, every shape T-S passes: scalars, at an offset, a string buffer, structures per leaf, an array-member leaf, rows, matrices, the array parts of a `reads` structure, a guarded atom (item 3) | 1 | O |
| Order D for `owns_range` (item 4) | 1 | O (1901) |
| The copy of an array member (item 5) | 1, or 2 by §4's hours | O |
| A loop's read range place and heap array parts; read-only blocks at calls, copies and loops (item 6) | 2 | O |
| The lint's rule, the token table, the readers that change (item 7) | each part's | O (the statement is not a licence) |
| The Memory page's paragraph (1055 to 1060) and `internal/encoding.md` 1222 to 1238 | each part's | I8 |

**Not built (each with its home):**
- **394:** pinned by `tests/memory/negative/call_keeps_owned_result_pin.c` (the planning's `q394/q394_pick.c`,
  `permission` at the closing brace) with its verifying twin (`q394_nothing.c`); a sentence on the page; `m8.md`.
- **A keeping call inside a loop body** (1911): the back edge cannot hold one share; pinned in session 2; `m8.md`.
- **Dispatchers and kept-walk steps** (1909): the first slot stays; the lint refuses the statement there; `m8.md`.
- **Literal lends** (liveness only, `literal_lend_cap`): unchanged. **A shape T-S or T-C does not pass:** pinned, `m8.md`.
- **Until session 2:** `tests/memory/negative/range_loop_after_keep_pin.c` (the planning's `loop/loop_after_keep.c`,
  `permission` at the loop) and one pin for a `const` array lent after a keeping call; session 2 flips both.

**Flips (answer 1904; any other `expect:` line or golden that would change is a stop):**
- **F1:** `tests/memory/negative/range_call_reads_unequal_pin.c` → `tests/memory/range_call_reads_after_keep.c`,
  `expect: verified` and `native-ok`; a new must-fail test names it as its `twin:` (`run_tests.py` 478 to 517).
- **F2:** `…/range_call_reads_two_atoms_pin.c` → `tests/memory/range_call_reads_twice_after_keep.c`, the same; F3 is its twin.
- **F3:** `…/range_call_reads_two_atoms_local.c`: `permission @ L29` → `lifetime @ L30` (its `return 0;`); `twin:` F2's file.
- **F4:** `…/range_struct_forward_one_more.c`: two `permission @ L44` → one. **F5:** `…/array_rows_forward_past.c`:
  two `permission @ L21` → one. **F6:** `…/ptr_spec_offset_struct_range_short_wrong.c`: `L33` and `L42`, each twice →
  each once. **F7:** `…/heldgroup_lend_strcpy_into_range_param_over.c`: two `permission @ L16` → one.
- **Self-test cases that pin 238's false alarm** (built cases, not spiked; each flips **only** as said here, any
  other outcome is a stop). **Part A:** `rngc_reads_meet_kept` (`selftest_cases30.inc` 3281) verifies;
  `rngc_reads_meet_kept_local` (3296), `e1e2e_rrcall_u_meet_kept_fail` and `e1e2e_rrcall_u2_meet_kept_fail`
  (`selftest_cases37.inc` 10218 to 10250): the call passes, then `lifetime` at the scope exit of the local whose
  share was kept. **Session 2 (item 6):** `rngd_two_reads_keep_entry`, `rngd_two_reads_eat_entry` (`cases30` 1881,
  1900), `e1e2f_mploop_keep_entry` (`cases38` 3654), `e2c3b3_loop_keep_entry_fail`,
  `e2c3b3_loop_two_reads_keep_entry_fail`, `e2c3b3_loop_two_reads_eat_entry_fail` (`cases43` 3859, 4007, 4294): the
  loop's entry passes, then `permission` at the function's return, whose `ensures` promises the range back (the
  kept share's real error: same category, the return's C line). A case T-A or T-P finds with a keeping callee that
  is not listed here and would change: one question to the owner before code.
- **Self-test cases under order D:** a case whose failing rows change **in index or count only** (same category,
  same C line: `rngc_negative_count`, `rngc_null_zero`, `rngc_fwd_one_more`, `e2c3b2_recursion_past_fail`, and those T-A lists).
- **Comments only** (no expectation): the five `tests/viper-smoke/memory/s45_r_*.vpr` headers, the text at
  `selftest_cases43.inc` 4857, `internal/encoding.md`'s sentence on question 238.
- **V-A (Viper):** exactly the programs with a least statement change in Part A, and `unleast.py` gives their base
  text byte for byte. **V-D:** exactly the programs with an owned range's marked rows at a call change in Part D
  (about 720), and `unorderd.py` gives the base text and map. Every other program, the rejection corpus and every
  golden: byte-identical.

## 3. Record 0081 "The least share over a range, and order D": rule text (revised only by the tables below and the audits)

**1. The least statement.** For the slots `[lo, lo + C)` of a block term `B` (base and count bound to locals, as
0060 item 8), one leaf receiver `R(k[, j[, l]])` of the element (the receiver of that leaf's marked row) and one
cell field `f`, the emitter writes, as **one statement of the lowered form** (`LStmt::Kind::Least`), these lines
together and nothing between them:

```
var lm__<n>: Perm
var lw__<n>: Int                     (one more `Int` per inner binder: lwj__<n>, lwl__<n>)
inhale (C > 0) ==> ((forall k: Int[, j: Int[, l: Int]] :: { T } RANGE ==> (lm__<n> <= perm(R(k, j, l).f))) && (RANGE[k := lw__<n>, …] && (lm__<n> == perm(R(lw__<n>, …).f)))) // cerastes:inhale-ok the least share over a range (record 0081 item 1)
```

`T` and `RANGE` are the trigger and the bounds of the leaf's marked row (inner bounds are positive literals). `<n>`
counts the method's least statements; the names are in no other declaration. **`emit.cpp` composes bound and
witness from one set of parts** (names, `C`, binders, `T`, `RANGE`, `R`, `f`), kept in the statement's `expr` and
`args` so that `poison_in` (1063) and `lstmts_mention` (38956) read them; the lowering cannot write one without the
other, and no other statement kind prints `inhale` or `assume`.

*Sound because* it is an assign-such-that whose witness always exists. (a) For every state and every `C > 0` the
finite, non-empty set of permissions `perm(R(k, …).f)` over `RANGE` has a minimum, attained at some index, whatever
the base (null, an unknown block, an offset): values for `lm` and `lw` exist that make the formula true, so no
execution is excluded; for `C <= 0` the formula is true. (b) The locals are fresh at each meeting of the statement:
Silver moves a declaration to its enclosing braces (`parser/Translator.scala` 198 to 207; `CfgGenerator.scala` 201
to 207) and Silicon binds fresh values at each entry into them (`Executor.scala` 400 to 403); the only back edges
are `while` loops, whose bodies are braces; the encoder refuses backward jumps and jumps into a block
(`encode.cpp` 47006, 47011); a call's rows are written once. So a path meets each statement at most once per fresh
value, and nothing else assigns or names its locals. (c) The formula is pure and reads no heap value (only `perm`,
bound locals and literals): one state, no well-formedness failure. (d) `lm` stands in one binding only, the one
that follows (item 3); `none < amount`, `amount < write`, the marked rows and Silicon's own precondition still
check that amount, so a wrong `lm` could refuse a program and never accept one. *What would be unsound:* a formula
with no model in some state (a dropped guard, `<` for `<=`, two ranges or fields in one statement, a local
constrained twice): it cuts the path. Guarded by the single writer, item 7's default deny, and the smoke probes.

**Two nets, neither a proof** ((a) to (d) are the proof). **The smoke probe** of a statement is `assert !(C > 0)`
directly after it (`assert !(g && C > 0)` for a guarded atom); it must be **reported**: `assert false` would be
reported through the path `C <= 0` even where the formula had no model. **The witness check** of a shape (T-S): on
a program whose range has three elements, in place of the `inhale`, `lm` and `lw` are assigned the smallest of the
three written-out `perm` terms and its slot; then `assert RANGE[k := k0] ==> (lm <= perm(R(k0).f))` over a fresh
`k0`, and `assert RANGE[k := lw] && (lm == perm(R(lw).f))`: both must **verify** (the formula holds for a witness
in every state of every path; no `perm` under a quantifier).

**2. Where it is written: a keeping call.** A contract **keeps a share** when a `requires` atom over cells
(`reads`, `reads_range`, a `reads` site's array part, or `owns`/`owns_range` given back only under a read atom) has
no unguarded partner of its own kind and place in the `ensures` (the partner relation of `gives_back_reads`,
15063 to 15089: `atom->amount == j`). A function **may hold a range unevenly** when its body holds a call, direct or
through a function pointer by its contract type, of a function whose contract keeps a share. **Only in such a
function** items 3, 5 and 6 apply; in every other function the text is today's. A dispatcher (`fnptr_call_<k>`) is
never such a function. *Fail closed both ways:* the statement where it is not needed is sound (item 1); the first
slot where the least was needed is today's false alarm. T-K fixes the predicate; widening it is always allowed.

**3. Calls** (amends 0060 item 6, 0063 item 8, 0064 item 7 "Amounts", 0065 item 8). In such a function, for each
read lend whose `least` takes a first slot today (`reads_range` that is not lent from a literal; the array parts of
a `reads` site), per leaf path and per field `v_T`, `d_T`: the least statement stands directly before **the next
binding** (the amount's; in a function that holds a literal the dividend's, which `literal_lend_cap`, 14489, binds
first), and that binding takes `lm` wherever it took `perm(F.f)`. Nothing else changes: the first-slot rows, the
liveness term, the caller's own amounts, `less_kept_statics`, `literal_lend_cap`, the division, the marked rows and
their sum form. The first slot stays for an element atom `reads(p[i])` whose leaves have no inner binder (one
cell is its own least; a leaf with `count` or `count2`, 3478 to 3501, takes the least over its cells), in a
kept-walk step, and for a base tied to a read-only block (session 2).

**4. Order D** (amends 0060 item 8; question 242). For an `owns_range` atom that has a shape row, the element
atom `owns(p[i])` included (a range of one slot, 13038 to 13063; F6's first call), not a whole global array, not an
array part: its marked rows, value then flag per leaf, inside `if (g) { }` for a guarded
atom, stand **first**; then the shape row and the liveness row; every later row as today, the length facts of an
aggregate element included. `reads_range` keeps its order (its marked rows need the amount). *Sound because* rows
only move among assertions over one state: no statement between them changes it, so every row holds in one order
exactly when it holds in the other; only how many errors Silicon prints for a wrong call changes (a failed marked
row ends its path). Messages are unchanged; a forwarder that passes too much gets one `permission`, the leaf's.

**5. Copies** (amends 0063 item 13). In a function of item 2, `array_copy_stmt`'s `rd` takes the least over
`[0, N)` of the source member's block for `v_T` and `d_T` (the statement directly before `rd`'s binding) where it
takes slot 0's. Every copy form with a first-slot `rd` by T-C.

**6. Loops and read-only blocks (session 2; amends 0060 item 11, the loop places of 0064 and 0065).** In a
function of item 2: a parameter's **read** range place takes a snapshot `kr_<place> := (n > 0) ? min(amt_k, (the
least per leaf and field) / M) : amt_k`, `M` the number of read range places of the field that may meet this one,
itself included (those `range_row_amount` adds in the sum form: the sum at a slot then stays within what the slot
holds; fail closed either way), bound once before the loop's entry rows after its least statements, with the
entry row `none < kr_<place>` under the entry rows' message; the entry rows, the permission conjuncts and the
back-edge rows take `kr_<place>` where they take `amt_k`. A heap array part's amount takes the least where it takes
slot 0's. Owned places are unchanged. Read-only blocks at calls, copies and loops by T-P. The snapshot is the only
local of the statement's that an invariant names, as `kl_<place>` is today.

**7. The lint (default deny; amends 0067 item 15's reading of invariant 4).** (1) `kw inhale` enters
`scripts/viper_tokens/allowed.txt` **in the commit that emits the first statement**, with (2); the older tag rule
stays, and `test_lint_viper.py` 216 to 220, which asserts that any tagged `inhale` passes, is rewritten. (2)
`lint_least`, run before the first view: every code line that holds `inhale` or `assume` is refused unless it is
the **last** line of a least statement; a least statement is exactly item 1's lines, contiguous, in the body of a
method of a C function (T-L fixes the name grammar: lemmas, C++ members), never in a `__wf`, trusted, prelude or
`fnptr_call_` method, a landing or a kept-walk step; its bound is the marked row of the same leaf and field that
follows in the same call (or copy, or loop entry), whatever that row's amount and whether or not it stands inside
`if (g) { }`, with `acc(R.f, A)` read as `(lm <= perm(R.f))`, its witness the same bounds and receiver over the
witness locals, its guard `(C > 0)` over that row's count, its reason the fixed text; each `lm__<n>`, `lw…__<n>`
stands in its `var` line and its `inhale` only, `lm__<n>` also in exactly one binding, the next one (a sibling
leaf's or field's statements between; the amount, or a literal holder's dividend that `_cap_local_ok` admits);
never in an invariant, a contract, a label's `old` or another method. (3) The amount grammar admits `lm__<n>` exactly where it requires the first slot's
`perm`, only for a base and field whose statement (2) accepted; the rule then hands the later rules a **view**
(the statement blanked, the first-slot text put back, as `lint_held_lends` does), so every other rule reads the
base text. (4) Order D: `lint_offset_calls` and `call_mutants` read an owned atom's group from its first marked
row; for an offset call the old order is refused. (5) `array_copy_call_problem` admits item 5's form the same way.

**8. Categories and messages:** none new, none changed.

**Step 0 tables** (an outcome outside a table is a stop).

**T-A (il-analyst; 45 min, read only).** In `call_atoms` and `array_copy_stmt`: every place a first slot stands
for a range; every context `call_atoms` runs in (plain statement, loop body, kept-walk step, dispatcher, `pure`,
ghost code); how one item's statements are placed (`bind` 19522; the "smaller set" placement 22596 to 22615) and
that a statement's lines cannot be separated; an existing pass over a function's calls for item 2, or where a new
one runs before the first call is lowered; every self-test case whose rows order D moves (`fail_only` with two
rows or a pinned index: `selftest_cases30`, `36`, `37`, `38`, `43`); **every self-test case with a keeping callee**
(a `requires` read atom with no partner), with what it expects today.

| Outcome | What is built |
|---|---|
| the statement is one lowered statement in the item of the next binding (the amount's, or a literal holder's dividend's); a pass over calls exists or is a pure walk | items 1 to 5 as written |
| `call_atoms` runs in a context §2 does not name | that context keeps the first slot; listed in the record; the lint refuses the statement there |
| a self-test case would change category or C line outside §2's lists | stop: listed for the owner, before code |
| the statement cannot stand directly before that binding | stop |

**T-K (il-analyst with edg-backend; before code).** The predicate of item 2 over `FnAtoms`, and
`S/tools/keepers.py`, which lists from the baseline's Viper the methods that call a method whose contract keeps a
share (V-A's expected list). **Outcome:** V-A's files are a subset of the listed ones, else the predicate or the
tool is corrected; a predicate that marks more than 200 programs is a question to `counsel`, not a stop.

**T-S (test-mutator with the il-analyst; before Part A's code, 90 min).** For each shape of §2's second row: a C
program after the planning's `min/` pattern (a `requires` that makes the range non-empty, a keeping call on an
element that is not the first, then the lend), its emitted Viper on the frozen base, the statement set in by a copy
of `tools/minform.py` extended to that receiver, Silicon on both, then with item 1's smoke probe, then its witness check.

| Outcome | What is built |
|---|---|
| the base reports `permission` at the call; the edited text verifies; the smoke probe is reported; the witness check verifies | the shape is built; the files are the lowering's target and the lint's first fixtures |
| the witness check does not verify | `counsel` (Silicon's incompleteness, or a wrong bound?); the shape is not built until it is explained |
| the base verifies already | no change for that shape; a positive test only |
| Silicon refuses the form, or takes more than §5 allows | the shape keeps the first slot; its program is a pin, `m8.md` |
| the edited text verifies **and** the smoke probe is not reported | **stop: unsound** (the owner at once) |

**T-C (il-analyst; 20 min).** The copy forms with a first-slot `rd` (`array_copy_stmt`; arrays of structures,
rows): each spiked as T-S's, built or pinned by T-S's table.

**T-U (edg-backend; before code).** `S/tools/unleast.py` (removes each statement and puts `perm(F.f)` back for
every occurrence of its `lm`, `F` being the receiver at the range's lower bound and 0 for the inner binders, for a
copy the bound first slot itself; restores the map's Viper line column) and `S/tools/unorderd.py` (moves an owned atom's marked rows back
behind its amount rows; restores the map's order), each with a test, each refusing any text it does not account
for; in a self-test file they renumber the header's `@ L<n>`. The models: the planning's `minform.py`, `orderd.py`.

| Outcome | What happens |
|---|---|
| every changed file gives its base text; every other file is identical | V-A and V-D are proved |
| a changed file whose inverse is not its base text | a finding for the il-analyst: fixed, or a stop |

**T-L (lint-owner; 45 min read only, then on the first regeneration).** Each rule the lint survey names, read
against the tree; then a battery on the new text (`S/tools/lint_battery.py`): the guard dropped; `<=` made `<` or
`>=`; `==` made `<=`; bound and witness over two ranges, two bases or two fields; a witness bound dropped; the
conjunction split in two inhales; the `var` lines moved to the top, doubled or dropped; an `lm` assigned, named
twice, named in an invariant or in another call's amount; a statement between the least statement and its amount;
the statement in a `__wf` method, a dispatcher, a landing; `inhale false`, `inhale acc(…)`, `assume false`, each
with the tag; a tagged inhale with another reason; an owned marked row left behind the shape row at an offset call.

| Outcome | What is built |
|---|---|
| the base lint refuses a new line | the rule that refused reads the view, or admits exactly the new form |
| a mutant lints clean and Silicon accepts it with a path cut (a must-fail test verifies, or its smoke probe is unreported) | **blocking:** a rule, or a stop |
| a mutant lints clean and is sound text (expected: the `var` lines at the top of the same braces, which is the same program to Silicon) | no rule; listed |

## 4. The sessions

**Session 1** (hours from the start): Step 0 by 1.5; Commit R by 2.5; Part A's snapshot by 4.5; Audits A and L back
by 7; **Commit 1 by 7.5**; **Commit 2 by 9.5**; Part C only if Commit 2 landed by hour 8, else it opens session 2.
The full check and the close run past the ten-hour mark by plan. Never start a part after a compaction.

**Step 0.** *edg-backend:* submodules with `--reference`, `scripts/bootstrap.sh`, `S/tools/`, the frozen base
(README last), the baseline in `S/base/` (the self-test and its lint, `regen_vpr.py`, the corpus lint,
`rejections.py` with raw texts), T-U, T-K's tool, the trial merge. *il-analyst:* T-A, T-K, T-C.
*lint-owner:* T-L's reading. *test-mutator:* T-S; the new tests pre-registered, each run once on the frozen base;
394's pin and twin; the two "until session 2" pins.

**Commit R** (documents; the advisor's read first). Record 0081 from §3 with the tables' results; dated pointer
lines in 0060 (items 6, 8, 11, 16 and its "Listed limit"), 0061 (242's row), 0063 (items 8, 13), 0064 (item 7), 0065
(item 8), 0067 (item 15); `CLAUDE.md` invariant 4 is unchanged (the tag is what it asks for).

**Part A (Commit 1): the least at calls.**
- *il-analyst* (the one holder of `lower.cpp`, `lowered.h`, `emit.cpp`), in proved sub-steps (build `-Werror`,
  `scripts/format.sh --check`, self-test 0 problems, regeneration with T-U): (1) `LStmt::Kind::Least` and its
  printer; the two counters; (2) `keeps_share`, `fn_keeps` (item 2); (3) `least_stmt` and its two uses in "4.";
  an internal error if a method would print one `lm__<n>` twice. *il-analyst-T* (a second instance, after a
  30-minute interface note): `src/viper/selftest_cases108.inc` with its lines in `selftest.cpp`: about 20 cases
  `least_*` (each shape T-S passed; a guarded atom; two atoms that meet; a call in a loop body and in both arms of
  an `if`; no keeping call: today's text; a dispatcher; a literal lend; a function that holds a literal, whose
  statement stands before the dividend), each verifying case with a **smoke twin** (item 1's probe: reported);
  §2's four self-test flips of Part A.
- *lint-owner:* item 7 (1) to (3) with `scripts/test_lint_viper.py` and `scripts/test_viper_tokens.py` (its pins
  at 181, 186, 312, 335, 607, 614, 758), `lint_mutate.py` classes for T-L's blocking mutants, T-L's battery.
- *test-mutator:* F1 to F3; positives `tests/memory/range_least_*.c`, one per built shape, plus: a keeping call in
  one branch only; two keeping calls; the keeping callee reached through a function pointer; the lend in a loop
  body whose loop holds no place of the range. Twins, each at its own row: an element given away whole before the
  lend (`permission` at the call; F1's new twin is one); **a false `CERASTES_CHECK` after the lend, per shape,
  under a `requires` that makes the range non-empty** (`check`: the path is not cut); a callee that writes through
  the lent range; a slot kept twice and the range then written (`permission` at the write). Both modes.
- *edg-backend:* `internal/encoding.md`; the floors; the proofs. *The orchestrator:* the Memory page's paragraph.
- **Proofs before the cut** (one assembled tree): T-U exact for V-A, T-K's subset; the rejection corpus identical
  in tag, line and raw text; the self-test (changed cases = §2's four, the new, and those T-A lists whose text
  alone changes), the new and changed cases through Silicon; both lint commands, 0 refused;
  the lint's three test scripts; **the Silicon set: every program of V-A on both binaries** (each at its
  `expect:` line; §5), and **the smoke sweep**: item 1's probe set after every least statement of every program of
  V-A and of the new tests, each reported, an unreported one examined before the cut; the new tests once; `run_tests.py --check-headers`;
  `scripts/build_docs.sh`, `check_doc_examples.py`; the trial merge.
- **Audit A (Fable, `xhigh`, 120 min; the session's one Fable audit):** a state in which the statement has no
  model, for every built shape (an empty or negative count, a null or dangling base, an offset, inner binders, a
  guarded atom's false guard); a second constraint on an `lm` (a loop body, a `goto`, two arms, a duplicated row);
  a statement whose lines are separated; the amount read where a later call changed the state; a wrong program
  that verifies because a row after the statement is skipped; `emit.cpp`'s single writer; the trigger of item 2
  (only completeness may rest on it); C++ mode. **Audit L (Opus, 60 min; the lint's diff, the base lint as oracle):**
  any tagged `inhale` or `assume` the lint and the token table accept that is not item 1's; the view; T-L's survivors.
- **Commit 1. Split point.** Its mutation lane (`viper_mutate.py` on the new must-fail tests, own `--vpr-dir`) in
  the background; twins it yields are Commit 1m.

**Part D (Commit 2): order D.** *il-analyst:* the owned marked rows written in "1." before the shape row (the
`if (g)` form kept), dropped from "4b."; the self-test cases of §2's list re-indexed, three new `orderd_*` cases.
*lint-owner:* item 7 (4), with a class "a marked row behind the shape row at an offset call". *test-mutator:* F4 to
F7 (the duplicate `expect:` line goes, the `Pins:` text says why); one new forwarder over structures at an offset;
the headers that say "the shape row fails" for an owned range corrected (comments only). **Proofs:** T-U
(`unorderd.py`) exact for V-D; the rejection corpus identical in tag and line; **the Silicon set: the must-fail
programs of V-D whose error stands at a call line, on both binaries, and every tenth of the rest**; §5.
**Audit D (Opus, 45 min):** a row that reads state a moved row's failure would have ended; a guarded atom; an atom
beside a second atom's separation row (F7's shape); `unorderd.py`. **Commit 2. Split point.**

**Part C (Commit 3): copies.** *il-analyst:* item 5 in `array_copy_stmt` by T-C. *lint-owner:* item 7 (5).
*test-mutator:* `tests/memory/struct_array_copy_after_keep.c` (the planning's `copy/`) and T-C's shapes, each with a
false-`CERASTES_CHECK` twin and an element-given-away twin. Proofs as Part A's. **Audit C (Opus, 45 min).** **Commit 3.**

**The full check and the close** (session 1). Merge M if `main` moved. **One joint check is proposed first** to a
session that closes the same day (the owner's rule of 2026-12-24); else `CERASTES_LONG=1 scripts/check.sh` once on
clang4. Red: one targeted fix (a 30-minute re-read if it touches `src/`) and one more run; red only on time limits
under load: those files alone, said plainly; still red: the owner. Then by `.claude/agents/orchestrator.md`,
"Closing the session": "As built" under record 0081; `plan.md` (sessions used against 2); `internal/notes/m8.md`
(§2's "Not built"); `internal/questions.md` (from 1916); `internal/status.md`; `internal/handoff.md` (`main`'s text
as merged, this row's passages, session 2's start, the owner's `git -C /home/matt/Documents/cerastes/cerastes merge
--ff-only m4.5e1f`); V-A's and V-D's lists in `internal/pending/m4.5e1f/s1/` for the sessions that merge `main`;
the cleanup on all three machines.

**Session 2** (after S15's close is in `main`; `S = build/m4.5e1f/s2`): Merge M; the baseline; Part C if owed;
**T-P** (il-analyst and lint-owner, 60 min, read only: `loop()`'s places and `range_row_amount` as they stand
then, the heap array parts, S15's shares of read-only blocks at calls, copies and loops, the `ro_*` rules; then the
planning's `loop/` spike redone on the new base and one spike per read-only form, by T-S's table). **Part P
(Commit 4): loops** (item 6; the "until session 2" loop pin and §2's six self-test cases flip; a pin for a keeping call inside the body;
positives for a `while`, a `for`, two places that meet, a heap array part; twins as Part A's). **Part Q (Commit 5):
read-only blocks** (the `const` pin flips or stays by T-P). **Audit P (Fable, 120 min):** an invariant that names a
least local; a snapshot stale at the back edge; a place held above what the function holds; values kept under a
smaller share. **Audit PL, Audit Q (Opus).** The full check as session 1's; the row's close (the row leaves
`plan.md`'s scope table for `internal/notes/done.md`; M4.8's need is met).

**Split points:** after each commit. A part not reached moves to the next session of this plan. At four sessions
the next step is a question to the owner (twice the plan).

## 5. The time rule (fixed before the numbers)

For each program of V-A, V-D's Silicon set and the new tests: Silicon's time on the new binary and on the base,
back to back on one machine with the same jobs. **Accepted:** new ≤ 1.5 × base + 10 s. Over the rule: twice more
on each side, the minima compared. Still over: a shape keeps the first slot (T-S's third row); for order D, stop and ask.

## 6. Ensemble

The orchestrator (Opus `xhigh`: record 0081, the page, each briefing at spawn, every commit, Merge M,
`S/orchestrator-state.md`); the soundness-auditor (a fresh instance per round; Fable for Audit A and Audit P,
`model: opus` for the others and every re-read); the `advisor` once (Commit R); `counsel` for the checkpoints and,
called by them, for the Sonnet agents (three calls a part each). Sonnet agents with disjoint files:
- **il-analyst:** `src/vir/lower.cpp`, `src/vir/lowered.h`, `src/viper/emit.cpp`; T-A, T-K, T-C. Replaced from its
  state file at about 350k tokens. **il-analyst-T:** every `src/viper/selftest_cases*.inc` (the new `108`; §2's
  flips in `30` and `37`; Part D's re-indexing in `30`, `36`, `37`, `38`, `43`), `selftest.cpp`'s two lines.
- **edg-backend:** the build, the baseline, the frozen binaries per proof, `S/tools/`, T-U, the proofs, the trial
  merge, `scripts/check.sh`'s floors, `internal/encoding.md`, the lanes and the full check. A change to
  `src/backend` or `src/driver` that seems needed is a stop.
- **test-mutator:** `tests/`, the flips, T-S, the Silicon sets and the smoke sweep, the count pins of
  `scripts/test_run_tests.py`, the mutation lane.
- **lint-owner** (a test-mutator instance): `scripts/lint_viper.py`, `scripts/lint_mutate.py`,
  `scripts/viper_tokens/`, their tests, `scripts/testdata/`, `S/tools/lint_battery.py`.

Shares of the 6 local runs: test-mutator 3, edg-backend 1, the il-analysts and the lint-owner 1, an auditor 1 for
its time box; the Silicon sets on the old computer. One `run_tests.py` runner at a time. Agents hand back at most 40
lines with the path of the full report (`S/<role>-report-<k>.md`), keep a state file, use absolute paths, write
scratch only under their own directory, and stop every process they start. Every lint rule is briefed as positive
identification. Auditors get the snapshot's audit worktree, `spikes.md` and the surveys.

## 7. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline (self-test and its lint, `regen_vpr.py`, the corpus lint, `rejections.py`) | Step 0; after Merge M | recorded |
| T-S's and T-C's spikes (two Silicon runs a shape, and its smoke run) | Step 0 | by the tables |
| the new tests on the frozen base | Step 0 | each positive `permission` at its call, copy or loop |
| each sub-step's build, self-test and regeneration with T-U (no Silicon) | Parts A, D, C | only V-A, V-D change |
| the new and changed self-test cases through Silicon | before each commit | each at its expectation, §2's flips as listed |
| the Silicon sets and the smoke sweep of §4 | before Commits 1, 2, 3 | as written; §5 |
| the lint's three test scripts and T-L's battery | before each commit that changes the lint | pass; each mutant by T-L |
| the new and changed tests through `run_tests.py`, once each | on a build no queued fix replaces | as written |
| an auditor's probes, in its time box and share | each audit | reported |
| `viper_mutate.py` on the new must-fail tests | after Commit 1, in the background | each new row killed |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc` | before a commit that changes a page | clean |
| `CERASTES_LONG=1 scripts/check.sh` (or the joint check) | once a session, after the last code change | green |

No other run.

## 8. Questions, stop rules, acceptance, verification

Settled before the session: 1900 to 1915 (Context). A question goes to `counsel` first; one that blocks a commit or
a part goes to the owner at once by the handoff's §4 (a push notification, the question in text, the 15-minute
timer; never the question dialog). **Stop and ask:** an outcome outside a table of §3; an `expect:` line, golden or
self-test expectation outside §2's flips; a Viper or map change T-U does not prove; **a wrong program that
verifies, or a smoke probe that is not reported** (the owner at once); a second writer of `inhale`, any `assume`,
an axiom, a domain or a trusted row; a least local in an invariant or a contract in session 1; a need to edit
`loop()`, an `ro_*` rule or RO lowering in session 1, or `src/backend`, `src/driver`, the fork or vlibc in either; a
trial-merge conflict inside a function body; anything of another session's; a program over §5's rule under order D.
A finding that fails closed and is still open after three rounds is pinned with a home and committed.

**Acceptance.** *Session 1:* Commit R with the advisor's read. **Commit 1:** F1 and F2 verify in both modes, F3
reports `lifetime @ L30`, the four self-test cases flip as §2 says; every built shape has a positive, a false-check twin and an element-given-away twin;
V-A exact by T-U, each program at its `expect:` line and inside §5; every smoke probe reported; the lint refuses
every tagged `inhale` and `assume` that is not item 1's and admits the corpus; Audits A and L passed. **Commit 2:**
F4 to F7 at one error each; V-D exact; the Silicon set at its `expect:` lines; Audit D passed. **Commit 3** (or
owed to session 2): the copy verifies after a keeping call; Audit C passed. 394 and the session-2 forms pinned;
the page's paragraph rewritten; the full check green, or joined and named as owed. *Session 2:* the loop and the
`const` pins flipped or pinned by T-P, the six self-test cases as §2 says; Audits P, PL and Q passed; the full check; the row closed.

**Verification, end to end:** `build/cerastes verify tests/memory/range_call_reads_after_keep.c --keep-vpr`
verifies in both modes and the kept Viper shows `var lm__0: Perm` and one tagged `inhale` before the amount of the
call to `peek`; `build/cerastes verify tests/memory/negative/range_struct_forward_one_more.c` prints one
`permission`; `python3 scripts/run_tests.py tests/memory/range_least_*.c tests/memory/negative/range_least_*.c`
passes; `S/tools/unleast.py` and `unorderd.py` over the regeneration give the base text for V-A and V-D and no
other difference; `python3 scripts/lint_viper.py` refuses a file with `inhale false // cerastes:inhale-ok x`;
`CERASTES_LONG=1 scripts/check.sh` ends "all green".

## 9. What the planning session left (documents only, nothing pushed)

One commit on the branch `m4.5e1f` (worktree `.claude/worktrees/m4.5e1f`), **not on `main`**:
- this plan;
- `internal/pending/m4.5e1f/planning/`: `spikes.md`, the spikes' programs, edited Viper, outputs and `tools/`, the
  three surveys and `cold-read.md` (both reads);
- `internal/questions.md`, "The planning of M4.5e1f" (1900 to 1915), at the file's end;
- `internal/notes/m4.5e1f.md` cut to a pointer at this plan (its notes are superseded: removed, not kept twice);
- `plan.md`: the row's scope line (planned, 2 (3), record 0081);
- `internal/handoff.md`: one paragraph in §3, "M4.5e1f Range call rows" (the start, the numbers 1900 to 1949,
  record 0081, S18's open question on this row answered); it is this row's only passage in that file;
- `internal/status.md`: the planning's entry, first.
**Until the branch is in `main`, `main`'s handoff does not name this row, its numbers or its record:** the
orchestrator's close brings them in. Nothing of `m5b`, `s15`, `s18`, the main checkout or their worktrees was
touched; no file of `src/`, `tests/` or `scripts/` changed.
