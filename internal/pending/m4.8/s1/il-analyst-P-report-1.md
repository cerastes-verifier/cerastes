# il-analyst-P-1 report: Part P, table T-P and prototype (2026-12-29/30)

## Verdict
No soundness finding: on the prototype no wrong statement verifies, no trust rests on the weaker statement, and zero-size members are all refused (no guard needed). The only flips in the candidate tests are 2201's two. Four places of record 0088's draft need correction (below), and the change needs four files outside my briefing's list.

## Evidence (all on disk under S = W/build/m4.8/s1)
- Table: S/t-p/table.md (117 rows, C23 and C++20 agree on each). Base S/frozen/base/cerastes, prototype S/p-wt/build/cerastes.
- Notes (modes, copies, readers, member order): S/il-analyst-P-notes.md.
- Patch: S/t-p/part-p.patch (clang-format clean). Inverse tool prototype: S/t-p/unorder.py.
- Prototype T-P: every row as record 0088 1a-1e says, but one: `px + 1 < pz` (x, y, a[3], z) is undecided, not verified (table members L192): x at its end and z at offset 0 meet the edge test although y lies between. Fail-closed. An adjacent-only edge (index difference 1) would decide it and is sound only because no member has size 0; I did not build it. Say it in the record or ask for it.
- Members in code, check, negated, one past the end (all four forms: neither verifies), array beside scalar, nested (parents differ: neither), struct array elements and matrix rows (neither), `||`/`?:`/`!!`/`==`/`!=` positions in requires (S or C as planned), invariants and `do {} while (0)`, two unrelated locals/globals/heap blocks (negation verifies), caller of requires(p <= q) with two members (reported), with two array elements (verifies).
- Two parameters with separate `owns`: `check(!(p < q))` is already reported on the base; with `owns_block` it verifies on both. Nothing newly fails in any T-P or progs2 program.

## Regeneration (candidate tests, not the whole tree)
- Candidates: the 1,506 test files whose base Viper holds an ordering statement or a `pointer-comparison` row (found by text in S/base/vpr); 2874 + 15 .vpr regenerated. 52 .vpr (26 tests, 2 modes) and their maps change; unorder.py gives all 52 back the base bytes. The whole-tree regeneration is still owed to the proof of the commit.
- Self-test: 6216 cases, 17 .vpr change, all 17 restored by unorder.py, and all 17 run under Silicon give their headers' lines.
- The 26 changed tests run on both binaries, both modes (S/t-p/pairs.py): the only differences are
  - tests/memory/negative/ptr_spec_order_members_wrong.c: `check @ L19` -> verified (both modes);
  - tests/memory/negative/ptr_arith_order_two_objects.c: the `pointer-comparison @ L28` line goes (L22, L33 stay).
  All 24 others give their expected lines on both.
- Time, 52 runs: base 520 s, prototype 512 s (load about 65, other sessions). Slowest five on the prototype (base -> prototype): pointer_arithmetic_contract.c c23 16.3 -> 14.7; pointer_order_statement_error.c c23 11.2 -> 13.1; ptr_spec_result_order.c c++20 13.8 -> 12.7; fnptr_tab_range_arithmetic.c c23 12.4 -> 12.5; pointer_order_statement_error.c c++20 12.8 -> 12.3.
- lint_viper on the 52 changed files: exactly one problem each, `rank` not in the closed list of Block domain functions (lint-owner: lint_viper.py near 32623, 32785-32822).

