# edg-fork-c report 2 (M5b session 3, step 2 of Part C)

## Outcome
Three commits on `m5b-c` (tip `9c007cdd8a`, parent of the first is `707518db46`); worktree clean, no process left.
- `c74f21075d` the front end's own `noreturn` raises no attribute event (report 1).
- `f18f613287` Part C: spec-only code cannot declare a name that an implicit declaration holds.
- `9c007cdd8a` spec-only code cannot declare a structured binding at file or namespace scope.
No IL layout change (`il_def.h` untouched), no new message. All 236 GH tests by sft2 (`cpfe`, gcc base) on the final
source: only the 7 failures of the parent (`GH-pp-separate-conflict` 4, `GH-spec-only-empty-decl-c` 3) [R]; the new
tests also pass afterwards on the rebuilt tip [R].

## Part C (f18f613287)
`a_decl_parse_state.names_existing_external`, set in `create_external_symbol_for_linked_entity` in C mode when the
external symbol exists; `attach_spec_only_attribute` gives `ec_spec_only_redeclares` on `ok && !diagnosed`. Note
`gh-spec-only-20-implicit-declaration.txt`, a sentence in `ext_intf.rst`, the n1 and n2 reasons in the comments
(decls.c, expr.c).
**Proofs [R]:** `-implicit-decl-c` (4 mode cases) and `-old-gcc-c` (gnu 30300) fail on the parent (rc 0) and pass;
`-ok-c` passes on both (4 mode cases).

| T-C row | test | parent -> fix |
|---|---|---|
| (a) cm, gcc, gnu 140000 c17, gnu 30300 | implicit-decl cases 1-4 | rc 0 -> error |
| (a) modes that error already (plain c23, strict, older std) | none (unchanged) | |
| p01 call in a body | implicit-decl b1 | |
| p02 sizeof | b2 | |
| p06a made by an attribute argument | b3 (`r_pre`) | |
| p07a made by spec-only code | b4 | |
| p17d made in the lemma's own declarator | b5 | |
| p03a, p03b discarded, _Generic; p17a static | b6, b7 (`char` lemma: incompatible parameter) | |
| p09n, v1-v3 (gcc < 3.4, block declarations) | old-gcc b1-b3 | rc 0 -> error |
| p03c, p03e, p04, p05x, p07c-e, p09g, p10a/h, p17b/f/g | no test of their own (same path); probe [R] | error |
| p08a-g, p13, p03d, p10e/i (already errors) | none; probe [R]: still an error | |
| p09a-e, k-m (mirror) | existing tests; probes unchanged [R] | |
| p10b-d, f, g (`__builtin_` twins), p12a (asm label), p16 (tag/label) | ok-c | accepted -> accepted |
| coordinator's reverse list: two lemmas, lemma naming an earlier one, after such ghost code, asm-label name, parameter / local / static local / tag names, an implicit declaration of another name | ok-c | accepted -> accepted |
| p14 (C++20) | none: the rule is C only | |

n1: instrumented the position net and ran all GH tests of the time (234) plus the T-C and n1 probes: 358 calls of
`attach_spec_only_attribute` in the GH run, the net reached 0 times [R]. n2: no test possible (reason in expr.c).
Cerastes-mode reverse check beyond the -ok test (cerastes's own ghost tests through this front end): **not run** (needs
a cerastes build at this source: the rehearsal's job).

## Structured binding (9c007cdd8a)
`ok = !is_struct_binding_container` for a variable in `attach_spec_only_attribute`. Tests `-struct-binding`
(`--c++17/20/23/26`; file scope, `const auto&`, `auto&&`, from a class value, namespace shape sb5, `extern "C++"`
block, from a macro: 7 errors; parent rc 0) and `-ok` (real bindings beside spec-only code, bindings inside a spec-only
function body and a lambda of spec-only code) [R]. Also run with `cpfe-cp`, the -ok with code generation [R].

## The general look: other declarations whose names end without the mark
Each form below was put in spec-only code at file or namespace scope and in a block, C23 and C++20 (`_` in C++26), and
its names used in real code [R: `c/nm/gen.py`]. **Only the structured binding was silent.**

| form | outcome |
|---|---|
| `int a, *b`; `auto a = 1, b = 2`; a function declarator beside | error (bad form) |
| anonymous union, static or not | error (bad form / "attribute does not apply") |
| bit-field in unnamed struct, tag or enum beside a variable, forward tag by pointer, tag in pointer-to-array or return type | error (bad form, or "would declare") |
| tag or enumerator in `sizeof`, array bound, compound literal (C) | error "would declare" |
| tag in a parameter of a declared function pointer or of a defined function | C: prototype scope, not seen by real code; C++: "would declare" |
| `extern` / `static` variable | marked at namespace scope (name error in real code); refused in a block |
| parameter name of a function pointer | not visible |
| `auto *p`, `decltype(auto)` | marked (C: `auto *p` is an error) |
| variable template | error |
| `_` (C++26), also beside a real `::_` | marked (real code in the namespace gets the name error) |
| lambda-local types, `new struct N` | not visible / error |
| class member (`struct X { [[ghost(...)]]; }`) | error "attributes ignored here" |
| structured binding | **was silent; fixed** |

Two things that are not spec-only entities, left as they are (no change of meaning found [I]):
- a call of an undeclared function inside spec-only code declares a real function implicitly (C, warning), which real
  code can then name without a declaration (`(void)nf` compiles; without the spec-only code it does not);
- a block `extern` inside the body of a spec-only function declares a real external name; real code after it cannot
  see it, but a later real declaration of another type is checked against it (a diagnostic the erased program lacks).

## Not run / not done
`edgy` and `.rto` recordings for the 7 new test files (the box run makes them); the 32-bit posture; a cerastes build.
`c/upstream-section.md` holds the paragraphs for all three.
