# il-analyst-Q, briefing 1 (Part B, in a worktree of its own)

Read `$S/briefings/common.md` first, then `survey-order-forall.md` section 2, record 0061 items 1, 6, 7, 9 and 10 (`internal/decisions/0061-quantifiers.md`), and the
entry E7/E22 in `internal/notes/m4.8.md` and `m4.8-triage.md`. Role `il-analyst-Q`.
You write in `$S/q-wt` only (a detached worktree of HEAD: edg-backend's `tools/mkwt.sh q-wt HEAD q` makes it with a build of its own once the
frozen base is ready; until then read). You hold there `src/vir/lower.cpp`'s places of Part B and `src/viper/selftest_cases120.inc`; edg-backend writes in the same worktree
`src/backend/encode.cpp` (`quantified_parameter_bare_and_indexed` 20601 and its use near 21590, `mark_forall_positions` 37932, `forall_site_read` 39038
to 39310) and `src/vir/check.cpp` (8622 to 8680, 9505 to 9532, the mirror of E22's refusal). The result is one patch, applied after Commit 1. il-analyst-C
edits `call_atoms` in the main worktree at the same time: stay out of 22803 to 24573 but for the one place where the call binds the parameters that `fq_base_formals` adds, and say exactly where that is.

**What is built** (plan §3, Part B; nothing else): E7 (i): `fq_base_formals` (17795) also collects the parameters that a `requires` clause applying a `pure`
function with a quantified clause names, and the call binds them. 2200 (i): `cerastes_forall` under `||` and in a `?:` arm of a loop invariant or a `check`, on the left of
`||`, and in a `do … while (0)` invariant, lowered as a contract clause is; no negation is admitted anywhere (a `?:` condition, a `!`, the left
of `==>` stay refused). On the left of `||` the right side no longer stands under the quantifier's guard (22431): that is a stricter row. No edit inside
`loop()`: `split_invariant` leaves a `||` whole; a need to edit `loop()` is a STOP.
**The soundness points Audit Q will read:** every element read under the quantifier is framed under the guard and the path (`permission`, bound, flag rows, in the `check` too);
the right side of `||` is judged also where the quantifier holds; the triggers are a contract clause's; a quantifier in negative position is refused.
Say in your report how each is met, with the emitted Viper of one program per position.

**First hand-back** (design, 30 to 45 minutes, before the bulk of the code): for each of the six pins of §3's "Flips" the base's refusal site, the edit
planned at each function, the Viper you intend (hand-written, run through Silicon once), and one wrong twin that fails. No code lands before record 0086 is filed;
drafting in `$S/q-wt` is allowed from now on. Report `$S/il-analyst-Q-report-1.md`.
