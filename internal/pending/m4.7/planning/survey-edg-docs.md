<!-- The planning of M4.7 (2026-12-21). A read-only survey: the EDG fork's attribute path for a typedef, the box suites and the pin, the contract reader, docs and test conventions. Tree: cerastes `main` at `6e27aaf7`, the fork at `f60b5cabed`. Nothing was built or run. Kept as the agent wrote it, for the briefings (`.claude/plans/m4-7-function-pointers.md`, section 0). -->

# Survey: contracts on a typedef of a function type

I built and ran nothing, so every behaviour below comes from reading code and recorded test output. `src/` lines are at fork tip `f60b5cabed`. cerastes pins `f6ef17b29e`, where `attribute.c` is about 1 line off near the functions cited.

**Four points for the plan**
- For a typedef, EDG does not even see a top-level declarator (Q2). Dropping `!is_typedef_decl` alone does nothing.
- If the fork accepts the attribute before cerastes reads it, I found no cerastes check that would report it. The flag and the reader must land together (Q9).
- A second typedef with a different contract would be dropped silently unless the fork compares the two (Q7).
- The pin lacks the upstream merge `92cf5497f3`; the fork's `cerastes` tip has it (155 commits ahead). Question 579 (`internal/questions.md:2140`) chose "series on today's pin, merge left to M5b". The same choice arises here.

## Part A: EDG fork

### 1. Registration
- **Structure:** `an_attr_registration` is `{name, sig, target, flags}` (`attribute.h:452-472`). The flags are `RAF_ENTITY_ATTACHED`, `RAF_MUST_MATCH` and `RAF_NO_CONSTANT_EVALUATION` (`attribute.h:412-430`).
- **Lookup:** `register_attribute_namespace` is at `attribute.c:1118`, `find_registered_attribute` at `:1159`. A match sets `ak_registered` and the signature (`:4153-4166`).
- **Validation:** `validate_registered_attributes` (`:1762-1825`) checks names, signature, target and unknown flags. `RAF_ENTITY_ATTACHED` needs target `r`. The other two flags and signature `R` need `RAF_ENTITY_ATTACHED`.
- **Target grammar:** the comment is in `an_attr_appl_descr` (`:480-560`): codes joined by `|`, with switches such as `:+x!`.
  - Codes: `T` `t` (switch `f`, function type) `c` `e` `E` `r` `v` `p` `d` `u` `n` `s` `l` `a` `C` `0`.
  - A function type would be `t:+f!`. There is no typedef code; a typedef is `iek_type` too.
- **Why types are refused:** `registered_target_is_valid` (`:1644-1700`) falls to `default: ok = FALSE`. Its comment says "an attribute of a class template would be dropped when only one is kept for each attribute kind". That concerns tags, not function types [inferred].

### 2. Where the attributes go, and #1835
- **Not top level:** `r_declarator` sets `func_info = NULL` under `DI_IS_TYPEDEF_DECLARATION` (`declarator.c:7659-7662`). `function_declarator` then sets `is_top_level_declarator = FALSE`.
- **Second exclusion:** both scan sites also test `top_level && !is_typedef_decl` (`:3046` for C++, `:4664-4666` for all modes).
- **Scan order:** C scans only in `scan_declarator_attributes` (`:92`). C++ scans in `cplusplus_function_declarator_trailer` (`:3044-3055`) and hands the list back with `unscan_attributes` (`:3069`).
- **Result:** the attribute keeps location `al_post_func` and goes to `attach_type_attributes` (call `:276`). That function puts it directly on a `tk_routine` (`attribute.c:6197-6248`).
- **The error:** `attach_type_attributes` → `apply_one_attribute` (`:6000`) → `check_target_entity_match` (`:5535`). Case `'r'` needs `entity_kind == iek_routine`.
  - It then calls `report_bad_attribute_target` (call `:5740`), which issues `ec_wrong_entity_for_attribute` (`:5000`) and makes the attribute unrecognized.

