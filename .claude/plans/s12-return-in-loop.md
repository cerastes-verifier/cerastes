# S12 A `return` inside a loop: its rows land outside the loop (one session): plan

Planned 2026-12-23 on `main` (`849b4b64`, which holds S16 and M5b's session 1), approved by the owner the same day.

## Context

**The row** (`plan.md`, "The order of what is left", row 5; the owner, 2026-12-08: "A new flat row before M4.8"). A
`return` inside a loop reports `permission` at the `return` when the function's `ensures` hands back something the
loop does not carry: a `requires` block site, a list, the place of a parameter the function assigns. Correct
programs, fail closed. Pinned by `tests/memory/negative/own_list_limit_ordinary_loop_return.c`,
`own_list_limit_loop_return_frame.c` and `loop_reassigned_param_return_no_atom.c`; the Memory page lists the limit.

**The cause** (read in `src/vir/lower.cpp`). `ret()` (22743 to 22815) writes, after the value: the scope exit of
every open block, the `noreturn` row or the result's well-formedness rows, `postconditions()` (25053), then `goto
l_end`. For a `return` inside a loop all of it stands inside the Viper `while` body, which Silicon checks with only
the invariant's state. Decision 0038 item 3 answered that in October by making such a loop carry the automatic
invariant; block sites (0047), lists (0071) and assigned parameters (0040) are not in it.

**The design: the rows move, the loop's state does not grow.** Silicon joins the framed-out state back at every
edge that leaves a loop (`third_party/silicon/src/main/scala/rules/Executor.scala` 96 to 104, `handleOutEdge`); an
edge that leaves several loops is split into one out-edge per loop (`silver/.../cfg/utility/LoopDetector.scala` 296
to 345). The leak row already relies on it (record 0047 item 7: "after the end label"), and so does every `break`.
So the `return` keeps its value in place and jumps to a **landing** after every loop, where its rows stand unchanged.

**What the planning found** (the tree at `849b4b64`; spikes run from the planning session with the owner's word on
the M5b worktree's build, whose `src/vir` and lint are `main`'s, on emitted Viper edited by script; three read-only
surveys; one cold read, which found no way for a wrong program to verify through §2 and whose corrections are in
this text; everything in `internal/pending/s12/planning/`, `spikes.md` first):
- **The pins** (spike 1): each fails on the base as pinned and verifies after the move: an ordinary loop with a
  list, a predicate loop (exhale mode 2), an assigned parameter.
- **The sweep** (spike 2): **113 of 13,086** regenerated programs have a `goto l_end` inside a `while` (57 sources;
  105 at loop depth 1, 8 at depth 2; never two in one method). Moved by script and run: **107 keep their `expect:`
  lines exactly** (category and C line; nine of them true errors whose rows moved), 6 are the three pins in both
  modes. Back to back, no time cost was seen.
- **New shapes** (spike 3): ten correct programs (a block parameter, a structure, a nested loop, `for` with a
  `switch`, `void`, three returns, a heap local, a structure result, aliasing `reads` parameters, an array of
  structures) report `permission` on the base and verify moved, each with `assert false` in its landing reported.
  Wrong twins keep or gain their true error: a leak the false `permission` hides today is reported as `leak`.
  An outward `goto` that leaves a block enclosing its loop verifies today: no sibling false alarm.
- **The lowering survey:** no function on the return path reads loop state (the call's fold on demand reads
  `loop_stack_` at 10846, the return's at 10925 does not), so the rows' text is the same in a landing; they must be
  built while `ret()` runs (they read `fn_.scopes`); `loop_stack_` (37417; pushed 28234, after the `DoOnce` test
  at 28211) is non-empty exactly inside a Viper `while`; a body is lowered once; one site writes `goto l_end`.
- **The lint survey:** no rule restricts label names, so a landing would be an **unread region** without a new
  rule; four rules refuse the new text falsely (literal holders, read-only holders, the scope exits of arrays of
  aggregates, a loop's own node variable); the corpus has no `return` in a loop in a method of the first three
  kinds and no method with two such returns: S12 adds those cases. 37 self-test cases have a `return` in a loop.
- **`m4.7`** (not in `main`) adds one statement after `postconditions` in `ret()` and in the fall-through, and
  changes `lint_viper.py` by about 2,400 lines; `m5b` changes none of the three files.

**Settled with the owner** (2026-12-23; `internal/questions.md`, "The planning of S12", numbers from 1100, clear
of M4.7's 800s and M5b's 1000 to 1049): **1100** the spikes ran at planning; **1101** the landing design, not the
notes' "carry the `ensures` sites"; **1102** three flips, the assigned-parameter pin included (§1); **1103** the one
full check runs on the box at 64 jobs.

**Settled by the planner, for the owner's review** (each fail closed or without soundness content): **1104** the
`return`'s value stays in the loop (a call or a read in it is a statement of the loop for every loop analysis);
**1105** the `return` half of the three carry triggers stays, so that no loop invariant changes (§1); **1106** an
outward `goto` is unchanged; **1107** the label is `l_ret__<k>`, a method with a landing gets one `goto l_end`
before the first, the self-test file is `selftest_cases90.inc`; **1108** the base is `main`; nothing waits for
M4.7 or M5b; **1109** the literal probe's internal error stays M4.8's; **1110** the lint lands first, in a commit
of its own that admits both shapes (the cold read's safer split); **1111** a `return` whose value reads the frame
inside a predicate loop stays reported (§1; S14's).

§2 is the rule text: the orchestrator files it as record 0038's amendment before code (invariant 6); from then on
the record wins over this plan.

## 0. Start

- **The owner's command:** `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s12 && claude --agent
  orchestrator --model opus --effort xhigh`, first message `S12, session 1, from Step 0
  (.claude/plans/s12-return-in-loop.md)`.
- **Worktree** `.claude/worktrees/s12`, branch `s12`, made by the planning from its commit on `main`; no submodules
  and no build yet. Session directory `S = build/s12/s1`; builds under `flock build/s12/build.lock cmake --build
  build/cmake -j 12`; `regen_vpr.py -j 4`.
- **Other sessions are live** (M4.7 in `.claude/worktrees/m4.7` with `m4.7-fork`; M5b in `.claude/worktrees/m5b`
  with its fork worktrees and the box lane `~/cerastes-m5b/`). Nothing of theirs is touched. **Never `cd` into a
  worktree or into `.claude/worktrees`** (the session moves there): `git -C`, absolute paths, `git show
  <branch>:<path>`. **The session tools under `internal/pending/s16/tools/` (the freeze, snapshot, cut, side-build
  and box scripts, `mapcmp.py`, `rejtextcmp.py`, `lint_battery.py`) name S16's worktree: never run them;
  edg-backend copies them to `S/tools/` with this worktree's paths.** The planning's spike tools
  (`internal/pending/s12/planning/tools/`) name a scratchpad and the M5b build: models only.
  - **The machine limit is the machine's** (handoff §4: 20 verifier runs, 10 heavy, 58 GB). While another
    orchestrator is live (a `claude … --agent orchestrator` process whose `/proc/<pid>/cwd` is not this
    worktree): at most **6** runs of ours and never more than 20 minus `pgrep -c java`, each batch after `free -g`
    shows 12 GB available and inside a memory-limited slice (`memrun`, copied from `git show
    m4.7:internal/pending/m4.7/s4/tools/memrun`); no local `check.sh`; no watchdog of ours while one runs (`pgrep
    -f watchdog.sh`), else `internal/pending/m4.6/s3/watchdog.sh`, stopped at the close.
  - **The box** (clang4): our own lane `~/cerastes-s12/base` (a clone from a bundle, `scripts/bootstrap.sh` in our
    container `s12-check`, always `docker run --init --memory <n>g`); `uptime`, `free -g` and `docker ps` first;
    the recipe `internal/pending/m4.6/s11/briefings/full-check.md`. **Nothing of ours starts there while another
    session's full check or an EDG suite runs; our full check waits for theirs.** Answer 1103 covers one full
    check at 64 jobs; a second run at 64 is asked again.
- **Merge M** (a merge, never a rebase; a commit that holds nothing else): **at the start, before the baseline, if
  `main` has moved** (expected: the owner's merge of `m5b`, which holds question 747's fix in
  `src/backend/encode.cpp`, a moved EDG pin and `4a364151`, the two long tests' time limits), and again before
  the full check if it moved since. After a later one: the build, a regeneration that differs from the last only
  by what the merged session's handoff lists, V-1's list cut again, §3's proofs again. **If `m4.7` reaches `main`
  first:** its statement after `postconditions` in `ret()` goes with the rows after the value (into the landing
  in a loop); the fall-through's copy stays before the landings; the lint-owner joins `lint_viper.py`
  (`lint_fnptr_body` pins `goto l_end / assert false / label l_end` for dispatchers, which hold no loop); the
  auditor reads each function body both sides changed (30 minutes).
- **Read at start (about 80 KB):** this plan; `internal/handoff.md` (§4 binds); record 0038 items 3, 4 and 7 and
  "Consequences" (`internal/decisions/0038-loops-and-jumps.md` 73 to 134, 169 to 177, 216 to 238); record 0047
  item 7, "At the function's end" (`0047-*.md` 264 to 270); record 0071 item 8 "Loops", item 14's "As built" and
  the last sentences of "Listed limits" (`0071-*.md` 143 to 149, 204 to 210, 259 to 262);
  `internal/pending/s12/planning/spikes.md`. To the briefings only: `survey-lowering.md`, `survey-lint.md`,
  `survey-records.md`, `cold-read.md` and the spike files beside it;
  `internal/pending/m4.6/s9/briefings/edg-backend-base.md` (the baseline recipe); `tests/README.md` 41 to 131
  and 898 to 943 (headers, twins).
- **Advisor checkpoints:** before Commit R (§2's text with T-A's result); before Commits L and 1; before the close.

## 1. Scope, with each form's consumer

**The consumers:** **(O1)** the owner's row (question Q-4 of M4.5f4 session 3) with answers 1101 and 1102;
**(I8)** invariant 8.

| Form built | Consumer |
|---|---|
| The landing of a `return` inside a loop (§2, item 7a): every loop form that becomes a Viper `while`, at any depth, ordinary and predicate loops, every result type, `noreturn` | O1 |
| The lint's rule for landings and the readers that follow them (§2, item 9a) | O1 (a landing is not an unread region) |
| The Memory page (the limit's bullet becomes what stays, below); `internal/encoding.md`'s paragraphs on returns and jumps | I8 |

**Not built (each with its home):**
- **What a loop carries.** The `return` half of the three triggers (`loop()`'s `frame`, 28700 to 28718;
  `struct_local_framed_in`, 5338 to 5360; `loop_carries_groups`, 13632 to 13652) is redundant for the rows and
  **stays**: no loop invariant changes in S12. Their outward-`goto` half is needed. Removing the `return` half is
  a question of speed only: a line in `internal/notes/m8.md`.
- **A read in the `return`'s own expression of what the loop does not carry** (1104, 1111): through a parameter
  the function assigns (decision 0040's documented limit, which a written atom mends: the Memory page, about
  2051), and in a predicate loop, which carries its instances and nothing else (`return s->count;` in a list
  loop; the page, about 2736): `permission` at the read, as for any statement there; a local set before the loop
  mends it. The page says so where the limit's bullet stood; a line in `internal/notes/s14.md` (walks).
- **An outward `goto`:** its scope exits stay at the jump (0038 item 7); what they need the loop carries. A false
  alarm a session meets there: `m8.md`.
- **Case splits at a landing** beyond those of the iteration's top (the loop writes `wsplits`, `bsplits_post` and
  `splits` again after itself, 30450 to 30476): no program of the sweep or the probes needs them; one that does
  is §7's stop.
- The internal error of `m4.8.md` 364; walks that keep their structure (S14); deeper folds (S13).

**Flips (pre-approved by answer 1102 and this plan; any other `expect:` line or golden that would change is a
stop).** Each is a `git mv` out of `negative/`, staged in Commit 1; the file becomes `expect: verified` and
`expect: native-ok`, loses its `twin:` line, gets a new "Pins:" text and its own must-fail twins.
- **F1:** `tests/memory/negative/own_list_limit_ordinary_loop_return.c` → `tests/memory/own_list_loop_return_in_ordinary.c`.
- **F2:** `tests/memory/negative/own_list_limit_loop_return_frame.c` → `tests/memory/own_list_loop_return_frame.c`;
  `own_list_loop_return_frame_mended.c` loses its only twin and gets a new one.
- **F3:** `tests/memory/negative/loop_reassigned_param_return_no_atom.c` → `tests/memory/loop_reassigned_param_return_no_atom.c`;
  `loop_reassigned_param_return.c` loses its only twin and gets a new one.
- **V-1 (Viper only):** exactly the programs whose base Viper has a `goto l_end` inside a `while` change (113
  today; the list is cut by rule from the baseline before any code), and the self-test cases of the same rule
  (37 at the planning; **not swept by the planning**). **For each, the inverse transform gives the base text
  byte for byte** (§2, T-U), its map by T-U's renumbering. Every other program's Viper and map, the rejection
  corpus and every golden: byte-identical. No `expect:` line of V-1 changes but F1 to F3, and no self-test case
  changes its expected category, count or C line.

## 2. Record 0038, "Amended by S12": rule text (revised only by the tables below and the audits)

**7a. A `return` inside a loop lands outside it** (amends items 3 and 7; question Q-4, answers 1101 and 1102).
A `return` that stands inside at least one loop lowered as a Viper `while` (`while`, `for`, `do … while`; not
`do { } while (0)`, which is no `while`) is lowered as:
1. **in place, as today:** the rows of its value and the assignment of the result (`res`, or the result's leaves);
2. **then `goto l_ret__<k>`**, k counting the method's such returns from 1 in lowering order;
3. **at the end of the method's body,** after the fall-through's rows (the `missing-return` or `noreturn` row, or a
   `void` function's own end rows): one `goto l_end`; then for each k in order `label l_ret__<k>`, **the rows that
   `ret()` writes today after the value, unchanged in text and in order** (the scope exit of every block open at
   the `return`, innermost first; the `noreturn` row, or the result's well-formedness rows and the rows of
   `postconditions()`), and `goto l_end`; then `label l_end` and the leak rows, as today.

A `return` outside every loop, and a method without such a `return`, are lowered as today, byte for byte. The rows
are built while the `return` is lowered (they read the scopes open there) and keep the `return`'s position: every
error is reported at the `return`, as before.

*Sound because* the rows are only moved, to a state that is the function's state at the `return`. Viper checks a
loop body in the invariant's state; at an edge that leaves the loop the state is the body's state joined with what
was framed out at the loop's entry, which no statement of the loop can have reached (it had no permission to it),
one join per loop left. That is the state a `return` after the loop sees, and the state in which the leak row
after `l_end` and Silicon's own check of the method's postcondition already run (0047 item 7). No row is dropped,
weakened or reordered; no `inhale`, no axiom; the loop's invariants, places, back-edge rows and what it carries
are unchanged. A local the moved rows assign (a row's temporary `t__<n>`, a result `out_<n>`, a list's leak ghost
`exm_L…`) leaves the loop's set of assigned variables; each is assigned on every path before it is read (T-A).

*What it gives back:* a `return` inside a loop of a function whose end rows need what the loop does not carry: a
`requires` block site, a list (0071's deviation D4), the place of a parameter the function assigns (0040), and
whatever a later record adds to a function's end. A wrong program is reported with its own error where the false
`permission` stood before it.

*Unchanged:* what a loop carries (item 3's trigger "the body holds a `return`" stays, now redundant for the rows;
0056 item 11; 0075 item 10); `break`, `continue` and `goto` (item 7: their scope exits stay at the jump); the
value's evaluation (an access in the `return`'s expression is an access inside the loop).

**9a. The lint (default deny; amends item 9 and record 0071 item 14).** In every method of every linted file
(the emitted programs and self-test cases; the hand-written `tests/viper-smoke/memory/` files, 23 of which have
the old shape, are not linted and stay as they are): (1) no `goto l_end` stands inside a `while`; (2) the labels
`l_ret__<k>` are numbered 1 to n, each stands once, at the method's top level, in one region that begins after
one `goto l_end` following the fall-through's rows and ends at `label l_end`; (3) each label has exactly one
`goto`, inside at least one `while`, and the gotos stand in the order of their labels; (4) a landing ends in
`goto l_end` and holds only the statement kinds a `return`'s rows have (T-L's list, from the base text), never a
`while`, a call, a store, an `inhale`, a written `unfold`, a label or another `goto`; (5) the rows of one landing
have the C position of its `return` (as T-A finds it). **Every rule that reads the rows before a `goto l_end`
reads a landing as the tail of its own `return`:** the scope-exit rule of arrays of aggregates judges each
landing by the arrays in scope at its jump; the literal and read-only holders' return rows; a loop's own node
variable may be named in the landings its loop jumps to. **In a method with landings the fall-through ends at the
one `goto l_end` before the first landing:** every rule about the end of the body reads that line in place of
`label l_end`, its `assert false` exemption included; `label l_end` is then reached only from `goto l_end` lines
and needs no rows of its own. **The exception that admitted a `return`'s fold on demand inside an ordinary loop
(`return_tail_reaches_end`) goes,** with (1), in the commit that changes the lowering (§3).

**Step 0 tables** (an outcome outside a table is a stop).

**T-A (il-analyst; 45 minutes, read only, before the code).** For every function `ret()` reaches after the value
(`scope_end` 6009, `scope_exit` and `array_scope_exit` 6199 to 6425, `owners_exit` 5770 with `ending_row` 4666,
the rows at 22772 to 22808, `literal_returns` 25012, `atom_returns` 23295 to about 24290 (**the survey did not
read 23800 to 24080**), `block_returns` 24885, `instance_returns` 10857 with `fold_on_demand`, `getter_frame_rows`
11000, the clause rows 25061 to 25170): (1) any read of state that differs inside a loop (`loop_stack_`,
`cur_loop_` and the members `survey-lowering.md` lists under its question 1); (2) every Viper local it assigns
and each read of it, a local the value's rows assign and the moved rows read included (the same path: sound, and
listed); (3) the `SrcLoc` of each row. Also: every writer of `goto l_end`; that `loop_stack_` is empty at each
function's start; that no pass over the finished tree depends on a row's place (`check_poison` 1072,
`calls_in_lowered` 2592, `emit.cpp`); how `selftest.cpp` (1886 to 1897) writes a case's `// expect: error <cat> @
L<Viper line>`.

| Outcome | What is built |
|---|---|
| no row's text depends on loop state; every assigned local is assigned before each read on every path; one writer of `goto l_end` | 7a as written; the functions and locals in the record |
| a row reads loop state | it is still built while `ret()` runs, so its text is today's: 7a as written; listed in the record, and Audit A reads that row's meaning outside the loop |
| a row whose position is not the `return`'s | 9a (5) reads the positions T-A lists; the record says so |
| a local the moved rows assign is read on a path that does not assign it; a second writer of `goto l_end`; a pass that depends on a row's place | stop |

**T-U (edg-backend; before the code): the inverse transform.** `S/tools/unland.py` with its test (the model, in
the other direction: the planning's `tools/move_ret.py`): from a new `.vpr` and `.map` it removes the `goto l_end`
before the first landing and every landing, puts each landing's rows, re-indented, in place of its `goto
l_ret__<k>` followed by `goto l_end`, and compares the result with the base `.vpr` byte for byte. Through the
same line map it renumbers the `.map`'s first column (the Viper line) and restores the base order, and, in a
self-test file, renumbers each header line `@ L<n>`; any other difference, a header's included, is refused. It
refuses any text it does not fully account for. `S/tools/v_list.py`: V-1's list by rule.

| Outcome | What happens |
|---|---|
| every file of V-1, and every self-test case of the rule, gives its base text; every other file is identical | V-1 is proved |
| a changed file outside the list that gives its base text | listed, not a stop |
| a file whose inverse is not its base text | a finding for the il-analyst: the move is not pure there; fixed, or a stop |
| a self-test case whose expected category, count or C line would have to change | stop: listed for the owner (none is known: the case names show no pinned false alarm) |

**T-L (lint-owner; before its code: 45 minutes read only; then on the first regeneration).** The rules
`survey-lint.md` names (its question 1 and its last table), each read against the tree (`scripts/lint_viper.py`):
`RO_GOTO_TARGET_RE` (20793, used 21203 to 21210); `_lit_return_rows` (20520 to 20565); `ro_body`'s return rows
(21237 to 21275); `lint_scope_exits` (9924 to 10059); `return_tail_reaches_end` and `body_local_of` (8031 to
8061) with their users (6661, 7590, 8122); `lint_jumps` (22774 to 22814), beside whose call the new rule runs;
the statement kinds of a `return`'s rows in the base text (for 9a (4)); the two fixtures and the tests that pin
the old shape (the survey's question 4). Then the base lint (`CERASTES_JOBS=1`) over the new text, and a battery
(`S/tools/lint_battery.py`, from S16's): a landing's label and another's swapped at a jump; a landing without its `goto l_end`; the `goto l_end` before the first
landing dropped; a row dropped from a landing (an exhale, a permission row, the fold); a row left in the loop; a
store, a call, an `inhale`, a `while` set into a landing; a landing nobody jumps to; two jumps to one landing; a
landing inside a loop, or after `label l_end`; `goto l_end` inside a `while` (the old shape); an array's exit
dropped from the landing of a `return` that leaves it; the fall-through's rows dropped before the first `goto
l_end` in a `void` holder and in a `void` function with an array of structures.

| Outcome | What is built |
|---|---|
| the base lint refuses a new line | the rule that refused admits exactly the new form, as positive identification (9a's second half) |
| a landing's own structure | the new rule `lint_return_landings` (9a (1) to (5)), with tests and `lint_mutate.py` classes |
| a mutant lints clean, and no must-fail test verifies with it (Silicon refuses it, or it is sound text) | no rule; listed with what was run |
| a mutant lints clean and a must-fail test verifies with it | blocking: a rule, or a stop if none can be written |
| a rule would have to read a text Silicon does not get (a landing judged only after it is put back in its loop) | not built that way: each rule reads the emitted text; the advisor if no such rule can be written |

## 3. The session

Hours from the start: Step 0 by 1.5; T-A, T-U and T-L's reading by 2; Commit R by 2.5; the lowering's snapshot by
4; the lint's by 4.5; Audit L back by 5.5; **Commit L by 6**; the proofs by 6.5; Audit A back by 7.5; **Commit 1
by 8**; the full check after it (3.5 to 5 hours on the box), the close written while it runs: **the check and the
close run past the ten-hour mark by plan; no part starts after Commit 1.** Never start a part after a compaction.
**The lowering does not land without its lint:** if Commit L has not landed by hour 8, or Commit 1 by hour 10,
the snapshot, the reports and the state log are saved under `internal/pending/s12/s1/` and session 2 (`S12,
session 2, from Part A's proofs`) starts from them. **If the box is not free when Commit 1 lands:** the session
waits up to 2 hours (the mutation lane and the close are done meanwhile), then closes with the full check owed:
the handoff's header and §3 name it as session 2's only step; it does not run here without the owner's word.

**Step 0.** edg-backend: the submodules with `--reference` (the main checkout's), `scripts/bootstrap.sh`; the
tools' copies and `memrun`; the frozen base binaries (`S/frozen/base/`) and the baseline into `S/base/` (the VIR
self-test and its lint, `regen_vpr.py`, the corpus lint, `rejections.py` with the raw outputs); T-U's two tools,
V-1's list and the self-test list. il-analyst: T-A. lint-owner: T-L's reading. test-mutator: the tests
pre-registered (below), each run once on the frozen base for its "before" outcome (each new positive:
`permission` at its `return`; each wrong twin: as the spike's `w1` to `w4`).

**Commit R** (documents only; the advisor reads it first). The orchestrator files §2 as "Amended by S12" under
record 0038 (7a with T-A's functions and locals; 9a), with a dated pointer line in: 0047 item 7 (its reason, "a
`return` inside a loop runs its postcondition rows inside the Viper loop body", is history for the rows);
0071 item 8 "Loops", item 14 "As built" and "Listed limits" (D4); 0073 (Q-4 and "Listed limits"); 0040
"Consequences"; 0056 item 11; 0012 item 9; 0014; 0015; 0032 item 8; 0064 (the lint's scope-exit rule).

**Part A (the lowering; il-analyst, the one holder of `src/vir/lower.cpp`).** In proved sub-steps (each: the build
with `-Werror`, `scripts/format.sh --check`, the self-test with 0 problems, the regeneration with T-U's proof):
1. `struct Fn` (2664 to 2717) gains the landings (label number, rows) and their count; `ret()` builds the rows
   after the value into a landing when `!loop_stack_.empty()` and writes `goto l_ret__<k>` in place; the epilogue
   (34455 to 34481) writes, between the fall-through's rows and `label l_end`, the one `goto l_end` and the
   landings, **before** the method is pushed (so that `check_poison` and `check_cycles` see the rows). The three
   carry triggers and `leave_to` are not touched.
2. `src/viper/selftest_cases90.inc` with its two lines in `selftest.cpp`: about 16 cases `s12_*`, each with text
   checks (`goto l_ret__<k>` inside the `while`; no `goto l_end` inside a `while`; the labels in order after one
   `goto l_end`; the rows' order) and, where it verifies, a vacuity twin: a block site in the frame; depth 2; a
   predicate loop; a `void` function; two returns in one loop and a third in a second loop; `do … while`; `for`
   with a `switch`; `do { } while (0)` inside a loop (a landing) and outside every loop (today's text); a literal
   holder (the model: `lit_loop_return`, `selftest_cases68.inc`); a read-only-global holder; an array of
   structures in scope at one `return` and out of scope at another; a structure result; a `noreturn` function; a
   `return` whose expression is a call. `VIR_CASES_MIN` (`scripts/check.sh` 164) and the count pins of
   `scripts/test_run_tests.py` rise with them (edg-backend and the test-mutator, on the il-analyst's count).

**Part L (the lint; lint-owner; Commit L, then its last step in Commit 1).** First on new-shape texts made from
the base by a copy of the planning's `move_ret.py`, then on the il-analyst's first regeneration.
- **For Commit L (both shapes admitted; no emitted program has a landing yet):** `scripts/lint_viper.py`:
  `lint_return_landings` with 9a (2) to (5); the readers of T-L and the fall-through's end; `RO_GOTO_TARGET_RE`;
  `scripts/test_lint_viper.py` (a class for the new rule; twins for the literal, read-only and scope-exit
  readers); new fixtures (two returns, a literal, a read-only global, an array of structures, a loop's own node);
  `scripts/lint_mutate.py` classes (a swapped landing jump, a dropped label, a dropped `goto l_end`, a statement
  added to a landing) with `scripts/test_lint_mutate.py`. **Its proofs:** both lint commands over the base
  regeneration and the base self-test output give the base's result (0 refused, the same lines read); over the
  new-shape texts 0 refused; the three test scripts; T-L's battery. **Audit L** reads it. **Commit L. Split
  point.**
- **In Commit 1:** 9a (1), and the exception removed with its docstring text (about 44 to 47, 265 to 271, 8073
  to 8075); the two fixtures and the tests of the old shape refreshed (T-L's list). A re-read scoped to that diff
  (30 minutes).
The survey's size: 150 to 200 lines of lint, 350 to 500 of tests.

**Part T (the tests; test-mutator; about 28 files in `tests/memory/`, both modes, each positive with
`native-ok`, each new `expect:` line a prediction corrected after its first run only as question 160 allows, and
listed).** F1 to F3 with the two new twins of the mended tests. Positives `loop_return_frame_*.c`: a block
parameter; a structure with a value clause; a nested loop; `for` with a `switch`; a `void` function; three
returns; a heap local freed at the `return`; a structure result; aliasing `reads` parameters beside a block
site; an array of structures; `do … while`; an owning local freed at the `return`; a held literal and a `const`
array (shapes that verify without the `return` first: not `m4.8.md` 364's); a `return` in `do { } while (0)`
inside a loop. Twins, each failing at its own row (the models: the planning's `spike3/w1` to `w4`): the block
freed before the loop (`permission` at each `return`); a heap local not freed (`leak` at the closing brace: today
hidden); a false `ensures` and a changed value (`postcondition` at the `return`); the second of three returns
wrong (the error at that `return`'s line alone); a nested leak; a wrong structure result; a callee that keeps a
cell of an enclosing block (`lifetime` at the `return`); F1's, F2's and F3's own twins (the header freed before
the loop; a node still held at the `return`: `leak`; for F3 a callee that keeps `*p` **before** the loop, or a
false `ensures`: the loop carries nothing through an assigned parameter, so a call inside it fails by itself).

**The pages.** The orchestrator: in `doc/modules/ROOT/pages/memory.adoc` the limit's bullet (2895 to 2897)
becomes §1's sentence on a read in the `return`'s own expression; the paragraph on a reassigned parameter (about
2051) stays. edg-backend: `internal/encoding.md` (370 to 372, 463 to 466, 2400; pointers at 405, 442 to 457,
2399). The test-mutator: the comments of the three kept tests that name the old limit.

**Proofs before Commit 1's cut** (all on one assembled tree, Commit L in it): T-U over the regeneration and the
self-test output; `rejections.py --base` with `internal/pending/m4.5f5/s4/tools/rejtexts.py` (no difference); the
self-test (0 problems; changed cases = the rule's list and the new), the changed and new cases through Silicon;
both lint commands with this worktree's lint, 0 refused; the lint's three test scripts; **the Silicon set: every
program of V-1 in both modes on both binaries** (each outcome its `expect:` line, F1 to F3 as flipped; §4); the
new tests once; `run_tests.py --check-headers`; `scripts/format.sh --check` (after `git add -N` of the `.inc`);
`scripts/build_docs.sh` and `check_doc_examples.py`.

**Audit A** (the soundness-auditor, fresh; 75 minutes; on the snapshot's audit worktree, with `spikes.md` and
the surveys). 7a's argument against Silicon's source (the out-edge join, an edge that leaves two and three
loops, exhale mode 2); **vacuity:** can a joined state hold more than `write` of something, so that every row
passes? Attacked with programs in which the loop carries part of what the frame keeps (a `reads` parameter's
amount, a range place over part of a block, a list instance beside its holder's site, a held group's share),
each with a false row at the `return` that must be reported. **Wrong programs whose error stood on the in-loop
rows:** something consumed, freed or handed over in this or an earlier iteration; a block allocated in the loop
and dropped; a double hand-back; a cell a callee kept; an owner still holding; a value the loop wrote and the
`ensures` constrains (the landing must know no more than the body did). T-A against the tree (a row that reads
loop state; a local read without its assignment); `do … while`, `for` with a step, a `switch` in a loop, `do {
} while (0)`; a predicate loop; a fall-through that could reach a landing; the `noreturn` order; `unland.py` (an
inverse that accepts a dropped or reordered row); C++ mode. **Audit L** (fresh; 45 minutes; before Commit L; the
lint's diff with the base lint as oracle): the unread region (the lint survey's traps 1 to 9), the readers
changed, the fall-through's end, the battery's survivors; then the re-read of Commit 1's lint step. No lint
change ends a session unread. A fix of either audit: a re-read scoped to its diff, 30 minutes.

**Commit 1** (the lowering, the lint's last step, the self-test, the flips, the tests, the pages; cut, as Commit
L, by the copies of `snap_lane.sh` and `cut_lane.sh`, the assembled tree checked in a detached checkout: handoff
§4). **Split point.** Its mutation lane (`viper_mutate.py` on the new must-fail tests, its own `--vpr-dir`, the
box if over 40 runs) follows in the background; twins it yields are Commit 1m.

**The full check and the close.** Merge M if `main` moved; if `main` still lacks `4a364151`, the test-mutator
sets `// timeout: 1800` in the two long tests of the handoff's §3 (no `expect:` line; a commit of its own);
`CERASTES_LONG=1 scripts/check.sh` once, after the last code change (the box, 64 jobs, answer 1103); red: one
targeted fix (a 30-minute re-read if it touches `src/`) and one more run (asked again if at 64); red only on
Silicon timeouts under the box's load: those files run alone here and the stages not reached on their own, said
plainly; still red: the owner at once. Then, by `.claude/agents/orchestrator.md`, "Closing the session":
- "As built (S12)" under the amendment; the limit texts of 0071 and 0073 marked lifted;
- `internal/notes/m8.md`: the "Listed limit" of 503 to 505 and the line at 545 go, §1's "Not built" lines are
  added; `s14.md` 43 and `s9.md` 260 updated; `internal/notes/s12.md` removed (with its line in
  `internal/notes/README.md`);
- **for the sessions that merge `main`:** `internal/pending/s12/s1/v-list.txt` and `v-selftest.txt` named in the
  handoff's header list; for M4.7's merge: `ret()` and the epilogue (Merge M's note above), `selftest_cases90.inc`
  taken, question numbers 1100 to 1149 taken;
- `internal/questions.md` ("S12 session 1", from 1112), `internal/status.md` (60 lines at most; sessions used
  against 1; the start-up reading measured; every deviation; the cleanup per machine), `plan.md` (row 5 done, its
  scope row to `internal/notes/done.md`, a Done row), `internal/handoff.md`: **main's text as merged, not
  rewritten:** S12 adds its result and its lists, its owner step (`git -C /home/matt/Documents/cerastes/cerastes
  merge --ff-only s12`, then push; if it refuses: Merge M, the proofs on the merged tree, one more full check)
  and its open questions, removes its own planning lines, and stays within 250 lines;
- the cleanup on every machine: the audit worktrees, `refs/tmp/s12-*`, the box lane and container, `memrun`'s
  slices, the watchdog if ours; `S/`'s reports to `internal/pending/s12/s1/`.

## 4. The time rule (fixed before the numbers)

For each program of V-1: its Silicon time on the new binary and on the base, back to back on one machine with the
same jobs. **Accepted:** new ≤ 1.5 × base + 10 s. A program over the rule is run twice more on each side and the
minima compared. Still over: stop and ask (there is no narrower form of 7a).

## 5. Ensemble

The orchestrator (Opus at `xhigh`: the record's text, the Memory page, each briefing at spawn, every commit,
Merge M, the state log `S/orchestrator-state.md`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
round: A, L and each re-read), and four Sonnet agents from the existing definitions:
- **edg-backend:** the build, the baseline, the frozen binaries per proof, `S/tools/` (the copies, `memrun`,
  `unland.py`, `v_list.py`), T-U and the rejection proof, `scripts/check.sh`'s floor, `internal/encoding.md`, the
  box lane and the full check. A change to `src/backend` or `src/driver` that seems needed is a stop.
- **il-analyst:** T-A; `src/vir/lower.cpp`; `selftest_cases90.inc` and its two lines in `selftest.cpp`. One
  instance, replaced from its state file at about 350k tokens.
- **test-mutator:** `tests/`, the flips, the "before" runs, the Silicon set, the count pins of
  `scripts/test_run_tests.py`, the mutation lane.
- **lint-owner** (a test-mutator instance): `scripts/lint_viper.py`, `scripts/lint_mutate.py`, their tests,
  `scripts/testdata/`, `S/tools/lint_battery.py`.

Shares of the 6 runs while another orchestrator is live: test-mutator 3, edg-backend 1, the il-analyst and the
lint-owner 1 between them, an auditor 1 for its time box. Of 20: test-mutator 8, edg-backend 4, il-analyst 3,
lint-owner 2, an auditor 3. One `run_tests.py` runner at a time. Agents never call the advisor, hand back at most
40 lines with the path of the full report (`S/<role>-report-<k>.md`), keep a state file, use absolute paths, and
stop every process they start (a stopped run's whole process group). Every reader and lint rule is briefed as
positive identification.

## 6. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline (self-test and its lint, `regen_vpr.py`, the corpus lint, `rejections.py`) | Step 0; after Merge M | recorded |
| the new tests on the frozen base | Step 0 | each positive `permission` at its `return`; the twins as `w1` to `w4` |
| each sub-step's build, self-test and regeneration with T-U (no Silicon) | Part A | only V-1 changes; every inverse is its base text |
| Commit L's proofs (§3, Part L) | before Commit L | the base's lint result unchanged; the new-shape texts admitted |
| Commit 1's proofs (§3), the Silicon set among them (113 programs, both binaries) | before Commit 1 | as written; §4 |
| the lint's three test scripts (`test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py`) and T-L's battery | before Commits L and 1 | pass; each mutant by T-L |
| the new and changed tests through `run_tests.py`, once each, timed | on a build no queued fix replaces | as written |
| an auditor's probes, on its audit worktree's build, in its time box and share | each audit | reported |
| `viper_mutate.py` on the new must-fail tests | after Commit 1, in the background | each new row killed |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc` | before Commit 1 | clean |
| `CERASTES_LONG=1 scripts/check.sh` | once, after the last code change | green |

No other run.

## 7. Questions, stop rules, acceptance, verification

Settled before the session: 1100 to 1111 (Context). A question goes to the advisor first; one that blocks a
commit or a part goes to the owner at once by the handoff's §4 (a push notification, the question in text, the
15-minute timer; never the question dialog). **Stop and ask:** an outcome outside a table of §2; an `expect:` line
outside F1 to F3, or a golden, that would change (a positive of V-1 that fails at a landing is one); a Viper or
map change that T-U does not prove; a wrong program that verifies; an `inhale`, an axiom, a domain or a trusted
row; a change to what a loop carries, to an invariant or to a back-edge row; a need to edit `src/backend`,
`src/driver`, the fork or vlibc; anything of another session's; a program over §4's rule. A finding that fails
closed and is still open after three rounds is pinned with a home and committed (decision 4 of the re-plan of
2026-12-04).

**Acceptance.** Commit R. **Commit L:** the lint reads a landing by 9a (2) to (5) and its readers, the base
corpus's result unchanged; Audit L passed. **Commit 1:** F1 to F3 verify in both modes with their twins failing
at their own rows; every shape of §3's Part T has a positive and a twin; V-1 exact by T-U, every program of it at
its `expect:` line; the lint refuses the battery's blocking mutants and admits the corpus; the Memory page's
bullet replaced; Audit A and the lint's re-read passed. The mutation lane run. The full check green, or named as
owed by §3's rule. The close, with the lists for other sessions' merges and the owner's fast-forward command. A
second session is a question to the owner the moment it is foreseen (§3's hours 8 and 10).

**Verification, end to end:** `build/cerastes verify tests/memory/own_list_loop_return_in_ordinary.c` verifies in
both modes, and `--keep-vpr` shows `goto l_ret__1` inside the loop and the rows after `label l_ret__1`; the leak
twin reports `leak`; `python3 scripts/run_tests.py` over the new tests passes; `S/tools/unland.py` over the
regeneration gives the base text for V-1 and no other difference; `CERASTES_LONG=1 scripts/check.sh` ends "all
green".

## 8. What the planning session left

One commit on `main` (documents only; nothing pushed), and the branch `s12` with the worktree
`.claude/worktrees/s12` made from it: this plan; `internal/pending/s12/planning/` (`spikes.md`; the spikes'
programs, Viper and logs; `tools/`; the three surveys; `cold-read.md`); `internal/questions.md`, "The planning of
S12" (1100 to 1111); `internal/status.md`, the planning's entry; `plan.md` (row 5 and its scope row);
`internal/notes/s12.md` cut to a pointer; `internal/handoff.md` with S12's start in §2 and §3 (of another
session's lines, only what was verified stale went). Nothing of `m4.7`, `m5b` or their worktrees was touched; no
file of `src/`, `tests/` or `scripts/` changed.
