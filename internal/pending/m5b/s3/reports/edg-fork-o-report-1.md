# edg-fork-o report 1 (step 1: table T-O)

**Outcome.** The table is in `o/table-TO.md`.  Part O fits: a prototype of the three hooks is 119 added lines of `src/`
(limit 240).  It is uncommitted in `m5b-fork-o` (copy: `o/proto.patch`), builds, closes every silent pair I found except the
using-declaration one (question 3), and leaves the 229 `GH-*` test files' per-file results as on the parent (the same 7
failing cases in `GH-pp-separate-conflict` and `GH-spec-only-empty-decl-c` before and after; not looked into) [R].

**Silent differences found today (ghost program vs erased program)** [R]:
1. `__attribute__((cleanup(h)))` with a mixed set: EDG warns "invalid cleanup routine" and drops the attribute; the erased
   program runs the cleanup.  A verified program could differ from the built one.  Not in the plan's rule; hooked (H3).
2. A spec-only `= delete` overload that resolution SELECTS: a requires-expression is false, erased true.  The rule's words
   ("selects no function") do not cover it.
3. Mixed sets: b5b, b5c (ambiguity in requires/SFINAE).
4. A mixed set as a value: 42 of 49 positions are accepted today, among them template deduction (`apply(h, t)` in a
   requires-expression is false, erased true).
5. `using N::g;` of only spec-only names is accepted; erased does not compile (no runtime difference).

**Decisions I need** (each built my recommended way unless said):
1. **Rule (1) also when the selected function is spec-only** ("selects no function of the program").  Yes: needed for item 2.
2. **Refuse also when the spec-only candidate is not viable** (the rule as written).  Cost: a concept over a mixed set applied
   to a type no overload takes (`static_assert(!C<Z>)`) is a hard error though the erased program compiles.  Recommend: keep
   the rule (fail closed), record the limit.  A narrower rule is not clearly safe: the erased set of one function takes EDG's
   non-overloaded call path, which is not identical to resolution [I], and a later-declared overload can hide behind
   visibility [I].  cerastes today refuses lemma names that anything else declares, so it meets none of this until that is lifted.
3. **using-declaration of only spec-only names**: close it in this part, as its own commit (about 15 lines, not built), or
   record it?  Recommend close: record 0074 item 14 (iv) says any use of the name is an error.  `alias("g")` of a ghost is of
   the same kind (erased: undefined entity); recommend record only.
4. For your information, part of the rule as built: a **template-id** (`h<int>`) is exempt from (1) and (2) (no spec-only
   template exists, so no spec-only function matches it); `(h)(x)` and `((h))(x)` are callees; `(&h)(x)`, `(*h)(x)`, `(c ? h : h)(x)`
   and `ap((h))` are refused (the name is a value there).

**Not run:** `edgy`; `cpfe-cp`; non-`GH` tests; the random differential; expansion statements, `__if_exists`.
Seen, not chased (not ghost matters): `__builtin_addressof` of an overload set asserts in the front end; a generic lambda
applied to an overload set in a requires-expression asserted (declarator.c 3343) in the erased program.

**Next (step 2)** after your answers: two commits ((1) with H1; (2) with H2, H3), the `GH-spec-only-mixed*` tests, the
differential, note, `ext_intf.rst`, upstream section.
