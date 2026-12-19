# edg-backend-m report 2 (code phase, froze `$S/frozen/m/`)

**Outcome.** The encoder half is built and frozen with il-analyst-m2's half: `$S/frozen/m/{cerastes,cerastes-fe,cerastes-vir-selftest,SHA256,README}`.
Whole tree built through the flock (-j 6); `scripts/format.sh --check`: 136 files conform; il-analyst-m2's proof holds (report 1: self-test 0 problems, only 78 `ma_*`
files new vs `$S/base/st`, 39 `ma_*` cases through Silicon as expected). Files I changed: `src/backend/encode.cpp`, `internal/encoding.md`. No `diagnostics.def`,
driver or `cerastes.h` change (the tag `unsupported_declaration` takes a `%s`).

**Freeze sha256** (`$S/frozen/m/SHA256`):
- cerastes 46ea275429ca18b317816f029ca8e02b19e2edae93387d2ad5306f8b28df7a06
- cerastes-fe 80097852ce498ec8cb7cc2a44770242f9506db014cf9d890113d5e169d5e88f5
- cerastes-vir-selftest f8a21c2207840c820ab6e87ef45e59d87b249f2e7e37d0a9edafefb5742c68df
- `src/` tree id (`find src -type f | sort | xargs sha256sum | sha256sum`): 717ed52b2647f29f9de4bf93a6e807000d27242f4a1c872dfd09ee45696655b9

