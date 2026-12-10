# edg-fork report 1: the probe FP (how the fork parses a ghost attribute's argument)

Written 2026-12-10 18:25 UTC (start 17:44 UTC, box until 22:44 UTC; used 41 minutes). Claims are marked [R] (read in code,
or output I produced this session: the command or file is named) or [I] (inferred).

## 1. Outcome (the plan's FP table)

| Row | Outcome |
|---|---|
| Approach 1: the argument's tokens kept (`a_token_cache`), scanned once when the attribute is applied | **Shows all three results, in C23 and C++20, in the stock configuration (test attribute `edg::r_ghost`) and in the cerastes configuration (`cerastes::ghost` with the real macros of `include/cerastes.h` and the `ghost_final.c` shapes).** Item 14 is built this way. |
| Approach 2: parsed in place from the attribute's argument hook | **Not built** (approach 1 worked; reasons it would cost more are in section 6, all read in the fork's code). |
| Spec-only as the registered attribute kept on the entity or statement (no IL layout change) | **Suffices for item 14 (iii) and (iv)**: no IL struct, enum or `il_display` change [R: `git diff f0ed5525af..cerastes-ghost-fp -- src/il_def.h src/il_display.c` is empty]. |
| Time box | Not exceeded: the prototype and its checks took 41 minutes of the 5 hours. |

The prototype goes well past the three results: (i) shapes, (ii) placement, (iii) marks, (iv) name errors in the contexts the
plan lists, (v) template and member scope, (vi) EDG's C generator, redeclaration both ways, 17 + 15 + 2 draft fork tests (all
fail on the pin's `cpfe`, all pass on the prototype). One gap is real and listed in section 5 (cp_gen_be and IL lowering were
not done).

## 2. What is where

- Fork worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork`; branches `cerastes-ghost` (at the pin
  `f0ed5525af`, untouched, session 2 builds the clean series on it) and `cerastes-ghost-fp` (prototype). Nothing pushed, no
  upstream merge, no rebase, no trailer. The clone `~/Documents/compiler` is untouched (branch `219`, clean) [R: `git -C
  ~/Documents/compiler status`].
- WIP commits on `cerastes-ghost-fp` (newest first): `fe9544290e` (WIP 8: an ordinary declaration of a spec-only entity is an
  error; no jump-bypass diagnostic for a spec-only variable; two more test cases), `e8fce753cd` (7: no unreferenced diagnostics
  for a spec-only variable), `519ea607a7` (6: the draft tests), `0f04ce44da` (5: EDG's C generator omits spec-only things),
  `431584e122` (4: shape checks, redeclaration check, name check in IL expression nodes), `b71872d6f4` (3: name check in
  primary expressions, attribute arguments are spec-only code), `2401bcd38c` (2: start-position fix), `8725caf31c` (1: the
  signature code `D`, kept tokens, the queue). Size: 14 files, +874/-15, of which `src/` is 10 files, +651/-15, and the rest the four draft tests [R: `git diff --stat f0ed5525af..cerastes-ghost-fp`].
- Stock build (the fork with `INCLUDE_EDG_TEST_ATTRIBUTES`, out of tree): `build/m4.5f3/s1/edg-fork/stock` (`ninja -j6 -C
  .../stock cpfe`); runner `build/m4.5f3/s1/edg-fork/cp.sh`; programs and outputs under `build/m4.5f3/s1/edg-fork/fp/`
  (`g1.*` first result, `neg/`, `iv/`, `ivc/`, `edge/`, `adv/`, `cer/` the cerastes-configuration runs, `*.il` the IL displays).
- cerastes against the series: worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-edg` (detached at
  `fff1fa2f`). **Deviation:** I did not run `scripts/bootstrap.sh` there (it builds Silicon, fetches Z3, builds the docs: not
  needed for FP and heavy). I configured CMake by hand with the arguments of bootstrap step 6b (`CERASTES_EDG_SRC` the fork
  worktree, `CERASTES_EDG_GEN` the generated headers of the stock build of the same tree) and built only `cerastes-fe` into
  `build/override/` (`ninja -j6 -C build/cmake cerastes-fe`; the vlibc, Java, Silicon and Z3 paths in the cache point at the main
  worktree's, unused). `cerastes verify` was therefore not run against the series (session 2). **Probe edits there, never to be
  committed:** `src/backend/register_attributes.cpp` (the row `{"ghost", "(D)", "0|r|v|s", RAF_NO_FLAGS}`) and `include/cerastes.h`
  (`CERASTES_GHOST(...)` = `[[cerastes::ghost(__VA_ARGS__)]]`, `CERASTES_LEMMA(...)` = the same with the `;`; both empty without
  the attributes) [R: `git -C m4.5f3-edg status --short`]. Runner `build/m4.5f3/s1/edg-fork/cfe.sh`.
- State file `build/m4.5f3/s1/edg-fork-state.md`. Processes: none running (checked with `ps` at 18:24).

## 3. The three results (evidence)

The mechanism, in one paragraph [R: the files named]. The attribute's signature is `(D)` (new code; `attribute.c`
`scan_attr_spec_only_arg`, line 2837): while the attribute is scanned, `cache_token_stream` keeps the tokens up to the `)` that
closes the argument list (nested `(`, `[[`, `{` are skipped as units) in a persistent `a_token_cache` (`new_fe`), appends a `;` and
the end-of-source token (as `scan_top_level_generated_code` does), and records the cache in a list of "pending" attributes. The
tokens are scanned once, where the attribute stands alone: at file or namespace scope in `check_special_declaration_form`
(`decls.c:21423`, the case `[[…]];` for C++ and for C23) and for a null statement in `statement()` (`statements.c:7838`). Both
queue the cache on the scope's existing `injections` list (the one reflection's `queue_injection` uses), whose loops already
rescan a cache with a terminator and call `declaration()` or `statement()`: `scan_namespace_declaration_list` (file and
namespace scope), the C++ compound-statement loop, and (new, same code) the C compound-statement loop. The injected code is
therefore parsed by the ordinary declaration and statement parsers, in the scope where the attribute stands, never in lookahead.
What it declares gets a copy of the attribute: on a variable through the statement's `prefix_attributes` (`unscan_attributes`
hands them to the declaration), on an expression statement through `add_statement_list`, on a function definition by
`attach_attributes` after `declaration()` returns.

