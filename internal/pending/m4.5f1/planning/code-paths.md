# M4.5f1 planning survey: the predicate and pure-function code paths (2026-12-05)

A read-only survey by an Explore or Plan agent of the planning session of M4.5f1, saved verbatim (the agent's final report). Claims tagged [read] were read by the agent at the cited lines; [inferred] ones were not run.

I ran nothing. The mapping from each message to its test comes from the `Pins:` comments and the message texts: an `expect:` line only fixes the tag and the line.

## 1. The `predicate` attribute today

**Where it is registered**
- `include/cerastes.h:64` defines `CERASTES_PREDICATE` as `[[cerastes::predicate]] inline` (`:82` is `inline` alone without the front end). `:62-63` define `CERASTES_FOLD` and `CERASTES_UNFOLD` as `[[cerastes::fold(X)]]` and `[[cerastes::unfold(X)]]`.
- `src/backend/register_attributes.cpp`: `:53-54` register `fold` and `unfold` with signature `(X)` on null statements; `:93` registers `predicate` on routines, with entity-attached and no-constant-evaluation flags.
- `src/backend/annotation_il.h:31-46,68-69`: `Annot::fold`, `Annot::unfold` and `Annot::predicate`.
- `src/backend/il_query.cpp:81-84`: `is_spec_routine` covers predicate, pure and the spec functions.

**What a predicate is lowered to: nothing.**
- The encoder's run loop at `encode.cpp:31733-31741` skips every spec routine (`continue`). Only a pure function with a body and a contract is read.
- Before that, `spec_routine_clean` (`:8067`) runs three checks: markers (`:12844`), structures by value (`:12819`), and globals or static locals (`:12732ff`).
- Static assertions in a predicate's memory region are exempt from the cross-check (`:31878`).
- No `vir::Function` is ever made for a predicate.

**Core refusals that do not name M4.5f1** (the task's filter would have dropped these):
- **fold and unfold in verify:** `annotation_statement`, `encode.cpp:23266-23271`. It refuses anything but `check` with `unsupported_statement`: "\"cerastes::fold\" here is not supported by \"cerastes verify\" (decision 0012)". **No verify test pins this**; a grep of `tests/{memory,scalar,vlibc,long,viper-smoke}` for FOLD/UNFOLD finds nothing.
- **A predicate called in a contract, invariant or `check`:** `encode.cpp:17877-17881` gives `call_in_annotation`. It is pinned by `tests/scalar/negative/reject_pure_predicate_call.c` (`expect: rejected cerastes-call_in_annotation @ L15`; its Pins line names M4.5f1).
- **`static` local in a predicate or pure body:** `:12757`, pinned by `static_local_predicate.cpp` (`unsupported_declaration @ L7`).
- **Global read in a predicate or pure body:** `:12782`. I did not look for its pin.
- **Front-end checks**, which stay: `annotation_checks.cpp:1097` `check_fold` (`fold_argument_not_call`, `fold_callee_not_predicate`), and `:1854-1931` (`predicate_and_pure`, `predicate_not_bool`, `contract_on_predicate`). These are pinned by `tests/annotations/negative/{fold_*,unfold_*,contract_on_predicate,decreases_on_predicate,predicate_*}.cpp`.

**Candidate Flips: messages that name M4.5f1**

Each entry gives the emitting line, the message, then the pin (file and `expect:`). All pin files are under `tests/memory/negative/` or `tests/scalar/negative/`.

- **`encode.cpp:16169`** `read_forall_function`: "… is a `predicate`: a quantifier reads a `pure` function (predicates: M4.5f1…)". Pin: `forall_reject_predicate.c`, `unsupported_annotation @ L15`. Its Pins line says "lifted by M4.5f1".
- **`:4809`** `reject_unread_function_markers`: "a `predicate` or `pure` function (M4.5f1 decides the markers…)". Pin (likely): `reject_owning_predicate.cpp`, `unsupported_annotation @ L7`.
- **`:12883`** `reject_markers_in_spec_function`: "…on a parameter of a pure or predicate function (decision 0042 item 4: M4.5f1 decides…)". Pins:
  - `reject_marker_pure.cpp` `@ L7`
  - `reject_marker_predicate.cpp` `@ L7`
  - `reject_not_invalidating_predicate.cpp` `@ L8`
  - all three `unsupported_annotation`.
- **`:12766`**: "\"cerastes::uninit\" on a local variable of a pure or predicate function (…M4.5f1…)". Pin: `reject_uninit_pure_body.cpp`, `unsupported_annotation @ L9`.
- **`:12840`**: "a pure function or predicate that takes or returns a struct by value (…M4.5f1…)". Pin: `reject_struct_value_pure.c`, `unsupported_declaration @ L12`.
- **`:8144`** (`pure_function_rules`): "it does not return `bool`, an integer or an enumeration (a pointer or a structure: M4.5f1)". Pin: `reject_pure_returns_pointer.c`, `pure_function @ L17`.
- **`:8184`**: "a parameter is not … (a structure: M4.5f1)". Pin: `reject_pure_struct_pointer_parameter.c`, `pure_function @ L13`.
- **`:8207`** (`read_pure_statements`): "(a statement after the `return`: M4.5f1)". **No pin found.**
- **`:8242`**: "its body declares a local variable or a type (…M4.5f1)". Pin: `reject_pure_local_declaration.c`, `pure_function @ L8`.
- **`:8258`**: "(an `if`, a loop, an assignment or another statement: M4.5f1)". Pin: `reject_pure_two_statements.c`, `pure_function @ L8`.
- **`:8646` (text), reported at `:8380` and `:8656`**: "a read through a pointer loaded from memory in a `pure` function (…M4.5f1…)". Pin: `reject_pure_body_loaded_pointer.c`, `unsupported_annotation @ L11`.
- **`:8666`** (`pure_clause_ok`): "a permission atom in the `ensures` of the `pure` function…". Pin: `reject_pure_atom_in_ensures.c` `@ L10`.
- **`:8703`**: "`owns`, `owns_range`, `owns_block`, `live` … in the `requires`…". Pins: `reject_pure_owns_in_requires.c` `@ L9`, `reject_pure_live_in_requires.c` `@ L9`.
- **`:8713`**: "a permission atom under a guard…". Pin: `reject_pure_atom_under_guard.c` `@ L9`.
- **`:8721`**: "a value clause that reads memory in the `requires`…". Pin: `reject_pure_requires_reads_memory.c` `@ L9`.
- **`:8750`** (`application`): "in a `decreases` (a measure applies no function: M4.5f1)". Pins: `reject_pure_call_in_function_decreases.c` `@ L15`, `reject_pure_call_in_loop_decreases.c` `@ L18`. All `unsupported_annotation`.
- **`:8004`** (`encode_measure`): "a measure that reads memory in a `pure` function (M4.5f1…)". **No pin found.**
- **`:17816`** (`call`): "… in the body of a `pure` function (…M4.5f1…)", about `cerastes_forall` in a body. Pin: `reject_pure_body_forall.c`, `unsupported_annotation @ L16`.
- **Pointer arithmetic, difference and ordering in a pure function's body or own contract** (question 451/493):
  - text built at `:2549`, `:2553`, `:2656`, `:13395`; reported at `:1958`, `:14399`, `:20597`
  - VIR backstop at `check.cpp:6080` ("…is M4.5f1's (record 0065 items 1 and 7…)")
  - check.cpp errors reach the user as `unsupported_expression` (`encode.cpp:32034-32048`)
  - Pins: `ptr_spec_reject_pure_forms.c` (L15 and L21 `unsupported_annotation`; L27, L33, L39, L47, L52 `unsupported_expression`), `ptr_spec_reject_pure_own_contract.c` (`@ L16`), `ptr_spec_reject_addr_value_positions.c` (L17, L24, L31, L38).
- **`check.cpp:6713, 6718, 6727, 6743`** (`pure_contract_rules`): "(record 0065 item 1 / 0062 item 3: M4.5f1)". These are VIR backstops, pinned only by self-test `rc` cases:
  - `selftest_cases33.inc:2027, 2036`
  - `selftest_cases43.inc:393, 403-433, 2202, 5988`

**Comment-only mentions (not rejections)**
- `reject_pure_restrict_parameter.c` (`@ L9`): the message does not name M4.5f1; only its Pins line does.
- The ports `tests/memory/verifast/carrays.c:7` ("Left out: the predicate `p` (M4.5f1)") and `struct_assignment.c:6` (`foo_ok`, `foo`, `bar`).

**M4.5f2 pins (not Flips)**
- `reject_pure_contract_cycle.c` (L12) and `reject_pure_mutual_recursion.c` (L11, L18), from `encode.cpp:9042, 9059`.
- `reject_owning_field_{recursive,mutual}.c`, from `encode.cpp:31417-31419`.

**M4.5f3:** 11 tests, about array values and lemmas.

## 2. How `pure` functions are lowered today

**Encoder** (`src/backend/encode.cpp`, 32,115 lines). The pure section runs from about `:8027` to `:9068`, roughly 1,040 lines:
- `spec_routine_clean` (`:8067`), `carries_pure_contract` (`:8087`), `pure_function_rules` (`:8101`), `read_pure_statements` (`:8196`)
- `encode_pure_body` (`:8325`), `read_pure` (`:8389`, which sets `f->pure`), `pure_clause_ok` (`:8651`), `application` (`:8730`, builds `Expr::Kind::Apply`), `check_pure_cycles` (`:8990`)
- How a call becomes an application: `call()` at `:17875-17879` sees a pure, non-predicate callee in a contract or annotation and calls `application(...)`.

**VIR** (`src/vir/vir.h`):
- There is no separate PureFunction type. `Function` carries `bool pure` and `const Expr* pure_body` (`:976-982`).
- `Expr::Kind::Apply` (`:585-592`) has `callee` and `args` (`:630-631`).
- `Builder::apply` is at `:1488`; `quantified_callee_offset` at `:1236-1250`.

**VIR checker** (`src/vir/check.cpp`, 7,788 lines): `apply` (`:6482`), `pure_body_rules` (`:6653`), `pure_contract_rules` (`:6705`), `application_graph` (`:6776`). About 370 lines.

**Lowering** (`src/vir/lower.cpp`, **32,155 lines**). There is no `src/backend/lower.cpp`.
- Naming: `pf_<name>__<id>` (`:69-70`).
- `function()` dispatches to `pure_function` (`:29400-29404`); `pure_function` itself is at `:30784` (about 120 lines) and builds a `low::LFunction`.
- Application rows: `apply_frame`, `apply_conjuncts`, `apply_node` (`:30316`), `apply_inv`, `apply_check`, about `:30028-30745` (about 720 lines).
- The definition check `pf_…__wf` is `wf_method` (`:31288`), whose pure branch is at `:31525-31541`. It is called for every pure function at `:943-947`.
- Who holds `lower.cpp`: the il-analyst role, one holder at a time (`internal/handoff.md:76`). The 24,893-line figure in `internal/notes/process.md:36` is stale.

**Emitter**
- `low::LFunction` is in `src/vir/lowered.h:290-321`; `LProgram::functions` at `:326`.
- `src/viper/emit.cpp:436` `function()` prints the head, the `requires`/`ensures` lines, an always-present `decreases` line and a body broken at self-applications. `emit()` at `:519` prints the functions before the methods.

## 3. Predicates, fold and unfold in VIR and the emitter: none

- A search of `src/vir` and `src/viper` for Predicate, Fold, Unfold, Unfolding and PredicateAccess finds nothing.
- `LExpr::Kind` (`lowered.h:78-98`) and `LStmt::Kind` (`:209-223`: Assign, Assert, Call, If, While, Goto, Label, Block, Comment, FieldAssign, Exhale, CaseSplit) have no predicate, fold or unfold node.
- The prelude (`src/viper/prelude.cpp`) declares no predicates. It has fields `v_<t>`, `d_<t>`, `tok` (heap programs only) and `lv`; `domain Block` with 8 functions plus `GB_*` constants and 4 axioms; and the prelude functions (`c_div`, `c_rem`, bitwise and so on).
- Ownership is field permissions throughout; `pf_` functions read with `acc(..., wildcard)`.
- The only Viper predicates in the tree are smoke tests: `tests/viper-smoke/ok.vpr:8-34` (`predicate cell`, `fold`, `unfold`, `unfolding … in`) and `fail_kinds.vpr:20,78-85`.
- The driver already maps `fold.failed`, `unfold.failed` and `predicate.not.wellformed` (`src/driver/silicon_output.cpp:34-35,41`; `scripts/run_tests.py` `_VIPER_ERRORS`).

## 4. `include/cerastes.h` vocabulary

**Macros (`:55-71`)**
- `CERASTES_REQUIRES`/`PRE`, `ENSURES`/`POST`: contracts.
- `INVARIANT`, `DECREASES`: loop clauses (`DECREASES` is also a function contract).
- `CHECK`, `FOLD`, `UNFOLD`: statement annotations.
- `PREDICATE`, `PURE`: function markers.
- `OWNING`, `OWNING_N(n)`: owning pointer parameter or field.
- `UNINIT`: a local without an initializer.
- `REF_TO_UNINIT`, `MUST_INIT`: initialization markers.
- `NOT_INVALIDATING`: the callee leaves what the pointer reaches in place.

**C functions (`:114-135`)**
- `cerastes_owns`, `cerastes_reads`, `cerastes_live`
- `cerastes_owns_block`, `cerastes_owns_vlibc_block`, `cerastes_zeroed`
- `cerastes_owns_range`, `cerastes_reads_range`, `cerastes_forall`, `cerastes_old_`
- plus the macro `cerastes_old(e)` (`:137`)

**C++ (`:143-169`):** `cerastes::owns`, `reads`, `live`, `owns_block` (1 and 2 arguments), `old`, `forall` (the lambda form, which verification does not read), `owns_range`, `reads_range`.

**How statement annotations are written and found**
- `CERASTES_CHECK(e);` is an attribute on a null statement. `INVARIANT`/`DECREASES` go before the loop, on the iteration statement.
- In the IL, `a_statement::attributes` is read through `classify` and `arguments_of` (`annotation_il.h:57-106`).
- The encoder reads them in `check_attributes_statement` (`encode.cpp:28446`) → `annotation_statement` (`:23263`), and loop clauses in `encode_loop_clauses` (`:23302`).

## 5. The Viper lint

**Where and how big:** `scripts/lint_viper.py`, 13,488 lines. Its tests are `scripts/test_lint_viper.py` (21,792 lines).

**What it knows today**
- There is no whitelist keyed on declaration kind. `predicate` is in `TOP_KEYWORDS` (`:313`) and `CLAUSE_END_RE` (`:288`, with `fold`, `unfold`, `apply`, `package`).
- `declarations()` (`:370`) records a predicate as a `Decl`, but no rule inspects `kind == "predicate"`, so a bodyless (abstract) predicate is not refused today.

**What it would need for predicates, fold and unfold**
- **Map entries for fold and unfold lines.** These are not check lines: `CHECK_LINE_RE` and `KIND_IDS` (`:298-305`, keyed on line kind) do not cover them, and `check_lines` is built at `:12998-13013`. A `fold.failed` row therefore has nowhere to map today. `DRIVER_CATEGORIES` (`run_tests.py:366`) has no fold category, though `permission` exists.
- **Predicate access as a read.** `HEAP_READ_RE` (`:7206-7207`) counts `acc`, `perm`, `.field` and `pf_(` as reads, but not a predicate access.
- **`unfolding` and `acc(P(…))` in `pf_` functions.** The `pf_` rules forbid them in `requires` (`pf_requires_problems`, `:11695`), and `unfolding` is also forbidden in offsets (`:7946`).

I have not shown that the lint would accept emitted predicates; that needs a run.

**VIR self-test**
- `src/viper/selftest.cpp` (2,100 lines) plus 46 `selftest_cases*.inc` files (69,593 lines), included at `:1525-1570`.
- It builds VIR by hand. `lc(name, doc, build)` makes a lowering case: it emits `.vpr` with `// expect:` lines and Silicon runs it through `run_tests.py`.
- `rc`, `rl`, `ru` and `rh` make rejection cases (`:607-630`).
- To add cases, write a `define_*()` in an `.inc` file and call it from the list at `:1887-1983`. The pure cases are in `selftest_cases33.inc`.

## 6. Tests layout

**File counts (one level)**

| Directory | Files |
|---|---|
| `annotations/{contracts,header,macros,negative,regressions,spec_functions,statements,warnings}` | 64 / 4 / 6 / 281 / 10 / 24 / 24 / 2 |
| `differential/verifast` | 8 |
| `edg-smoke` | 5 |
| `il/{contrast,g1,inventory,m3,verifast-plain,walker}` | 34 / 10 / 18 / 30 / 12 / 6 |
| `long/memory` | 3 |
| `memory` | 1,146 |
| `memory/negative` | 2,585 |
| `memory/verifast` | 14 |
| `scalar` | 376 |
| `scalar/headers` | 5 |
| `scalar/negative` | 1,251 |
| `viper-smoke` | 4 |
| `viper-smoke/memory` | 991 |
| `vlibc` | 33 |
| `vlibc/headers` | 1 |
| `vlibc/negative` | 99 |

**Where pure and predicate tests live:** there is no `tests/pure/` or `tests/predicates/`. Files named `*pure*`:

| Directory | Files |
|---|---|
| `scalar` | 13 |
| `scalar/negative` | 41 |
| `memory` | 22 |
| `memory/negative` | 75 |

- Predicate-named verify negatives: `memory/negative`, 5 files.
- Front-end predicate tests: `annotations/spec_functions/predicate_*.cpp` and `annotations/statements/{fold_unfold,template_fold_unfold}.cpp`.

**VeriFast ports:** they are in `tests/memory/verifast/` (14 files). There is no `cell.c` port and no placeholder: an exact `find` turns up only unrelated `cell_*.c` tests. `internal/differential.md` does not exist.
- The source is `~/Documents/verifast/examples/cell.c` (86 lines), per `internal/pending/m4-replan/d-port-sources.md:6`.
- The milestone row is `plan.md:202`, and the open notes are in `internal/notes/m4.5f.md`.
- `tests/differential/verifast/` holds only C++ template originals, per its README.
