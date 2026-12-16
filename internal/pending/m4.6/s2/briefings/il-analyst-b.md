# il-analyst (a fresh instance), M4.6 session 2: Part B's VIR, lowering and checks (record 0075 items 3 to 7)

Read first: `build/m4.6/s2/briefings/common.md` (rules for every agent) and `part-b-common.md` (Part B's scope, the
interface files, the order, your share: **3 verifier runs**); **record 0075** items 3 to 7 and 18 closely, with the
rules they reuse: record 0060 (ranges in contracts: the range atom's rows, item 3's counts, item 6's share at a
call), record 0061 items 1, 3 and 6 (quantifiers, classes, the class rows), record 0065 items 13 and 14 (a pointer
local's place; the `cerastes_old` form of a quantifier); the Viper target files `part-b-common.md` names; the
lint-owner's plan (`internal/pending/m4.6/s1/lint-owner-report-1.md` §5, §6). Your Part A predecessor's report
`build/m4.6/s2/il-analyst-report-2.md` shows the state of `check.cpp` and `dec.h`. **Your files:** `src/vir`,
`src/viper` (you are the one holder of `lower.cpp`), the self-test cases (a new `src/viper/selftest_cases<N>.inc`
for Part B: tell the orchestrator its name, it keeps a `git add -N`). Role name `il-analyst-b`: reports
`build/m4.6/s2/il-analyst-b-report-<k>.md`, state `build/m4.6/s2/il-analyst-b-state.md`.

## 1. First: `build/m4.6/s2/part-b-vir.md` (before code; hand back when it is written)

The VIR interface `part-b-common.md` describes, for the edg-backend and the lint-owner: the nodes and fields for a
string atom on a parameter (read, owned), `cerastes_strlen(p)` as a term (in each position of item 4), and a call's
string argument for cases (ii), (iii), (iv) of item 6 (the case, the operands: `sl_p` and `i`; the block, offset and
end for `str_fz_<field>`), with what `check.cpp` checks of each (the backstop of every refusal of items 3, 4 and 6
that VIR can see), and the **exact emitted Viper** for each (the formal `sl_<p>: Int`; the atom's rows inside the
`requires`, its `ensures` for the read and the owned atom; inside the body the atom **is** the range `(s, sl + 1)`
for every rule of records 0060, 0061, 0065; the `str_fz_schar` and `str_fz_uchar` blocks' text; a call's ghost line
with the `application.precondition` row; case (ii)'s `assert 0 <= i && i <= sl_p`), with map ids and texts
(categories `out-of-bounds`, `permission`: none new). Say where your text differs from S61's fixtures and the
lint-owner's B1 to B7, and why. Then hand back: the orchestrator agrees it with the edg-backend's
`part-b-encoder.md`.

## 2. Then (after the orchestrator's message that Commit 1 is cut): build it

The VIR additions, the lowering, `prelude.cpp`'s blocks (printed only in a program with a case (iii) call on that
field), `check.cpp`'s rules, the self-test cases (each rule a must-verify and a must-fail case, each refusal a
rejection case; the vacuity of each atom). No existing program's Viper, map or self-test output may change (a change
is a STOP: report it). No `inhale`, no axiom, no `exists` outside the `str_fz` blocks, no magic wand, no ghost field.
Run the VIR self-test into `build/m4.6/s2/il-analyst-b/selftest` against `build/m4.6/s2/base/selftest` (old outputs
identical; the new cases listed), and run the new lowering cases through Silicon within your share. Report as
`il-analyst-b-report-2.md` (outcome first; file:line for each claim). The edg-backend's encoder and your lowering
meet in one build: say when yours is in.
