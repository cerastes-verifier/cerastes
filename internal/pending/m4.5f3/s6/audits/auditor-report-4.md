# auditor report 4: Audit X2 (M4.5f3 session 6), the re-read of Audit X's fix round: no blocking finding; 1 should-fix (three over-refusals of the new walk), 1 should-fix (tests), 5 notes

2026-12-15, 10:28 to 10:45 New York time (17 of the 25 minutes). Snapshot 7e50d816 (parent 8f9d49e9), audit worktree
`.claude/worktrees/m4.5f3-audit`, frozen x5 (`sha256sum`: cerastes 054f5b65..., cerastes-fe 089eb589... [R]). Read-only: I wrote
only under `build/m4.5f3/s6/audit-x2/` and this file. No process of mine is running [R: `pgrep`]. Advisor not called.
[R] = I ran it and read the output; [I] = inferred from reading. Paths `p/...` are under `build/m4.5f3/s6/audit-x2/`.
Source lines are `src/backend/encode.cpp` of the audit worktree.

## Verdict

**No wrong verification found, and the walk fails closed.** 140 probe programs, the 114 class test files and Audit X's four
`!=` probes, all on x5 [R]. No lemma that takes a class variable's address by any route was accepted (65 attack programs:
59 refused, 4 report their wrong `check`, 2 verify as they should); an excused variable was never a cell and never
written; the class lemma's Viper is the C spelling's, line for line. The `!=` deletion changed no Viper. The refusals of
(3) and (4) are what the report says, and no earlier test changed its output.
What is wrong is the other direction: **the walk refuses three kinds of correct lemma with a text that is false** (item 1),
the first of which is any lemma that reads a struct field and copies, compares or calls a member of a class variable.
Fail-closed (exit 2), so should-fix, not blocking; but it leaves should-fix 1 of Audit X only partly closed, and a lemma
over a linked structure and a sequence is the first one a user of the class will write.

## Should fix

1. **The walk refuses a lemma that uses a class variable by value, saying its address is taken, in three cases the C
   spelling verifies.** `lemma_walk_expr` (`:30377`) fails on every node kind it does not name (`:30446`), on every
   reference to the variable that is not one of the two bindings (`:30393`), and above a depth of 64 (`:30375`); the sweep
   (`:36402`) then prints `error #cerastes-ghost: the address of the parameter "t" is taken (a lemma's parameter or local is
   never a memory cell)`. No address is taken in any of these:
   - (a) **A field access anywhere in the lemma, its contract included, beside a class variable the front end flags** (a
     copy, a member call in code, an `==` in a `check`). `p->x` is `eok_points_to_field` over a node of kind
     `enk_field` [R: `--il_display`, `c4.il:48204`, `:48225`; the parameter `t` has `address_taken: TRUE`, `:47985`], a
     kind the walk does not name. Refused [R]: `p/c3_field_contract.cpp` (the field only in `requires`),
     `p/c4_field_check.cpp` (only in a `check`), `p/c6_field_code_nobind.cpp` (the class parameter used only inside two
     `check`s; `p/b05c_field_noclassuse.cpp`, the same without `t == t`, verifies), `p/g10_list_step.cpp` and
     `p/e1_list_lemma_class_local.cpp`: the repository's own `tests/memory/lemma_nodes_count_values.c` read as C++20 with
     one line added in its lemma, `cerastes::seq<int> one = cerastes::seq<int>(1); cerastes::seq<int> two = one;
     CERASTES_CHECK(two.size() == 1);`, is refused at line 40, "the address of the local "one" is taken". The same file with
     that line in the C spelling verifies (`p/e1c_list_lemma_c_local.cpp`), as do `p/c3c_field_contract_cspelling.cpp` and
     the unchanged original (`p/e0_orig_as_cpp.cpp`). Without the field the class forms verify (`p/c1`, `c2`, `c5`, `c5b`:
     `*p`, `cerastes_owns(*p)`; `p/g1`, `g3`, `g4`: `fold`/`unfold`, `cerastes_old_value`, a subscript). That the cause is
     `enk_field` and nothing else is [I] from those pairs and the IL.
   - (b) **`?:` whose arms are class variables** (record 0074 item 2 lists `?:`): `S w = t.size() == 1 ? t : u;`
     (`p/b01_cond_init.cpp`), `lemk(u.size() == 2 ? v : v, u)` (`p/b03b_cond_lemma_arg_lv.cpp`),
     `if ((t.size() == 1 ? t : u).size() == 1)` (`p/a13b_cond_obj.cpp`), and
     `S w = t; CERASTES_CHECK((t.size() == 1 ? t : u).size() >= 0);` (`p/b02_cond_check.cpp`) are refused [R]. The last
     one's `check` alone verifies (`p/b02b_cond_check_noflag.cpp`): one statement decides whether another, unrelated, is
     accepted. Arms that are not variables verify (`p/b03_cond_lemma_arg.cpp`); the C form verifies (`c3c`, its line 8).
   - (c) **An expression deeper than 64**: a `check` of `n + 1 + ... + 1` with 70 terms beside `S w = t;` is refused
     (`p/g6_depth.cpp`); 20 terms verify (`p/g6b_depth20.cpp`) [R]. The reader's own walks allow 1000 (`:11393`, `:23836`).
   None is pinned by a test, none is in the record, the page or the report (which says "Should-fix 1 (lemma bodies and
   class values): FIXED"; `tests/annotations/seq_class_lemma_inductive.cpp` and `seq_class_lemma_locals.cpp` have no
   struct and no `?:`). Either extend the walk (a field node
   holds a field and no variable, so it is a leaf like `enk_routine` [I: il_def.h:13583]; the arms of an `eok_question`
   that stands as the object or the copy's source; the reader's depth), or give these refusals a text that says what is
   refused, pin them, and state the limit in record 0074 item 12 and the `[#seq-class]` section. The orchestrator decides;
   it is not a soundness matter.

