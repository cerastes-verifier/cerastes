# M4.5f3 planning survey: the EDG fork and what ghost code needs from it (2026-12-10)

A read-only Explore agent's report (Opus), kept verbatim below this line. Nothing was built, fetched or run. Line numbers are for the pin `f0ed5525af`. The plan cites its sections 3 (how attribute arguments are parsed, the entry points), 4 (spec-only models) and 5 (placements).

---

I've answered all eight questions. Nothing was edited, built, fetched or run; the only commands were greps, reads and read-only git. Source line numbers are for the pinned EDG commit `f0ed5525af`, read from the cerastes worktree's submodule. The compiler clone's working tree is on another branch, so its files don't show the pin.

The short version: **R7 (spec-only entities) is not implemented at all.** Neither EDG upstream nor the fork has C++26 contracts. Registered attributes cannot sit on a file-scope `[[...]];`. Raw `[[cerastes::...]]` is not silently ignored by gcc/clang under `-Werror`: the harness's canary relies on gcc and clang warning on an unknown scoped attribute, so annotations only stay invisible to other compilers through the macros.

Path prefixes (all absolute):
- **W** = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5/`
- **E** = `W/third_party/edg/src/`
- **D** = `W/internal/upstream/attribute-registration.md`

---

## 1. The upstream draft (D)

**R1..R8, quoted in full (section 4)** [read: D:122-135]:

| # | Requirement | What unmodified EDG offers (`9847356d`) | In the series |
|---|---|---|---|
| R1 | An external tool registers its own namespace and attribute names, without editing `attribute.c` | Nothing: namespaces are a static list (`attribute.c:970-977`). Unregistered ones can be recorded as raw tokens behind a build macro, with a warning (B.1, B.3) | **B**: `register_attribute_namespace`, kind `ak_registered`, closed namespaces |
| R2 | Placement on every entity and statement kind a specification can attach to (contracts, invariants, ghost statements, spec-only declarations, base class, parameter, lambda) | Mostly. 17 kinds recorded (B.4). Not accepted: attributes on template parameters (misparsed), before or after the word `concept`, or inside a requires-expression | **B** (target check, no silent drop), **C** (null and iteration statements), **D0**, **D** (after the parameter list, on the function). Template parameters, concepts and requirements: not changed. Classes and enumerations: not allowed as targets of registered attributes (section 7) |
| R3 | An attribute survives redeclaration, merged by a per-attribute policy (accumulate or must match) | After the parameter list: the IL keeps one declaration's attribute, on the type, and drops the others (B.2). Prefix: accumulates | **D**: `RAF_ENTITY_ATTACHED` (accumulate) and `RAF_MUST_MATCH`; **F**, **G**, **I** for class-template members and specializations |
| R4 | Arguments are C++ expressions that EDG looks up, overload-resolves and type-checks, with errors at the attribute's own line | Yes, for attributes with an expression signature (`enable_if`, `assume`) (B.3a) | **B**: any signature in the existing notation, including `(Xb)` and `(X)` |
| R5 | Scopes and binders: parameters, `this`, the result, pre-state, quantifier variables | Parameters, `this` and lambdas: yes. Pre-state needs nothing. A binder for the result: no | **E**: signature code `R`; **H**, **I**, **J** for member functions, lambdas and substitution |
| R6 | Dependent arguments in a template prototype, substituted ones in each instance | Yes for expression-signature attributes (B.3b) | **B**, **F** (class parameters), **J** (fails closed) |
| R7 | Spec-only entities: type-checked, in name lookup, flagged so a back end never emits them, without storage | No marker; an attributed field still takes storage (B.4) | **Not implemented.** cerastes marks predicates and pure functions with attributes and handles them itself |
| R8 | Diagnostics for a misplaced attribute or an attribute on the wrong entity | Descriptor target strings do this for built-in attributes, but in clang and GNU modes only as a warning, and some placements are dropped silently | **B**: always an error for a registered attribute; the attribute account |

**5.3, registration (commit B `ae98d79a22`)** [read: D:195-260; E/attribute.h:386-490]
- **What an embedder registers.** It calls `register_attribute_namespace(&ns)` before `edg_main`.
  - The namespace record holds a name, flags (`RANF_CLOSED`: an unknown name in the namespace is an error) and a NULL-terminated table.
  - Each table row is `{name, sig, target, flags}`.
- **Argument kinds (`sig`).** These use EDG's existing notation [read: E/attribute.c:122-174]:
  - `X` / `Xc` / `Xe` / `Xce` (unevaluated or evaluated expression; conditional-expression precedence), with suffix `b` for a contextual conversion to bool;
  - `t` (type-id), `ci` / `ct` (constants), `n` (identifier), `sn` / `sx` (strings), `*` (raw tokens);
  - `?` (optional) and `+` (repeated);
  - `R`, new in commit E (an optional result name).
- **Placement kinds (`target`).**
  - Allowed: `r` routine, `v` variable, `d` field, `p` parameter, `s` statement (switches `:+n!`, `:-n!`, `:+i!`, `:-i!`), and also `u n l a C E` [read: E/attribute.c:1656-1662].
  - Rejected at startup: `t`, `c`, `e`, `T`, `0`, a `W` prefix, and any switch without `!` [read: E/attribute.c:1633-1689, 1751-1815].
- **Flags.** `RAF_ENTITY_ATTACHED`, `RAF_MUST_MATCH`, `RAF_NO_CONSTANT_EVALUATION`.
- **In the IL:** kind `ak_registered` with typed arguments.
- **"Never dropped silently":** an error in every mode, plus a translation-unit-end account (`attribute_trans_unit_wrapup`).

**5.4, statement properties (commit C `0dfcd606d8`)** [read: D:262-277]
- The `s:+n` / `s:-n` / `s:+i` / `s:-i` switches are added.
- In C99 and later, an attribute in front of an iteration or selection statement is moved off the front end's generated block onto the statement itself [read: commit diff at E/statements.c ≈4134-4147].
- **What the IL holds:** the attribute list on the statement itself, `a_statement.attributes` [read: E/il_def.h:16547-16549]. Each entry is an `ak_registered` `an_attribute` (`namespace_name`, `name`, `syntactic_location`, `arguments`, where an argument is `aak_expression` with an expression tree) [read: E/il_def.h:3162-3240, 2749-2765].
- A template's statement attributes are re-scanned with the body for each instance (B.3d; D:594-597).

**5.8, naming the result (commit E `0687d72bb2`) — the binder mechanism** [read: D:339-365]
- How it parses:
  - Signature `"(R,Xb)"`. If the arguments start with `identifier ,`, the identifier names the result; otherwise the first argument is the condition.
  - It is only allowed after the parameter list of a non-block-scope function whose return type is not void or deduced. There are 4 error codes for the other cases.
- How it is represented:
  - In the IL the result is `enk_param_ref` with `param_num` 1 and `levels_up` 0; the real parameters are `levels_up` 1.
  - The name is stored as an `aak_token` and is ignored by must-match comparison.
- Entry points in the fork:
  - `a_post_func_attr_context` and `set_post_func_attr_context` [read: E/attribute.h:523-543; E/attribute.c:2849-2868].
  - `push_result_binder_scope` pushes a copy `sck_func_prototype` scope with `outside_parameter_list` and `is_result_binder_scope` set [read: E/attribute.c:2871-2887; E/scope_stk.h:1065].
  - `scan_attr_result_binder` declares the name via `add_to_param_id_list(...)` with `param_num = 1` [read: E/attribute.c:2971-3048; E/symbol_tbl.c:16708].
  - The scope is popped at the end of `scan_attr_arg_list` [read: E/attribute.c:3072-3085, 3248-3252].
- Declarator side: `post_func_attributes_are_attached_to_function` and `init_post_func_attr_context`; `scan_declarator_attributes` sets the context around `scan_attributes(al_post_func)` [read: E/declarator.c:37-89, 154-160, 174-182; second site at 3043-3053].
- Supporting fixes: `this`-lookup skip in E/overload.c:13304 (commit H); `check_named_results_of_instance` [E/attribute.c:3331].

**Section 6, what the embedder gets** [read: D:501-563]
- `ak_registered` entries carrying namespace and name.
- Entity-attached attributes on `routine.source_corresp.attributes` with `al_post_func`, propagated to templates and instances with substitution.
- Parameters as `enk_param_ref` (`levels_up` 1), the result as `param_num` 1, `this` as `param_num` 0.
- Statement attributes on the statement.
- Every misplacement is an error, so the IL that reaches the back end is complete.
- No `cerastes` string anywhere in EDG.

**Section 7, the 12 known limitations** [read: D:565-632]
1. Member-template prototypes in already-existing class instances miss attributes that are only on an out-of-class definition.
2. Explicit specializations of member templates with must-match attributes are errors.
3. Lambdas in function-template contracts cannot name template parameters; generic lambdas there are errors.
4. Function parameter packs in declaration attributes are rejected.
5. Must-match uses EDG's expression equivalence, which gives false mismatches.
6. GNU emulation duplicates `extern "C"` routines.
7. No class, enum or type targets.
8. Only the post-list form is `al_post_func`; prefix forms scan before the parameters exist.
9. No result name for void, deduced or trailing return types, constructors, destructors or conversion functions.
10. Names in an attribute in front of `for` are looked up before the init-statement.
11. Modules drop registered attributes.
12. **Not provided: spec-only declarations (R7)**; `cp_gen_be` printing; IL version bump; other merge policies; a hook macro or option.

**Appendix A rows on ghost material** [read: D:883-901, 929-930]

| Feature | One possible C++ form | Status |
|---|---|---|
| Predicates | `[[cerastes::predicate]]` function | in plan; the input/output split is open |
| Lemmas | `[[cerastes::lemma]]` function | not in plan |
| Ghost fields, variables, globals | "declaration marked spec-only (R7); or ghost state modelled outside the object" | open (question 4) |
| Inductive types, pattern binders (`?x`) | "no obvious C++ form" | "open design point for cerastes, not EDG" |
| open / close, assert | `fold` / `unfold` / `check` on a null statement | in plan |
| Lemma calls, ghost assignment, leak | "attributed null statement" | open |

- A.3 says ghost declarations need "entities that take part in lookup and type checking but are never emitted (R7)".
- A.3 says ghost statements go "on a null statement (and on a declaration statement for ghost variables)" and "possibly (ghost locals)".

**Is R7 implemented? No.**
- Summary item 5: "not implemented and cerastes does not need it yet" [read: D:65-70].
- Open question 4: "a flag on the IL entity honored by layout, or should tools model ghost state without ghost fields?" [read: D:671-672].
- Evidence probe `ghost_field_layout.cpp`: `sizeof(S)` is 8 where 4 was asserted ("8 == 4"); the attributed field is ordinary [read: D:1240-1243, 1341].
- Decision 0007 lists it as cut: "spec-only entities (phase 5, R7), which are needed from M4.5 on" [read: W/internal/decisions/0007-edg-attribute-registration.md:261].
- **What it would take**, from the earlier draft's "Phase 5" [read: `git show ba543a03:internal/upstream/attribute-registration.md`, lines 498-505]:
  - a flag on the IL entity, set by a descriptor flag, so that back ends, EDG's code generators, layout and `sizeof` skip it;
  - "For functions, classes and variables this is a flag only. For a field it changes the layout, which is a larger change."
  - It was planned as an optional "PR 6", with "layout code for phase 5. Not yet written."
- The nearest thing that does exist is fork commit P (`RAF_NO_CONSTANT_EVALUATION`), which only stops compile-time evaluation of calls [read: D:471-499].

## 2. The EDG clone at `~/Documents/compiler`

- **Checked-out state** [read: git]:
  - The checked-out branch is **`219`**, not `cerastes`. HEAD is `2a812a29d4` ("Add self-compilation tools and CI runners [GH #219]").
  - `git status --short` prints nothing (clean). The stash has entries from other branches (cir, boost, macos_clang).
- **The `cerastes` branch:**
  - Its tip is `92cf5497f3`, which is **not** the pin `f0ed5525af`. The pin is an ancestor, 153 commits behind.
  - Those 153 are an upstream merge `6cd339c21f` (of `7d987c9fcd`, 2026-12-05) plus two test-maintenance commits, `cb9505dd04` and `92cf5497f3`.
  - The top 40 of `git log --oneline -40 cerastes` are those three plus 37 upstream commits (`7d987c9fcd` … `6a2cd7e1c0`).
- **The pin:**
  - `cerastes-verifier/cerastes` equals `f0ed5525af`, so the local branch is unpushed past the pin.
  - The submodule `W/third_party/edg` is at `f0ed5525af` (`7.0-95-gf0ed5525af`) in both the worktree and the main checkout.
  - Since the pin, the upstream merge touched `attribute.c` (+71), `statements.c` (+1539), `expr.c`, `decls.c` and `declarator.c`. Line numbers below are therefore for the pin.
- **The series.** The first-parent log of the pin shows the merges. The 26 non-merge commits in `main..f0ed5525af` are:
  - the series proper: A `822c8f35f8`, FILT `86b5465978`, B `ae98d79a22`, C `0dfcd606d8`, D0 `5acfa7f720`, D `5d53cc9a91`, F `8b4d48ff56`, E `0687d72bb2`, G `f1d201885f`, H `fa150e01c7`, I `207da5dffd`, J `88916714e6`, K `23f55e3628`, then `c539de4101`, L `3b97dcf3eb`, M `45954e8d6d`, N `2c423db33d`, P `b9519388ea`;
  - bug-fix branches: `35e10894c9`, `46d897f6b0`, `1419c40a6d` (enable_if packs); `cca18c33c5`, `7b4d725551`, `b49d77f810`, `3f91f945f9` (macOS); `3b05dd5c43` (branch 0022).
- **Files touched.** The merge-base with local `main` is `ec2f12cffa`. `git diff --stat ec2f12cffa f0ed5525af` gives 37 files, +4518 −101:
  - src: `attribute.c` (+1741), `attribute.h`, `templates.c` (+759), `il.c` (+402), `Changes`, `scope_stk.c/.h`, `declarator.c`, `overload.c`, `decls.c`, `expr.c`, `class_decl.c`, `templates.h`, `il.h`, `interpret.c`, `error.c`, `error_msg.txt`, `decl_spec.c`, `symbol_tbl.c/.h`, `statements.c` (+8), `exprutil.c`, `fe_wrapup.c`, `il_def.h`, `il_display.c`, `cmd_line.c`, `cp_gen_be.c`, `fe_init.c`, `pending_changes/…`;
  - also `doc/source/ext_intf.rst` and `il.rst`, `dev_tools/.../filter`, and macOS bases and cmake files.
- **Where each piece is implemented:**
  - **Registration and argument parsing:** E/attribute.c (`register_attribute_namespace` 1112, `find_registered_attribute` 1153, validation 1558-1815, `scan_attribute` 3510-3644 with the registered branch at 3575-3600, `scan_attribute_args` 3257, `scan_attr_arg_list` 3051, `scan_attr_expr_arg` 2488). The expression parser is E/expr.c:35576 `scan_expr_for_attribute`.
  - **Binder:** see §1, 5.8.
  - **Statement attributes:**
    - E/statements.c:7840-7845 (scan in `statement()`), 8436-8466 (C compound statements), 8095-8101 (handed to a declaration via `unscan_attributes`), 1770-1776 (attached in `add_statement_list`);
    - E/attribute.c:4696 `check_simple_statement_constraints`, and the `s` case at 5080-5085.

## 3. How arguments are parsed, and whether one could be a declaration

**Parsed in place, not re-scanned** [read: E/attribute.c:3510-3600, 3257-3314]
- `scan_attribute` identifies the attribute and its signature, then `scan_attribute_args` adds the stop token `)` and calls `scan_attr_arg_list`, which walks the signature string.
- For `X`, that calls `scan_attr_expr_arg` → `scan_expr_for_attribute(precedence, evaluated, convert_to_bool)` [read: E/expr.c:35576-35647]. That function:
  - switches to the enclosing scope's memory region;
  - pushes `ek_sizeof` (unevaluated) unless `e`, and sets `unevaluated_expr_will_be_kept_in_il`;
  - calls `scan_expr(..., EOPT_DISALLOW_COMMA_OPERATOR)`, so there is no top-level comma;
  - optionally converts to bool.
- No token cache is kept. The exceptions:
  - `*` and unrecognized attributes keep raw tokens (`aak_raw_token`) [E/attribute.c:2756-2795];
  - `unscan_attributes` only re-hands an already-parsed list [E/attribute.c:4319-4331];
  - template declaration attributes are substituted (`substitute_attribute_expr`, E/attribute.c:5924, 5983-6158), not re-tokenized.

**Which scope the arguments see:**
- After the parameter list: the declarator's prototype scope (plus the result-binder scope for `R`).
- A statement attribute: the block scope at the start of the statement, scanned *before* the parser knows whether a declaration follows [E/statements.c:7844, 8441]. In front of `for`, that is before the init-statement.
- A prefix declaration attribute: the enclosing scope, before the parameters exist (limitation 8).

**Restrictions on arguments:**
- unevaluated unless `e`; contextual bool with `b`;
- function parameter packs and pack expansions rejected in declaration attributes [E/attribute.c:2798-2837];
- after one error the remaining arguments are skipped [3195-3201];
- substitution fails closed (J).
- `RAF_NO_CONSTANT_EVALUATION` is not an argument rule. It marks the *function* carrying the attribute so that the interpreter refuses to call it [E/attribute.c:4080-4097; E/interpret.c:22865, 23148, 23457, 24028].

**Could an argument be a declaration?** Nothing parses one today.
- Code `t` parses a type-id (`type_name`, E/attribute.c:2460); `ct` disambiguates with `is_decl_not_expr` [3111-3116].
- Declarations already occur *inside* expression arguments, but are scoped there:
  - GNU statement expressions (comment at E/expr.c:35619-35624);
  - lambda bodies, which become ordinary closure classes and routines (D:1138-1142).
- Usable entry points [read]:
  - `scan_nonmember_declaration(a_decl_parse_state*, a_source_range*)` covers file, namespace, function, condition and block scopes [E/decls.c:22435; extern at E/decls.h:1799]. With `dps.keep_terminating_token = TRUE` it neither consumes nor checks the terminator [E/decls.h:1198-1201]. That is exactly how condition declarations ending in `)` are parsed, inside a pushed `sck_condition` scope [E/statements.c:3852, 3887-3891, 3953-3955].
  - `decl_statement` (static) wraps it to make a `stmk_decl` and record the declared entities [E/statements.c:2001-2092].
  - `statement` (static) at 7805; `compound_statement_full` [E/statements.h:522].
  - `function_declarator` [E/declarator.c:3175]. It is reused by `scan_requires_expr_parameters` to declare a parameter list into a persistent prototype scope [E/declarator.c:4693-4732].
  - `add_to_param_id_list` (the result binder's tool).
  - Token re-parse: `cache_curr_token` / `rescan_cached_tokens` [E/decls.c:21530-21542]; the IFC module reader feeds a token cache to `scan_nonmember_declaration` [E/ifc_modules_read.c:4696-4721].
- **Hazards if a hook parsed a declaration there** [inferred]:
  - Statement prefix attributes are scanned before `add_statement`, so a declared local would go into the block scope (visible afterwards) but get no `stmk_decl` unless the hook mimics `decl_statement`.
  - The expression region switch in `scan_expr_for_attribute` doesn't apply.
  - Declaration-attribute substitution handles expressions only.
- **Other existing features** [read: grep]:
  - No OpenMP support.
  - GNU `cleanup` is `"(n)"`, an identifier looked up at apply time [E/attribute.c:297, 7960-7980].
  - `enable_if` is an expression.
  - Pragma token re-scans parse identifiers only (e.g. `redefine_extname`, E/attribute.c:12066-12094).
- **No C++26 contracts:** zero hits for `contract_assert`, `P2900` or `__cpp_contracts` in the pin, in local `cerastes` and in `edgcpp/main` (`7d987c9fcd`). There is no `post(r: …)` model and no erased-code provision to borrow.

## 4. Spec-only entities in EDG today

There is no ghost or spec-only flag in E/il_def.h (grep returns nothing). The nearest models [read]:

| Model | What it is | Anchor |
|---|---|---|
| `is_prototype_instantiation` | in the IL and type-checked, never generated | E/il_def.h:12553 |
| `is_consteval` | compile-time-only functions | E/il_def.h:12450 |
| `compiler_generated` | means "not declared in the source"; not suitable | variable 11741, field 11978, routine 12458 |
| `has_no_unique_address_attribute` / `is_optimized_empty_class` | a field with no storage of its own: the one existing case of an attribute changing layout | E/il_def.h:12049-12062 |
| `tk_reflection` | opaque builtin type | E/il_def.h:5645 |
| Fork P (`RAF_NO_CONSTANT_EVALUATION`) | functions never evaluated at compile time | §1 |

- **Requires-expression parameters (the best "names visible only in spec" model):**
  - `scan_requires_expr` sets `dps.for_requires_expr_params` and calls `scan_requires_expr_parameters`, or pushes a bare `sck_func_prototype` scope [read: E/expr.c:43504-43552].
  - `scan_requires_expr_parameters` calls `function_declarator` into a prototype scope "that persists after the call" and flags each parameter `is_requires_expr_param` [read: E/declarator.c:4693-4732; E/il_def.h:6507].
  - The `enk_requires` node holds `parameters` [E/expr.c:43572-43576].
  - The fork's result binder copies this pattern: a prototype scope plus `add_to_param_id_list`.
- **Unevaluated operands:** `ek_sizeof` expression stack; lambdas in them become ordinary IL entities with no marker (D:1138-1142).

## 5. Where `[[...]]` can appear, and what is kept

| Placement | C++20 | C23 | Registered attribute kept in IL? |
|---|---|---|---|
| Null statement `[[a]];` in a block | null statement | treated as a null statement (C23 grammar calls it an attribute-declaration) [read: W/internal/il-inventory.md:349-372] | yes, on `stmk_empty` (`s:+n!`) |
| Expression statement / compound statement / if | yes | yes | yes [read: E/../tests/tests/changes/GH-stmt.sft.cpp:25-27] |
| Iteration statement | yes | yes (commit C fix) | yes |
| Declaration statement | prefix attributes are handed to the declaration (`unscan_attributes`) and appertain to the entity | same | yes on the variable (`v`, e.g. `uninit` `v:+a!`); a statement-target attribute there is "does not apply here" (namespace scope read: GH-reg-err.sft.cpp:34; block scope [inferred]) |
| Parameter | yes | yes | yes, `param_type.attributes` via `attach_param_attributes` (`iek_param_type`) [read: E/decls.c:917-935; W/src/backend/register_attributes.cpp:61-63] |
| Struct member | yes | yes | yes, the field's `source_corresp.attributes` (`d`); an empty member `struct S { [[r]]; }` is an error [read: GH-reg-err-compat-c.sft.c:22-23] |
| File or namespace scope `[[ns::x(...)]];` | parsed as an empty declaration; attributes attached to nothing (`iek_none`) [read: E/decls.c:21481-21490, 884-886] | taken as "expected a declaration": a warning in non-strict mode, attributes not attached [read: E/decls.c:21557-21585; default severity es_warning, E/error.c:8398]; account error at TU end for a registered one [inferred, untested] | **no.** C++ registered: error "does not apply here" [read: GH-reg-err.sft.cpp:44-46]. Unregistered: recorded nowhere [read: W/internal/decisions/0011-verify-driver.md:91]. Registered attributes cannot use the stand-alone target `0` at all [E/attribute.c:546, 4990, 1633-1689] |
| Class, enum or type | — | — | not allowed (`t/c/e` rejected); a prefix on a class definition is dropped [read: il-inventory 5b-class] |
| Template parameter, inside concepts and requirements | rejected or misparsed | — | no (B.4) |

## 6. C mode

- **How C gets spec expressions today.** In C23, registered attributes are scanned "in C23 as in C++" [read: E/../tests/tests/changes/GH-reg-err-c.sft.c:9]. The argument goes through the same `scan_expr`, so it is a C expression with C lookup.
  - Pre-C23 C accepts `: :` as `::` [E/attribute.c:3542-3544].
  - `__has_c_attribute(cerastes::requires)` is 1 [E/attribute.c:12279-12285]; `<cerastes.h>` keys on it.
- **C spec vocabulary:**
  - C23 variadic functions without a named parameter (`cerastes_owns(...)` etc.);
  - `cerastes_old(e)`, a `__typeof__` macro;
  - `cerastes_forall(f, args...)`: a named pure function stands in as the binder (decision 0029 item 4);
  - `cerastes_unfolding` [read: W/include/cerastes.h:92-153].
- **Mechanisms a builtin `__cerastes_seq(T)` could copy** [read]:
  - Keyword type operators: a token (`type_transform_names` at E/symbol_tbl.c:19795-19815; `enter_keyword` such as E/fe_init.c:891, 946 for `__underlying_type` and `_BitInt`), a `decl_specifiers` case (E/decl_spec.c:12509-12545; `__typeof__` at 12565) and `scan_type_returning_type_trait_operator`. The result is a `tk_typeref` with a `trk_*` kind (E/il_def.h:9700-9758; E/expr.c:18985).
  - Type-transforming attributes: GNU `vector_size`, appl target `"T"` [E/attribute.c:811] → `tk_vector`. Registered attributes may not use `T`.
  - Builtin functions: `builtin_user_table` "added by the customer" (compile-time table; `__builtin_launder` has a "magical" result type) [read: E/sys_predef.h:378-430]. There is **no runtime registration hook for keywords, types or builtins** [inferred from those tables].
- **IL type-kind candidates** [read: E/il_def.h:5580-5647]:
  - `tk_class` / `tk_struct` (a header class template; C++ only);
  - `tk_typeref` + `trk_*` (a *spelling* of another type, not a distinct type);
  - `tk_vector`;
  - `tk_scalable_vector` (the "sizeless" precedent: no static storage, no data members);
  - `tk_reflection`, `tk_nullptr` (opaque builtins);
  - `tk_template_param` (C++ only).
  - A genuinely new C sequence type would mean a new `tk_` kind, which is an IL change touching il_display, il_to_str, types, layout and the walkers [inferred].

## 7. The cerastes side

- **Registration:** the table at W/src/backend/register_attributes.cpp:42-96, namespace record at :98 (`RANF_CLOSED`), call at :104.
  - It has an `#error` if `!EDG_ATTRIBUTE_REGISTRATION` [:28-33].
  - Registered: `requires`/`ensures(R,Xb)`/`decreases` (contract flags), `invariant`, `check`/`fold`/`unfold`, `owning` (`r|v|p|d`), `uninit`, `ref_to_uninit`, `must_init`, `not_invalidating`, and `predicate`/`pure` (`RAF_ENTITY_ATTACHED|RAF_NO_CONSTANT_EVALUATION`).
  - It is called from W/src/driver/main.cpp:80 and W/src/driver/verify_main.cpp:701.
