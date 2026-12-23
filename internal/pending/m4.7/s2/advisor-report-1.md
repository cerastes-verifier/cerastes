# Advisor report 1 (M4.7 session 2): two questions before Audit A

**Verdict: both settled, 0 the owner's.** Q1: (a), fail closed, with conditions the brief does not state (1, 2 and 6 below). Q2: (a), under gates read at the split point.

## Q1. Item 8's first two bullets: Commit 1 or Commit 2

- **Soundness first:** (a) fails closed. (b) is unsound: a committed state that verifies a wrong program it refused before, plus a lint exception on the rule that guards assumed `ensures`. (c) fails closed, by a refusal no record states.
- **Ruling: settled, (a).** For `internal/questions.md`: "Record 0076 item 8's first two bullets (the escaped functions; their `static` locals' atoms on `fnptr_ext_<k>`, the dispatcher and every caller through K) are built in Part A (Commit 1), not Part X. Without them Commit 1 verifies S62 (a)'s `a_target`, and items 5 and 7 cannot both hold. Part X keeps bullets 3 and 4 (717's half; a function pointer in a declared-only signature) and Audit X. A deviation from the plan's §4, no change of the record. Fail closed."
- **Why:**
  - `internal/pending/m4.7/s1/il-analyst-s62-report-1.md:24-26`: `a_target` verifies without the atom and fails at the `check` only with it.
  - The record needs it in Part A by its own text: item 7 gives the dispatcher its implementers' atoms (0076:152), item 5 makes the trusted method's contract the dispatcher's clause for clause (0076:126-128). The plan's split (§4, lines 425-427) cannot satisfy both, and the record wins over the plan (0076:6-7).
  - The mechanism is there and only half filled: `encode.cpp:11323-11325`, `:19064`, `:19109`; `complete_fn_types` fills `fn_rows_[k.call]` with the implementers only (`:26392-26396`), nothing for `k.ext`, no `atom_edges_`.
  - Not a stop: §9's rule is "a wrong program that verifies and has no fix inside the item"; the fix is inside item 8. A choice between fail-closed alternatives is the advisor's (`internal/questions.md:35-37`).
  - No existing program's Viper changes: the two bullets touch only a unit that has a K (question 719, `internal/questions.md:3223`).
- **Conditions:**
  1. **The whole rule, not the lint's shortcut.** `build/m4.7/s2/il-analyst-state.md:3-4` has the pending step as "encoder adds `fn_rows_[k.ext]`". If that row holds the implementers only, the lint goes green (the two contracts are equal) and `a_target` still verifies: its `g` is exported and converted nowhere. Build the escaped set ((a) every function with a number, (b) every function with a verified body, `main` apart, unless the reader positively identifies internal linkage); `fn_rows_` of both `k.ext` and `k.call` hold it; `atom_edges_` goes from every caller in `fn_callers_` to every escaped function with a body.
  2. **`check.cpp`:** the refusal of implicit atoms on the trusted method becomes equality with the dispatcher's, not a dropped rule; self-test rejection cases for a missing atom and for an extra one (`fnptr_rej_implicit_on_ext` is new, no golden of an existing case moves).
  3. **Tests in Commit 1** (invariant 2), each `expect:` line written from the rule before the first run: the advisor's program with `g` exported and never converted (`check` fails) and its `static` twin (verifies); the local's owner reached through an exported caller (the "whole set" clause); a caller through K that is not the owner, in such a unit (verifies only if callers carry the atoms); `p(x) + g(y)` (`unsequenced`) with its twin. Before the run the test-mutator lists by rule which written tests have an exported or converted function with a `static` local (ten `fnptr_*` files hold one); a correction is question 160's and is listed. S62's two `_unframed` fixtures stay labelled controls, or out (handoff §3).
  4. **Proof:** `vprdiff` against the base shows the Flips' files only. Any other existing file is a stop (§9): the rule would have reached a unit without a function pointer.
  5. **Audit A** takes from Audit X (with `advisor-read.md`): a function the escaped rule misses (linkage, C++ linkage, one reached only through an escaped function); the atoms are a set and equal on the two methods; the fences of condition 6, each attacked with a program. Its time box takes about 30 of Audit X's 60 minutes.
  6. **The fences.** Commit 1's soundness rests, with (a) too, on what Part A still refuses: a function pointer in the signature of a function without a body, in a global, a member, a result, behind `K **` or an address-taken local, and in a function type's own parameters. Each needs a pin in Commit 1. I found none for the first among `tests/memory/**/fnptr_*` (F2 retires `reject_function_pointer.c`, whose function had a body).
  7. **Texts:** `internal/encoding.md:2653` ("Part X adds to both"), the comments at `encode.cpp:11323` and `:19108`, the handoff's Part X list, the status entry's deviations.
  8. **What Commit 1 may claim:** "item 8's first two bullets". 717's hole (a declared-only function that calls back by name) stays open until Commit 2, in a unit with function pointers too (handoff §5).
