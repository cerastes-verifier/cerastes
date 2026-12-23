# edg-fork-q-2, report 4: after the scoped re-read (2026-12-23 ~04:44Z)

**Done.** One commit on `m5b-q`, 2a4dedefe5: documentation, tests and expectation lines only, no source
behaviour change. No item needed a fix in code. Worktree clean, nothing pushed, no trailer.

1. Template bodies: `ext_intf.rst` and the pending note now name deferral as the cause (variadic templates included),
   say that with the deferral off the mark after a use in the body is the error, and why both are sound.
2. New tests [R]: `GH-first-decl-clang-nodefer` (38: the 34 `-clang` cases, the two `-clang-body-ok` texts and their
   variadic forms, all the one Q error with `--no_defer_parse_function_templates`), `GH-first-decl-clang-variadic-ok`
   (2, accepted with the deferral on). Both require `FUNCTION_PROTOTYPE_INSTANTIATION_DEFERRAL_ALLOWED`;
   `edg_x86_64_cp/changes.log` has their 40 "REQUIREMENTS NOT MET" lines.
3. The limit of `RAF_NO_CONSTANT_EVALUATION` (GNU non-clang and Microsoft second routines) is in `ext_intf.rst`.
4. Item 7, no fix: function-template redeclarations have no warn-only path that makes a second template (a mismatch is
   an error or an overload) [R: read]. `microsoft_specialization_redef` reaches the block that records the earlier
   routine [R: read], and MSVC 6.0 emulation does not parse `[[ns::name]]` at all [R: probe], so the flag cannot be
   written there.

## Proofs [R]
- All `GH-first-decl*` and `GH-decl-list-attrs*` files pass with `cpfe`, recordings match.
- With `cpfe-cp` all pass except the two new files (38 with rc 4, the option does not exist there; 2 with rc 2, that
  binary scans the bodies): the two whose requirement it does not meet.

## Not run
EDG's harness (so the expectation lines are written by hand, not produced by it), x86_32, the verifier's own
configuration, a rebuild (no source file that is compiled changed). `q/table-TQ.md` and `q/upstream-section.md` updated.
No process of mine is running.
