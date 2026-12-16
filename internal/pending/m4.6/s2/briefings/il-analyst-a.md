# il-analyst, M4.6 session 2: Part A (`check.cpp`'s twin of record 0075 item 1's exception; self-test cases)

Read first: `build/m4.6/s2/briefings/common.md` (the rules for every agent; session 1's inputs are under
`internal/pending/m4.6/s1/`); the saved briefing of this work `internal/pending/m4.6/s1/briefings/il-analyst-a.md`
(its §1 to §3 stand as written; its paths, report number and build timing are replaced by this file); **record
0075** (`internal/decisions/0075-chars-and-strings.md`: item 1 closely); record 0061 item 3 and question 261
(`internal/decisions/0061-quantifiers.md`, search "261"); the P93 report's finding F1
(`internal/pending/m4.6/s1/edg-backend-report-3.md` §1; minimal pairs in `internal/pending/m4.6/s1/p93/f/min/`).
Record 0075 wins over the plan. **Your files:** `src/vir`, `src/viper` (you are the one holder of `lower.cpp`), the
self-test cases (`src/viper/selftest_cases*.inc`). Scratch under `build/m4.6/s2/il-analyst/`. **Machine share: 1
verifier run.** Role name for report and state files: `il-analyst`.

**Timing.** The edg-backend is cutting the session's baseline now. **Do not build** (nor edit `src/`) until
`build/m4.6/s2/base/bin/README` exists (`test -f`); until then do §1, the premise, from the code and with the
binary `build/cerastes` through the regeneration hook (`--cerastes_verify_selftest=silicon_timeout`, as
`scripts/regen_vpr.py` does). The premise can be shown without a scratch build: a character read under C's
promotion where it is accepted today (a `check`, a one-class `cerastes_forall` over a `char` range, an `int` local
initialized from a `char` element) shows whether the lowering emits a `conversion` row and what term it prints; an
`int` two-class `forall` in a loop invariant shows the shape the exception reuses. **Report the premise first**
(`build/m4.6/s2/il-analyst-report-1.md`, outcome first, file:line for each claim) and hand back if it is false
(STOP: the record's reason does not hold). If it holds, write the report and go on to §2 and §3 without waiting.

The edg-backend changes `encode.cpp`'s `forall_later_class_arithmetic` in parallel: **write into your report the exact
predicate you use (function name, file:line) and the shapes `forall_multi_class` now accepts**, so the orchestrator
can check that both checks accept the same shapes. When your change and your self-test cases are in, build, run the
VIR self-test into `build/m4.6/s2/il-analyst/selftest` (old outputs identical to `build/m4.6/s2/base/selftest`; new
cases listed), and write `build/m4.6/s2/il-analyst-report-2.md`. Then tell the orchestrator: the edg-backend's
proof runs on one build holding both changes.
