# Counsel call 1 (half B of M5b "keep what was written", session b1): the function table, and where `__generic` is refused

Session b1, plan `.claude/plans/m5b-keep-written.md` (§4, §7), record `internal/decisions/0084-*.md`; W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written,
S = W/build/m5b-keep-written/b1, state log `S/orchestrator-state.md`. Report to `S/counsel-report-1.md` (you cannot write: write it to a scratch file if you can,
else hand it back whole; I save it). Step 0 (the comparison) is running; no code is written yet.

**Question 1, the function table (no soundness content; does not block).** `S/function-table.md`: what M4.5e3's live tree edits in `src/backend/encode.cpp`. The plan's §4 "Step 0" lists this row's
functions. By my reading they are disjoint: M4.5e3 edits quantifier readers (2020 to 2838, 8930, 25463, 28619 to 29575); this row's nearest are `global_member_of_address_constant` (25673, not edited by us).
S15's session 3 (branch s15, record 0078 item 7; no src change yet) will add readers of elements and members of `const` arrays: `read_array_global_init`, `init_element_value`'s neighbours, `kept_constant` callers.
What I would do: edit as the plan lists; keep `kept_constant(c, at)`'s name, signature and meaning ("false: refused, already noted"), so that a reader S15 adds asks the new rule by itself; tell S15's session today that
`FrontEndsOwn` and `AtCaseLabel` go and that by C1 (e) a member's value taken from a folded list needs every container around it judged. Is anything missing: a function of ours that one of theirs calls with a changed meaning, or the reverse?

**Question 2, `__generic` (fails closed as built; without it a wrong program can verify; blocks Commit 2, not now).** Record 0084 C6 refuses EDG's keyword `__generic` "in the text of verified code, C and C++, with the names of
question 1610". Those names stand in `src/driver/two_readings.cpp`, `is_mode_query` (702) used by `evaluation_mode_findings` (846 on): the annotated reading, after macro expansion, so a paste, a `-D` macro or a system header's macro
hides none. But the plan's stop rule and the head of record 0084 say that no file under `src/driver` changes. Facts: `__generic` is a keyword in C only (F/src/fe_init.c 1005 to 1009, `c99_mode`; F = .claude/worktrees/keep-written-fork); it
leaves no node (re-read M2, S1: `internal/pending/m5b-keep-written/a1/auditor-report-m2.md`); `__genericfx` is off (`FIXED_POINT_ALLOWED=0`, cmake/EdgFrontEnd.cmake 92).
(a) One name more in `is_mode_query` with its message (src/driver, one place, about 3 lines): sees it after expansion; needs the owner's word because of the stop rule. **What I would do: ask him, recommending this.**
(b) A row in `annotation_checks.cpp`'s table of names (about 2047, the builtins of question 1603): in `src/backend`, no stop; but that gate reads the text of the verified files, and does not see a name that a paste or a macro of the
command line (`-DG=__generic`) gives (record 0011 item 7 says so): there a wrong program would still verify, so (b) alone is not enough.
(c) Some other place in `src/backend` that sees tokens after expansion (the preprocessing events, `pp_events.cpp`?): I found none; please look.
Is (a) right, and is there a (c) that I missed? Does the refusal of `__generic` also need the *annotations'* text (contracts), or does the annotated reading cover them?

Answer each: settled, or sent back with the reason. At most 60 lines.
