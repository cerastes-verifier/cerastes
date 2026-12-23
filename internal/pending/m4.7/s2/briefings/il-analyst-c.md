# il-analyst-c (M4.7 session 2, Part X): the VIR's half

Read first: `$S/briefings/common.md`, `$S/briefings/part-x.md` (the rule), `$S/il-analyst-b-state.md`, `$S/il-analyst-b-report-1.md`
and `-2.md`, `$S/interface-notes.md`, `$S/advisor-report-2.md`. Role `il-analyst-c`: report `$S/il-analyst-c-report-<k>.md`,
state `$S/il-analyst-c-state.md`, scratch `$S/il-analyst-c/`. Your files: `src/vir/*`, `src/viper/*`; the one holder of
`lower.cpp`. **Machine share: 1 verifier run.**
1. X2 in `lower.cpp` (the three bodiless rows of record 0054 item 2, about 36060-36260, for a block site rooted at a `static`
   local: nothing emitted) and in `check.cpp` (the clause's shape; no implicit atom of a bodiless function that covers an
   output atom with a closure site). One function decides "can cover": see `cov_of`; the encoder uses the same or a wider one.
2. X1: `check.cpp` accepts implicit `static` atoms on a declared-only function (positively: `Global::owner` set, the shapes of
   `Builder::global_atom`, a set, equal in `requires` and `ensures`, `requires` only for a `noreturn` one); the lowering of a call of
   such a function takes and returns them as a call of a function with a body does (ghost amounts, `held_updates`, the
   sequencing rows).
3. X3: `check.cpp` accepts an `is_fn` parameter and result on a function without a body, and an `is_fn` call result as a value;
   `lower.cpp`: no range fact on the result, in the trusted method's `ensures` above all.
4. Self-test cases: each acceptance, each refusal, the advisor's condition 3 (a WRITTEN clause of the same shape still draws
   0054's rows).
Proofs as il-analyst-b's. Report 1.