**Result 1, parsing (lemma with contract attributes at file scope; ghost local with an initializer, an assignment and a lemma
call in a block), both languages.** Stock configuration, `fp/g1.c` / `fp/g1.cpp` (`[[edg::r_ghost(void lem(int n) { int k = n + 1;
})]];` and three ghost statements): `cp.sh --c23 --no_code_gen g1.c` and `cp.sh --c++20 --no_code_gen g1.cpp` exit 0. Cerastes
configuration, `fp/cer/ghost_final.c` and `.cpp` (the planning's `ghost_final.c` with the probe macros; `CERASTES_REQUIRES(n !=
NULL)` after the lemma's parameter list and `CERASTES_CHECK(n != NULL);` in its body are parsed inside the attribute):
`cfe.sh --c23 --cerastes_walk fp/cer/ghost_final.c` and `--c++20 … ghost_final.cpp` exit 0 and the walker lists, in both modes,
`routine noop_lemma … attr [[cerastes::requires]] on routine`, `attr [[cerastes::ghost]] on routine`, `stmt stmk_empty … attr
[[cerastes::check]]`, `attr [[cerastes::ghost]] on variable seen`, and two `stmt stmk_expr … attr [[cerastes::ghost]]`
(`fp/cer/ghost_final.c23.walk`, `.c++20.walk`). Not listed by the walker: the call inside the `if` block (the walker prints only
what it knows; the call is in the IL, `fp/g1.cpp.il`).

**Result 2, `--il_display`: the entity or statement with its tokens' own positions and the spec-only mark.** Stock, `fp/g1.cpp`
(line 5 is `    [[edg::r_ghost(int g = 0)]];`): variable `g`: `decl_position.seq: 5`, `column: 24` (the `g`), `attributes: file-scope
attribute@…` (kind `registered`, namespace `edg`, name `r_ghost`); the statements `g = g + 1;` and `lem(y);`: `position.seq: 6,
column: 20` … `end_position.column: 29`, `attributes: file-scope attribute@…`, `kind: stmk_expr` (`fp/g1.cpp.il` lines 2752, 3859 to 3885,
4079, 4136). Cerastes configuration (macros: the position is the macro invocation's, the token's own is in `orig_seq`/
`orig_column`, decision 0002's M2 amendment): `noop_lemma` `decl_position.seq: 541 column: 1`, `orig_seq: 542 orig_column: 6`, i.e.
line 7, the name `noop_lemma`, in the macro argument (`fp/cer/ghost_final.c23.excerpt`; `.il` the whole display). A diagnostic
inside the code points at the token's own line: `fp/g1.cpp` warns `variable "k" was declared but never referenced` at line 2, in
the attribute's argument. The draft fork tests check these fields with `match_regex` (`GH-spec-only.sft.cpp`, `-c.sft.c`).

**Result 3, `sizeof` of a ghost name in code is an error, in both languages and both configurations.** Stock `fp/s1.c` /
`s1.cpp`: `unsigned long z = sizeof g;` gives `error: variable "g" is spec-only: its name can only be used in spec-only code`
(line 6; so do `lem(3);` and `x = g;`). Cerastes configuration `fp/cer/sz.c` / `sz.cpp` (macros `CERASTES_GHOST(int g = 0)` …
`sizeof g`): the same error at line 11 in C23 and C++20.

## 4. What (i), (ii), (iv), (v), (vi) take, and what the prototype does

All in `fp/` as programs with outputs; every case below was run in both languages unless said.

- **(i) the accepted shapes (error otherwise).** Built as a positive identification after the parse, not a keyword list. File
  scope: after `declaration()` (called with a `dps` of our own) the declared symbol must be a function that is defined or a
  variable; else `error: spec-only code must be a declaration of variables, an expression or a function definition`
  (`attach_spec_only_attribute`, `decls.c:21318`). Block scope: the statement `statement()` returned must be an expression
  statement (checked in `add_statement_list`) or a declaration whose entity takes the attribute (a typedef, a tag, a using
  fall to the target check "does not apply here"; `static_assert` and `asm` are refused by the attribute-on-a-declaration
  rules). Two declarations or statements: EDG's existing `extraneous tokens injected after declaration/statement`. Checked
  cases (all errors, `fp/neg/n01..n28`, `fp/adv/h15*`): `using namespace`, typedef, struct, enum, `static_assert`, function
  declaration without body, template and variable template, `if`, `{ }`, `return`, `goto`, label, `asm`, `()`, two
  declarations, a nested function definition. **Not refused by the fork (the plan puts them on the cerastes side, item 15):**
  storage class and `extern int e` at file scope (`n23`), the type of a ghost local (a class type with a destructor gives an
  ordinary destructor call in the IL: `fp/edge/d1.cpp`), qualifiers.
- **(ii) placement.** File or namespace scope (`namespace N { … }`, `extern "C" { … }` tested) and a null statement directly
  in a compound statement (function body, nested block, `switch` block, `try` block, a lambda's body, after a `case` label, after
  a user label; `fp/edge/e1.*`, `l1.*`). Everything else is an error, mostly EDG's own existing diagnostic because the pending
  attribute can only be applied by the two queue sites: an attribute with kept tokens on a declaration, a class, a parameter, a
  non-null statement, a function (`n12`, `n13`), the dependent statement of `if` (`n11`, `queue` refuses it), in a class
  (`v15`: `attributes ignored here`), two spec-only attributes on one declaration (`m1`: `attribute does not apply to any entity`
  for the second). The messages for the template and the two-attribute cases are generic: session 2 gives them their own
  (cheap).
- **(iii) mark and IL.** The registered attribute (copy) on the routine, the variable and the expression statement. The
  declaration statement (`stmk_decl`) of a ghost local does not carry it: its variable does (a back end that sweeps statements
  looks at the declared entity) [R: `fp/g1.cpp.il`]. The copy's own `position` is the macro's (a copy of the original).
- **(iv) names.** Error, in code, at the point where an IL expression node is built, and in the primary-expression scan:
  `expr.c` `case sk_variable` / `case sk_routine` (precise position) and the six node builders in `il.c`
  (`var_lvalue_expr`, `var_rvalue_expr`, `function_lvalue_expr`, `function_rvalue_expr`, `function_addr_expr`; `var_addr_expr`
  calls `var_lvalue_expr`). "In spec-only code" is a counter (`enter_spec_only_code`) set while an injected code is scanned and
  while any registered attribute's argument is scanned (so a contract or a `check` may name a ghost name). Contexts run, all
  errors: `sizeof` (also of an array bound, `case`, `static_assert`, `decltype`, `noexcept`, `typeof`, `_Generic`, `alignof`
  forms, `__builtin_constant_p`), an array bound that a ghost local shadows an enumerator in (`enum { K }` and ghost `int K`),
  `sizeof(T)` with a ghost `T` shadowing a typedef (`ivc/c9`, `c10`), a default argument (`iv/v12`), a lambda capture and a
  lambda body (`v7`, `v8`: capture needed the node check), a macro (`v9`, `cer/iv/k5`), `&lem`, `X<&lem>`, `X<lem>` (`h2`, `h2b`), a
  function pointer initializer, `using ::lem; lem(1)`, a member function body, ADL (`h23`), an overloaded call that picks the
  spec-only function (`v1`: found silently before the node check; now an error), user-defined operators (`h12`, `h12b`), a
  template body (cerastes configuration: errors at the template, `cer/tmpl.cpp`; stock configuration only at instantiation).
  **Redeclaration, both ways:** a spec-only definition of a name declared before is an error (`n15`), an ordinary declaration of a
  spec-only entity is an error (`r1`, `r2`, cases 15 and 16 of the C++ test file). **Not done:** a lookup that finds a spec-only
  entity but builds no node is not an error by itself (`using ::lem;` alone, a declaration that only names it): no code can
  result [I].
- **(v) templates and members.** `queue_spec_only_code` refuses inside a template declaration, a prototype instantiation and
  any instantiation, and outside file/namespace/compound scope (cerastes configuration: `fp/cer/tmpl.cpp` line 7: `attribute
  "cerastes::ghost" does not apply here`; stock configuration reports it when the template is instantiated, `--instantiate=used`,
  as the draft test case 14 does). A member declaration is `attributes ignored here` (EDG's own).
- **(vi) EDG's own generators.** `il.h`'s `ignore_routine_in_back_end` / `ignore_variable_in_back_end` now include the spec-only
  test (both the lowering and the non-lowering definitions), `c_gen_be.c` skips a spec-only expression statement in
  `dump_statement`: the generated C of `fp/g2.cpp` has neither the lemma nor the ghost local nor its statements
  (`fp/g2.out.c`). **Not done:** `cp_gen_be.c` (it never calls `ignore_*`; it regenerates from the source sequence lists and
  its statement and routine emitters at `gen_statement_full` / `gen_routine_decl`: estimated 40 to 80 lines and the BADC
  tests, [I]), and IL lowering's statement lowering (`lower_il.c`, the entity loops already use `ignore_*`) [I].
- **Two diagnostics a spec-only variable must not cause** (both done): "declared but never referenced / set but never used"
  (`scope_stk.c` `report_unreferenced`; a ghost local used only in annotations is "unused" to EDG) and "transfer of control
  bypasses initialization" (both sites in `statements.c`; without this a `case` after a ghost local warns and a `goto` over one is
  an error in C++ though the program without it is valid).

## 5. Risks seen and the "should-fix 3" list

- (a) real tokens: yes, `a_token_cache`, positions and sequence numbers kept [R]. (b) parse once, never in lookahead: the cache
  is consumed by the loop that pops the queue (once); attribute scanning in the two placements is not speculative, and a
  second scan (templates, abbreviated function templates) cannot reach the queue (templates are refused first) [R/I]. (c) the
  terminator: `;` and end-of-source appended; a function definition leaves the `;` behind, skipped by the file-scope loop [R].
  (d) error recovery: a mutation fuzz (delete, duplicate, insert, swap 1 to 3 tokens of one ghost
  program with a lemma, a namespace and ghost statements, both languages, `build/m4.5f3/s1/edg-fork/fuzz.py`): about 26,000 runs, no hang (20 s limit) and no crash from
  the series; **2 aborts, both an upstream bug present at the pin without any ghost code:** `void f ( :: int x ) { }` with
  `--c23` gives `internal error: assertion failed: decl_spec.c, line 9029 in report_bad_type_name` (reproduced with the
  unmodified pin's `cpfe`, `fp/bad2.c`). Not chased (rule: scope to cerastes); say if you want it drafted under `internal/edg_bugs/`.
  (e) redeclarations: both ways, section 4. (f) the generators: section 4 (vi). (g) a test attribute: `edg::r_ghost`,
  `"(D)"`, `"0|r|v|s"` next to `r_null` (`attribute.c`). (h) the C23 file-scope `[[…]];` change is scoped: the new branch is taken
  only when an attribute with kept tokens is on the declaration; any other attribute on an empty declaration behaves as before
  (the warning `expected a declaration` and the account error stay). (i) commit hygiene: not done in the prototype (section 7).
  (j) IL: the attribute kept, no layout change.
- **Regression checks run (R).** Fork test corpus: the 408 `//type:fn` cases of `tests/tests/changes` (1484 files) produce the same
  output with the pin's `cpfe` and the prototype (`diffrun.py`; 0 differ; the 32 that differ afterwards are the new tests). The
  cerastes corpus: all 7054 `.c`/`.cpp` files under `tests/`, `--cerastes_walk` with the pin's `build/cerastes-fe` (main
  worktree) and the series' `build/override/cerastes-fe`: **7050 identical** (listing and diagnostics); the 4 that differ are
  `annotations/negative/macro_define_*` / `macro_redefine_requires_macro.cpp`, whose message quotes the path of the include
  directory compiled into each binary (`cmpfe.py`, `cmpfe-full.out`). This is a preview of F4, not F4: no `vprdiff`, no
  `rejections.py`, no walker goldens, no box suites.
