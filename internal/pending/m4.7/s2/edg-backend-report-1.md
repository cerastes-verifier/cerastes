# edg-backend report 1 (M4.7 s2, Part A), written about 01:45Z 22 Dec

## Outcome
Readers, values, the call through a pointer, the dispatcher and the recursion refusal work. [R] Rejected pins
(`build/m4.7/s2/edg-backend/quick.sh rejected.txt`, hook only): all match but `fnptr_reject_pure_parameter.c`.
Verified/error pins (`vrun.py`, real Silicon, serial, c23 then c++20): every mismatch traced to a test-side cause
(below), none to the encoder, VIR or lowering. Build clean; `format.sh --check` has no complaint about `src/backend`.

Changed: `src/backend/encode.cpp`, `src/backend/diagnostics.def` (tag `function_pointer_recursion`),
`internal/encoding.md` (new section), `internal/il-inventory.md` (two IL forms). il-analyst's notes 1 to 3 are applied
(c_name is K's text; struct arguments of the dispatcher are Aggregates; a bodiless function with a function pointer is
refused by name).

## Test-side mismatches (for the orchestrator / test-mutator)
1. [R] `(void)p;` or `return p;` of a pointer parameter with no `requires` is `lifetime` on the BASE binary too
   (`l1.c`, `l2.c` in my scratch): `fnptr_frame_memory.c` L15, `fnptr_impl_array_parameter.c` L11 (and
   `negative/..._needs.c`, a second error L12), `fnptr_impl_plain.c` L21, `fnptr_impl_returns_pointer.c` L11/17/23.
2. [R] `fnptr_impl_declared_only.c`: `ext` has no contract, so `call_without_contract` L13; record item 4 says a
   declared-only function "with a contract" is an implementer. The test is wrong, in my reading.
3. [R] `fnptr_while_condition.c`, `negative/..._after.c`: the loop has no `CERASTES_DECREASES` (`missing_decreases`).
4. [R] `fnptr_impl_requires_global.c`, `negative/..._unmet.c`, c++20 only: `return x < limit ? x : limit;` with a
   `const` object is today's C++ refusal ("a `const` object read as an operand of `?:`").
5. [R] `negative/fnptr_reject_pure_parameter.c`: `pure_function` is reported at the application (L15), not the
   declaration (L9): a pure function is read where it is applied.

## For your decision
1. **Part A alone is unsound until Part X.** [R] `build/m4.7/s2/edg-backend/h1.c` is `verified`:
   `int cb(int x, int (*f)(int)) { static int n; n = x; f(x); CERASTES_CHECK(n == x); return 0; }` with
   `requires(f != NULL)`; another unit's `f` may call `cb` again. It is record item 8 (b) and the trusted method's
   atoms. I recommend Part X lands before Commit 1 is cut, or in it; I did not build it.
2. A function **without a body** that takes a function pointer stays refused (`unsupported_type`, "M4.7, not built
   yet"), as today and as check.cpp requires. Part X opens it.
3. One refusal the record does not list: a designator of a function whose contract holds `cerastes_string`
   (`unsupported_expression`). Without it check.cpp refuses the dispatcher's call with a text about string arguments.
4. Accepted and proved by the dispatcher: converting a function with `owning` or `must_init` parameters, or with a
   predicate instance, is not refused; each fails as `function-type` at the conversion ([R] `p1.c`, `p2.c`, `p5.c`).
5. Two IL forms P94 did not list, both read (please name them to Audit A): a compiler-generated cast between
   compatible function types (`c != 0 ? inc : keep` with `int keep(const int)`), and a use of a `const` local pointer
   folded to the function's constant, whose source tree is the variable (read as the variable).
6. Behaviour visible in existing tests (`diffbase.sh` over 47 files that spell a function type, against the frozen
   base; same tags and lines, no `.vpr` differs): message text only in `lemma_reject_function_pointer_parameter.c`,
   `reject_not_invalidating_typedef_used.c`, `forall_reject_form_pointer_global.c`; and
   `range_reject_function_pointer.c` now `unsupported_annotation` L10 (INDEX.md's prediction, the owner's).

## Not run
No full-suite identity check (regen/rejections over the whole suite), no `check.sh`, no lint, no box. The accepted
pins were last run before three small edits (format, the recursion report's tie-break, one refusal text); the rejected
pins and the 47-file diff were run after them.
