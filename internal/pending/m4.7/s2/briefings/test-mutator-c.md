# test-mutator-c (M4.7 session 2, Part X): the tests of Part X

Read first: `$S/briefings/common.md`, `$S/briefings/part-x.md` (the rule), record 0076 item 8, `$S/advisor-report-2.md`
(condition 4 and "Beyond the question" 2 and 3), `$S/test-mutator-b-state.md`, `$S/test-mutator-report-2.md` (the fences). Role
`test-mutator-c`: report `$S/test-mutator-c-report-<k>.md`, state `$S/test-mutator-c-state.md`, scratch
`$S/test-mutator-c/`. Your files: `tests/**`, `doc/modules/ROOT/examples/**`, the harness. No verifier run before I say so.
Write from the rule, before any run (about 30 files, `tests/memory/{,negative/}fnptr_ext_*`, `static_local_ext_*` for those
without a function pointer):
1. X1 without a function pointer: question 717's program (`internal/pending/m4.7/s1/orch/o1_exported_static_callback.c`): the
   `check` fails; the same function `static`: verifies; two calls in two statements; `fire() + g(x)` (`unsequenced`) with its
   twin; the "whole set" clause; a `static` array and structure; a `noreturn` declared-only function; a C++ file with an
   unnamed namespace and one with `extern "C"`; a declared-only function that no function calls; one with `reads`/`owns` of its
   own beside the atom.
2. X1 with a function pointer: the same through a declared-only function that takes K; `set_hook(cb); ... fire();`; the
   advisor's two programs of `internal/pending/m4.7/s1/advisor-report-1.md`, Q1 (i) and (ii), each with a must-verify twin.
3. X2: must-verify with an `owning` `static` local and with a structure that has an owning member, on a declared-only
   function and through a pointer; must-fail on a use of the pre-call block after the call, a double free, a leak, two locals, a
   nested leaf, a written `ensures` that hands over a fresh block beside the clause; the pins of the kept refusal (the covered
   case) in both places; must-verify and must-fail for "an output atom of a declared-only function covered by a `static`
   local of its pointee type". The three pins `fnptr_static_owning_{pointer,member,reached}.c` flip in this part: rewrite them
   as the rule now has it. `owning_field_cover_fresh_leak.c`: do NOT touch it (question 725, the owner's); write its twin with
   `pick` declared `static` (the leak at its closing brace), `owning_field_cover_static_leak.c`.
4. X3: a declared-only function that takes a function pointer (used with a contract that compares it, with `NULL`, with a
   designator that satisfies the type and one that does not: `function-type`), one that returns one (called at once, kept and
   called, without the null test: `null-dereference`), a cycle through it and an implementer (refused), a higher-order
   signature (refused). The fences `fnptr_fence_bodiless_{parameter,result}.c` flip: they become positives with twins.
Report 1 when written, with a table (file, item, expected, twin, unsure).
