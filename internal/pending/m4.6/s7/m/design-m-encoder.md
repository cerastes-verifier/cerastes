# Design M, encoder side (edg-backend-m): `main(int argc, char **argv)` as the entry (record 0075 item 17)

Author: edg-backend-m. Phase 1 (design only; no edit of `src/`). `W` = the worktree, `S` = `$W/build/m4.6/s7`.
Evidence tags: [R] = read in code or output produced this session (file:line or the command); [I] = inferred.
Probes: `$S/edg-backend-m/probe.sh` (no-Silicon, the regeneration hook) and `$S/edg-backend-m/ver.sh` (one real Silicon run), both on a
private COPY of the tip's `build/cerastes` and `build/cerastes-fe` (`$S/edg-backend-m/bin/`, built 18:26 on 12-18 = the session-6 tree; the
frozen base was not ready); every form below is in `$S/edg-backend-m/p/forms/*.{c,cpp}` and the outputs are in `.../p/forms.out`.

## 0. Today (the base) [R]

- `is_main(r)` (`encode.cpp:6576`) is name-based: the name `main`, not a class member. A `main` with parameters is an ORDINARY function
  today: `set_entry` is called only for a parameterless global-namespace `main` (`encode.cpp:44410-44415`:
  `is_main(r) && ps->kind == sck_file && fns_[r]->params.empty()`), so such a `main` never calls `program_start` and holds no global.
- Every form of the table below that EDG accepts is accepted and VERIFIED by the base encoder as an ordinary function (probe outputs in
  `forms.out`: `Silicon did not finish within 0 seconds` = the encoder passed). Example `m01.c23.vpr`: `method f_main__0(p_argc__0: Int,
  p_argv__1: Ref)` with only the two range rows (`argv` nullable). No test, page or self-test case has such a `main` (orchestrator log 03:27Z).