- **Position nuance (pre-existing).** In C++ a null statement in macro arguments gets the position of the outermost macro
  invocation (`CERASTES_CHECK` inside `CERASTES_LEMMA(` reports `L6:1`, the `CERASTES_LEMMA(` line; in C the `;`'s `L10:28`);
  `plain.cpp`/`plain.c` show the same C/C++ difference without any ghost code. The check's argument keeps its own position
  (`arg 1 @ L10:18`) [R: `fp/cer/plain.*`, `ghost_final.*.walk`].
- **Known false rejections (fail closed).** A ghost local cannot be named by anything but spec-only code, including a lemma
  that is not yet defined (a lemma may only call itself and earlier ones: no prototypes; cold-read-2 should-fix 5: a
  prototype could be allowed, small). `goto`/`case` over a ghost local no longer diagnose (done).

## 6. Why not approach 2 (parsed in place from the argument hook) [R: code read at the pin and in the prototype]

- The attribute is scanned before its placement is known: `statements.c:7909` (`scan_attributes(al_prefix)` before the `switch
  (curr_token)`), `statements.c:8539` (C loop, before `is_decl_start`), `decls.c:22707` (before `check_special_declaration_form`).
  An in-place parse would declare entities for `[[ghost(int g)]] int y;` and for an attribute on the dependent statement of an
  `if`, then diagnose.
- For a block, `decl_statement` and `statement` cannot be called from the hook without first clearing `p_start_pos` (it points
  at a local of the enclosing `statement()`, `statements.c:7903`; a stale value once gave garbage statement positions in my
  prototype, fixed by `2401bcd38c`), and the declaration needs `keep_terminating_token` with the stop token `)` instead of `;`:
  the terminator plumbing is in more places than the two loops.
- At file scope `begin_potential_abbr_func_templ_caching(dps)` (`decls.c:22698`) caches the declaration to re-parse it as a
  template: a second scan of the same attribute (should-fix 3 (b)).
- The queue of approach 1 reuses code that already exists for the same job (the reflection injections).

## 7. Draft of session 2's commit series (item 14), each failing on its parent and passing on itself

Tests under the `edg::` test attribute `r_ghost`, in C23 and C++20, with `//require:INCLUDE_EDG_TEST_ATTRIBUTES 1`; the draft
tests already exist (generators: `build/m4.5f3/s1/edg-fork/gen/mktests.py`, `mkfp.py`; runner `sftrun.py`: a minimal copy of
what `edgy` does for `fp` and `fn`; **the real runs are on the box**). Every commit: `[GH #?]`, an entry in
`src/pending_changes/*.txt`, `src/Changes`, `ext_intf.rst` for the signature code, a feature macro (say
`EDG_SPEC_ONLY_ATTRIBUTES` next to `EDG_ATTRIBUTE_REGISTRATION`, `attribute.h:393`).

1. **Signature code `D`.** `registered_sig_is_valid` (only as the sole code), `registered_target_is_valid` accepts `0`, the kept
   tokens (`scan_attr_spec_only_arg`), the pending list, the misplacement error in `check_target_entity_match`, the
   `edg::r_ghost` test attribute. Test: every place the code cannot be scanned (declaration, class, parameter, function,
   non-null statement) is `does not apply here`. Fails on the parent (unknown attribute).
2. **Scanned at file and namespace scope.** `check_special_declaration_form` branch, the queue (`queue_spec_only_code`), the
   `scan_namespace_declaration_list` hook, `attach_spec_only_attribute` with the shape and the redeclaration errors, the
   two new error codes. Tests: the `fp` test (lemma, namespace, `extern "C"`) and the file-scope error cases.
3. **Scanned in a block.** `spec_only_null_statement`, the C++ and C compound-statement loops, `add_statement_list`'s
   expression-only check, `finish_spec_only_statement`. Tests: ghost local, assignment, call; labels; `switch`; the
   dependent statement; two statements.
4. **Names.** `expr.c`, `il.c`'s six builders, `enter/leave_spec_only_code` at the injections and at registered arguments,
   `ec_spec_only_name_in_code`, `ec_spec_only_redeclared_in_code`. Tests: the contexts of section 4 (iv).
5. **Quiet diagnostics.** `report_unreferenced`, the two jump-bypass sites. Tests: no diagnostic for a ghost local in a `switch`
   and for a `goto` over one.
6. **Generators.** `il.h`, `c_gen_be.c`, and what `cp_gen_be.c` and the lowering need (BADC tests: the generated code has no
   lemma and no ghost local).

Effort for session 2, from the prototype [I]: the series' code exists; cleaning into six commits with tests that fail on the
parent about 2.5 hours; `cp_gen_be`/lowering about 1 hour; the box suites (both 64-bit configurations, 11 minutes each at the
pin) and documenting in `internal/upstream/attribute-registration.md` about 1.5 hours. The 3-hour merge into `cerastes` is
separate and unchanged.

## 8. Questions and decisions for you

1. **cerastes registration** (session 2/3, `register_attributes.cpp`): `{"ghost", "(D)", "0|r|v|s", RAF_NO_FLAGS}` is what the
   probe used. The target string only matters for the copies that mark entities (a misplaced original is refused by the pending
   rule). No other flag is needed.
2. **Lemma prototypes** (cold-read-2 should-fix 5): the prototype refuses a bodiless function; allowing a declaration whose definition
   follows needs a check at the end of the translation unit. Default: not built (item 13 (a) says "one function definition").
3. **Warnings inside ghost code** (an unused local of a lemma body is an ordinary EDG warning at its own line): left as they are.
4. cp_gen_be: do you want it in the series (it is for upstreamability and the BADC suite, not for cerastes)? Default: yes, in
   commit 6, as the plan's item 14 (vi) says.

Nothing in this report needs an owner decision; nothing blocked.
