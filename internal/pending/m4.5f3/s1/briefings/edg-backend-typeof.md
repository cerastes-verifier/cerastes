# edg-backend (fresh instance), first task: do the sequence macros' `__typeof__` copies trip `spec_call_in_code`?

Read first: `build/m4.5f3/s1/briefings/common.md`; `build/m4.5f3/s1/edg-backend-state.md` (your predecessor's state:
take it over); `build/m4.5f3/s1/edg-backend-report-2.md` (P91: the header text, the IL shapes, "Two facts for Part
A2"); record 0069 item 11 (`internal/decisions/0069-predicates.md`, "The `typeof` copy": why `cerastes_old_value`'s
`__typeof__(e)` copy was reported as `spec_call_in_code` by `annotation_checks.cpp`'s R4a pass,
`check_all_spec_references`, and the narrow positional excusal that was built for it after five audit rounds).

**The question.** The proposed header puts copies of operands into cast types: `_take(a, n)` and `_drop(a, n)` cast
to `__typeof__(a)`, `_concat(a, b)` to `__typeof__(1 ? (a) : (b))`, `_at(s, i)` to `__typeof__((s)(0)) const *`.
The operands will routinely be applications of `pure` functions or getters (`cerastes_seq_at(seq_reverse(x), 0)`,
`cerastes_seq_take(cerastes_old_value(stack_values(s)), 1)`). P91 (a) saw `spec_call_in_code` for `p_nest(cerastes_seq_drop(s,
1))` and attributed it to the four routines `cerastes_seq_new_`, `_op_`, `_at_`, `_len_` missing from the
specification-function list (`src/backend/il_query.cpp:55-70`). **Does the report persist, for an application
inside an operand, once those four names are listed?** (If R4a reports the routine nodes in the typeof copies, it
does; record 0074 item 2 then needs its own excusal rule before code.)

**How (a temporary experiment; the tree must be exactly as you found it afterwards).** The working tree holds
Commit R's uncommitted changes (`git diff | sha256sum` = `6ff118fe2c2f938516e19e26f51d1ae7cdc722d504067731ba7274ab70dd78ac`)
plus the test-mutator's new untracked tests: record both before you start. (1) Add the four names to the list in
`il_query.cpp` and put P91's header text (report 2, with the `_concat` line) into `include/cerastes.h`; build
`cerastes-fe` and `cerastes` with flock. (2) Probes under `build/m4.5f3/s1/edg-backend/typeof/`, C23 and C++20, each a
`pure` function or a contract: an application as the operand of each of `_take`, `_drop`, `_concat` (each side),
`_at`, `_len`, `_of` (an element), `==`, `?:`; a getter application and `cerastes_old_value(getter(p))` as an
operand of `_at` and `_take`; nesting (`_at(_take(f(s), 1), 0)`). Run `scripts/cerastes-fe.sh --c23|--c++20
--cerastes_walk` (and `cerastes verify` through the regeneration hook, `--cerastes_verify_selftest=silicon_timeout`,
only if the walk alone does not show the annotation checks' verdict). Record every diagnostic: which routine, which
position, and whether it comes from a node under a typeof (show the IL path: `--il_display` for one case). (3) Revert
both files exactly (`git diff | sha256sum` must equal the hash above again; `git status` shows only the
test-mutator's files besides), rebuild with flock, and check `build/cerastes` and `build/cerastes-fe` hash the same
as `build/m4.5f3/s1/frozen/r/`'s (if a rebuild is not byte-identical, say so and copy the frozen R binaries back
into `build/`).

**Report** (`edg-backend-report-4.md`): the outcome first (persists / does not persist, with the exact diagnostics);
if it persists, the narrowest rule you can see that excuses exactly the macros' own copies, in the style of 0069 item
11 (the typeof is the cast type of the macro's own expansion of `cerastes_seq_*_` under a registered attribute's
arguments, its expression positioned at the call's operand), and whether the existing excusal code for
`cerastes_old_value` (`annotation_checks.cpp`) can carry it. Do not build any fix. Machine share: 1 verifier run.
**After this task:** Part A2 (`build/m4.5f3/s1/briefings/edg-backend-a2.md`) starts only when the orchestrator says
the A1 binaries are frozen; until then read the A2 briefing and its sources, and edit nothing.
