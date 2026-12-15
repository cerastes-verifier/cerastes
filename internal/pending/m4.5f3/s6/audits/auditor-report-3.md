# auditor report 3: Audit X (M4.5f3 session 6), the class `cerastes::seq<T>`: no blocking finding; 3 should-fix, 8 notes

2026-12-15, 09:30 to 10:00 New York time (30 minutes of the 60). Snapshot 8f9d49e9 (base a79d01a1), audit worktree
`.claude/worktrees/m4.5f3-audit`, frozen x4 (`sha256sum`: cerastes 30a0d0b4..., cerastes-fe b0ea4199... [R]). Read-only: I wrote
only under `build/m4.5f3/s6/audit-x/` and this file. No process of mine is running. Advisor not called.
[R] = I ran it and read the output; [I] = inferred from reading.

## Verdict

**No wrong verification found.** 81 probe programs and 252 one-line isolations [R]. Every line that had to be refused or to
fail was reported, in its file or alone in its isolation, and every must-verify companion verified, with these exceptions,
none a wrong reading: the three `sizeof` forms of note 4; the unused `pure` functions of note 9; `seq<__int128>`, read as
`cerastes_seq(__int128)` is; and lines whose expectation was my error (a `check` after a failed one in the same function is
not reported; `_at` is total, so `f(S()) == 0` holds beside the reported row; an isolation that blanked a declaration its line
needed). The reader's identification, the rows of every member, the copies, the `==`/`!=` forms and the refusals by place held
against all five attacks. Three should-fix items (a completeness hole that contradicts the record and the doc page; a false
inventory fact with a dead reader branch; missing tests), and notes.

## Should fix

