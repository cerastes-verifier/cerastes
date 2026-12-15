# edg-backend-x3 report 1: Audit X fix round for Part X: frozen/x5; all four items done, no STOP

2026-12-15 (about 11:40 to 12:20 New York). Nothing running; nothing committed; advisor not called. [R] = run or read this session.
Files changed: `src/backend/encode.cpp` only (src/vir, src/viper, src/driver, scripts, include: not touched [R: `git status`]); `internal/il-inventory.md`, `internal/encoding.md` (docs). build/ = frozen/x5 (`sha256sum -c` in the frozen dir: OK). I do not rebuild without the orchestrator's word.

## Outcome
- Should-fix 1 (lemma bodies and class values): FIXED. The audit's `lemma_b` to `lemma_g` verify; `lemma_c_spelling.c` verified before and after; `lemma_h` (`u = t` in a lemma) stays refused, by the older rule "an expression statement in a lemma's body that is not a call of a lemma" (a lemma has no write), not by the sweep. Positive identification by a walk of the lemma's IL (below).
- Should-fix 2 (`!=`): FIXED. Dead branch and the `not_node` leg deleted; docs corrected to `--il_display`'s output. Viper and verdicts of `ne`, `ne_c`, `ne_k`, `vals2` byte-identical before (frozen/x4) and after [R: `cmp`].
- Should-fix 3 (parity with C): ghost local with no initializer: FIXED (refused, C's tag and text). `(void)(g = S(2))`: C refuses `(void)(g = 2)`, and x4 ALREADY refused the class form with the same text: no change (the test-mutator has pinned it: `seq_class_reject_ghost_void_assignment.cpp`).
- Note 4: FIXED (`names_seq_class` follows pointer-to-member and routine types). Note 6: FIXED. Note 8: **not Part X's** (below): no fix.
- Proof against the Q1 commit's regeneration: every existing .vpr and map identical (10605 of 10605), self-test identical, rejections 0 MISMATCH, rejtexts the same 4 files as x4's. Against x4: zero differences in any text or Viper, but the 9 added tests (below).

## Diff by function (encode.cpp)
| function | change |
|---|---|
| new: `LemmaUseWalk`, `lemma_walk_expr`, `lemma_walk_init`, `lemma_walk_attributes`, `lemma_walk_statement`, `lemma_class_variable_excused` (before `annotation_statement`) | the walk of should-fix 1 |
| `encode_body` (parameter loop) | a parameter flagged `address_taken` is made a cell (`mark_address_taken`) unless it is a lemma's class parameter that `lemma_class_variable_excused` excuses (without this, the sequence parameter became a cell: "internal inconsistency: a cell of a sequence type", exit 3: found by the first run) |
| `encode_body` (the lemma sweep after the body) | `if (lv->address_taken && !lemma_class_variable_excused(lv, r))` |
| `operation` | the `eok_not` branch over a compiler-generated `eok_not` deleted |
| `class_member_call` | parameter `not_node` and its legs deleted (`equal` is now always true; the `!=` never reached it) |
| `ghost_declaration`, `lemma_local` | refuse `is_seq_class(type) && !v->has_explicit_initializer` (il_def.h:11624) with the existing "without an initializer" refusals |
| `names_seq_class` | recursion with a depth guard: pointer/reference, array, `tk_ptr_to_member` (class and member type), `tk_routine` (result and each parameter) |
| `first_pure_write` | reads `variant.expression` only for `dik_expression` / `dik_class_result_via_ctor`; any other kind holds no expression: null |
format.sh was run (one line of mine rewrapped); `format.sh --check`: 124 files conform.

## Should-fix 1: how it is established that EVERY address-taking use is one of the two bindings [R, [I] where marked]
The flag is a single bit, so counting uses is impossible from it. The rule is the converse: **the variable is excused only if every reference to it anywhere in the lemma is one of the two bindings**; since EDG sets `address_taken` only on a reference to the variable (exprutil.c `change_ref_kinds(... SRK_ADDRESS_TAKEN)` over the operand's reference entries; symbol_ref.c:2512) [I: read in the grep, not traced to every call], a flag that could come from a use other than the two needs a reference that is not one of them. The walk (`lemma_class_variable_excused`) covers: every statement of the body (blocks, declarations and their initializations `v->initializer.dynamic`, `stmk_init`, expression statements, `if` condition and both arms, `return`), every attribute argument (the statements', the routine's, the parameters'), through expression nodes of the kinds `enk_operation`, `enk_temp_init`, `enk_variable`, `enk_routine`, `enk_param_ref`, `enk_constant` (integer only). Bindings counted: (1) the object operand of an `eok_dot_member_call` whose callee `seq_class_routine` identifies (after compiler-generated `eok_lvalue_adjust` / `eok_class_rvalue_adjust`); (2) the source of a `dik_constructor` that `seq_class_routine` identifies as the header's copy constructor, in `class_copy_source`'s shape. Anything else makes the walk fail (fail closed): an `enk_variable` of the target outside (1) and (2), an expression kind not named, a statement kind not named, an address constant, a depth over 64, an attribute argument that is not readable, a non-declaration entity, a flag with zero bindings seen. `enk_param_ref` is a leaf: a contract names a parameter by number (expr.c `make_param_ref_operand`; class_decl.c:3576), a node that holds no variable (this is what the first debug run found: the contract's nodes are of that kind).
- The `==` and `+` argument is a by-value `seq` (the IL shows `bool (cerastes::seq<int>) const noexcept`), so it is a copy-constructor binding (2), not a third kind: **no excuse beyond your two** was needed. The header's `operator=` never reaches a lemma (a lemma has no write), so it is not excused.
- Evidence the walk really refuses: `p/n5.cpp` (`const S& r = t;`) makes the walk fail (a debug print I had added showed it, since removed) and the program is refused (twice, by the reader's own texts); `n3`, `n4`, `n6` (`&u` in a pointer local, a pointer cast, a check) are refused by the reader before the sweep. I could not build a program the reader accepts that the sweep alone refuses (the reader refuses every address form first): the walk is the backstop, tested by that one debug-print run only [I: no must-fail test exists that only the walk catches; the existing `seq_class_lemma_reject_address.cpp` is refused by the reader at lines 11 and 14].
- Before/after (frozen/x4 against build): lemma_b, c, d, e, g: refused ("the address of the parameter/local ... is taken") -> verified; lemma_f verified -> verified; lemma_h refused -> same refusal. New probes in `edg-backend-x3/p/`: `v1.cpp` (a recursive lemma, a lemma called with a class argument, `+`, `==`, `subseq`) verifies; `n1` (wrong ensures), `n2` (a failing check on a class local) fail with the right rows.

## Should-fix 2
Deleted. Docs: `internal/il-inventory.md` (the `!=` row now says: `eok_not` NOT compiler generated, 6 of 6 in `il1.il`/`il2.il`, over the compiler-generated `eok_dot_member_call`) and `internal/encoding.md` (the `!=` bullet; I also added a bullet for the lemma excuse). No other text mentioned the compiler-generated `eok_not` (`grep`).

## Should-fix 3 and notes
- `CERASTES_GHOST(cerastes::seq<int> g);` before: verified (the empty sequence); after: `error #cerastes-ghost: the ghost local "g" without an initializer (a ghost local is declared with its value: record 0074 item 15)`, the C spelling's text [R: `c3a.c`, `c3a.cpp`, x4 and build]. `S g2{}`, `S g3 = S()`, `S g4 = {}`, `S g5 = S{}`, `S g6{1}` still verify (`p/c3f.cpp`). **Extension, report if unwanted:** the same refusal for a lemma local `S u;` (`p/c3g.cpp`; before it was read as the empty sequence), since item 16 says a lemma's local is declared with its value; say if you want it back.
- Note 4: `sizeof(PMF)`, `sizeof(S (*)(S))`, `sizeof(int S::*)` (audit's code6, code12, code14) now `error #cerastes-sequence: sizeof of the class cerastes::seq<T> ...`; code15 (a user's struct) unchanged.
- Note 8: **the C spelling gives the same text.** Probe `p/n8c.cpp` on `frozen/base` (before Part X): `char16_t` as an earlier parameter type, then `cerastes_seq_of(unsigned short, sh)` -> "the value may not fit in `char16_t`". Cause: `vir::Program::int_type(name, bits, signed)` (src/vir/vir.cpp:721) interns by width and signedness and keeps the first name given, so a 16-bit unsigned type is named after whichever such type the program mentioned first. Not Part X's; src/vir is a STOP; no fix. (Without an earlier `char16_t` the text says `unsigned short`: `n8.cpp` on base and build.) The audit's `p/elems2.cpp` has `u'a'` earlier.

## Proof (logs `edg-backend-x2/x5-*.log`, outputs `build/m4.5f3/s6/x5/`; `proof.sh x5`)
frozen/x5 (`frozen/x5/SHA256`): cerastes `054f5b65...`, cerastes-fe `089eb589...`, selftest `c69ccce5...` (unchanged), cerastes-fe.sh `8d3bf804...`.
| check | vs the Q1 commit (q1x) | vs x4 |
|---|---|---|
| regen_vpr | 10710 expected, 10710 written, 0 missing | |
| vprdiff | 10605 in both: **10605 identical, 0 differences**; 105 only new | 10710 in both: **10710 identical, 0 differences** |
| VIR self-test | 4441 + 1162, 0 problems; directory identical (`diff -rq` empty) | identical |
| rejections (3933 runs) | **0 MISMATCH**; 23 "added" tests, no change or removal | only 9 added tests (below) |
| rejtexts | the same 4 files as x4 (`seq_macro_define_{ghost,lemma}.c`, both modes) | **0 text differences** (beyond line 1, the command path); 9 only-new |
| cmpwalk | 3 files differ (`lemma_ensures_at_end.c`, `seq_macro_define_{ghost,lemma}.c`), as in x3/x4 | same list |
| `format.sh --check` | 124 files conform | |
The 9 tests only in x5's rejtexts / rejections (the test-mutator's, since x4): `seq_class_reject_{bool_index, ghost_no_initializer, ghost_void_assignment, sizeof_member_pointer, spec_constructor, spec_member, spec_member_declared, spec_member_template, spec_member_template_declared}.cpp`.

**Two things about the proof you must know.**
1. The tree held 18 test files with a bad header (the test-mutator's work in progress: a `twin:` that points into `negative/`), so `proof.sh`'s `rejections.py` stopped at "bad header" (31 lines) and its `regen_vpr` skipped them. I ran `rejections.py` in a private copy of `scripts/` and `tests/` without those 18 (`edg-backend-x3/tree`, deleted; list in `edg-backend-x3/badhdr.txt`); the 18 are therefore NOT in the regen/vpr counts above. I ran each of the 18 directly with `frozen/x5/cerastes verify` [R: `edg-backend-x3/bh/*.out`]: the 5 positive ones verify (`seq_class_{count_types, integer_types, lemma_inductive, lemma_locals, shapes}.cpp`), the 12 negatives report their expected error and line (out-of-bounds L13 x2, conversion L13 x4 and L15, postcondition L20/L16 x2, check L35/L40), and `seq_class_lemma_reject_address.cpp` is refused at L11 and L14 with `cerastes-sequence`. I did not run the harness on them (no runner started).
2. `x5-rejections.log` (the proof.sh one) is the failed run; the real one is `x5-rejections-q1x.log` (exit 1 only because tests were added: "DIFFERS ... added:").

## Not done / for the orchestrator
- Tests for what I changed are the test-mutator's: should-fix 3 (c)'s ghost-local test exists (`seq_class_reject_ghost_no_initializer.cpp`); a lemma-local-without-initializer test (the extension) and a test that only the walk catches do not exist (I found none constructible).
- No process of mine is running; scratch is `build/m4.5f3/s6/edg-backend-x3/` (probes `p/`, `lem.sh`, `rejcmp.sh`, `bh1.sh`, `vb/` and `va/` the before/after Viper of ne*.cpp).