- EDG itself already refuses (so these never reach us) [R forms.out]: a K&R definition in C23 (`#3561-D`, m10), `static main` in C++ (`#378`,
  m13.cpp), `inline main` (`#404`), `constexpr main` (`#2405`), a template `main` (`#466`), `= delete` (`#1804`), an overload of `main`
  (`#159`, n02, n03, n21), `requires` on a non-template (`#3049`). EDG accepts with a warning only: `extern "C" main` in C++ (`#2949-D`, n04),
  `noexcept`, `static main` in C (`#177-D`), a non-`int` return type (`#951-D`, m18, m21), a default argument (n06), `argv[5]` (m17), `main(int)`,
  `main(long, char **)`, three parameters (the test-mutator's probe1 agrees).
- Already refused by the encoder and unchanged: `[[noreturn]]`/`_Noreturn` (`encode.cpp:6892`, m33, n07), a variadic `main`
  (`encode.cpp:6882`), `!prototyped` (`encode.cpp:6887`), `restrict` on `argv` (m25), `[static N]` (m26), `volatile` on a parameter,
  a call of `main` (`callee_for_call`, `encode.cpp:32728`; m22 in both modes), `requires` on `main` (`contract_on_main`, `encode.cpp:44329-44338`;
  m23 both modes), a try-block body (n10), a reference parameter (n17, n19).
- `reject()` reports once per (tag, file, line) (`encode.cpp:5783-5795`): when one line has two causes of one tag, only the first is printed.
  The causes below are therefore tested in a fixed order (section 2).

## 1. Positive identification of the entry form

The new entry is exactly this, and nothing else: a definition or declaration, in a verified file, of the routine `main` with **all** of

| # | condition | how it is read [R/I] |
|---|---|---|
| E1 | the routine is the global-namespace `main` | `is_main(r)` and `r->source_corresp.parent_scope->kind == sck_file` (the test `set_entry` already makes; `ns::main` has `sck_namespace` and stays an ordinary function with its own parameters, n01) [R 44410] |
| E2 | external storage in C | `!has_internal_linkage_or_inline(r)` (`encode.cpp:42796`: `sc_static`, `is_inline`, `nlk_internal`); EDG's own rule is that a C `static main` is not "main" (`decls.c:18422`: `declared_storage_class` unspecified or extern) [R] |
| E3 | returns `int` | `skip_typerefs(return_type(r))` is `tk_integer`, `int_kind == ik_int`, and `byte_plain_integer` (`encode.cpp:30550`: no enumeration, `bool`, `wchar_t`, `char8/16/32_t`, bit-precise), with no qualifier (`f_get_type_qualifiers(.., TRUE) == 0`) |
| E4 | exactly two parameters | the length of `routine_supplement(r)->param_type_list` (`encode.cpp:6582`) is 2, `has_ellipsis` false, `prototyped` true (the last two are refused earlier, `encode.cpp:6882-6888`) |
| E5 | parameter 1 is `int` | `skip_typerefs(p->type)`: `tk_integer`, `ik_int`, `byte_plain_integer`; top-level qualifiers `(f_get_type_qualifiers(p->type, TRUE) \| p->qualifiers) & ~TQ_CONST == 0` (a `const int argc` is the same function type, [basic.start.main] / C23 6.7.7.4; a `volatile` one is refused by `check_signature` already, `encode.cpp:6953`) |
| E6 | parameter 2 is `char **` | `skip_typerefs(p->type)` is a non-reference `tk_pointer` to a non-reference `tk_pointer` to plain `char` (`ik_char`, the test of `byte_char_pointer`, `encode.cpp:30586`, one level deeper): the INNER pointer type has no qualifier (`char *const *`) and `char` has none (`const char **`); the top-level qualifier of the parameter may be `const` (`char **const argv`) and nothing else (`restrict` is refused already, m25) |
| E7 | no bound on the array spelling | for EVERY declaration the unit writes (`r->declared_type` and each `ents_->secondary_decls[r].declared_type`, the loop of `check_array_parameter_declarations`, `encode.cpp:6613-6648`): `p->declared_type` of parameter 2 is either not an array or an array with `dt->incomplete` (`char *argv[]`); `char *argv[5]` is refused (the bound is a claim nobody checks) |
| E8 | no marker | `owning_`, `markers_`, `not_invalidating_` (`encode.cpp:7041-7068`) have no entry for `r`, and `has_function_marker(r)` (`encode.cpp:6564`) is false: an `owning` `argv` would make `function_of` add an `Owns` atom to the `requires`, which the entry may not have |
| E9 | no default argument (C++) | `p->has_default_arg` false for both parameters (as `annotation_checks.cpp:4382` reads it) |

Accepted spellings of the two entry forms (all [R] verified today as "accepted by EDG" and reaching the encoder; after the change they are the entry):
`char **argv`, `char *argv[]`, `char *argv[const]` (= `char **const`), `char **const argv`, `const int argc`, unnamed parameters
(`int main(int, char **)`, C23 and C++: m03; the VIR parameters are then named `arg1`/`arg2`, `p_arg__0`), typedef spellings of `int` and
`char **` (`typedef int I; typedef char **AV;` m19: C23 5.1.2.3.2 says "or equivalent ... any equivalent types may be used"), a trailing return
type `auto main(..) -> int` (n09), `noexcept` (n08), `extern "C"` in C++ (n04: EDG forces `nlk_cplusplus_external` for `main` at `decls.c:3488-3492`,
so the IL cannot tell it from an ordinary one; the front end's own `#2949-D` warning is printed) [I for the last].
`int main(void)`, `int main()` stay exactly as they are (section 6).

**What is refused** (tag `unsupported_declaration`; the diagnostic's own text is `"%s is not supported by \"cerastes verify\" (decision 0012)"`,
`diagnostics.def:101`, so NO new tag and NO `diagnostics.def` edit; the task's four words are the `%s`). Position: `at` = `check_signature`'s
`sig_at`, the declaration's line (the line of the name `main`, for a definition the line of the declarator) [R 6861]. Order of the tests (the
first that fails is the one reported, since `reject` dedupes by tag and line): E2, E3, E4/E5/E6, E7, E8, E9.

| form | verdict | text (the `%s`) |
|---|---|---|
| `int main(int argc, char **argv)`, `char *argv[]` and the spellings above, C23 and C++20 | entry | |
| `int main(int, char **, char **)`, any 3+ parameters (`envp`) | refused | `a "main" with a third parameter (\`envp\` and any other: M8, record 0075 item 17)` |
| `main(int)`, `main(long, char **)`, `main(unsigned, char **)`, `main(int, const char **)`, `main(int, signed char **)`, `main(int, unsigned char **)`, `main(int, char *const *)`, `main(int, char ***)`, `main(int, int *[])`, `main(enum E, char **)`, `main(bool, char **)`, `main(int, char *)`, a first parameter that is not plain `int` | refused | `a "main" whose parameters are not \`int argc, char **argv\` (the entry is \`int main(void)\`, \`int main(int argc, char **argv)\` or \`int main(int argc, char *argv[])\`: M8, record 0075 item 17)` |
| `void main(int, char **)`, `unsigned main(..)`, an enumeration result | refused | `a "main" with parameters that does not return \`int\` (record 0075 item 17)` |
| `static int main(int, char **)` in C | refused | `a static "main" with parameters (the program's entry is not static: record 0075 item 17)` |
| `char *argv[5]` | refused | `an array bound on the parameter of "main" (write \`char **argv\` or \`char *argv[]\`: record 0075 item 17)` |
| `CERASTES_OWNING`, `CERASTES_MUST_INIT`, `CERASTES_REF_TO_UNINIT`, `not_invalidating` on a parameter of `main` | refused | `an annotation on a parameter of "main" (record 0075 item 17)` (`k02` is refused today with its own text; `k01` `CERASTES_OWNING char **argv` is ACCEPTED today as an ordinary function: it must be refused here) |
| C++ `int main(int argc = 1, char **argv = nullptr)` | refused | `a default argument of "main" (record 0075 item 17)` |
| `[[noreturn]] main`, variadic, K&R / no prototype, `restrict`, `[static N]`, `volatile` parameter, a reference parameter | refused as today, with today's texts (earlier tests in `check_signature`; they also run first) | unchanged |
| `ns::main(int, char **)`, a class member `main`, `S::main` | an ordinary function, exactly as today (E1 fails; no check applies) | none |
| `int main(int, char **);` (a declaration with no definition in the unit) | the same rules at its line (they run in `check_signature`, which sees declarations too); it is not an entry (no body: `set_entry` is inside `if (body != nullptr)`, `encode.cpp:44408`) | as above when it is not the entry form |
| `requires` on `main`, a call of `main`, `main` as a `lemma`/`pure`/`predicate` | refused as today (`contract_on_main`, `unsupported_expression` "a call of \"main\"", the lemma rule R4 `annotation_checks.cpp:4305`) | unchanged |

Why a `main` declaration is refused even with no body: the record says any other parameter list is refused; a bodiless `main(long)` is harmless
(no call is possible) but costs nothing to refuse, and a verdict that depends on whether a body exists would be a rule nobody could state [I].
If the orchestrator prefers "definitions only", drop the `body == nullptr` case: nothing else changes.

C++ forms that need no code: an overload of `main`, a template `main`, a deleted/constexpr/inline `main` are refused by EDG [R forms.out].
K&R: EDG refuses a K&R definition in C23 (m10); there is no `-std=c17` in the driver (`VERIFY_STD_OPTIONS`, `scripts/run_tests.py:247`).

## 2. Where the code goes (the code phase; `src/backend/encode.cpp` only, plus `internal/encoding.md`)

All in `encode.cpp`; no driver, `cerastes.h` or `diagnostics.def` change (record 0075 item 19: no new tag; `unsupported_declaration` has a `%s`).

1. `bool is_global_main(a_routine_ptr r) const` beside `is_main` (`6576`): `is_main(r)` and `parent_scope->kind == sck_file`; the same test
   as `encode.cpp:44411`, which then calls it.
2. `bool check_main_parameters(a_routine_ptr r, a_routine_type_supplement_ptr x, const a_source_position& at)` (one function, the tests of
   section 1 in that order, each a `reject(Diag::unsupported_declaration, at, ...)` and `return false` on the first). On success it records
   `main_entry_form_.insert(r)` (a `std::set<a_routine_ptr>` next to `signature_ok_`, `encode.cpp:7038`). Called from `check_signature`
   immediately after the `does_not_return && is_main` test (`encode.cpp:6892`) when `ours && is_global_main(r) &&
   x->param_type_list != nullptr`; a false result sets `ok = false`. The markers of E8 are read by `read_marker` (`encode.cpp:6918-6940`), which
   runs BEFORE the parameter loop; so the check goes after that block (after `check_not_invalidating_pairs`, `encode.cpp:6940`), not at 6890.
3. `set_entry` (`encode.cpp:44410-44415`): the condition becomes `is_global_main(r) && (fns_[r]->params.empty() ||
   main_entry_form_.count(r) != 0U)`; `internal_error` if `main_entry_form_.count(r) != 0U && fns_[r]->params.size() != 2U` (a VIR parameter
   per C parameter: `function_of` builds them from the same list). Nothing else asks "is this the entry" in the encoder: the two other users read
   `prog_.entry()` (`encode.cpp:18817`, `34883`), which keeps its meaning.
4. `internal/encoding.md`: the entry paragraph (`:510`, `:573`, `:812`) gets one sentence and the Routines paragraph (`:1758`) the new refusals.
5. A parameterless `main` takes the early exit (`param_type_list == nullptr`): no new code runs for it.

## 3. What the VIR receives, and the split with il-analyst-m

[I until `$S/design-m-vir.md` exists; il-analyst-m's state file (03:55Z) leans: the entry holds a SYNTHETIC `requires` read-range atom over
`argv` with the amount a local `amt_0 := write / 2`, and no method `requires` printed.] My side, firm:

- The entry `vir::Function` has **two ordinary parameters** from `function_of`, exactly as for any function with an `int` and a `char **`
  parameter [R base `m01.c23.vpr`: `p_argc: Int`, `p_argv: Ref`; the Type of the second is `ptr(ptr(char))`, the cells `v_ptr_schar`]. `params[i].init
  == None`, `not_invalidating == false`, `is_restrict == false`; `requires_`, `decreases_` empty (a `requires` is `contract_on_main`); `ensures_`
  only what the user wrote (scalar clauses over `argc` and the result; an atom is refused by the encoder, section 5); not `noreturn`, `lemma`,
  `pure`. `Program::set_entry(&f)` is called exactly as today.
- **Recommendation (the one decision the split needs):** the synthetic atom is made by LOWERING from `prog_.entry()->params` (when the entry
  has two parameters), never by the encoder. Reasons: (a) the encoder's rule "an `ensures` atom needs its `requires` partner" (`k05`
  refused at the base with its text) and check.cpp's `atoms` rule stay as they are: an atom in `requires_` would make a user's
  `ensures reads_range(argv, argc)` legal; (b) one place (lowering) states the entry's rows, which is what the lint pins row by row (item 18);
  (c) nothing in the encoder reads `main`'s contract for `argv` (the string-root and annotation-read rules look at the caller's `requires`
  atoms: `strlen(argv[1])` is refused today with the `string` tag, `s1.c`, "the argument is a loaded or computed pointer": unchanged and correct).
  If il-analyst-m needs the atom in `requires_`, the encoder would build it at the `set_entry` site (one `Atom` over `Formal(1)` with count
  `argc + 1`, as `encode_contract` builds a written `reads_range`), `check.cpp:1294` would have to admit exactly that clause, and (a) is lost:
  say so before the code phase.
