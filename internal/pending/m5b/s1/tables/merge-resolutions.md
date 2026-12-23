# M5b session 1: the merge of upstream 5f9fcbce53 into the fork (merge commit 81af5f444b, parents c7c4769bca, 5f9fcbce53)

Clone /home/matt/Documents/cerastes/edg-compiler, worktree .claude/worktrees/m5b-fork, branch cerastes-m5b.
`git -C <clone> show --remerge-diff 81af5f444b` shows the two conflict resolutions (72 lines) and nothing else.

## 1. Textual conflicts (2)

### 1.1 src/statements.c, compound_statement_full, the C-mode branch of the statement loop
- Upstream (0ab92500fd, GH #674): after the declaration-or-statement, `if (p_start_pos == &gnu_extension_pos) p_start_pos = NULL;`
  (the address of a local of this iteration must not stay behind).
- Fork: at the same place, `finish_spec_only_statement(...)` when the iteration scanned injected spec-only code, then
  the injected token cache is flushed (`flush_past_token_cache_terminator`).
- Resolution: both, upstream's first (directly after the statement, as upstream has it), then the fork's two blocks.
- Why: finish_spec_only_statement reads only the counted statements and prefix_attributes, never p_start_pos, and adds no
  statement; neither block depends on the other. The C++ branch needs nothing: upstream's other hunk of the commit is at
  the end of statement(), and the fork's change in statement() (spec_only_null_statement, case tok_semicolon) sets
  p_start_pos = NULL itself and does not return early past that hunk.

### 1.2 tests/expectations/edg_x86_64_cp/changes.log
- Upstream: 6 lines added (EDGcpfe17306, 21624, 22076, 22267, 25760, 27177). Fork: the GH-* lines.
- Resolution: both kept (87 lines = 81 of the fork + 6; no duplicate key); upstream's EDGcpfe27177 line before the fork's
  GH lines, where it sorts.

## 2. Silent overlaps: the 20 source files that both sides changed (besides src/Changes)

Method: every changed line of each side mapped to its function (EDG's closing `}  /* name */`), the two sets
intersected (script $S/m/funcs.py), and upstream's hunks read beside the fork's. Functions changed by BOTH sides:
declarator.c pointer_declarator and r_declarator; statements.c compound_statement_full and statement; templates.c
full_specialization (decls.h, il.h, il_def.h: adjacent declarations only). All other files: no common function.

| File | Upstream | Fork check or hook | Finding |
|---|---|---|---|
| statements.c | statement-start position cleared (0ab92500fd) | spec-only statements | 1.1 |
| declarator.c | a collapsed reference keeps its written spelling (97871b1ae8; typeref kinds trk_collapsed_*, only under CREATE_LEXICAL_TYPEREFS) | registered attributes of declarators, DI_IS_TYPEDEF_FUNCTION_DECLARATOR | declares_typedef_function_type asks derived_type == NULL; upstream only replaces an already non-NULL derived_type, so the answer is the same. Not reached differently. |
| templates.c | pack expansion dependence, type-transforming intrinsic substitution, concept correspondence, `__thread` for variable template instances and specializations | attribute rescans, must-match, substitution error; full_specialization: note_explicit_specialization(rp) | upstream's full_specialization hunk is on the variable path, the fork's on the routine path. No new caller or early return around a fork hook. |
| expr.c | subscript of array rvalue is an xvalue (CWG 1213), `auto(x)` mark, record_cast_* renamed, type-transform names start a type, padding builtins | spec-only name errors (scan_identifier), new/delete check, statement expression refusal, rescan failures | no common function; no new way to name a routine or variable that bypasses the checks. |
| exprutil.c | reuse of glvalue temporaries keeps the value category, reference-cast spelling, generic designators in rescans | requires_expr_satisfied_full (instance_param_types) | separate. New node kind built: enk_reuse_value only (no enk_variable/enk_routine builder that would bypass il.c's check_not_spec_only). |
| il.c | concept-id and designator comparison, cast-type typerefs dropped in copies, pragma list appends | lambda copy in attributes, check_not_spec_only in the four node builders | separate. |
| interpret.c | constexpr storage stacks: init_constexpr_stack, block reuse; destructors that were skipped now run (6def11fe3b, 5ab4e3931f) | RAF_NO_CONSTANT_EVALUATION in process_call_work, process_ctor_work, process_dtor_work | upstream changes no call path; destructor calls that now run go through the checked process_dtor_work (more refusals, not fewer). |
| overload.c | value_initialization gets fold_to_constant (constexpr temporary with destructor, cec8742746) | enable_if rescans, result binder scope | separate; folding goes through the interpreter, where the check is. |
| lower_il.c | zero_non_value_bits / padding lowering | lower_statement skips spec-only statements | separate. |
| c_gen_be.c | storage for objects of empty classes, rows of empty-class arrays | dump_statement skips spec-only statements | no new statement emission path; a spec-only variable cannot have a class type. |
| cp_gen_be.c | type-operator and collapsed-reference spelling, parentheses in template arguments, auto casts | spec-only statements and source-sequence entries generated to a discarded file | upstream's additions render types and expressions inside the existing statement and declaration routines; no new caller of gen_statement_full or walker of the source sequence list. |
| class_decl.c | masked copy/move functions and triviality | missing declarator, defaulted members, lambda capture fields | no common function. |
| symbol_tbl.c | member lookup: progenitors of the same subobject, direct bases only | parameter ids, scope numbers | separate. |
| decls.c, decls.h | is_type_start_full (type transforms), inline namespace redeclaration, check_variable_decl_modifiers extern, tuple-like (CWG 2386) | attribute attachment, spec-only forms, linkage specifications | no common function; a structured binding stays refused in spec-only code. |
| decl_spec.c | thread_local static data member templates | attribute and tag attachment | separate. |
| cmd_line.c | two xvalue flags | dump of registered namespaces | separate. |
| il.h, il_def.h, il_display.c | new typeref kinds, is_auto_cast, uses_direct_init_syntax | ak_registered | upstream's IL change is upstream's own; the fork's enumerator is unchanged. |

Upstream-only files read for the fork's sake: lexical.c (positions around line splices: 09b7f51abd, 6c5d71dffc),
disambig.c (`...` after a template argument), pragma.c (the pragma placement check is sampled, not dropped:
EXPENSIVE_CHECKING only). The fork changes none of them.

For Part E / T-U (an upstream behaviour, not a resolution): the new typeref kinds exist only under
CREATE_LEXICAL_TYPEREFS = DEFAULT_RECORD_FORM_OF_NAME_REFERENCE; cerastes's configuration has BACK_END_IS_CP_GEN_BE=0
and sets neither macro (cmake/EdgFrontEnd.cmake), so it should be FALSE there [I: not built].

## 3. Fix-ups after the merge commit
None so far (run M decides).

## 4. Checks at the merge commit
- Native stock build (clang-21) of 81af5f444b's tree: builds, 0 warnings in the log. ($S/m/stock)
- Every changes/GH-* test (139 files, 1976 runs: cpfe and cpfe-cp, every option set and case, --no_wrap_diagnostics
  --no_code_gen): output and exit status identical between c7c4769bca ($S/m/base) and the merge ($S/m/cmp-gh.py,
  $S/m/cmp-gh.txt).