2. **Rules of the fix round without a test** (invariant 2).
   - (a) The refusal of a lemma local of the class with no initializer (`:30108`, the implementer's "extension"): right and
     the C spelling's text exactly [R: `p/r3n_lemma_noinit.cpp` against `p/r3c_lemma_noinit.c`; x4 verified it, `out4/`],
     but no test (`grep`: only `negative/seq_class_reject_ghost_no_initializer.cpp`, the ghost local).
   - (b) The walk has no must-fail test that it alone decides. `negative/seq_class_lemma_reject_address.cpp` is refused by
     the reader at both lines [R: `tout/`]. I confirm the implementer's statement for real addresses: among the 59
     refused programs I found none the reader accepts. The programs only the walk refuses are those of item 1, where it
     is wrong; if they stay refused they are the pins.

## Notes

3. The report says the header's `operator=` "is not excused". The code excuses the object of every member, `assign`
   included: the test is `seq_class_routine(direct_callee(n)) != SeqMember::none` (`:30415`) [I]. Harmless today: the
   reader refuses every assignment in a lemma before the sweep [R: `p/a09*.cpp` 8 forms, `p/a22`, `p/d35`]. Naming the
   read-only members there would make the walk's own claim true if a lemma is ever given a write.
4. A lemma that takes `cerastes_owns(*p)` and does not give it back verifies with no leak row, in the class spelling, the
   C spelling and with no sequence at all [R: `p/c2nk_...`, `c2nc_...`, `c2ni_...`; class and C Viper identical]. So no
   leak row is lost by the class; whether a lemma should have one is not Part X's.
5. `names_seq_class` (`:13921`) answers "no" above 16 levels, as its loop did before: `sizeof` of such a type would be
   accepted [I, not run]. No object, no call.
6. The sweep's text names only the variable's declaration (the lemma's first line for a parameter), not the use: with
   item 1 a user cannot find what to change.
7. `scripts/cerastes-fe.sh --c++20 --il_display p/c4_field_check.cpp` in the audit worktree prints the listing, then 34
   errors (33 of the form 'the macro "cerastes_..." cannot ...', and the sweep's) and exits 2; `cerastes verify` on the
   file prints 1. I take it for the audit setup (Audit X's note 10: the header path compiled into the frozen binary is
   the session worktree's) [I, not looked into]. The listing is whole (`c4.il`, 48898 lines).

## The three checks

**(1) The walk** [R unless marked]. Attack forms, each in a lemma that also has an excused binding (`S w = t;`), all
refused, the reader first unless said (three do not test what they meant: a04 is refused for a `pure` function with no
body, d31 and d43 do not compile): a pointer local `S* p = &t` (a01), `(&t)->size()` in code and in a `check` (a02,
a10), `(*&t).size()` (a03, a10b), `&t != &u` (a10c), a reference local, `const S&` and `S&&` (a11, a11b), a move written as
a cast (a11c), a reference parameter of a lemma (a05: the type, then the sweep) and of a `pure` function with a body (d28),
a template `addr(T&)` (a08b), `addressof` by hand through `char&` (a08), `__builtin_addressof` (a08c), two lambdas (a07,
a07b), a local class (a26), a pointer-to-member call (a14), `static_cast<const S&>(t).size()` (d37), a comma object (a13),
`(void*)&t` (a17), an array of pointers (a18), a statement expression (a19), `if (S* p = &t)` and `if (S w = t; ...)`
(a12, a12b), `noexcept(&t)`, `sizeof(&t)`, `decltype(&t)`, `__typeof__(&t)` (a15, a15b, a15c, d38), `cleanup` and
`[[maybe_unused]]` on a local (a16, a21), `(void)&t;` and `return (void)&t;` (a25, a24), a destructor call (d27), a `goto`,
`while`, `switch`, `try` (d45 to d48), a `const S` and an `S*` parameter (d40, d41), a `CERASTES_GHOST` statement, local
and reference inside a lemma (a09e, a09f, a10d, a10e). **Written:** `u = t;`, `u.operator=(t);`, `S w = (u = t);`,
`if ((u = t).size() == 1)`, `lemk((u = t), u)`, a `check` of `(u = t).size()`, `S x = w.operator=(t);`,
`const_cast<S&>(t) = u;` (a09 to a09h, d35, a22): all refused; `w += u` does not compile (d43). **Accepted and right:** a
copy written by hand, `S(t).size()`, `S w = S(t)` (a06 verifies, a06b's wrong `check` fails), `t.S::size()`,
`t.operator[](0)`, `t.operator==(u)`, `t + t`, `t == t`, `S w{t}`, `S v = {t}`, `S e(t)`, `auto f = t`, nested blocks, a
`pure` function taking the class by value, character, `sizeof` and enumeration constants, a cast (a20, d29, d39, b07,
b08, b10 to b16, r4: each has a wrong `check` and it is reported); `true`/`false`, a null constant in `requires`, an
attribute `[[likely]]` on a branch (b06, g8, b04c, d44: verify). **A cell:** none; `p/k1.cpp` (a recursive lemma with
`requires`, `ensures`, `decreases`, three class locals, two copies, `==`, `!=`, `[]`, `first`, `subseq`, `+`, and its
caller) against `p/k1c.cpp` (the same lines in the C spelling, as C++20): the 111 non-comment Viper lines identical, the 37
map rows identical in Viper line, kind, category and source line, the contract's well-formedness rows among them.
**Rows:** `p/k2.cpp`, one lemma each with its parameter bound in code: postcondition (L6), termination (L9), the recursive
call's precondition (L13), index (L17), count (L21), two `check`s (L25, L29), the precondition at a ghost call from code
(L36), a `check` after a lemma call that proves less (L42): 9 of 9 reported.
Not determined: whether a use the walk cannot see can set the flag ([I]: every reference of a lemma's body is an expression
node under a statement or an attribute argument the walk visits, a local's own attribute is refused by the reader, and a
contract's parameter is an `enk_param_ref`; I did not trace EDG's every setter of `address_taken`, nor did the
implementer). A debug count of flagged variables against walked bindings over the test suite would settle it.

**(2) `!=`** [R]. `p/ne2.cpp`, one place each: a lemma's `ensures` (L6), `if (t != u)` in a lemma's code, both arms (L11,
L16), a lemma's `check` (L20), a lemma's integer local from `t != u ? 1 : 0` with `!(t != u)` (L24), a lemma-call argument
(L29), a `check` over ghost locals in both senses (L32, L34), a ghost integer (L36), a lemma's `requires` at its call
(L38), the condition of a `?:` that chooses a sequence (L41): 11 of 11 reported, the companions in the same functions
verify. Audit X's `ne.cpp` (a `pure` body, `requires`, `ensures`, an invariant), `ne_c.cpp`, `ne_k.cpp`, `vals2.cpp` on
x5: Viper byte-identical to x4's (`cmp` against `audit-x/vpr/`), maps identical but the file path, verdict text identical.
The deleted branch being dead is thereby confirmed by output, not only by reading.

**(3) The refusals** [R]. `CERASTES_GHOST(S g);`: x4 verified, x5 `cerastes-ghost` "the ghost local "g" without an
initializer ...", the text of `CERASTES_GHOST(cerastes_seq(int) g);` to the letter (`p/r1_ghost_noinit.cpp`,
`p/r1c_ghost_noinit.c`). `S g{}`, `= S()`, `= {}`, `= S{}`, `{1}`, `(1, 2)`, `(a)`, `((S()))`, `{a}`, `= S(a)`, `auto`:
still read, each value held by an equality that verifies, 7 of them also by a must-fail (`p/r2_ghost_inits.cpp`,
`p/r4_direct_inits.cpp`); the same forms as lemma locals (`p/r3_lemma_inits.cpp`, r4; 3 must-fails). `sizeof`: 11 types
naming the class through a pointer to member, a function type, a reference to function, a parameter, a nested function
pointer and a member of another class, and `alignof`, refused
(`p/s01` to `s11`, `s15`); `int P::*`, `int (*)(struct P*)`, `int (*)(...)` verify (`s12` to `s14`); x4 verified `s02`.
**Nothing lost:** the 114 class test files of the snapshot (Audit X's 87 and the 27 added since) run with x5 without the
harness (`trun.sh`, `tchk.py`): 112 match their `expect:` lines, the other 2 read by eye and matching (EDG's own errors
#415, #415, #415, #349 at L13 to L16; a duplicated expect line). The outputs of the 87 are byte-identical to the ones
Audit X kept from x4 (`cmp`, 0 of 87 differ).

## Claims reproduced, and not

- Reproduced [R]: the before and after of should-fix 1 (r4's lemmas refused on x4, verified on x5), of should-fix 3 and
  of note 4; the texts; "Viper of the `!=` probes identical"; "`lemma_h` stays refused by the older rule" (a09); the diff
  touches `src/backend/encode.cpp` only under `src` (`git diff --stat 8f9d49e9 7e50d816`); no `inhale` or `assume` is
  added by the diff ([I]: it adds no emission at all, only a walk, two conditions and deletions).
- Contradicted: "the header's `operator=` ... is not excused" (note 3); "should-fix 1: FIXED" holds for the audit's
  `lemma_b` to `lemma_g` and not for item 1's programs.
- Not run: `regen_vpr`/`vprdiff` (10710 identical), the VIR self-test, `rejections.py`, `rejtexts.py`, `format.sh`, the
  harness itself, the native compiles; `first_pure_write`'s kind check (unreachable, read only).

Files: `build/m4.5f3/s6/audit-x2/` (`p/` probes, `out/` and `vpr/` x5, `out4/` and `vpr4/` x4, `tout/` and `tvpr/` the
114 tests, `ax/` Audit X's probes on x5, `c4.il`, `run.sh`, `trun.sh`, `tchk.py`, `tests_all.txt`).