## Code shape proposed (the patch)
lower.cpp (mine):
- `ordering_today_` (std::map<const Expr*, bool>), filled by `classify_orderings()` as the first line of `Lowerer::run()`: requires_/ensures_ of every function (true), decreases_ (false), and in bodies invariants (true), measure (false), keeps `when` (false) and `then` (true). `classify_ordering` keeps `true` only through ReportAt, ToBool, BoolToInt, `&&`, `||`, and the arms of `?:`; a node met with two meanings is an internal error.
- `ptr_order_statement`: classified true = today's text; else `one_complete_object && c_order`. A node not classified with `cmode_ != None || once_invariant_` is an internal error; a `check`, ghost statement or lemma body is C by default.
- `ptr_order`: the row asks `one_complete_object`, the value is `c_order`. New helpers `one_complete_object`, `c_order`, `order_op`. `one_object` stays (difference row and S).
Outside my list, needs your word (no row of section 2's table owns them):
- src/vir/lowered.h: `bool rank` flag; src/vir/lowered.cpp: "rank" in `is_domain_function`; src/viper/emit.cpp:963 passes it; src/viper/prelude.h: the parameter. prelude.cpp (mine) emits `  function rank(r: Ref): Int` after ARGV_LIVE's line, only when used.
Not written: selftest_cases125.inc (no final code before the record).

## Inverse text rule (proof of the tool commit)
1. Delete the prelude line `  function rank(r: Ref): Int`; every Viper line number above it in the .map, and in a self-test file's `// expect:` header (`@ L<n>`), drops by 1.
2. `((A != null) && (B != null)) && (lvloc(block_of(A)) == lvloc(block_of(B)))` -> the same with `(block_of(A) == block_of(B))`.
3. Innermost first, `(block_of(A) == block_of(B)) ? (offset_of(A) OP offset_of(B)) : (((parent_of(block_of(A)) == parent_of(block_of(B))) && (!((index_of(block_of(A)) < index_of(block_of(B))) ? ((offset_of(A) == len(block_of(A))) && (offset_of(B) == 0)) : ((offset_of(B) == len(block_of(B))) && (offset_of(A) == 0))))) ? (index_of(block_of(A)) S index_of(block_of(B))) : (rank(A) OP rank(B)))` -> `offset_of(A) OP offset_of(B)`, S = `<` for OP `<`/`<=`, `>` for `>`/`>=`.
Everything else is refused.

## Corrections to S/0088-draft.md
1. 1c "the body of a `pure` function": vacuous. A pointer ordering is REFUSED in a pure body, a quantifier's function, a pure function's own requires/ensures (encode.cpp:34038-34047, probes S/t-p/acc). Also refused: in `decreases`, under `old`, in an atom's count, an element's index, a trailing quantifier argument.
2. 1c "T-P FILLS: predicates": no predicate can hold a pointer ordering (value clauses compare integers or sequences, check.cpp:4484-4525; a predicate on a structure with an `int *` member is refused). "the left of an implication": there is no implication operator; it is `!a || b`, a negation.
   Add the node kinds looked through: ReportAt, ToBool, BoolToInt (a superset of what the string trust peels). Keeps clause: `when` C, `then` today's meaning (acceptance of an ordering there not probed).
3. 1d "T-P FILLS: copies": no ordering node is copied (lower.cpp fq_resolve :18218, fq_loop_read :19098, strip_instances :41631 rebuilds only the `&&` spine, subst_formals :42197 and apply_site_forall :42236 copy only a quantifier's arguments, where orderings are refused; encode.cpp clone_place builds places only). The internal error is for `cmode_ != None` OR a `do {} while (0)` invariant (lowered with cmode_ None).
4. 1e's last sentence is wrong as worded: two parameters with separate `owns` could not be proved `!(p < q)` before either (one array). The negation is lost only for pointers into different blocks of one complete object. (`check(!(p < q))` over two parameters with `owns_block` still verifies.)
"Why it is sound", trust paragraph, T-P FILLS:
- check.cpp:14349-14440 and 14503-14580 (string_ordered, result_string_chain) and encode.cpp:36079-36370 (read_chain) read orderings only as conjuncts of an `ensures` clause's `&&` spine or of the right side of `r == NULL ||`: all today's-meaning positions. lower.cpp:21844 `cerastes_strlen(r)` means something only through that atom. `!!(s <= r)` is read by none of them.
- check.cpp:355-460, 1085-1240 (trusted bodiless contracts, 0037 item 12): a polarity walk that only accepts or refuses; no fact comes from it. But one change to state: a NEGATED ordering in a trusted `ensures` (its "Weak" class) now gives the caller `!C`, stronger than `!S`. It is implied by the written text being true (C(a<b) implies the machine order), so sound; a FALSE trusted contract (`!(p < r)` with r a later member) can now make the caller vacuous where it did not. `!!(p <= r)` there states C, weaker.
5. 1a, size zero (your question): empty struct (C and C++, also a C++ class with only a method), `int a[0]`, `int m[3][0]`, flexible array member, a struct of only such: all refused (cerastes-unsupported_declaration: decisions 0043 item 2, 0059 item 2, 0063 item 1; `struct Z { int a[]; }` alone in C is the front end's #3251). No guard; no wrong twin possible (S/t-p/zero/*.c). Record one line: the sibling rule rests on no member having size 0.
Also worth a line: a `check` can order pointers to freed members (`a < b` after `free`), as `<=` within one freed block already could: annotations speak of addresses.

## Questions for you
1. Approve the four extra files (lowered.h, lowered.cpp, emit.cpp, prelude.h)? Recommended: yes.
2. Edge test for non-adjacent members: keep the plan's (recommended) or decide adjacent-only?

No counsel calls. S/p-wt is a registered detached worktree (patched, built); remove it or keep it for the final code. No process of mine is left.
