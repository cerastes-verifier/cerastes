# edg-fork-c report 1 (M5b session 3, step 1 of Part C; the small fix)

## Outcome
T-C is in `c/table-TC.md`. The hole is real in cerastes's mode: `int g(void){return b(1);} [[..ghost(void b(int x){})]];`
compiles with two warnings, rc 0, and holds two routines `b`; the real call names the implicit one [R: c/tc/p01].
The small fix is committed on `m5b-c`: `c74f21075d`. One thing outside Part C needs your decision (structured bindings).

## Proposal for Part C (please confirm)
- **Check:** one C-mode bit in `a_decl_parse_state` (front-end struct, no IL change), set in
  `create_external_symbol_for_linked_entity` when an external symbol of the name already exists;
  `attach_spec_only_attribute` gives the error when `ok && !diagnosed` and the bit is set. It sees every route in T-C
  (b) from one place: implicit declarations in any scope, block-scope externs, functions and variables.
  `declares_new_routine` (Part Q's) is not enough: gcc < 3.4 clears the symbol's routine first, and it says nothing of
  variables [R: decls.c 4770-4790, 10389-10423].
- **Message:** no new one: `ec_spec_only_redeclares` ("function "b" was declared before: spec-only code cannot
  redeclare it") at the attribute, after the front end's own warning that names the implicit declaration.
- **Wider than the rule's words:** any earlier external name, not only an implicit one. The difference shows only in
  `--gcc --gnu_version=30300`-like modes, where an explicit incompatible block `extern` in a closed scope also only
  warns (p09n, v1-v3: two entities, rc 0). It refuses more; I would keep it.
- **Mirror** (real declaration after the spec-only one): covered by existing errors; a later implicit declaration
  cannot happen (the lemma is visible, or a local hides it and the call names the local) [R: p09a-o].
- **n1:** no program found that reaches the position net (c/tc/n1*, p14*): every reuse of an IL entry sets
  `prev_type` first (decls.c 5215). I would write that reason, and run all GH tests once with the net instrumented.
- **n2:** unreachable: marks are attached only by `attach_spec_only_attribute` (refuses every operator and literal
  operator) and by the block route (variables only); `[[edg::r_ghost]]` without code is a parse error [R: n2a-c].

## Decision needed: structured bindings (not Part C's rule)
`int c = 1; int arr[2]; namespace N { [[..ghost(auto [c, d] = arr)]]; int g() { return c; } }` compiles on the parent
with rc 0 and no diagnostic; `g` returns the ghost `c`, the erased program returns `::c` [R: c/tc/sb1, sb5]. File and
namespace scope only; block scope refuses (sb2, sb3). `cerastes verify` refuses it by its own rules (no ghost global;
the reference net), so nothing is verified wrongly today [R: sb5c]. I would refuse a structured binding in spec-only
code at every scope with `ec_spec_only_bad_form`, as at block scope: a commit of its own with tests, in step 2. It
does not block Part C.

## The small fix (c74f21075d)
- `record_unregistered_attribute_event` (macro.c) returns at once while `scanning_generated_code`: one place for its
  four callers (not only the one near attribute.c 4455). Not `in_generated_code()`: that is FALSE without Microsoft
  extensions.
- **No program token is scanned under the flag** [R: read]: the three setters scan front-end buffers:
  `builtin_function_type` (a type string, `p_expand_macros` FALSE, ended by end-of-source; no `<` or `std::` in
  builtin_defs.h, so no user template), `scan_top_level_generated_code` (internal templates, vccorlib preamble, CLI
  metadata) and `get_definition_of_class` (returns before setting it unless the class comes from an assembly).
  [I] no instantiation of a user template can start inside one. An instrumented build printed only `noreturn` among
  the suppressed events, over builtin-heavy C and C++ probes [R].
- Proof: `GH-pp-events-attributes-own-text(-c)` fail on 707518db46 (two extra events) and pass on c74f21075d, with
  `cpfe` and `cpfe-cp` [R]. All 229 GH tests run by sft2 on the instrumented fix build and again on the fix:
  the same 7 failures as on the parent (`GH-pp-separate-conflict` 4, `GH-spec-only-empty-decl-c` 3) [R].
- Not run: `edgy` (no `.rto` recordings for the two tests: whoever runs the box harness makes them); no
  `pending_changes` note or doc change (the documented text already said it).

Files: `c/table-TC.md`, `c/upstream-section.md`, `edg-fork-c-state.md`, probes `c/tc/`, `c/nr/`. Base binaries
`c/base-bin`. No process left running.
