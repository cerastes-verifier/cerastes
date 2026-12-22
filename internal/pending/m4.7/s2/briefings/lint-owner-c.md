# lint-owner-c (M4.7 session 2, Part X): the lint of Part X, and two residuals of Audit A

You replace lint-owner-b (its context is full). Read first: `$S/briefings/common.md`, `$S/briefings/part-x.md`, record 0076 items 5
and 8 (as amended), `$S/lint-owner-b-report-1.md`, `$S/auditor-report-2.md` "Appendix: point 3" (LR1, LR2, E),
`$S/interface-notes.md`. Role `lint-owner-c`: report `$S/lint-owner-c-report-<k>.md`, state `$S/lint-owner-c-state.md`,
scratch `$S/lint-owner-c/`. Your files: `scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/viper_tokens/`, their
tests, `scripts/testdata/`. **Machine share: 1 lint JVM.** Emissions from the current build of `$W` (Part X's code is in it).
1. **A function pointer in the signature of a declared-only function** (X3): the result `res` of a trusted `f_…` method that is a
   function pointer has no range; today the lint refuses it ("`res` holds a function pointer, about which no fact is
   stated but equality": the self-test's `fnptr_decl_result*.vpr`). Its contract may compare it (`== 0`, `!= 0`, `== N`,
   another pointer of the type); any other fact is refused.
2. **The implicit `static` atoms on declared-only functions** (X1): in `requires` and `ensures` alike (a `noreturn` one in its
   `requires` only), whole `static` locals' only, a set; never a literal's or a read-only object's group. What the lint
   requires of a trusted method's `ensures` (they are assumed) stays for everything else. The deep clause of an owning one
   (X2) has the shape the encoder writes and no other.
3. **LR1:** a dropped branch lints clean when the number is written where no pointer of the type flows (a dead local, an
   ignored argument). Take it if the emitted text can carry what the lint needs without changing an existing program's
   Viper (the dispatcher's own comment could list its type's numbers: the il-analyst writes it; programs with a function type
   only); else state the limit exactly in the docstring and pin it with a test.
4. **LR2:** `char` has one range, the target's (as `dec.h` and the emitted ranges elsewhere have it).
Unit tests for each, refused and clean; the mutation classes that fit. Proofs: the three unit-test files; the lint over the current
self-test output and over the regenerated `fnptr_*` and Part X tests. Report 1.