- **Configuration macros:** W/cmake/EdgFrontEnd.cmake:47-91, justified in W/internal/decisions/0002-backend-integration.md:72-92.
  - `RECORD_UNRECOGNIZED_ATTRIBUTES=1`, `PROTOTYPE_INSTANTIATIONS_IN_IL=1`, `ALL_TEMPLATE_INFO_IN_IL=1`, `DO_IL_LOWERING=0`, both `BACK_END_IS_*=0`, `EXTRA_SOURCE_POSITIONS_IN_IL=1`;
  - `FULLY_RESOLVED_MACRO_POSITIONS=1` (needed for diagnostics inside macros);
  - `INCLUDE_EDG_TEST_ATTRIBUTES=0` (keeps the `edg::` test namespace out; also shifts `an_attribute_kind` values);
  - `RECORD_MACROS_IN_IL=1`, `GENERATE_SOURCE_SEQUENCE_LISTS=1`, `DEFAULT_REMOVE_UNNEEDED_ENTITIES=0`.
- **The header:** W/include/cerastes.h:34-90 picks the attribute forms via `__has_cpp_attribute` / `__has_c_attribute(cerastes::requires)`; otherwise the macros are empty (`PREDICATE`/`PURE` become `inline`). It fails closed with `#error` if `__CERASTES__` is defined without the attributes [:47-52]. Spec functions are declared and never defined in both languages.
- **The automated check: yes, "native-ok".**
  - W/scripts/run_tests.py:2090-2290 runs, per mode: `<cc> -x c++|c -std=c++20|c23 -Wall -Wextra -Werror -U__CERASTES__ -I include -I vlibc -c -o /dev/null` [:2141-2148]. The file must compile with exit 0 and no output.
  - Compilers: Apple clang (macOS) or LLVM clang (Linux), plus GCC if installed. **No MSVC.**
  - Canaries before any test [:2093-2100, 2170-2210]:
    - a clean snippet must compile silently;
    - an unused-variable snippet must be rejected;
    - a snippet with an unknown scoped attribute, `[[unreg_ns::x]] int canary_v;`, must be rejected (both compilers warn on it, `-Werror` makes that fatal).
  - It is required of every positive test in `NATIVE_POLICY_DIRS` [:381] and of any test that includes `<cerastes.h>`. 2131 test files carry `expect: native-ok`. It runs from W/scripts/check.sh:99.
  - Policy: no `#ifdef __CERASTES__` around program code [read: W/tests/README.md:566-640].