**What I ran [R]** (all on these binaries or the identical `build/` ones; no process of mine is left):
- `regen_vpr.py --cerastes $F/cerastes` with the `silicon_timeout` hook over a sample of 197 test files that hold a parameterless `main` (every 5th of the 985 files that define `int|void main(`), both modes: 337 files; `vprdiff.py` against `$S/base/vpr`: **337 identical, 0 differences** (done twice, once on a first build and once on the frozen binaries).
- Regen of the 57 `main_args_*` files (80 Viper files expected, 80 written); the 29 `rejected` pins of `tests/memory/negative/main_args_reject_*.c`, both modes, give exactly the tag and line of their `expect:` (the C++ run of `main_args_reject_static.c` is EDG's #378: the test is `c-only`).
- Silicon, one run at a time: `main_args_count.c`, `main_args_step.c`, `main_args_global_reload.c`, `main_args_unnamed.c` verified; `main_args_pass_load.c` fails `lifetime` at L14; `main_args_local_read_chars.c` fails `out-of-bounds` and `permission` at L29 (as test-mutator-m's current headers say).
- The 85 forms of my design (`$S/edg-backend-m/p/forms.out` before, `forms2.out` first build): every refusal below; the entry spellings (`char *argv[]`, `[const]`, `char **const`, `const int argc`, typedefs, unnamed, trailing return type, `noexcept`, `extern "C"` in C++) reach Silicon; `ns::main(int, char **)` stays an ordinary function.

**The call site of `give_entry_args`.** `Encoder::give_main_entry_args(r, f, decl)` (`encode.cpp`, next to `is_main`), called from the run loop at the old `set_entry` site (after `function_of(r, true, decl)` has read the contract, before `encode_body` runs for any routine):
```
if (is_global_main(r)) {
  if (fns_[r]->params.empty())                prog_.set_entry(fns_[r]);        // as today, nothing else runs
  else if (main_entry_form_.count(r) == 0U)   internal_error("a \"main\" with parameters reached the entry without its form check ...");
  else if (give_main_entry_args(r, fns_[r], decl))  prog_.set_entry(fns_[r]);
}
```
`give_main_entry_args` order: (1) every `ensures` clause: an atom (`holds_atom`) is `unsupported_annotation` at the clause line (`reject_loc`), else a mention of `Formal(1)` (any depth, `old` included) is `unsupported_annotation` at the clause line; (2) if any was reported return false; (3) if `params.size() != 2` or `requires_` is not empty: false when something was already reported (`contract_on_main`'s `requires` leaves its clause in the list), else `internal_error`; (4) `b_.give_entry_args(*f, loc_of(decl))`. The partner rule for an `ensures` atom and every other contract check ran inside `function_of`, before it: they never see the synthetic clause. After the call the only encoder readers of the entry's `requires_` are those that read `contract_atoms`/`requires_sites_loop_ok`: `requires_atoms_stay_in_frame` (a predicate loop in the entry is refused, M8: a comment names the clause; fail closed) and the loop rule at the `l.fn == prog_.entry()` globals test; both want the clause to count as the range atom it is. `add_static_local_atoms` skips the entry already (`fi->second == prog_.entry()`).

**Parameter names.** Named: `p_argc__0`, `p_argv__1` (the encoder's `param_vars` names, the source names). Unnamed `main(int, char **)`: `p_arg__0`, `p_arg__1` (the lowering's `formal_name`; I read it in the Viper of `m03`: `p_arg__0: Int, p_arg__1: Ref, amt_0: Perm` before il-analyst-m2's lowering, and il-analyst-m2 states the same).

**The form** (`check_main_parameters`, called at the end of `check_signature`'s marker block when `ours && is_global_main(r) && x->param_type_list != nullptr`; a parameterless `main` takes no new code): not `static` in C; returns plain `int` (no qualifier); two parameters: plain `int` (top-level `const` only) and a pointer to an unqualified pointer to unqualified plain `char` (top-level `const` only); `register`/typedefs/unnamed accepted; no array bound on any declaration; no `owning`/`must_init`/`ref_to_uninit`/`not_invalidating` (`owning_`, `markers_`, `not_invalidating_`, `has_function_marker`); no default argument. Tests run in that order, the first failure is reported (`reject` dedupes by tag and line).

**Every refusal text** (the diagnostic wraps it: `<text> is not supported by "cerastes verify" (decision 0012)` for `unsupported_declaration`; `... (decision 0037)` for `unsupported_annotation`):
1. `a static "main" with parameters (the program's entry is not static: record 0075 item 17, M8)` [C only]
2. `a "main" with parameters that does not return `int` (record 0075 item 17, M8)`
3. `a "main" with a third parameter (`envp` or any other: M8, record 0075 item 17; the entry is `int main(int argc, char **argv)`)`
4. `a "main" whose parameters are not `int argc, char **argv` (the entry is `int main(void)`, `int main(int argc, char **argv)` or `int main(int argc, char *argv[])`: M8, record 0075 item 17)` (one parameter, a wrong type or qualifier, `const char **`, `char *const *`, `char ***`, a reference, `volatile`/`restrict`/`_Atomic` on a parameter)
5. `an array bound on the parameter of "main" (write `char **argv` or `char *argv[]`: M8, record 0075 item 17)`
6. `an annotation (`owning`, `must_init`, `ref_to_uninit`, `not_invalidating`) on a parameter of "main" (M8, record 0075 item 17)`
7. `a default argument of "main" (M8, record 0075 item 17)`
8. (`unsupported_annotation`, at the clause) `an atom (`owns`, `reads`, `live`, a range or a block atom) in the `ensures` of "main" (nothing is held or returned at the program's end: M8, record 0075 item 17)`
9. (`unsupported_annotation`, at the clause) `an `ensures` of "main" that names `argv` (the argument array is held for the body only: M8, record 0075 item 17)`
Unchanged: `contract_on_main`, a call of `main`, `[[noreturn]]`, variadic, K&R (EDG #3561 in C23), `[static N]`, the lemma rule. A bodiless global `main` with another list gets 3 or 4 at its line (test-mutator-m's `main_args_reject_bodiless.c` agrees).

**Deviations (refused, home M8, not in record 0075 item 17's list):** an array bound, a default argument, a marker on a parameter, a C `static main` with parameters, a non-`int` result with parameters, a bodiless `main` with another list, an `ensures` that names `argv` or holds an atom (m0-decisions D2). Accepted beyond the two spelled forms (same function type): typedefs, `const int argc`, `char **const argv`, `argv[const]`, unnamed, `register`.

**For the orchestrator.**
1. il-analyst-m2's finding 1 (a function with a range place, a string literal and a loop hits an internal check on the BASE binary: `$S/il-analyst-m2/c/litloop.c`) reaches `main(argc, argv)` programs that use a string literal and loop; I did not touch it.
2. Predicate loops in the entry with arguments are refused (M8) because the synthetic range counts as a permission atom (comment at `requires_atoms_stay_in_frame`); no pinned test for it exists: add one (a `main(int, char **)` whose loop invariant holds a list instance) if wanted.
3. `argc + 1` still overflows as any `int` sum (m0-decisions 6).
4. The full-corpus proof and the lint are edg-backend-base's and lint-owner-m's; I ran the sample above only.
