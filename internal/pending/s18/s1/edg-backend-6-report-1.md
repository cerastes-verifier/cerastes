# edg-backend-6, report 1: the fourth fix round of Part H2 (rules (T), (D), S1), 2026-12-27

S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1`. [R] = read or run this session; [I] = inferred. Counsel calls: none (the orchestrator relayed `counsel-report-3.md`, points 1 to 7, all built).

## Outcome

Built and frozen: `S/frozen/h2f` (binaries, `h2-final.patch`, README). Patch: `S/edg-backend-6/h2-final.patch`, all of Part H2 against `61148e34f8` (`diagnostics.{h,cpp}`, `encode.cpp`, `il_query.{h,cpp}`, `internal/encoding.md`, `internal/il-inventory.md`); [R] `git apply --check` passes on the session's worktree. **No STOP: no verified or `error` test or doc example flips.**

## Built (class `CompletedByThisFile`)

- **(T).** `is_unfixed_enum`: enumeration, not `is_scoped_enum`, no `has_explicit_enum_base`. `completed_in` and `held` read it, so by-value signatures, atoms and markers judge it as a structure. `enum class e;` and `enum e : int;` stay accepted [R].
- **(D), functions, C only** (`same_signature`): every user-header declaration against every declaration of the primary file and against `r->type`. Result and parameters one by one, after C's adjustment, a parameter's own qualifiers aside at every nesting, below that every level with its qualifiers and every bound (`same_unqualified_type`, `same_function`, ours; leaves are `f_identical_types`). A header declaration without a type and without a typed twin at its position is refused. `completed_signature`, `completes`, `behind`, `constant_bound` are gone.
- **(D), variables, C and C++** (`same_variable`): the same against `v->type`, the outermost array bound apart. The definition of a deduced (`auto`) or `constexpr` variable is read through `v->type`: its `declared_type` is `int` for `constexpr int k` under a header's `extern const int k;` and was refused [R].
- **Not compared, found by probing:** advisory attributes. With the routine flags compared, `warn_unused_result` on a header's declaration refused a plain definition with "is `int (void)` ... and `int (void)`" [R]; `same_function` now asks what `f_identical_types` asks of a routine (prototype, ellipsis, `this` fields, exception specification's presence, calling convention, alignment). Not `does_not_return`: it stands on the composite only (`added_noreturn` judges it; comparing it refused every header `_Noreturn` function) [R].
- **One report per function:** where (D) reports, the by-value walk over that function's types is left out (`differing_`): else `enum e` for `unsigned` gave two errors, the first saying that the header's function takes the enumeration (test-mutator's `own_text_redeclared_enumeration.c` expects one) [R].
- **S1.** A parameter variable is skipped (read with its function, judged by its position); another entry without a position is judged by the function or class that holds it (`holder_position`); one that none holds stays a header's. `report_by_value` falls back to the contract's line. Entities without a position that I found [R]: unnamed parameters, built-in typedefs, `__va_list_tag` and its members, built-in templates and their constants, implicit `operator new`/`delete`, namespaces, macros: all but parameters are the front end's own and name no type of the program [I].

## Checks [R]

- Auditors' 900 probe files (four rounds), h2e against final: 40 newly refused, all pairs of B1/B2 or row bounds (`hd_row/b`, without an annotation, among them); 6 newly accepted, S1's `u_unnamed`, `v_c`, `v_cx`, `v_hdr`, `v_ptr`, `v_res`; `nr_multi/b`, `t_multinr` still exit 3 (auditor's N4, unchanged).
- **Every test and doc example of the tree** (13216 files, 24764 runs, no-prover hook; binary before the last three relaxations): verified 7171, error 10839, rejected 6754 runs; verified and `error` all reach Silicon (25 vlibc fixture runs needed `h2-wt` as cwd); rejected runs match `base` but for 330 without a baseline text and 32 vlibc: against h2e 4 differ, the row tests (`own_text_structure_row_{caller,nested,unsized,vla}`): new message, same tag and line. Then every test with a quoted include (962 runs) through the two later binaries: 0 differ.
- `drafts.py` 151 of 151. `--selftest` 1460. `format.sh --check`: 177 files conform. Build without warnings.
- **Not run:** Silicon (but the two probe runs below), regeneration, `run_tests.py`, `check.sh`, `run_contracts.py`, lint, mutants.

## For the orchestrator

1. **Two user headers that declare one function differently, the `.c` file only calling it** (`S/edg-backend-6/probe/hh/`): `h1.h` `unsigned get(void) CERASTES_REQUIRES(true);`, `h2.h` `enum e {A, B}; enum e get(void);`. `a.c` includes h1 and returns 7; `c.c` includes h2 then h1 and `switch`es: **both verified by Silicon on h2f, linked exit 3** (h2e verifies `c.c` too; with h1 first it is refused, `conversion`). (D) does not run: the `.c` file declares nothing. Item 29 trusts it in words ("a file that opens other files ... or in another order"), so inside the claim there is no hole [I]. To refuse it anyway: compare the user-header declarations with each other when there are two (drop the `mine == nullptr` return); a change of rule text, so not built.
2. Refused and intended, for item 30 and the page: `unsigned` in the header and an enumeration in the definition; `int (*p)[]` against `int (*p)[5]`, both ways (item 30 has both).
3. New tests worth having: `warn_unused_result` on the header's declaration (must verify); `extern const int k;` with `constexpr int k` (C++, must verify); `const` parameter, array/pointer and typedef spellings (must verify); an unnamed parameter of a by-value structure in a `typedef` (must verify, C and C++).
4. Counsel's S1 (a redeclared C library function with an enumeration result) is outside these files' rule and I did not probe it.

No process of mine is left. State: `S/edg-backend-6-state.md`.