### 3. The result name
- **Refusal:** `init_post_func_attr_context` (`declarator.c:59-89`) sets `ec_attr_result_name_not_allowed` when `post_func_attributes_are_attached_to_function` (`:37`) is false.
- **Issued in:** `scan_attr_result_binder` (`attribute.c:3531-3608`). `set_post_func_attr_context` is at `:3415`.
- **Scope:** `push_result_binder_scope` (`:3431`) pushes an `sck_func_prototype` scope. The result is parameter 1 of that scope, with type `ctx->dps->type`.
- **Level trap:** an unnamed `ensures(p)` gets the extra scope only if `ctx->error != ec_attr_result_name_not_allowed` (`:3603`). Unless the typedef case clears that error, its parameters are `{k,0}`, not `{k,1}`.
- **Parameters are in scope:** yes. The prototype scope is popped at `declarator.c:4669`, after the scan at `:4664`.
- **Needed change:** make the predicate true for a typedef's own function declarator.
  - `dps->type` already holds the return type there (`:7683`) [inferred for typedefs].
  - `func_info` is the local block, so the check against parameter names works [inferred].

### 4. The account
- **Code:** comment at `attribute.c:1189-1204`; entries at `:1238`; end-of-unit check in `attribute_trans_unit_wrapup` (`:1423-1461`), which issues `ec_unattached_attribute` (#1866).
- **"Applied" for a type:** `apply_one_attribute` calls `account_for_registered_attribute` before the target check (`:6019-6023`). An attribute left on a type is therefore already accounted for. Only the target check needs to accept it.
- **Limit:** the account cannot detect a type that is discarded later.

### 5. Functions declared through a typedef
- **First declaration:** `fn_t f;` keeps the typeref, so the parameter entries are the typedef's own. `remove_routine_typedef_if_needed` (`class_decl.c:16065`) copies only for cv-qualified types and for destructors or `operator delete`.
- **Merge:** `decl_routine` → `reconcile_routine_types` (`decls.c:5979`, call `:9816`) → `composite_type` → `composite_routine_type` (`types.c:15184`).
  - A parameter with attributes stops the other type from being used (`:15353-15357`); lists are joined by `composite_attributes` (`:15443`).
- **Members:** `check_typedef_function_type` (`class_decl.c:27995`) copies through `copy_routine_type_with_param_types` (`il.c:16074`). Parameter attributes are copied at `il.c:15802`.
- **Type-level attributes:** I saw nothing in `composite_routine_type` that merges them. `copy_type_full` does `*to = *from` (`il.c:15866`), so a copy shares the same list.

### 6. EDG tests
- **Location:** `tests/tests/changes/GH-<name>.sft.cpp` or `.sft.c`. This series uses `GH-reg*`, `GH-postfunc*`, `GH-result-name*` and `GH-spec-only*`.
- **Header:** `//type:`, `//options_all:`, `//require:INCLUDE_EDG_TEST_ATTRIBUTES 1`, `//cases:N`, `//match_regex:`; cases use `#if TEST_NUMBER == n`.
- **Recordings:** `.<name>.rto/default.<case>.1.txt` and `default.<case>.matches.txt` beside the test. Suite results are in `tests/expectations/<config>/changes.log`.
- **Test attributes:** `edg_test_attributes`, `attribute.c:13207-13222`.
- **Running** (`.agents/skills/edg-cpfe-build-test/SKILL.md`): `edg-docker-test --non-interactive changes/GH-postfunc`; add `-W` to record.
- **Tests that pin today's refusal:**
  - `GH-postfunc-err.sft.cpp:52` (typedef) and `:75` (alias)
  - `GH-postfunc-err-c.sft.c:22`
  - `GH-result-name-err.sft.cpp:47`

  They stay valid if the new flag goes only on new test attributes.
- **Series docs:**
  - `internal/upstream/attribute-registration.md`, with probes beside it
  - `src/Changes:1686-2020`
  - `src/pending_changes/gh-spec-only-*.txt`
  - `doc/source/ext_intf.rst:5051-5500`; the text at about `:5151` calls a typedef an error

### 7. Size of the change [inferred]
About 150 to 250 lines in `src/`, plus 5 to 7 tests. For scale, the series doc gives commit D +428 and commit E +478 lines, docs included.

| File | Functions to touch |
|---|---|
| `attribute.h` | the flag, and a feature macro like `EDG_SPEC_ONLY_ATTRIBUTES` |
| `attribute.c` | `validate_registered_attributes`, `check_target_entity_match`, a list comparison built on `equivalent_attributes` (`:3944`), `edg_test_attributes` |
| `declarator.c` | `r_declarator`, `function_declarator`, `cplusplus_function_declarator_trailer`, `post_func_attributes_are_attached_to_function`, `init_post_func_attr_context`, `scan_declarator_attributes` |
| `decls.h`, `decls.c` | a state bit if used (initialized near `decls.c:307`), `decl_typedef` (`:12506`) |
| other | `error_msg.txt:3692` wording, `ext_intf.rst`, a pending-changes note |

I would use a flag, not target `t:+f!`. That target would also accept pointers to functions, returned function types and lambdas.

**Traps**
- **Which declarator:** `DI_IS_TYPEDEF_DECLARATION` is passed down to parameters (`declarator.c:3701-3704`), so test `dps->declared_storage_class`. `typedef int (*fp)(int) [[…]]` differs only by `derived_type != NULL`, which `function_declarator` is not given.
- **Redeclared typedef:** `decl_typedef` keeps the first type when `identical_types` holds. In `types.c` I found attributes read only for `enable_if` (`:8985`), so a different second contract would vanish.
- **Template substitution:** `copy_type_with_substitution` copies only `ak_conditional_explicit` from a routine type (`templates.c:19358-19384`). Other attributes are lost.
- **Out of scope unless asked:** `using F = int(int x) [[…]]` takes another path (`type_name_full`, called from `alias_declaration`, `decls.c:17450`). Block-scope typedefs are excluded by `innermost_function_scope == NULL`.

## Part B: cerastes

### 8. Box suites and the pin
**Procedure** (`internal/notes/side-sessions.md:59-66`, `internal/notes/m5.md:153-156`)
1. On clang4, create `~/cerastes-edg-suites/tree` from a git bundle of the fork. The M4.5f3 session removed its copy (`internal/status.md:966`).
2. Run `run.sh <label> <commit> <64|32> <jobs> <filters>`. It does a clean build, then `edgy -j 48`.
   - Filters: `changes,regressions,imported,edg,cwg,stdlib`.
   - Configurations: `edg_x86_64` and `edg_x86_64_cp`.
   - Duration: 11 minutes for both.
3. Compare with `cmp_run.py`, against the expectations of the run's own commit.

The scripts are in `internal/pending/m4.5f3/s2/tools/fork/box/`.

**Rules**
- Clean build every run; containers are named `cerastes-edg-<job>-<pid>`.
- A new mismatch means no pin move (M5b's stop rule, `side-sessions.md:114`).
- Known at the old pin `f0ed5525af`: `cwg1835` and `cwg2881`. The upstream merge adds four upstream mismatches and `GH-postfunc-subst-error` cases 10, 11 and 14.
- Whether the 32-bit configurations are part of the gate is an open owner question.

**Moving the pin** (records 0066 and 0009)
- Commit on `cerastes` in `~/Documents/compiler`; never rebase or force-push. The owner pushes to `cerastes-verifier`.
- `third_party/edg` can fetch an unpushed commit through the remote `fork-local`.
- `scripts/edg_tree.py check` (`check.sh:85`) requires the organization URL, a clean submodule at its gitlink, and the pin contained in `origin/cerastes` or `fork-local/cerastes`. The second case reports `NOT YET PUSHED`.
- `check.sh:212` also runs `describe --verify-build`.

### 9. The contract reader
- **Collection:** `contracts_of(a_routine_ptr)` (`annotation_il.h:220`) reads only `r->source_corresp.attributes`, filtered by `is_contract` and `al_post_func`. A version for a type is trivial.
- **References:** `interpret_param_ref` (`annotation_il.h:164`) needs no routine. In `ensures`, parameters are level 1 and the result is `{1,0}`; in `requires` and `decreases`, parameters are level 0.
- **Encoding:** `encode_contract(a_routine_ptr, vir::Function*)` (`encode.cpp:10707`). `param_reference` (`:19425`) resolves by position into `cx_.fn->params`, and the result through `b_.result`.
- **Other callers of `contracts_of` in `encode.cpp`:** `contract_names_block_atom` (6484), `carries_pure_contract` (11355), `contract_instances_of` (14311), `lib_trust` (31151), `routine_has_contract` (32834), and 23692, 30553, 44570, 44624.

**Pointing it at a `tk_routine`** is feasible with a refactor [inferred]. What assumes a routine today:
- `function_of` (`:10060`) builds the shell from `check_signature`, `rname`, `decl_position`, `lib_trust`, and the `markers_` and `not_invalidating_` maps.
- `encode_contract` keys `cx_.routine`, `written_sites_` and `fn_measure_at_` by routine, and asks `is_main` and `routine_is_spec_only`.
- `expr_tree.cpp:101` (`nth_param`) reads `owner->type`.

The least invasive design is a bodiless `vir::Function` keyed by the typedef's routine type.

**Silent acceptance risk**
- `annotation_checks.cpp` calls `check_attribute` only for routines (5034) and statements (2868, 5009).
- `g_c.cerastes_attributes` is used only to mark exempt nodes (3559).
- The walker skips a named typedef's attributes for the routine and lists them as `on typedef` (`walker.cpp:766-787`).

**Text that states today's rule:** `annotations.adoc:124-129`, record 0006 line 68, record 0007 line 116, and `requires_on_typedef.cpp`. Its siblings are `requires_on_alias.cpp` and `requires_on_function_pointer.cpp`.

### 10. Docs and tests
**`pages/`**

| File | Title |
|---|---|
| `overview` | Overview |
| `installation` | Installation |
| `annotations` | Annotations |
| `ordinary-compilers` | Building annotated code with ordinary compilers |
| `verifying` | Verifying a program |
| `integer-semantics` | Integer semantics |
| `memory` | Memory and ownership |
| `error-messages` | Error messages |

**`pages/tutorial/`, in nav order**

| File | Title |
|---|---|
| `index` | Tutorial: verifying C with cerastes |
| `first-proof` | A first proof |
| `integers` | Integers do not wrap |
| `loops` | Loops |
| `calls` | Calls and contracts |
| `pointers` | Pointers and ownership |
| `structures` | Structures |
| `heap` | The heap |
| `arrays` | Arrays and quantifiers |
| `lists` | Predicates and a linked list |
| `trees` | A tree that owns its subtrees |
| `sequences` | What a list holds |
| `strings` | Strings |

`nav.adoc` has Overview and Installation, then the blocks Tutorial, Reference and Developer guide (`pages/dev/`, 8 pages). A new chapter needs a nav line.

**Examples** (`tests/README.md:995-1100`)
- They live in `examples/tutorial/<chapter>_<name>[_…_error].c` with an ordinary `// expect:` header. `run_tests.py` runs them by default.
- A page shows one only through `include::example$tutorial/x.c[tag=source]`.
- `scripts/check_doc_examples.py` rejects orphans and hand-written listings.

**Outcomes** (`tests/README.md:41-122`): `verified`, `error <category> @ L<n>`, `rejected <diag> @ L<n>`, `frontend-ok`, `frontend-error`, `frontend-warning`, `frontend-refused`, `golden`, `native-ok`.

**Error categories** (`:451-482`):
- `precondition`, `postcondition`, `check`, `invariant-entry`, `invariant-preserved`
- `overflow`, `division-by-zero`, `shift`, `conversion`
- `missing-return`, `termination`, `noreturn`
- `uninitialized`, `null-dereference`, `permission`, `lifetime`, `pointer-comparison`, `unsequenced`
- `invalid-free`, `leak`, `out-of-bounds`, `fold`

**Other header lines**
- `mode: c++20 | c23`: the default follows the suffix. `.c` tests run in both modes unless `c-only: <reason>`.
- `twin: <path>`: required under `negative/`. Every positive needs a twin or `twin-exempt:`. In `tests/scalar` and `tests/memory` the twin must expect an `error` and cover every mode (`:889-928`).
- `verify-options:` (closed list) and `timeout:` (long tests only).
- `Pins:` names the item a test pins. For `rejected` tests in `tests/memory/negative/` it also names the session that will re-expect them (`:930-934`).
- `Pre-registered from record NNNN (Part X), before any run: …` is a comment convention found in 5,945 files. It is not part of the header grammar.