## 8. Decisions mentioning ghost, R7, spec-only or binder

These are about source-level spec entities:
- **0007, attribute registration.** Spec-only entities (R7) were cut from the series, "needed from M4.5 on" (:261). Registration rejects `0`, `c`, `t`, `e` targets (:263-270).
- **0029, ownership annotations, item 4.** `forall` in C uses a named pure or predicate function as its binder. "A typed binder (`forall(size_t i; …)`) would need an EDG fork commit (the result-name code … cannot type a variable)", so it was not built (:146-151).
- **0061, quantifiers.** The binder is `f`'s first parameter; `cerastes_old` is allowed under a binder. Viper-side "typed ghost functions".
- **0062, pure functions.** Applications become ghost functions (`hva_…`); calls under a binder are deferred to M4.5e2.
- **0063, arrays in structures and storage.** By-value structures with more than 7 array elements are deferred to M4.5f3 as "array values as ghost sequences" (questions 295 and 309) (:111).
- **0069, predicates.** Predicates are `[[cerastes::predicate]]` functions; instances may use the result binder; owner ghosts are untouched by fold and unfold.
- **0040, 0047, 0060.** Uses of the *result binder* (`*result`; `__r` in vlibc contracts; an index may be the result binder).
- **0025.** Its "R7" is an unrelated warning-rule label (`int_in_truth_context`), not the requirement.

