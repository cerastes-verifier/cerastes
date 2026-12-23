# edg-fork report 2: the series is committed on `cerastes-fntype` (tip `59c521cb6e`), nothing pushed

Times 21:13 to 21:36 UTC, 2026-12-21. Fork worktree `.claude/worktrees/m4.7-fork` (clean), from the pin `f6ef17b29e`.
The owner's clone is still on `cerastes` = `f60b5cabed`; only the worktree and the branch were added.

## Commits, with each test on its parent and on itself [R]

Parent runs: a minimal runner (`s1/edg-fork/sft.py`, `fn`/`fp` rules) on the parent's `cpfe`. Self runs: the same
runner and `edg-docker-test -W` (the real harness, `edg_x86_64` and `_cp`, recorded). Logs `s1/edg-fork/c<k>-*.log`.

| Commit | What | On parent | On itself |
|---|---|---|---|
| T1 `8449abf52e` | flag `RAF_TYPEDEF_FUNCTION_TYPE`, accepted positions, everything else refused; test attributes `edg::r_tpre`, `r_tany` | `GH-typedef-fn` 0/1, `-c` 0/3, `-err` 1/24, `-err-c` 1/4 pass (the two passing cases pin old behaviour) | 1/1, 3/3, 24/24, 4/4 |
| T2 `b79f89bc56` | a signature `R` names the result; `edg::r_tpost` | `-result` 0/1, `-result-c` 0/3, `-result-err` 1/8 (the unflagged attribute) | 1/1, 3/3, 8/8 |
| T3 `3e793816f6` | a redeclared typedef must repeat the list; macro `EDG_TYPEDEF_FUNCTION_TYPE_ATTRIBUTES` | `-redecl-err` 0/11, `-redecl-err-c` 0/2; `-redecl`, `-redecl-c` pass (accepted forms) | 11/11, 2/2, 1/1, 1/1 |
| T4 `59c521cb6e` | pending-change notes only (shorter titles, `allowed_words`); **no test** | | |

Related suites at the tip (`changes/GH-postfunc,GH-result-name,GH-reg,GH-spec-only,GH-typedef-fn`, both configurations):
8 `PASS--OUTPUT MISMATCH` in `edg_x86_64`, none in `_cp`: `GH-reg`, `GH-postfunc`, `-c`, `-cls`, `-inherit`, `-inst`,
`GH-result-name`, `-unnamed`, the pin's known eight (`internal/notes/side-sessions.md`). I compared four of the diffs:
they differ only by the ` (0xXX)` suffix. `GH-postfunc-err*`, `GH-result-name-err*`: unchanged.
`edg-collect-changes --check` on my three notes: only `invalid tag 'GH #?'` (the earlier series has the same).

## Refused (each in `GH-typedef-fn-err`, `-err-c` or `-result-err`)

Pointer, reference and pointer-to-member typedef; alias-declaration; block typedef; member typedef (also of a class
template, with an instantiation naming it); typedef in a function template; several names (flagged declarator first,
second, or followed by `*p`); function returning a pointer to function (inner and outer list); `(F)(int)` and
`(F(int))`; unflagged attribute; undefined name and non-condition argument; parameter of function type inside a typedef;
template-argument type-id; cast type-id; pointer in a trailing return type; prefix position; after the declarator-id;
no prototype (C17) and identifier list. Redeclaration: other condition, other attribute, one side without any, one
more, other order, through another typedef name, after a using-declaration, by an alias-declaration, reopened namespace,
and without `RAF_MUST_MATCH`.

**Accepted:** `F(params) attrs;` at file or namespace scope (`extern "C"` too), also variadic, `noexcept`, `const`
qualified, trailing return type (attribute before `->`, no result name). On a function declaration a flagged attribute
behaves as before.

## Choices you may want to change (all fail closed)
1. `(F)(int x)` and several names are refused, as the briefing listed, although EDG accepts `int (f)(int) [[a]]` and
   attributes on one declarator of several functions.
2. A later declaration **without** the list is an error too (the plan's "not equivalent"); functions with
   `RAF_MUST_MATCH` allow it. It applies to every flagged attribute, with or without `RAF_MUST_MATCH`.
3. The target of a flagged attribute cannot have a switch on `r` (registration is an internal error otherwise).
4. The feature macro has no fork test (a macro of EDG's header). Part E's `register_attributes.cpp` should
   `#error` without it and set `RAF_TYPEDEF_FUNCTION_TYPE` on `requires` and `ensures` only.

## For record 0076 and the reader: where EDG copies, merges or drops the list
- [R] Attached to the declarator's own `tk_routine` entry. A typedef of a typedef, `decltype`, `auto`, template type
  deduction and `id<F>::type` keep the chain to it (probe `s1/edg-fork/p7.cpp`).
- [R] Redeclared typedef: the first type is kept; T3 checks the list.
- [R] **Redeclared variable: the composite type, silently.** `extern F *p; extern int (*p)(int);` gives `p` a plain
  `tk_routine` with no attributes; plain then `F` gives `F`; `F` then `G` gives `G` (`p8.c`, `p7.cpp` lines 23, 24).
  Parameters take the definition's type (line 28). A function's `F *ret(); int (*ret())(int);` kept `F`.
- [R] `composite_routine_type` (`types.c`) either returns one of the two routine entries (attributes and all, possibly
  no longer under a typedef) or allocates a new one without them.
- [R] `?:`: `c ? a : g` (F*, G*) is typed `F *`, `c ? h : a` (plain, F*) plain: the first arm wins.
- [R] **`F *`, `G *` and `int (*)(int)` are one type to EDG:** `F *ar[] = { a, g };` has no diagnostic. [I] no cast
  node either. Rule 4 has to compare K of the source and the destination itself, and `?:` K per arm.
- [R] A using-declaration after a typedef of the same name, or a using-directive bringing a second one, is not
  compared (only the typedef-after-using order is); lookup picks one.
- [R] `F f;` does not give `f` the attributes; after `F f; int f(int x) {...}` the address of `f` prints as plain, so
  "a function declared through a contract type" may not be visible from the routine's type alone.
- [R] `copy_type_full` shares the attribute list. [I] template substitution copies no attribute from a routine type
  (`templates.c`, only `ak_conditional_explicit`); a namespace-scope typedef is never dependent.
- Not examined: modules (IFC), multi-translation-unit correspondence.

My reading [I]: no wrong "verified" follows from the merges as long as the reader takes K from one place per entity
(its final declared type) and proves and assumes against that same K; a silently lost contract then only weakens what
a caller may assume and makes the implementer meet the empty precondition. The plan's `annotation_mismatch` covers
parameters only; whether variables and results need it is your call.

## Also
- Upstream note: section 5.16 added to `internal/upstream/attribute-registration.md` (uncommitted, yours to commit).
- Builds of mine used `ninja -j 6`; `edg-docker-test` rebuilt and ran at its default parallelism (it has no job option).
- Scratch and `tests/runs` in the fork worktree removed; `build/` (956 MB) left for session 3. No process or container
  of mine is running.
- Remains for session 3: the two 64-bit suites on the box, cerastes against the series in `m4.7-edg` (not built here
  at all, so the fork has not been compiled in cerastes's macro configuration), Audit F, the merge into the fork's
  `cerastes`, the suites again; the pin move.