- `argv[i]`, `argv[i] == NULL`, `argc` as a loop bound and `argv[i][j]` reach the VIR as they do for every `char **` parameter [R: the base
  accepts all four; `p5.c` (loop over `argv[i]`), `c1.c` (`argv[1][j]`), `c2.c` (a `check` and an invariant that read `argv[i]`) are all
  encoded]: loads of the cells `Index(Formal(argv), i)` with the load row of a loaded pointer; `argv[i][j]` is a `Deref` through that
  load, a read of a `char` cell. No encoder refusal is needed or wanted for the last; it fails downstream in the rows (section 4, pin c1).
- Nothing in the encoder knows `ARGV_LIVE`; it is the lowering's (item 17).

## 4. The advisor's pins, probed on the base and predicted after

Base = the copy of the tip's binaries; every program is `$S/edg-backend-m/p/pins/<name>.c`, run with `ver.sh` (Silicon, 1 run at a time).
"After" is a prediction from record 0075 item 17, the S61 fixture `s61_e_main_argvlive.vpr` and il-analyst-m's spikes v1 to v4 [I]; the
frozen build after the code phase gets the real run (test-mutator-m's tests `main_args_*` cover each).

| pin | base [R] | after [I] |
|---|---|---|
| (a) `argv` to a helper that holds `reads_range(argv, n)` and loads `argv[0]` (`p1.c`; the test-mutator's `main_args_pass_load.c`) | `p1.c:6 error: lifetime: uses argv[0] after the object it points to may have ended` (the helper's load row) and `p1.c:10 error: permission: calls first_null, which needs to read the range ... without the permission` (main holds nothing). `main_args_pass_load.c` on the base: L14 `lifetime`, L21 `permission` | the CALL (L21) verifies: main holds the read share. The helper's load row (L14) STILL fails, category **`lifetime`** (not `permission`): the helper's contract cannot say `ARGV_LIVE`, so its load row has no disjunct. Fail-closed by design (home M8). **Mismatch with the test-mutator's pre-registered `error permission @ L14`: the driver names the load row `lifetime`, base output above** |
| (b) `argv[i]` stored in a global, reloaded in another function (`q1.c` base analogue with a local array; `p2.c`) | `q1.c:7 error: lifetime: uses g after the object it points to may have ended` at the reload in the other function (a pointer to a local, reloaded, fails the load row); `p2.c`: the reload function also needs `reads(g)` (`p2.c:6 permission: reads g without owning it`) | the store in `main` under `argc > 0` verifies; a reload in another function (with `reads(g)`) fails its load row, **`lifetime`**, at the reload line; a reload in `main` itself, before anything overwrites the global, verifies (the cell's value is `argv[0]`, and `ARGV_LIVE(block_of(argv[0]))` holds for `0 < argc`). Same for a structure member (`p2b.c`, `main_args_global_reload*.c`). Category `lifetime`, not `permission` (the test-mutator's `main_args_global_reload_other.c` says `permission @ L15`: check) |
| (c) `argv++` then `argv[0]` (`p3.c`) | `lifetime` + `null-dereference` at `argv++` (nothing holds argv) | with the share stated over the FORMAL `p_argv` (fixture rows), `argv++` (pointer arithmetic: needs non-null, live: `program_start` gives both) and `argv[0]` (cell `off(p)+1`) verify under `argc > 1` (`main_args_step.c`); unguarded (`argc` may be 0) `argv[0]` reads cell `off+1` of `[off, off+argc+1)`: in range, but its VALUE row `ARGV_LIVE` is only given below `argc`: the load row fails (`main_args_step_unguarded.c` says `out-of-bounds + permission`: for `argc == 0` the cell `off+1` is out of the range, so the share row fails `permission` and the bound row `out-of-bounds`; the load row is not reached, fine). The generic path for a stepped range parameter verifies today (`r1.c`: `a++; a[0] + callee(a, n-1)`, only an `overflow` from my own arithmetic) |
| (d) `argv` as a range argument: `reads_range(argv, argc + 1)` callee (`p4.c`, `touch(argv, argc)` with `0 <= argc < 1000`) | `p4.c:10 permission: calls touch, which needs to read the range` | verifies if the entry holds the atom over `[0, argc + 1)` at an amount the callee's ghost `amt` may take from (`write/2`: spike v1); the callee needing `owns_range` fails `permission` at the call (`main_args_pass_owns_range.c`); a callee needing `argc + 1` ELEMENTS where the call is written `pass(argv, argc + 1)` fails `overflow` at `argc + 1` (program_start gives `0 <= argc` only: test-mutator finding 1), not as a range row |
| (e) `argv[1]` or `argv` as a string argument (`s1.c`, `s2.c`, `s3.c`) | `s1.c:8 error #cerastes-string: cerastes cannot tell which buffer holds this string: the argument is a loaded or computed pointer, ... (M8, record 0075 item 6)`; `s2.c:6 unsupported_expression` (a conversion to or from a pointer type); `s3.c:9 #cerastes-string ... the pointer "s" has no declared root` | **unchanged**: the encoder's string-root rule (item 6) refuses all three at their C lines before any entry rule applies, because none of them is a parameter, a named array or a range parameter of main's own `requires` (main has none: recommendation of section 3). Refused, tag `string`, home M8 |
| (f) `argv[i][j]` (`c1.c`, `main_args_local_read_chars.c`) | encoded without refusal in both modes | fails downstream at its C line with THREE rows per the S61 fixture `s61_e_main_argvlive_read_fail.vpr` (header: L114, L115, L116): the use row `perm(lvloc(block_of(t)).lv) > none` (category **lifetime**: the `ARGV_LIVE` disjunct is in the LOAD row only), the bound row (`out-of-bounds`) and the cell row (`permission`). The test-mutator pre-registered two (`out-of-bounds` + `permission`): **a lifetime error at the same line is expected too** unless the lowering puts the disjunct into the use row (il-analyst-m's call; the record's soundness argument covers the load row only) |

Nothing wider is built. The forms that are accepted but whose verdict is "fails fail-closed at a mapped row" are listed above; the forms
refused by the encoder are section 1's table; **deviations to report** (a form not in record 0075 item 17, refused here, home M8): the bound
`char *argv[5]`, a default argument, a marker on a parameter of `main`, a C `static main` with parameters, a non-`int` result with parameters,
a bodiless `main` with a foreign parameter list. Acceptances beyond the two spelled forms: the typedef, `const int argc`, `char **const argv`,
`argv[const]` and unnamed spellings (justification: the same function type, C23 5.1.2.3.2 "or equivalent").

## 5. The backstop (`src/vir/check.cpp:1272-1297`, il-analyst-m's file) and what the encoder guarantees

Today's `entry()` has `if (!m->params.empty()) err(.. "has parameters (decision 0041 item 4)")` (`check.cpp:1287-1289`).
The encoder guarantees, whenever it calls `set_entry`: the function has a body in a verified file; it is the global-namespace `main`; it has 0
parameters, or exactly 2 which are (`int`, `char **`) with the exact C types of section 1 (no marker, `init == None`, no `restrict`, none
assigned an owning role); `requires_` and `decreases_` are empty (`contract_on_main`); `ensures_` has no atom (an atom needs a `requires`
partner: `k05`); it is not `noreturn`, not a lemma, not pure; it is never called (`callee_for_call`).
The backstop should therefore refuse, with `err(m->loc, ...)` (an internal inconsistency, never a user diagnostic): the entry with a number of
parameters other than 0 or 2; with 2 whose first type is not the program's plain `int` type (an `Int`, not `Bool`, not an enumeration, not a
struct, not a pointer) or whose second is not `ptr(ptr(c))` with `c` the program's plain `char` (8-bit; `int_type` of `char`, as
`encode.cpp:6112` makes it) and non-struct pointee at each level; a parameter with `init != None`, `not_invalidating`, or `is_restrict`; any
`requires_`/`decreases_` (as today); an atom in `ensures_` of the entry (no `requires` partner: refused by `atoms`, as `check.cpp:1291` says); `f.noreturn`, `f.lemma`, `f.pure`; an entry with no body. The existing `!m->params.empty()` error is replaced by those.
The lowering must also guard: `ARGV_LIVE`, the extra `program_start` parameters and the disjunct are produced ONLY when `prog_.entry()` has two
parameters (a parameterless entry's Viper stays byte-identical, section 6).

## 6. A parameterless `main` stays byte-identical

[R/I] The new code runs only when `x->param_type_list != nullptr` for the global `main` (section 2, item 5) and changes `set_entry`'s condition only
for a `main` with parameters. A parameterless `main` therefore takes exactly today's path in the encoder: same VIR, same entry. The Viper and
map are then byte-identical iff the lowering keeps its output for an entry with no parameters (il-analyst-m guards it, section 5). Check in
the code phase: `scripts/regen_vpr.py` over the whole corpus on the new binaries, compared with `$S/base` outputs by `scripts/vprdiff.py`
(no test has a `main` with parameters, so the whole-corpus diff must be empty; `.c` and `.cpp`, both modes), plus `format.sh --check`.

## 7. Open points for the orchestrator

1. **Diagnostics of the pins disagree with the test-mutator's pre-registrations** (section 4, rows (a), (b), (f)): the load row of a loaded pointer
   is reported with category `lifetime` (probe `main_args_pass_load.c` on the base prints `L14 lifetime`), not `permission`; `argv[0][0]` fails
   three rows (lifetime, out-of-bounds, permission) in the S61 fixture, two are pre-registered. Record 0075 item 17's "(`permission`)" is a loose
   label for the load row. The test files' `expect:` lines are test-mutator-m's (invariant 1 forbids editing an `expect:` once set; a new test's
   expectation may be corrected after the first run with the reason in its header, rule 12).
2. **Where the synthetic atom lives** (section 3): recommendation lowering. Needs il-analyst-m's agreement.
3. **A `main` declaration with a foreign parameter list and no body** is refused (section 1, last-but-two row): say if "definitions only" is wanted.
4. `il_header.main_routine` (`il_def.h:18821`) is EDG's own record of the global `main` (set only when the C `main` is not static); I use
   the storage-class test instead, which I can probe through the existing binaries; the field is an alternative the code phase may use if it asserts
   equality with the name-based test.

Processes started and stopped: no verifier process is running (all `ver.sh` runs finished; `ps` checked at the end of this phase).