These use "ghost" only in the Viper encoding (encoder-generated state, no source syntax):
- **0012, 0019:** a ghost `Bool` flag for locals without an initializer.
- **0028, the memory model:** ghost fields (init flag, liveness cell `lv`, free token).
- **0032, 0036, 0037, 0039, 0043, 0044, 0045, 0060:** ghost amounts or fractions, and pre/post ghost values in `f__wf`.
- **0038, 0041, 0042:** snapshots, global ghosts, ghost flags.
- **0052:** a ghost `Perm` output amount.
- **0054, 0055, 0056, 0058:** owner ghosts (`held_v`, `tv_v`, leaf ghosts).
- **0059, 0064, 0065:** quantifier binder names and ghosts per slot.
- **0067:** the lint's ghost-state discipline, which pins the binder names.
- **0070:** `hva_` ghosts for recursive getters.

Background from outside the decisions: the owner said fork additions for ghost values are "completely fine", for example R7 for ghost variables and fields [read: W/internal/questions.md:1866-1872; W/internal/notes/m4.5f.md:71-73]. M4.5f3's planning surveys are in W/internal/pending/m4.5f3/planning/.

**Constraints for the design** [inferred from the above]:
- Ordinary compilers only ignore ghost syntax through `<cerastes.h>` macros. A raw `[[cerastes::…]]` warns, and native-ok's `-Werror` rejects it.
- Today, predicates and pure functions stay visible to other compilers as `inline` functions; only their attribute disappears.
- Any ghost spelling at file scope, on a class, or as a stand-alone attribute-declaration needs a fork change.
- Ghost locals could ride on a `v`-target attribute on an ordinary declaration erased by a macro. That needs no parsing hook, but nothing in EDG would mark the variable as spec-only.