- **The alternative:** (c) needs a record amendment first (invariant 6), flips the row's own positives and is removed again by Part X. (b) would be the owner's, and I would not put it to him: the lint rule could not hold at Commit 1 without an exception.
- **Agrees with the caller's recommendation:** yes. Missed: conditions 1, 2 and 6.
- Note: the page sentence on `static` locals across a call through a pointer is Part D's by the plan (§2 item 18); nothing is owed at Commit 1 beyond the not-supported list.

## Q2. After Commit 1, on to Part X in this session

- **Soundness first:** no soundness content.
- **Ruling: settled, (a), decided at the split point by these gates and logged there.**
  1. Commit 1 has landed (Audit A passed, its checkpoint call made) by about hour 6. If `main` then holds session 10's close, Merge M comes first (§0) and the hour is read after it.
  2. No compaction of the orchestrator's context (`plan.md:475-476`; `.claude/agents/orchestrator.md:157-159`).
  3. Before Part X's code: the list by rule of the existing programs whose Viper changes (0076 item 8, third bullet), cut from this session's baseline. An `expect:` line among them goes to the owner at once, with no timer default, and Commit 2 waits for him.
  4. Fresh briefings from the state files; a fresh auditor for Audit X; the advisor checkpoint before Commit 2.
  5. **The way back, fixed before the start:** if Commit 2 cannot land (the owner's answer missing, an Audit X blocker without a fix, Audit X not passed by about hour 10), close on Commit 1. Part X's work goes to a patch under `internal/pending/m4.7/s2/`, and the tree is back at Commit 1 before the full check, so the check is of a committed state. Never Commit 2 without Audit X.
  6. One full check, after the last code change. The fork lane's end and Part E stay session 3's. The status entry lists the deviation from §10 ("Session 2: Commit 1") and counts sessions against "9, likely 11".
- **Why:** the protocol stops a session "at the first split point after about 10 hours" or after a compaction (`plan.md:475`), not at the first split point; §0's "a part not started by hour 10 opens the next session" assumes a part may start before it. A split point under the plan's rules is the advisor's (`internal/questions.md:36-37`). Session 1's ruling to close rested on three facts that do not hold here: §3 reserved Part A in words ("Part A is session 2's"), the full check was already running, and 722 was unanswered. §4 has no such sentence, no check has started, 717 is answered. With Q1 (a) the mechanism of Part X is built and warm.
- **The alternative:** (b) close at Commit 1: one more session start (the reading, a baseline, a full check) and 717's wrong verification stands a session longer. It is the answer whenever a gate fails.
- **Agrees with the caller's recommendation:** yes. Missed: gates 3 and 5, and Merge M's place.

## Checked
- Read: the brief; the state log; the state files of lint-owner, il-analyst and edg-backend; record 0076's header and items 1 to 9; the plan's Context, §0, §1 (Flips), §3, §4, §7 to §10; handoff §1 to §5, §7, §8; `internal/questions.md:31-43` and `:3203-3250`; session 1's advisor reports 1 and 2; S62's report 1; `internal/il-inventory.md:9872`; `encode.cpp:11323-11325`, `:19036-19179`, `:26274-26461`; `internal/encoding.md:2645-2663`; `scripts/lint_viper.py:390-392` (the lint already exempts the read-only groups, as item 8's fifth bullet needs); `plan.md:474-476`; `orchestrator.md:64-73`, `:151-159`; the names of the `fnptr_*` tests; the Verifying page's diff and `drafts/pages-a.md`.
- Unverified, from the brief: that a member, a global and a result are refused in Part A (I read `encoding.md`'s sentence and the type readers' call sites, no run); that (c) flips `fnptr_impl_implicit_atoms*`; the 45 minutes and the 04:30Z estimate; that the first programs run end to end. I read no report of edg-backend or the test-mutator in full.

## Needs
- The test-mutator, by `grep`, no run: the pin's name for each fence of Q1 condition 6, and the list of Q1 condition 3.
- At the checkpoint before Commit 1: the advisor's program and its `static` twin run on the commit's build (in the budget: new tests through `run_tests.py`, once each), and `vprdiff`'s file list.
