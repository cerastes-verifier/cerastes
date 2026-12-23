# edg-backend-c report 3 (M4.7 s4): the marked edges go by what a contract grants (G1 to G5)

**Outcome: built in side722. One existing recursion test now verifies, against the briefing's "must stay refused": I changed no test; your call.** [R]

## STOP item: `tests/memory/negative/fnptr_cell_reject_recursion_bodiless_nested.c` (expects `function_pointer_recursion` @ L32)
- `fire(const struct outer *s) REQUIRES(reads(*s))`, `struct outer { struct ops *in; int k; }`. The contract gives `*s`, not `*s->in`, so by G1 ("never through a pointer that no atom follows") `fire` can call nothing. Now: `verified (2 functions)`, C23 and C++20.
- I think the new verdict is right for the model (`fire` cannot read the cell, and `s->in` is NULL anyway); the test was written for the walk by type. No reading of G1 keeps it refused.
- A rewrite that stays refused (`edg-backend-c/g/nested_granted.c`): `fire`'s contract also gives `*s->in`; `handler` passes an `outer` with `in` pointing to a local `ops`. Refused @ the `a = {handler}` line, both modes.

## The other change, expected
`fnptr_fence_sibling_operation.c` (the e05 limit pin) verifies now: it wants `expect: verified`.

## The change (`encode.cpp`, `internal/encoding.md`; `edg-backend-c/grants.diff`, against `refs/tmp/m4.7-s4-p2`)
`held_fn_types` (by value; `owning` and `ref_to_uninit` members followed), `granted_objects` (every Atom node under any guard, object `a->type.pointee`; `live` gives nothing), `granted_fn_types` (that, plus by-value parameters and marked/owning pointees; to a fixed point over each found type's `requires`, `ensures` and result). Both uses of the signature walk go through it. In doubt (an unreadable atom, an instance node, a contract type with no trusted method) the old walk counts too. The atom edges are untouched (G5).

One reading of mine: **a result's types still count one level**, as before (G3 "as today"). Without that, `fnptr_ext_reject_recursion_result.c` (`get()` with no parameter) would verify.

## Proof
- All 627 test files that mention a function type, each mode, before (p2) and after: 1179 runs, **only the two above differ** (both: refusal gone); every other diagnostic and kept `.vpr` identical. `e06` Viper identical. (`two4.sh`, `two4.log`.)
- Still refused: d14, d16b, d17, `transitive`, `transitive_declared`; and probes of each road to a cell (`gen6.py`): owning member, `owning` / `ref_to_uninit` parameter, `K **` under `reads`, a global the contract names, a place through a load, an atom on the member, a guarded atom, a nested member, `owns_block`, a by-value K, a second type's `requires` objects, and its result's `ensures` objects.
- Silicon, one at a time through `memrun`, verified: e05, p06_late, a `file` whose `read` calls `f->sops->size(f)` (`g/file_ops_call.c`, refused before), and the correct programs with no grant (no contract, `live` only, an atom on another object).
- Not run: `run_tests.py`, the lints, the full `regen_vpr.py`, `rejections.py`.

## For you
- Record 0076 item 8 (third and fourth bullets) needs the new rule; not mine.
- Messages unchanged ("takes or returns a pointer to ..."). That is wrong wording for the one new case, a `K` reached only through a global the contract names (that case was accepted before; G1 makes it refused). I can give it its own text.
- The briefing's single-table shape (`size` and `read` in one `file_operations`, contracted) cannot be written with contracts: `read`'s contract would name `*f->ops` while `struct file_operations` is still incomplete (EDG #70).
- Tests for the test-mutator: `edg-backend-c/g/` and `g2/`.
