# il-analyst-662 (M4.6 session 8): question 662's rule, a pointer `==`/`!=` in a trusted contract's `ensures`

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s8`). Role `il-analyst-662`: report
`$S/il-analyst-662-report-<k>.md`, state `$S/il-analyst-662-state.md`, scratch `$S/il-analyst-662/`. **Machine share: 2
verifier runs** (no `run_tests.py`: the session's one runner is not yours; direct Silicon under `setsid timeout` for a
probe, or the regeneration hook for a no-Silicon probe). **Phase 1 (now): design only, no edit outside `$S`.** Phase 2
(code) starts when `$S/go-il-analyst-662` exists; its files are then named in it (expected: `src/vir/check.cpp`, one new
`src/viper/selftest_cases73.inc` and its registration; `src/backend/` is edg-backend's, so if the rule needs the front
end, say exactly what and the orchestrator assigns it). Another il-analyst edits `src/viper/selftest_cases69.inc`,
`70.inc` and `72.inc` this session: never touch those.

**Why (unsound, found by Audit M0 in session 7; the owner's answer (a) to question 662, `internal/questions.md` 662;
`internal/notes/m8.md` "From M4.6 session 7", first item).** A user's bodiless declaration is trusted as written
(decision 0012 item 1). In a contract, `==` and `!=` of two pointers are the model's identity with no comparison row
(decision 0037 item 12, `internal/decisions/0037-pointer-parameters-and-contracts.md`). In code the same comparison
carries the `pointer-comparison` row (`src/vir/lower.cpp`, `one_past_end`, about line 7533: two non-null pointers into
different blocks, one of them one past its end, are not decided by the model). So `bool same(char *a, char *b)
CERASTES_ENSURES(r, r == (a == b));` without a body hands its caller an equality the model decides and C does not
(`&x + 1 == &y` is false in the model and may be true in C); with Part M, the equality from which `ARGV_LIVE` of
another block follows. Audit M0's program: `internal/pending/m4.6/s7/` (find `pc.c` and Audit M0's report there).
**The owner's rule:** refuse a pointer `==`/`!=` in a trusted (bodiless) contract's `ensures` unless the comparison
row's condition is also stated; fail closed; pins; one full audit round.

**Phase 1: write `$S/il-analyst-662/design.md`** (every claim [R] with file:line or a probe's output, or [I]):
1. **Where the rule lives:** which check sees a bodiless function's `ensures` with its operands' types and knows the
   function is bodiless (`src/vir/check.cpp`: `f.body == nullptr`, `trusted_reason`; or the front end); the tag and the
   text of the refusal (an existing tag if one fits; a new tag needs a `diagnostics.def` line and record text), at the
   comparison's C line.
2. **Which functions:** a user's bodiless declaration (the target); a routine trusted from vlibc (its six string
   contracts state `__r == __dest` / `__r == __s`, `third_party/vlibc/include/vlibc/string.h`: their definitions are
   verified against that contract by record 0075 item 15, so say whether and how they are exempt by positive
   identification); the platform's allocation views; a `pure` function, a predicate, a lemma; a declaration that has a
   body elsewhere in the unit (not trusted).
3. **Which comparisons:** both operands of pointer type and neither a null constant (a comparison with a null constant
   has no row: exempt); under `old`; inside a quantifier, a `cerastes_forall` helper's arguments, a getter; reached
   through a `pure` function called in the `ensures` (does a `pure` function's body comparison carry the row, or is it
   identity too? probe it); the `requires` of a bodiless function (not in the owner's sentence: say whether a trusted
   `requires` with a pointer `!=` is the same hole for the callee's `ensures`, with a program, so the orchestrator can
   put it to the owner; do not build it unasked).
4. **What "the condition is stated" means**, as positive forms a user can write: for each operand that is not a null
   constant, the same contract (which half, which state) holds an atom whose cells exclude one past the end (a cell
   atom `owns(*x)` / `reads(*x)`, a string atom, a range atom whose count the contract shows is at least 1, ...), or the
   two operands are known to share a block; say which forms you can identify exactly in the checker and which you would
   refuse (fail closed is acceptable: each refused form a listed limit with home M8).
5. **The suite's impact:** every existing test and doc example whose program has such a comparison in a bodiless
   function's `ensures` (`grep` over `tests/`, `doc/modules/ROOT/examples/` or wherever doc examples live, and
   `tests/vlibc/trusted_contracts.txt`), each with what the rule would do to it; any `expect:` line that would change
   is a STOP for the orchestrator (no flip is pre-approved for this rule).
6. **The tests** you propose (C pins for the test-mutator: each refused form, each accepted form with a must-verify
   and a must-fail twin; rejection self-test cases `rc` for you).
Hand back report 1 with the design's path and the decisions you need.