1. **A lemma's body cannot use a class-typed parameter or local in code position** (fail-closed, exit 2, misleading text).
   `src/backend/encode.cpp:36143-36158`: after a lemma body is read, every variable with EDG's `address_taken` is refused
   ("the address of the parameter "t" is taken (a lemma's parameter or local is never a memory cell)"). A member call's object
   and the copy constructor's `const seq&` argument set that flag, so `S u = t;`, `S u = t.first(1);`, `if (t.size() == 1)`,
   the recursive `lemk(t.subseq(1))` and `S w = u;` are all refused [R: `audit-x/p/lemma_b.cpp`, `lemma_c.cpp`, `lemma_d.cpp`,
   `lemma_e.cpp`, `lemma_g.cpp`]; only an empty body, a `CERASTES_CHECK` and a local built from constants pass (`lemma_a.cpp`,
   `lemma_f.cpp` verify). The C twin with the same body verifies [R: `p/lemma_c_spelling.c`]. So an inductive lemma over the
   class cannot be written. This contradicts record 0074 item 12 ("Items 1 to 11 and 15 to 17 hold with `cerastes::seq<T>`",
   `internal/decisions/0074-ghost-sequences-and-ghost-code.md:265`), the doc page ("Everything above holds for it: ... ghost
   locals and lemma parameters", `doc/modules/ROOT/pages/annotations.adoc`, `[#seq-class]`) and edg-backend-x2 report 3 ("the
   lemma-local class type is not a deviation"). No test pins it: both lemma tests have an empty body
   (`tests/annotations/seq_class_lemma.cpp`, `negative/seq_class_lemma_precondition.cpp`). Either excuse the implicit object
   and the copy's reference binding in that sweep, or pin the refusal with its own text and state the limit in the record and
   the page. The orchestrator decides which; it is not a soundness matter.

2. **The inventory's `!=` row is not what the tool prints, and the reader's `!=` branch is dead.**
   `internal/il-inventory.md:9779` says "`eok_not` (compiler generated) over a compiler-generated call of `operator==`".
   `scripts/cerastes-fe.sh --c++20 --il_display` on `audit-x/p/il1.cpp` and `p/il2.cpp` (a `pure` body, a `requires`, an
   `ensures`, two `check`s; both operand orders): 6 `eok_not` nodes, **none** `compiler_generated`; the 6 calls under them all
   are, 3 with `eval_right_to_left` [R: `audit-x/il1.il`, `il2.il`; P92's own listing `p92/out/p3_members.txt:210` shows the
   same]. `src/backend/encode.cpp:26074` takes its branch only when the `eok_not` itself is `compiler_generated`, so it is
   never taken [I: from that condition and the IL]; `s != t` is read by the ordinary `!` over the class `==`. The value is
   right and the Viper is the C spelling's [R: `p/ne_c.cpp` against `p/ne_k.cpp`: identical Viper, identical map rows but
   columns; `p/ne.cpp`, `p/vals2.cpp`: every must-fail `!=` line fails]. What is wrong: a gate-evidence row no output backs;
   `internal/encoding.md:2420` repeats it; the branch and the `not_node` leg of `class_member_call` (`encode.cpp:25753`) are
   code no test can reach. Delete the branch (the design report's row, "the regular `eok_not` path", was right) and correct
   both documents.

3. **Rules and accepted shapes without a test** (invariant 2).
   - (a) The `conversion` row that `class_convert` (`encode.cpp:25570`) puts on the count of `last(n)` and on each converted
     operand of `subseq(i, j)` (`:25905`, `:25924`): every `last` test has a `size_t` count and every `subseq` test has two
     operands of one type. My `p/rows1.cpp` lines 52, 56, 60 (`last` with `int`, `long long`, `char`) and 74 (`subseq(unsigned,
     int)`) fail with `conversion` [R] and can be lifted.
   - (b) An index, count or element of `char`, `unsigned char`, `short`, `long long`, `unsigned long long`, `wchar_t`,
     `char8_t`, `char16_t` (all read correctly [R: `p/rows1.cpp`, `p/elems2.cpp`]) has no test beyond `int`/`size_t`, and the
     refusal of a `bool` index or count has no pin: the header's trait admits `s[b]`, `s.first(b)`, `s.last(b)`, `s.subseq(b)`
     natively and the reader refuses them, `cerastes-sequence` "which is not an integer" [R: `p/boolix.cpp`, 7 lines].
   - (c) Shapes the reader accepts and reads correctly, none tested, the first in neither P92's nor P92b's table [I: grep of
     both reports]: a default argument of the class type (`S s = S(1, 2, 3)`, `S s = {}`; `p/u_default.cpp`); operator-function
     syntax (`s.operator==(t)`, `s.operator[](0)`, `s.operator+(t)`, and `g.operator=(S(2))` as a ghost statement); explicit
     template arguments (`s.first<unsigned char>(300)`: the argument's conversion keeps its `conversion` row; `p/iso/m_move_L23`,
     `L26` to `L28`, `L30`, `L31`); a ghost local with no initializer (`CERASTES_GHOST(S g);` is the empty sequence); `s.S::size()`;
     `(void)(g = S(2))` as a ghost statement [R: `p/vals2.cpp`, `p/shapes_ok.cpp`, `p/shapes_bad.cpp`, `p/iso/t_misc_L*`].
   - (d) A member or constructor explicitly specialized by the user, declared or with a body: refused correctly, no pin
     [R: `p/id_memspec.cpp`, `id_memspec_decl.cpp`, `id_memtspec.cpp`, `id_memtspec_decl.cpp`, `id_ctorspec.cpp`].

## Notes

4. `sizeof` of a pointer-to-member or function-pointer type naming the class verifies in code [R: `p/code6.cpp`, `code12.cpp`,
   `code14.cpp`, exit 0]: `names_seq_class` (`encode.cpp:13917`) follows pointers and arrays, not `tk_ptr_to_member` or
   `tk_routine`. Harmless (no object, no call; the same for a user's struct, `p/code15.cpp`); extend it or say so.
5. Tags of lookalike uses differ from the page ("are `cerastes-sequence`"): a temporary of a lookalike (`cerastes::seq<const
   int>(1)` in a `check`, any construction after a user-specialized constructor or after `#define explicit`) is
   `unsupported_annotation_expression`, "an expression of kind enk_temp_init" (`src/backend/expr_tree.cpp:517`); a ghost local
   of `seq<const int>` is `cerastes-ghost` [R: `p/id_elem2.cpp`, `p/id_ctorspec.cpp`, `p/macro_explicit.cpp`]. Refused either way.
6. `first_pure_write` (`encode.cpp:11369`) reads `d->variant.expression` for every `dynamic_init` kind but `dik_constructor`
   without testing the kind (`clone_class_init` and `class_value_root` do test). Unreachable today; one condition closes it.
7. `is_header_seq_template` caches by template pointer in a function-static map (`src/backend/seq_class.cpp:70`): right for
   one translation unit a process, stale if a process ever reads two.
8. Type names in texts: "may not fit in `char16_t`" for a conversion to `unsigned short`, "`char`" for `signed char`
   [R: `p/elems2.cpp:30`, `:19`]. Not determined whether Part X's (a base binary run of the C spelling would settle it).
9. A `pure` function with no contract that nothing applies is not read: `p/unused_pure.c` (the C spelling, an `_at` past the
   end) verifies [R]. The C spelling's behaviour, outside this diff; it matters when writing must-fail tests.
10. The frozen binary reads `<cerastes.h>` from the session worktree's `include/` (compiled in), not the audit worktree's; the
    two files were identical during the audit [R: `diff`]. An edit there changes what frozen/x4 does.
11. The page's `last(n)` row does not name the `conversion` row of a signed count.

## The five attacks

1. **Positive identification** [R]: an alias, `using`, a namespace alias, `const` typedef read correctly with a must-fail each
   (`p/id_alias.cpp`); a member, member template or constructor specialized: refused; `template class cerastes::seq<int>;` read
   correctly (P92 lists it); a forward declaration by the user: `a template` refused; a second copy of the header and a
   `#line` into the header's path: refused (`annotation_macro_changed`; physical path); `seq<bool>`, `<int*>`, an enumeration,
   `<const int>`, `<volatile int>`, a class, `<seq<int>>`, `<float>`, `<void>`, `<int&>`, `<cerastes_seq(int)>`, `<nullptr_t>`:
   refused (`p/id_elem.cpp`, `id_elem2.cpp`); `seq<__int128>` verifies as `cerastes_seq(__int128)` does (`p/t_i128.c`); a
   derived class, a user conversion operator to the class, a user specialization of `detail_::integer_` or `same_` ("a variable
   template"), `#define requires(...)`: refused; a function `int fn(cerastes_seq_tag_*)` or a null pointer cast converted in: "a
   constant of a sequence type" (`p/m_fn.cpp`, 11 forms); a move written as a cast, `(*&s)`, `(&s)->`, `(s, s)`, a
   pointer-to-member call: refused. **Folded constant:** 0 `ck_aggregate` and 0 `dik_constant` in the IL displays of six probes (copies,
   `const` parameters, `s + s`, default arguments, ghost locals, brace forms); `constexpr` is a compile error, `const`/`static`
   locals and globals are refused by place (`p/fold*.cpp`).
2. **Rows** [R]: `p/rows1.cpp` (45 functions, 36 that must fail, over `int`, `size_t`, `char`, `unsigned char`, `short`, `long long`, `unsigned`,
   `unsigned long long`, `wchar_t`, `char8_t`, `char16_t`): every out-of-range, negative or past-the-end index and count fails,
   every bounded twin verifies; `p/vals2.cpp` (31 wrong values: operand order of `+`, element order, `first`/`last`/`subseq`
   confused, `empty` negated, every `==`/`!=` form); `p/elems2.cpp` (24 element conversions); `p/shapes_bad.cpp` (47: copies do
   not alias, `g = h; h = ...` keeps `g`, a loop forgets a ghost sequence, each initializer form); `p/v_rows2.cpp`, `p/pre.cpp`
   (rows and preconditions inside ghost initializers, assignments, lemma arguments, invariants); `p/v_wf.cpp` (contracts,
   measures); `p/se.cpp` (29 side effects and real calls inside a class initializer: all refused); `p/ovl.cpp` (overloads
   across the spellings and across `long`/`long long` are kept apart).
3. **IL kinds**: the accepted shapes are the tables' but for item 3 (c); `usual_arithmetic_conversions` with null operands
   makes no diagnostic and reads no state [R: read `third_party/edg/src/exprutil.c:12073`].
4. **The class in code** [R]: 59 forms (`p/code1.cpp` and its isolations, `code2` to `code14`): 56 refused, a member call
   always `spec_call_in_code`; the 3 that verify are note 4.
5. **Side by side** [R]: `seq_sum`, `pred_seq_stack_reverse`, `seq_drop_past_len`, `pred_seq_stack_reverse_not_reversed`
   against their class twins: identical Viper once C's `(x ? 1 : 0) != 0` is removed, same map rows but columns
   (`audit-x/twincmp.py`); the C original of `pred_seq_stack_reverse` run as C++20 is identical to the class twin with no
   normalization at all. The one map difference in C mode (the loop's internal row at line 60 against 58) is C against C++.

## Claims reproduced, and not

- Reproduced [R]: both doc examples; the expectations of all 87 new files by direct `cerastes verify` runs on x4 without the
  harness (`audit-x/tchk.py`: 85 matched; the other 2, a duplicate expect line and EDG's own error numbers, read by eye and
  matching); no change to `src/vir`, `src/viper`, `src/driver`, `scripts` in the diff; no `inhale` or `assume` line in any
  Viper my probes emitted; the inventory's rows for the ghost assignment (`eok_ref_indirect` compiler generated over
  `operator=`, no `eok_assign`), `eok_reference_to` and the two adjustments (all compiler generated), the reversed `==`.
- Contradicted: the inventory's `!=` row (item 2); report 3's lemma-local statement (item 1).
- Not run: `regen_vpr`/`vprdiff` (10605 identical), the VIR self-test, `rejections.py`, `rejtexts.py`, `format.sh`,
  `--check-headers`, the native clang and GCC compiles. The folded-constant text being unreachable is consistent with what I
  saw and not proved.

Files: `build/m4.5f3/s6/audit-x/` (`p/` probes, `p/iso/` isolations, `out/` verdicts, `vpr/` Viper, `tout/` the 87 tests,
`il1.il`, `il2.il`, `run.sh`, `chk.py`, `twincmp.py`, `tchk.py`).
