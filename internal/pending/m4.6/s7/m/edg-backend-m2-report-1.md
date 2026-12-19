# edg-backend-m2 report 1 (M4.6 session 7, Audit M should-fix 1, notes 3 and 9)

Outcome: all three items done in `src/backend/encode.cpp` (+ two sentences in `internal/encoding.md`); built (flock, -j 6),
`scripts/format.sh --check` green (136 files conform) [R]; frozen as `$S/frozen/m2/` (cerastes, cerastes-fe,
cerastes-vir-selftest, SHA256, README last) after il-analyst-m3's four cases were in (`grep -c` of marej_offset,
marej_string_atom, marej_implicit_atom, marej_predicate in selftest_cases71.inc = 4) [R]. No existing test, self-test
case or program's Viper changed [R, see Regression].

## frozen/m2
- sha256: cerastes 119f4897bcb186b0e030c03dfba6e9021ff27353ce21e0a451fab49f2f3d2f3b; cerastes-fe
  1a5e926fa0f2a213311fb6d123bcb4e35905924fe0ef9d4af700d072cc71ca4d; cerastes-vir-selftest
  9a60d3c6ccc2f79c72cd59bba2032566486c4eb0264169e36e9c8937e7510b8a [R, $S/frozen/m2/SHA256].
- src hash `find src -type f | sort | xargs sha256sum | sha256sum`: e8aa116796ed21071dec408b7df28965665079eaa223e7e4878d51e3a3727896
  (re-computed after a second `cmake --build`, which relinked the same binaries) [R].
- Caveat: il-analyst-m3 may still change `check.cpp` (state file: "mutants, report" pending); then frozen/m2's src hash is stale for that file.

## 1. Audit M S1: a measure on `main(int argc, char **argv)` [R]
`give_main_entry_args` now refuses every clause of `f->decreases_` before the `ok` test, with `reject_loc(Diag::unsupported_expression,
c.loc, ...)` (the clause's own line; one report per clause). Tag `cerastes-unsupported_expression`, the parameterless `main`'s measure
refusal's tag. **Text:** `a measure on the entry function 'main' (decision 0028 item 5: program_start is inhaled once; record 0075 item 17)`
(the parameterless text is "a `requires` or a measure on the entry function 'main' (decision 0028 item 5: program_start is inhaled once)").
Probes on frozen/m2, both modes: `a30_decreases.c` line 3, that text; two `decreases` (`n8_dec2.c`, line 4) and `DECREASES(argc, 1)`: the same.
Before: the backstop's untrue text (same files on frozen/m).

**Other clauses on this entry that reach the backstop: none found.** Probed on frozen/m (all refused before the backstop, or by EDG):
`requires` (contract_on_main, with and without a measure), `ensures(false)` (accepted, as before), `_Noreturn`/`[[noreturn]]` ("a "main" declared not to
return", unsupported_declaration), `ref_to_uninit`/`owning` on the function (see 2), `[[cerastes::invariant|check|fold|unfold|uninit|not_invalidating|must_init]]`
on the function (EDG #1835 "does not apply here"), `[[cerastes::predicate]]` (predicate_not_bool), `[[cerastes::pure]]` (the function is a spec routine,
never the entry: "nothing to verify"), `CERASTES_PURE`/`PREDICATE` (EDG #404 inline). The remaining fields the backstop tests (`lemma`, `deallocates`,
`trusted_reason`, a bodiless entry, `result_init`) cannot come from a user `main` with the accepted form [I: from reading the encoder paths:
lemma/pure/predicate are `continue`d before `set_entry`, bodiless is refused in check_main_parameters, result_init needs a function marker which is refused].
The `ensures` forms (atom, `argv`) were already refused at their lines (existing tests). Probes in `$S/edg-backend-m2/p/`.

## 2. Note 3: the marker refusal's text [R]
`check_main_parameters` now has two refusals: a marker on a parameter keeps its text (`... on a parameter of "main" ...`, unchanged);
a marker on the function (`has_function_marker`) says `an annotation (`owning`, `ref_to_uninit`) on the function "main" (M8, record 0075 item 17)`.
Same tag (`unsupported_declaration`) and line (checked: `main_args_reject_marker.c` output identical old/new; `e10_owning_fn.c` line 3, as on frozen/m).

## 3. Note 9: array bound on a prototype [R]
Reachable cheaply, and it was not a one-liner but small (~15 lines, same function): the loop over declarations carries each declaration's
position (the definition's `at` for the primary type, `SecondaryDecl::position` when `written_by_program`, else `at`) and the refusal is
made there with `reject(...)` and returns. `h01_lines.c` (bound on line 3, definition line 5): the bound refusal is now at line 3; the
`array_parameter_mismatch` report that was already printed on frozen/m (line 5) is unchanged. `h02_proto_other.c` (two prototypes, the second
with `[3]`): line 4. Not on frozen/m's behaviour for the single-declaration case: `main_args_reject_array_bound.c` output identical.
If you want this reverted for a smaller diff, drop the `Decl` struct: it is independent of items 1 and 2.

## Regression [R]
`$S/edg-backend-m2/cmp.sh` ran every `tests/memory/main_args_*` and `tests/memory/negative/main_args_*` file (47 files, c23 and c++20 where
the file's mode has both; `--cerastes_verify_selftest=silicon_timeout`, so no Silicon) on frozen/m and on my build and diffed the first 40
lines of output: **identical for all except `tests/memory/negative/main_args_reject_decreases.c`** (a test-mutator file, untracked, see below).

## Needs the orchestrator / test-mutator
`tests/memory/negative/main_args_reject_decreases.c` (not mine; pre-registered by the test-mutator) says `// expect: rejected
cerastes-contract_on_main @ L9` and calls the tag a guess. The tag the refusal gives is **`cerastes-unsupported_expression`** at L9 (the
`CERASTES_DECREASES(argc)` line), both modes. That header's correction ("first-run correction on frozen/m2 with its reason") is its owner's
(invariant 1 / question 160: a new test's expect line may be corrected after its first run with the reason in its header). Its header
line also mis-describes frozen/m ("unsupported_expression from the backstop here": true) which is fine.
Also needed: a test of the marker-on-function text and the prototype's bound line is not written (tests are not mine): `e10_owning_fn.c` and
`h01_lines.c`, `h02_proto_other.c` in `$S/edg-backend-m2/p/` are candidates (expect `rejected cerastes-unsupported_declaration @ L3` /
`@ L4` for the last two; h01/h02 also print the `array_parameter_mismatch` error at the definition, which a test's `expect:` line must list or the
harness takes only the first error: check tests/README.md).

## Commands
- build: `flock build/m4.6/build.lock cmake --build build/cmake -j 6` (twice; second relinked the same hashes).
- probes: `$S/edg-backend-m2/probe.sh <file> c23|c++20 [lines]` with `BINDIR=$S/frozen/m2`; compare: `$S/edg-backend-m2/cmp.sh <file>`.
- `scripts/format.sh --check`: after `clang-format -i src/backend/encode.cpp` (one line of mine needed rewrapping): "136 files conform".
- Processes started: none left (the java processes visible in `ps` belong to other agents' lint runs).
