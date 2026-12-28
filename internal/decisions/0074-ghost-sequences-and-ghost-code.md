# 0074 — Ghost sequences and ghost code (M4.5f3)

- **Status:** **accepted** (2026-12-15, M4.5f3 session 6, with its As built section below; filed 2026-12-10, M4.5f3 session 1, after P91, FP and S60 (a), (c) and (e), and after the
  orchestrator's advisor checkpoint, before code: invariant 6; S60 (b) and (d) added the same day; P92 not yet run),
  written from the plan's §2 (`.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md`, approved by the owner on
  2026-12-10); to be revised only by the decision tables of P91, S60, FP and P92 (below, "Facts and the branches
  taken"; S60's fixtures are filed as `tests/viper-smoke/memory/s60_*.vpr`) and by the audits (A1, A, AL; F; B; P; E;
  G; L; M; D; X). From its filing on, this record wins over the plan. Owner decisions (`internal/questions.md`, the
  block "The planning of M4.5f3"; every option of every question was fail closed):
  - **570:** the unmapped Silicon error at an instance measure is this row's (item 20).
  - **571:** magic wands (a walk that keeps its list or tree, `push_all.c`) are the new flat row S14.
  - **573:** both spellings of the sequence type, `cerastes_seq(T)` and the C++ class `cerastes::seq<T>` (item 12).
  - **574, 577:** lemma functions and ghost locals are built, inside the attribute `cerastes::ghost`, with an EDG fork
    series in this row (items 13 to 18); the three termination limits of record 0073 and its D5 go to M8.
  - **575, 578:** the lint admits the type name `Seq[Int]` and one fixed prelude block of eight total functions,
    nothing else with a bracket (items 5, 11, 19).
  - **576:** a predicate's value parameter and VeriFast's `?x` binders are not built (a getter instead; M8).
  - **579:** the fork series is built on today's pin `f0ed5525af`; cerastes pins the series' tip; the fork's
    upstream merge stays M5b's.
  - Settled by the planner, shown to the owner with the plan: the macro names `CERASTES_LEMMA` and `CERASTES_GHOST`;
    a ghost statement only directly in a block; no mutual recursion among lemmas; a ghost local of an integer or a
    sequence type only; the fork's name-use rule (item 14 (iv)); the total prelude; the port's `seq_sum` written total.
- **Amends** 0062 items 2, 3 and 6 to 10 (sequence-valued `pure` functions); 0069 items 8 and 10 and 0070 items 8 and
  9 (sequence-valued getters and entry values); 0070 items 4, 10 and 12 and 0013 item 1 (loops, measures, two
  instances of one predicate); 0067 items 1 and 17 (the lint: `Seq`, `|`, `++`, `..` and two bracket shapes); 0038
  item 3, 0047 items 7 and 10, 0070 item 11 (a loop that calls a lemma over an instance is a predicate loop); 0007 (an
  EDG series that extends attribute registration, Part E); 0008 item 2 (every annotation macro's argument: item 18, "The
  preprocessor channel", session 3). New tags `sequence`, `ghost`, `preprocessor_state_change` and
  `preprocessor_scan_incomplete`; no new category.

## Context

A list's or a buffer's content cannot be stated today: a contract names integers, a `pure` function returns an
integer, and a predicate's value clauses compare a getter with constants. VeriFast's `reverse.c` and `sum_full.c`
state what a stack holds as a value list, and M4.6's string contracts need what a buffer holds. This record gives
cerastes **ghost sequences** of integers, lowered to Viper's `Seq[Int]` through a fixed prelude of total functions,
usable wherever a `pure` function's value or an annotation expression stands, and **ghost code** that every other
compiler ignores: ghost locals and lemma functions written inside the attribute `[[cerastes::ghost(…)]]`, which
needs the EDG front end to parse a declaration or statement inside a registered attribute's argument and to keep
real code from naming what it declares (a series on the organization's fork, pinned at its tip). The planning's
spikes (`internal/pending/m4.5f3/planning/spike-seq.md`, `syntax.md`) showed that a sequence-valued getter with
`cerastes_old_value` states both ports' contracts, that `reverse.c`'s loop verifies with no lemma, that Silicon checks
an index but clamps a slice silently (so cerastes writes its own rows), and that the sequence surface compiles
natively and in today's EDG while a lemma written as an ordinary function fails the native check.

## Decision

**Sequences (the C spelling, read in C and in C++)**

1. **The type.** `cerastes_seq(T)` (`<cerastes.h>`) is the type of finite sequences of values of the integer type `T`
   (character types included; `bool` and an enumeration are not element types: no consumer, refused with `sequence`,
   M8). It is a pointer to a function type that returns `T` and takes a pointer to the header's `struct
   cerastes_seq_tag_`: distinct per `T` in both languages, complete and scalar to every compiler, never called. The
   back end reads that shape as a sequence type only when the tag is the header's own, the tag parameter and its
   pointee are unqualified and the routine type carries no exception specification (`noexcept(false)` included) and
   none of the routine-type properties `seq_shape` lists (a does-not-return flag, `warn_unused_result`, a calling
   convention, …; each either stopped earlier by the attribute gate or refused there: Audits A, A2r and A4r; a
   `const` tag, a C++ `noexcept` or a `warn_unused_result` routine type is a lookalike, refused as any other function
   pointer, fail closed); an `extern "C"` spelling is the header's own type in the Clang emulation mode cerastes runs
   EDG in (decision 0007; the mode options that would make C and C++ function types distinct are refused by the
   driver), and would be a lookalike in a strict mode; any other function-pointer type stays refused. The element's
   own qualifiers are not part of the sequence (`cerastes_seq(const int)` is read as `cerastes_seq(int)`: the same
   values). No sequence expression is ever evaluated by a compiled program (annotations are erased, `pure` functions
   are never called, ghost code is inside the attribute), which is why `==` on it may mean equality of sequences.
2. **The operations** (macros over functions declared and never defined, read by their shape as `cerastes_old` is):
   `cerastes_seq_empty(T)`; `cerastes_seq_of(T, e_1, …, e_n)`, n at least 1; `cerastes_seq_len(s)`;
   `cerastes_seq_at(s, i)`, of type `T`, never an lvalue to the reader; `cerastes_seq_concat(s, t)`,
   `cerastes_seq_take(s, n)` (the first `n`), `cerastes_seq_drop(s, n)` (all but the first `n`); `s == t`, `s != t`;
   `c ? s : t`. **The reader types every operand itself** (the header passes them through `...`, so EDG checks none):
   both operands of `_concat`, both arms of `?:` and both sides of `==` are of one `cerastes_seq(T)`; `i` and `n` are
   integers; each `e_k` is an integer converted to `T` with a `conversion` row. `check.cpp` checks the element type
   at every sequence node. Every other operator, conversion or use of a sequence is refused (tag `sequence`). **The
   `typeof` copies** (the experiment `internal/pending/m4.5f3/s1/reports/edg-backend-report-4.md`; record 0069 item
   11's rule, extended). The header gives the result type of `_take(a, n)` and `_drop(a, n)` as `__typeof__(a)`, of
   `_concat(a, b)` as `__typeof__(1 ? (a) : (b))` and of `_at(s, i)` as a pointer to `__typeof__((s)(0))`, which
   keeps a copy of the sequence operand as the expression of a type; `annotation_checks.cpp`'s R4a pass reports a
   routine node in it as `spec_call_in_code` whenever that operand applies a `pure` function or a getter (measured:
   in every annotation position, both modes, with the four routines on the specification list; `_len`, an `_of`
   element, an index or a count, `==`, `!=` and `?:` keep no copy and are clean). **A routine node in the expression
   of a `typeof` type is excused exactly when** that `typeof` is the cast type of the macro's own expansion, lying
   under the arguments of a registered cerastes attribute or in the body of a specification function (a read `pure`
   function's, whose calls are exempt already: `seq_reverse`'s body applies itself inside `_concat`; A2), in one of
   three shapes, and the node lies in the sub-expression the shape names: (a) `_take`, `_drop`: an `eok_cast` over a
   call of `cerastes_seq_op_` whose first operand is the constant 1 or 2; the copy is the whole `typeof` expression,
   whose root has the position of the call's second operand (implicit conversions peeled); (b) `_concat`: the same
   with the constant 0; the copy is a conditional of three operands, and only its second and third operands are
   excused, each when it has the position of the call's second or third operand; (c) `_at`: an `eok_indirect` over an
   `eok_cast` over a call of `cerastes_seq_at_`; the cast's pointee, past unnamed cv-qualifier layers only, is a
   `typeof` of a call whose callee operand has the position of the sequence operand of `cerastes_seq_at_` (its
   conversion to `cerastes_seq_any_` peeled), and only that callee operand is excused. **The excused sub-expressions
   are scanned again** for these three shapes and for 0069 item 11's (an operand that is itself such a macro or a
   `cerastes_old_value` puts its own copy into a type inside the outer copy), within the existing walk's budget.
   Nothing else is excused: a declaration's `typeof`, a typedef the program names, a `decltype`, a `typeof` with a
   type operand or any other kind of type stops the walk as in 0069 item 11. **Why it is sound:** 0069 item 11's
   argument, word for word: the copy is never evaluated (a pointer to a function is a scalar, never variably
   modified), it stands only where its original stands, under an annotation's argument, where the original is judged
   by the annotation rules as written, and the encoder never reads a type's expression. Must-reject twins: an
   application inside a `typeof` written in code, in a type, and one inside a hand-written `__typeof__` cast under an
   annotation whose position is not the call's operand. **Listed limit** (0069 item 11's, question 549, open for the
   owner; no wrong verdict): a hand-written cast of one of the three shapes whose operand and copy come from two
   command-line macros (`-DZ=…`) is excused inside one annotation even when the copy names another call (every token
   of a `-D` macro has one position; Audit A, note 1); in code it is refused. Audit A's SF1 (session 1): the R4a pass
   now knows the four `cerastes_seq_*_` routines by their reserved names alone (Audit A2r: a program that declares
   them before the header or redeclares them after it must not move them out of the list), so a type in code made of
   the header's macros alone is refused too; the same gap for `cerastes_forall` and `cerastes_old_value_` in a type
   in code (unevaluated only, read by the encoder as its type or constant, as a native compiler reads it) is older
   than this record and stays (M8).
3. **Where a sequence expression may stand:** the body and contract of a `pure` function, a getter's
   `cerastes_unfolding(P, E)`, a function's `requires` and `ensures`, a loop invariant, a `check`, a `decreases`
   (as `cerastes_seq_len(E)`), ghost code. In a predicate's value clause only `cerastes_seq_len(g(p->m))` against
   an integer constant and `==`/`!=` of a getter application `g(p->m)` against another or against
   `cerastes_seq_empty(T)` (a clause holds no operation with an obligation: 0070 item 1). **Narrowed in session 2**
   (the plan's draft allowed any sequence expression without `_at`, `_take`, `_drop`): `_of`, `_concat`, `?:` and
   every other sequence operation in a clause are refused (`sequence`, M8): the ports' clauses are a length (S) or none
   (R), and no consumer needs more. In code it is refused (`spec_call_in_code`).
4. **Element range.** Every sequence of type `cerastes_seq(T)` holds only values of `T`: `_of` checks each
   element; the other operations keep it; a sequence parameter carries it as an implied `requires` and a sequence
   result as an implied `ensures`, proved with the body (a getter's from its predicate's cell facts). In Viper it
   is the prelude function `sq_in(s, lo, hi)`. Where a contract's well-formedness is checked (`__wf`), a
   sequence-valued application carries its element range exactly as an integer-valued one carries its type's
   range today (0062 item 8's fact (i), for `pure` functions and getters alike; a getter's written `ensures` is
   not known there, `syntax.md` §4), on the same argument: the definition check proves it wherever the
   application is defined (for a sequence, Silicon's own check of the function's implied `ensures`: S60 (a)).
   Without it `seq_sum(node_values(n))` in an `ensures` would be a false alarm. Nothing else is assumed. **Where they
   surface:** the implied `requires` is a row of each application (0062 item 7's callee value clauses), category
   `precondition`, at the application, "the sequence passed to `f` as `s` may hold a value outside the range of
   `T`"; the implied `ensures` is the function's `ensures sq_in(result, lo, hi)` line with 0062 item 11's native
   row, category `postcondition`, at the function's `return`, "the sequence `f` returns may hold a value outside
   the range of `T`". No C program can violate the implied `requires` (item 2 types every operand: an argument is a
   sequence of the parameter's own type, built by operations that keep the range). The implied `ensures` fails
   beside an earlier error only: an `_of` element whose `conversion` row fails stays in the sequence, so the
   function's result breaks its range too, and the twins pin both errors at the one line
   (`tests/annotations/negative/seq_of_out_of_range.c` and its siblings; Audit A, note 6); otherwise a failure there
   is a prover's miss. Invariant 2's must-fail tests for the two rows are S60's twins
   `tests/viper-smoke/memory/s60_a_reverse_no_requires_fail.vpr`, `s60_a_sum_no_requires_fail.vpr`,
   `s60_a_getter_range_fail.vpr`, `s60_a_range_elem_fail.vpr` and `s60_a_wf_no_fact_sum_fail.vpr`, those C twins, and a
   must-verify C test that relies on each fact.
5. **Rows.** `cerastes_seq_at(s, i)`: `0 <= i && i < len(s)`; `_take` and `_drop`: `0 <= n && n <= len(s)`; each
   an explicit row before the operation, at its C position, category `out-of-bounds`, with its own text. The
   prelude functions are **total** (`sq_at` yields 0 out of range; `sq_take` and `sq_drop` clamp as Viper does),
   so the rows are the only check and Silicon's own never fires, as for `c_div`.
6. **The length is the mathematical length.** `cerastes_seq_len(s)` (C type `size_t`) carries no range fact. As
   an operand of a comparison, as a measure, as the bound of item 5's rows and as the index or count of `_at`,
   `_take` or `_drop` (an operand only those rows and the total prelude read; A3) it is exact. In any other position
   (arithmetic, a `return`, an argument, a conversion to another type, an initializer; a cast to `size_t` itself is
   elided by the front end and leaves the length where it stood: Audit A, note 5) it first gets a `conversion` row, "the
   length fits `size_t`", so that no place that assumes a type's range (0062 item 8's fact (i), the unsigned
   operators) ever sees a value outside it. Fail closed: a bound the program does not state is a false alarm.
7. **Sequence-valued `pure` functions** (amends 0062 items 2, 3, 6 to 10). A read `pure` function may take and
   return sequences; record 0062's rules hold otherwise. Its measure may be `cerastes_seq_len(s)` of a sequence
   parameter. `E` may read elements of a range parameter and build a sequence from them. The definition check
   proves item 4's implied `ensures` and holds items 5's and 6's rows. An application's arguments may be any
   sequence expressions the site may hold (getter applications and entry values included).
8. **Getters and entry values** (amends 0069 items 8 and 10, 0070 items 8 and 9). A getter's value may be a
   sequence (measure: its instance). `cerastes_old_value(g(p))` of a sequence-valued getter application stands
   where records 0069 and 0070 let an integer one stand, and as an argument of an operation or an application.
   **Listed limit (Audit B, session 2; fail closed, M8):** under a nullable predicate the nested application of a
   sequence getter is written `(p != null) ? pg(link) : sq_empty()`; when the getter's value holds no other
   `sq_empty()` that Silicon evaluates (reproduced: an integer getter `1 + (int)cerastes_seq_len(node_values(n->next))`
   over a predicate that bounds the length, and a sequence getter whose base case is `cerastes_seq_of(int, 0)`), Silicon
   prints its "Could not resolve expression sq_empty() … during the axiomatisation of function pg_…" warning, which
   both readers accept for `pf_` functions only (record 0069 item 8 left the recursive arm of 0062 item 11's argument
   untraced; both readers have tests that a `pg_` warning is refused), so the run ends with exit status 3, never a
   verification. Widening the readers needs that trace; a default that is no function application needs a lint shape
   beyond questions 575 and 578. No port meets it (`node_values` and `stack_values` verify).
9. **Loops and measures** (amends 0070 items 10 and 12, 0013 item 1). A loop invariant may hold sequence
   conjuncts beside its instances. `cerastes_seq_len(g(v))`, `g` a sequence-valued getter over an instance of the
   invariant (a loop) or of the `requires` (a function), is a measure component where a getter application is one.
10. **Two instances of one user predicate in a loop invariant** (amends 0070 items 4 and 10). Between `P(a)` and
    `P(b)` of one nullable predicate the pair row becomes `a != b || a == null`, and the later instance's held
    row counts the earlier one when they are equal (`perm(P(b)) >= 2 * write` then), at the loop's entry and back
    edge; **no fold is inserted** (a user predicate's null instance is held and leak-checked like any other: 0070
    item 7). **The two are one row** (session 2's second run): at the entry and at the back edge the pair is checked
    by one assertion, `((a != b) || (a == null)) && (perm(P(b)) >= ((a == b) ? (2 * write) : write))`, with one text
    that names both conditions, in place of the strict pair row (which stood after the instances' rows) and of the
    later instance's plain held row; written as two rows, a program that makes `b` alias `a` failed the pair row on
    the path where `a` is not null and the counted row on the path where it is, one cause reported twice
    (`tests/memory/negative/pred_loop_pair_back_edge.c`, whose one `permission` the strict row gave on both paths).
    S60 (c) verified the same conditions as two assertions. The back edge's leak rows of the two instances count them the same way (`perm(P(x)) <= ((a == b) ? 2 *
    write : write)` for `x` each of `a` and `b`: two null instances are carried to the next iteration, and a third is
    a leak); session 2's first run found the plain bound `perm(P(x)) <= write` failing on two empty lists (a false
    `leak`; S60 (c)'s fixture had left those rows out). Exactly two instances of one nullable user predicate in one
    loop invariant; three or more, two predicates, a predicate that does not hold for null, a call and a contract keep
    the strict rows (M8). (Amended by record 0076 item 22: exactly two instances at a call and in a contract have the counted row too; by its item 23: one of the two in a loop invariant may stand over a cell.)
11. **VIR and Viper.** `vir::Type::Kind::Seq` with its element type (`Type::operator==` compares elements);
    `LType::SeqInt`, printed `Seq[Int]`; `Expr` kinds for the operations and for sequence equality (one kind per
    operation, `SeqEmpty`, `SeqOne`, `SeqLen`, `SeqAt`, `SeqCat`, `SeqTake`, `SeqDrop`, `SeqEq`, their operands in
    `a` and `b` only, so every walker that recurses over the operands sees them; `_of(T, e_1, …, e_n)` is `SeqCat`
    over `SeqOne`s; `!=` is `Not` over `SeqEq`; `c ? s : t` is `Cond`; `SeqLen` has the type `size_t` and a flag
    `len_exact`, which the reader sets only for a direct operand of a comparison, the whole of a measure component,
    or the index or count of `_at`, `_take`, `_drop` (item 6's exact positions; item 5's bounds are written by the
    lowering, not by a `SeqLen` node); `check.cpp` identifies a set flag positively by the node's immediate parent,
    else an internal error; every other `SeqLen` gets item 6's `conversion` row at the node in the lowering, under
    its guard). **The emitted shapes of item 4** (A3): a sequence parameter's `requires sq_in(p, lo, hi)` among a
    function's parameter-range lines; a sequence result's first `ensures sq_in(result, lo, hi)` (no
    `cerastes:result` tag: that tag stays an integer's); at an application in a method's contract or a `pure` body
    the callee's `sq_in(arg, lo, hi)` one more conjunct of its guard (and of fact (ii)'s); in `f__wf`, a loop
    invariant and a `check` an explicit row before the callee's other value rows; in a `__wf` method each sequence
    formal's and result's `sq_in` and fact (i) as `sq_in(<hva_ ghost>, lo, hi)`; the prelude printed with the other
    prelude functions, before the predicates. Every site of `backend.md` section 7 (T1 to T5, E1 to E4, S1 to S3)
    gets an explicit branch or an internal error before any sequence can reach it. **The prelude**, printed once,
    only in a program that uses a sequence, always the same text, each function total with its empty `decreases`
    line: `sq_empty`, `sq_one`, `sq_len`, `sq_at`, `sq_cat`, `sq_take`, `sq_drop`, `sq_in`, exactly this text (S60
    (a); `sq_in` quantifies over membership, not over an index: the index form made a matching loop with Silicon's
    sequence axioms):
    ```
    function sq_empty(): Seq[Int]
      decreases
    {
      Seq[Int]()
    }
    function sq_one(x: Int): Seq[Int]
      decreases
    {
      Seq(x)
    }
    function sq_len(s: Seq[Int]): Int
      decreases
    {
      |s|
    }
    function sq_at(s: Seq[Int], i: Int): Int
      decreases
    {
      (((0 <= i) && (i < |s|)) ? s[i] : 0)
    }
    function sq_cat(s: Seq[Int], t: Seq[Int]): Seq[Int]
      decreases
    {
      (s ++ t)
    }
    function sq_take(s: Seq[Int], n: Int): Seq[Int]
      decreases
    {
      s[..n]
    }
    function sq_drop(s: Seq[Int], n: Int): Seq[Int]
      decreases
    {
      s[n..]
    }
    function sq_in(s: Seq[Int], lo: Int, hi: Int): Bool
      decreases
    {
      forall x: Int :: { x in s } (x in s) ==> ((lo <= x) && (x <= hi))
    }
    ```

    Everywhere else a sequence is the type name `Seq[Int]` in a declaration and
    applications of those eight. `pf_`, `pg_` and `hva_` functions take and return `Seq[Int]`.

**The C++ spelling (question 573; C++20 mode only)**

12. `<cerastes.h>` declares, under `__cplusplus >= 202002L`, the class template `cerastes::seq<T>`, its members
    declared and never defined, every parameter and result by value: `seq()`; an `explicit` constructor from one
    or more elements, constrained to take no sequence and no pointer; `size()`, `empty()`, `operator[](i)`,
    `front()`, `back()`, `first(n)`, `last(n)`, `subseq(i, j)`, `operator+`, `operator==`. Meanings: `size` is
    `_len`; `empty()` is `size() == 0`; `s[i]` is `_at`; `front()` is `s[0]`; `back()` is `s[size() - 1]`;
    `first(n)` is `_take`; `last(n)` is `_drop(s, size() - n)` with the row `n <= size()`; `subseq(i, j)` is
    `_take(_drop(s, i), j - i)` with the rows `0 <= i`, `i <= j`, `j <= size()`; `+` is `_concat`. It converts
    from `cerastes_seq(T)` implicitly and to it by the member `c_seq()`, both read as the identity. **Reading:**
    a class type is a sequence only when it is an implicit instantiation of the primary template that
    `<cerastes.h>` declares in namespace `cerastes`, and a routine is read only when it is the instantiation of
    the header's own member (a specialization, a member with a body, a user's own `seq`: refused, `sequence`).
    The reader reads exactly the IL shapes P92's table lists into the same VIR as the C spelling. Items 1 to 11
    and 15 to 17 hold with `cerastes::seq<T>` for `cerastes_seq(T)`.
    **Revised by P92 and P92b (session 6, before code; "Facts and the branches taken").** (a) **Copies.** The class
    also declares, and never defines, its copy constructor and copy assignment (`seq(const seq&) noexcept`, `seq&
    operator=(const seq&) noexcept`: the one place a reference stands in its interface, as C++ requires); no move
    member and no destructor is declared (the fork refuses a spec-only variable whose class has a non-trivial
    destructor). With the class empty and its copies implicit (P92's header), EDG folds a copy into an aggregate
    constant whose only link to its source is a field EDG documents as for its own use (`constant.expr`); with the
    copy members declared, every copy is a constructor call naming the header's copy constructor and every assignment
    a call of the header's `operator=` (P92b: 0 folded constants over 174 function bodies, against 76), so the reader
    never reads that field: **a folded constant of the class type is refused**, as is a move constructor, a reference
    to the class anywhere but as the copy members' argument, and a user's `operator=`. (b) **The parameters of
    `operator[]`, `first`, `last` and `subseq`** are member templates over the integer types, so that the index or
    count reaches the call as written, as it reaches the C operations through `...` (a `size_t` parameter would put a
    conversion the C spelling has not under every argument). (c) **The element constructor** takes one or more values
    of the integer types (`bool` and the character types included) and nothing else (no sequence of either spelling,
    no pointer, no null constant: a constraint over a trait of the header's own, `cerastes::detail_`, since the
    header includes no standard header); the reader converts each element to `T` with item 2's `conversion` row (a
    `bool` element is accepted, as 0 or 1, where the C spelling's `cerastes_seq_of` refuses one: a difference noted
    at Part X's build, sound either way).
    **The conversion in** takes exactly `cerastes_seq(T)` (a constrained template, so that no null constant
    converts: `f(NULL)`, `f(nullptr)`, `f(0)`, `s == nullptr`, `s = 0` and 11 more forms are compile errors in g++,
    clang++ and EDG alike). `f({})` is the empty sequence. **No constraint on `T` at class level:** `cerastes::seq<bool>`,
    `cerastes::seq<int*>` and an enumeration compile, and the reader refuses them (`sequence`), as it refuses
    `cerastes_seq(T)` of those; a qualified element (`cerastes::seq<const int>`) is refused too (`sequence`; no
    consumer), unlike `cerastes_seq(const int)`, which item 1 reads as `cerastes_seq(int)`. (d) **`back()` and `last(n)`** are read as their C compositions,
    `_at(s, _len(s) - 1)` and `_drop(s, _len(s) - n)`: the length under a subtraction carries item 6's `conversion`
    row, and the unsigned subtraction its `overflow` row, which is the row `1 <= size()` (resp. `n <= size()`) of the
    first draft, under the category `overflow`; `_at`'s and `_drop`'s own rows then hold. A user discharges them as in
    C, with a stated bound on the length (P92b: with `1 <= len` and `len < 1000000` stated, verified; without the upper
    bound, the `conversion` row fails). `subseq(i, j)` is `_take(_drop(s, i), j - i)`, its rows those of `_drop`,
    `_take` and the subtraction `j - i` of `i`'s and `j`'s types. **`subseq(i)`** (one argument; added by the owner in session 6, after the
    tests showed that item 12's members had no tail without a subtraction of the length: `last(s.size() - 1)` and
    `subseq(1, s.size())` need a stated bound on the length that `cerastes_seq_drop(s, 1)` does not) is `_drop(s, i)`,
    from index `i` to the end, with `_drop`'s row `0 <= i <= size()` (as `std::span::subspan(offset)`; `subseq(i, j)`
    is from `i` to `j`). (e) **The reader's shapes** (P92's table, P92b's
    for copies; `internal/il-inventory.md`, chapter M4.5f3): the class is an implicit instantiation (`is_specialized`
    false) whose template is the header's `seq` in namespace `cerastes`; a member or operator use is an
    `eok_dot_member_call` of a routine that is an uninstantiated-body (`defined` false), unspecialized instance of
    the header's member; `!=` is `eok_not` over a compiler-generated `operator==` call, and a mixed `c == s` a
    reversed one (`eval_right_to_left`), read with its operands in source order; a construction, a conversion in and
    a copy are `dik_constructor` of the header's constructors (in a temporary's `enk_temp_init` where a by-value
    argument or operand needs one), a call result `dik_class_result_via_ctor`; `cerastes_old_value(g(p))` is the C
    shape over a class-typed getter; `cerastes::old(...)` of the class binds a reference to a temporary and is refused
    (`cerastes_old_value` is the spelling in both languages). An ordinary local, a data member, a global, a pointer or
    reference, `sizeof`, `decltype` of the class in code, and a class derived from it are refused by place, as the C
    spelling's are, with the tag `sequence` (a reference to the class keeps `unsupported_type`; a member the program
    gives a body is `unsupported_declaration` there, as any user template is; a construction through a user-specialized
    constructor is `unsupported_annotation_expression`; the pins `seq_class_reject_*.cpp` hold each) (the reader refused a local and a data member of the class before Part X too, as a structure of a system file, `unsupported_type`, `unsupported_declaration`: P92's wrapper header, a verified file, had hidden those refusals; edg-backend-x report 1). Every message names the C operation the use means (one text per VIR node, as for the C spelling). The class's routines are specification routines: a member call in code is `spec_call_in_code`; `s.c_seq()` as the operand of `_concat`, `_take`, `_drop` or `_at` puts a member call into the macro's `typeof` copy, excused by item 2's positional rule. (f) **In a lemma** (Audits X and X2): EDG marks a
    variable's address as taken when it is the implicit object of a member call or binds the copy constructor's
    `const seq&`, and item 16 refuses every lemma variable whose address is taken (a lemma's variable is never a
    memory cell). A class-typed lemma parameter or local is excused exactly when a walk of the lemma's IL ties every
    reference to it to one of two bindings: the object of a read-only header member (every member but `operator=`)
    or the source of the header's copy constructor, read through the compiler's adjustments and through the arms of a
    conditional standing there; a field operand is a leaf; any other reference, an unknown node or a depth beyond the
    reader's 1000 keeps the refusal. Such a variable is a value, never a cell. A ghost local or a lemma local of the
    class needs an initializer, as the C spelling's does (items 13 and 16): `CERASTES_GHOST(cerastes::seq<int> g);` is
    refused (`ghost`). **Listed limit** (Audit X2's third round; fail closed, M8): the walk reads no other node
    kind, so an address constant in a lemma's code beside such a variable (`if (p == &garr[1])`, where EDG folds the
    address into a constant) is refused, at the use, though the same lemma over an integer or in the C spelling is
    read (`tests/annotations/negative/seq_class_lemma_limit_address_constant.cpp`); a use of the variable the walk
    cannot tie is refused at that use (`seq_class_lemma_reject_reference_use.cpp`).

**Ghost code (questions 574, 577, 579)**

13. **The attribute** (amended 2026-12-26, M5b's pin move: it stands alone; the last section). `[[cerastes::ghost(G)]];` stands (a) at file scope, `G` one function definition, a
    **lemma**: the macro `CERASTES_LEMMA(G)`, which carries the `;` (a `;` left at file scope is a pedantic error
    to a C compiler); (b) as a statement directly in a block of a function's body, where `fold` stands, loops
    included, never as the unbraced body of an `if`, `else` or loop (another compiler would see an empty body):
    `CERASTES_GHOST(G);`, `G` a declaration of one variable with an initializer (a **ghost local**), an
    assignment `x = e` to a ghost local, or a call of a lemma. `CERASTES_GHOST` is nothing to another compiler;
    **`CERASTES_LEMMA(G)` is, in both readings, a file-scope static assertion of a true constant
    (`CERASTES_LEMMA_ANCHOR_`: `static_assert(true, "cerastes lemma");` in C++11 and later, whose literal `true` the
    static-assertion re-check of decision 0024 skips, where `1` became an extra `assert (1 != 0) == true` row in every
    method; `static_assert(1, ...)` in C23, `_Static_assert` in C11 and C17; the header as a whole needs C23 or C++11),
    followed under cerastes by `[[cerastes::ghost(G)]];`** (session 4, Audit L's blocking finding and the owner's answer
    Q-s4-3, 2026-12-14: when the macro and its `;` were nothing to another compiler, tokens written before it,
    `__attribute__((constructor))`, `[[gnu::constructor]]`, an alignment specifier, a `mode` attribute, bound to the
    ghost attribute-declaration for cerastes and to the NEXT real declaration natively: a wrong program verified,
    `internal/pending/m4.5f3/s4/audits/auditor-report-2.md` finding 1; the IL does not record the prefix. With the
    anchor any prefix binds to the static assertion in both readings, which declares nothing: a harmful prefix is a
    native compile error, `extern "C"` and `__extension__` change nothing; EDG accepts a prefix on a static assertion
    silently, so cerastes may verify such a program, which then does not build natively: fail safe. The precise rule,
    the fork refusing an attribute-declaration of spec-only code that carries anything else, is M5b's.) The property
    kept: both readings of every macro of `<cerastes.h>` put the same tokens outside `[[...]]` (a harness self-test
    compares them, `scripts/test_run_tests.py` `LemmaAnchorTests`), but `cerastes_unfolding(P, E)`, an expression whose
    reading under cerastes adds a left operand of a comma (record 0069 item 9), which binds no prefix (allow-listed in
    that test with its reason). **The raw spellings** (Audit L2, should-fix 1): a lemma written as the raw
    `[[cerastes::ghost(G)]];` or as `CERASTES_GHOST(G);` at file scope has no anchor and is accepted (this item's rule
    names the raw form): its `;` stands in both readings, so a prefix binds to that one declaration in both (the
    attribute-declaration for cerastes, an empty or attribute declaration natively) and never reaches the next real
    declaration; a form with the `;` dropped is refused by EDG (#1835, #2470), pinned. What an empty declaration with a
    prefix means natively is measured for the prefixes Audit L2 tried (`constructor`, `__extension__`, `extern "C"`,
    OpenMP directives): nothing, or a native error. An attribute-declaration whose attribute another compiler acts on
    (`[[omp::directive(...)]];`) is accepted by cerastes without a lemma too (older than this record: decision 0011 item
    7's rule does not reach an attribute-declaration, of which the IL keeps nothing): `internal/notes/m5.md`, M5b's fork
    work. **Superseded in session 5 (the owner's answer to the handoff's question 1, 2026-12-15, option (a); the
    paragraph above is kept as the history of why): a lemma is written `CERASTES_LEMMA(...)` and in no other spelling.**
    The reader (rule R10 of the lemma refusals) accepts a lemma only when (i) its `cerastes::ghost` attribute token
    originates (EDG's original position of the token) in the replacement text of the header's own `CERASTES_LEMMA`
    macro (the macro record whose file is the real `<cerastes.h>`; a missing record refuses), and (ii) a file-scope
    static assertion stands at the same position, its own tokens originating in the replacement text of the header's
    `CERASTES_LEMMA_ANCHOR_`. That replacement text is the anchor followed by the attribute with nothing between, so
    whatever stands before the invocation binds to the static assertion in both readings; for the same reason a
    program's own macro that wraps the invocation (`#define L(...) CERASTES_LEMMA(__VA_ARGS__)`, `#define W
    CERASTES_LEMMA`) is accepted: what its replacement list puts before `CERASTES_LEMMA` precedes the anchor in both
    readings. Condition (ii) makes the anchor a measured fact rather than a property of the header's text: a program
    that redefines `static_assert` as a macro gets a static assertion whose tokens originate in its own macro, and is
    refused. Refused with tag `ghost` at the lemma's position: the raw `[[cerastes::ghost(G)]];` at file scope,
    `CERASTES_GHOST(G);` at file scope, a hand-written static assertion before a raw attribute (with or without a
    prefix between them), a hand-written `CERASTES_LEMMA_ANCHOR_` before a raw attribute, a lemma read from another copy
    of the header. The raw attribute stays a spelling of a ghost STATEMENT (b), where no prefix can stand. Re-expected
    by the answer (pre-approved by it): `tests/annotations/lemma_raw_spelling.c` and `lemma_file_scope_ghost.c`
    (verified to rejected) and their twins `negative/lemma_raw_spelling_wrong_ensures.c` and
    `negative/lemma_file_scope_ghost_wrong_ensures.c` (an error to rejected). Probe:
    `internal/pending/m4.5f3/s5/reports/edg-backend-report-2.md`; build and proofs: `edg-backend-report-3.md`. **Audit
    R10** (Fable, `internal/pending/m4.5f3/s5/audits/auditor-report-1.md`): sound, no finding; session 4's witness
    (`__attribute__((constructor)) CERASTES_LEMMA(...)`) is accepted by cerastes and is a native compile error in all four
    compilers (fail safe); a `#define true 1` before the macro is accepted (the same tokens in both readings); the
    header's C11, C17 and pre-C++20 anchor spellings are read by no `cerastes verify` run (C23 and C++20 only) and are
    native-only. Any
    other `G` or place is refused (by EDG under item 14, else tag `ghost`).
14. **The fork series** (amended 2026-12-26, M5b's pin move: structured bindings, names out of sight, mixed sets; the last section) (branch `cerastes-ghost` from `f0ed5525af`; small commits, each failing on its parent and
    passing on itself, with tests in C23 and C++20 under a test attribute; no `cerastes` string in EDG; merged
    into the fork's `cerastes` when done; documented in `internal/upstream/attribute-registration.md`). A
    registered attribute may declare that its argument is a declaration or a statement. The front end then
    (i) accepts as the argument **only** a simple declaration of variables, an expression, or a function
    definition; anything else (`using`, a typedef or alias, a type definition, `static_assert`, a namespace, a
    linkage specification, `asm`) is an error; (ii) parses it once, in the scope where the attribute stands: an
    attribute-declaration at file or namespace scope (C23's and C++'s) and a null statement in a block, and
    nowhere else; (iii) records what it declares as the ordinary function, variable or statement it is, marked
    **spec-only** with the attribute's namespace and name, at the tokens' own positions (FP: the mark is a copy of
    the registered attribute on the declared routine or variable, or on the expression statement; a ghost local's
    declaration statement itself carries none, so every reader and item 18's sweep key on the declared entity; no IL
    layout change); (iv) makes **any use of
    a spec-only entity's name** outside spec-only code and registered attributes' arguments an error, in every
    context, unevaluated and constant ones included (R7's "in name lookup"); (v) rejects it inside a template and
    at member scope; (vi) leaves spec-only entities out of EDG's own code generators. The implementer's list
    (kept tokens, the terminator, error recovery, redeclarations, the C23 file-scope change, the IL
    representation): `cold-read-2.md`, should-fix 3 (a) to (j), binding. **Two rules added in session 2** (the fork
    lane's measurement, `internal/pending/m4.5f3/s2/`; settled by the advisor, for the owner's review, before the
    commits): (vii) a spec-only variable of a class type, or of an array of one, is accepted exactly when its
    destructor is trivial, whatever its constructors (the series first required a trivial class, which refused every
    ghost local of item 12's `cerastes::seq<T>`; a construction lies in the variable's own unmarked initialization
    statement, which no generator emits, while a destructor's call at the scope's end and its cleanup frame would be
    built outside the spec-only code); (viii) a block-scope spec-only variable whose storage is not automatic
    (`static`, `thread_local`, `extern`) is an error, whatever its initializer (a dynamic initializer of a `static` one
    made EDG's C generator read freed memory in its end-of-file IL walk; cerastes refuses every storage class anyway,
    item 15). Each is its own commit on `cerastes-ghost`, failing on its parent and passing on itself. **Audit F
    (session 2, `internal/pending/m4.5f3/s2/audits/auditor-report-2.md`) found the series short of (i) and (iv)**, each
    a fork commit with tests in both modes, proved under `edgy`, with the front end alone (`--no_code_gen`: cerastes
    does not lower the IL) and through the cerastes front end against the series: (B1) a spec-only declaration must
    create a new entity: a `using`-declaration, or any declaration that resolves to an entity that exists, is an error
    (at the tip it marked the REAL entity spec-only); (B2) the name check of (iv) holds for code compiled while
    spec-only code is scanned: a template instantiated, or a body compiled, from inside spec-only code or a registered
    attribute's argument is checked as real code (the depth is saved and cleared around it), and the false refusal that
    counted an instantiated body's statements goes with it (S5); (B3) a spec-only routine named by an attribute of real
    code (`cleanup`) or selected for real code by overload resolution where no ordinary node names it (a placement
    `new`'s `operator new`) is an error in the front end proper, not only in EDG's lowering; (S3) a linkage
    specification without braces is refused, as (i) says. **And three new refusals, fail closed, as (viii) was:** (ix)
    no tag (a structure, union, class or enumeration) and no enumerator is first declared inside spec-only code in a
    scope that real code can see (B4: an elaborated-type-specifier in a lemma's parameter, a ghost initializer or a
    ghost expression declared the tag in the enclosing real scope, where real code then saw it; the same holds in
    other registered attributes' arguments); (x) no spec-only code inside a `constexpr` or `consteval` function or a
    lambda's body (a lambda's call operator is implicitly `constexpr`) (B6: constant evaluation executed ghost
    statements); (xi) no statement expression `({ … })` inside spec-only code proper, the argument of a
    declaration-argument attribute and the bodies of the functions it defines (S1: it carried a `return`, a `goto` or a
    `static` local of the real function); in the arguments of other registered attributes cerastes's own readers
    refuse it, as before, with their own messages. **Hiding by lookup** (B5: a set of spec-only overloads that real
    code's lookup finds and overload resolution rejects hides a real function silently in SFINAE and a
    requires-expression): an overload set whose routines are ALL spec-only is refused outside spec-only code exactly as
    a single spec-only name is (the fork's option P, built after the measurement of `edg-fork-report-4.md` §5); a set
    that mixes spec-only and real routines (only its failure outcomes, no viable function or an ambiguity, can differ
    from the erased program) is closed on the cerastes side by item 16 (a lemma stands at file scope, in no namespace,
    with a name nothing else declares; templates are refused), and the fork's general rule in overload resolution
    (option Q) goes to M5. **Audit F2** (the re-read, `auditor-report-5.md`) found two more: (xii) a spec-only
    operator function (literal operators included) is refused: one in a namespace hid the real operators of the
    enclosing scopes from real code there, which then silently used a built-in or another function (an operator is not
    looked up where the name check of (iv) stands, so the single-name rule never applied); with no spec-only operator,
    operator lookup never meets one (real code's; a local class in a lemma's body is Part L's); and B1: a
    `using`-declaration in spec-only code is refused by what it is, not where it stands, and a redeclaration of an
    entity that exists by EDG's redeclaration check, with the source-position comparison kept as a second net (the
    first fix compared positions only, which one macro expansion holding both the real declaration and the ghost
    `using` made equal). Audit F3 (`auditor-report-6.md`) re-read both: clean; the position net and B3's net for a
    spec-only `operator new` are now reached by no test (second nets).
15. **A ghost local** has an integer type or a sequence type, no qualifier or storage class, no array type; it
    lives to the end of its block and, by item 14 (iv), no code can name it. Its initializer and an assigned
    value are annotation expressions with their rows at the statement's line. A ghost statement writes a ghost
    local and nothing else. In a loop a ghost assignment is a write of that loop, like a local's. In Viper: a
    local and an assignment. **Owed by Part G (Audit F, session 2), each with a must-fail test:** a ghost declaration
    carries no attribute; EDG accepts after a label (`L:`, `case`, `default`) and lets a real `goto` or `switch` jump past
    a ghost local's initializer (a warning only), so the encoder never assumes a ghost local is initialized on a path
    that skips its declaration (a jump past it, then a `check` of its value: refused or a failure, never verified);
    `throw` in a ghost expression is refused.
16. **A lemma** returns `void`, has its body in the verified file, is an ordinary named function with no other
    declaration of its name (no overload, operator, template, member or variadic function; 2026-12-26, M5b's pin move: the last section), and takes integers,
    pointers and sequences. Its contract is an ordinary function's, with a `decreases` when it calls itself. Its
    body is all ghost: `if`/`else`, blocks, declarations of locals with an initializer (integers, pointers,
    sequences; never assigned again), `CERASTES_FOLD`, `CERASTES_UNFOLD`, `CERASTES_CHECK`, plain calls of itself
    and of lemmas defined before it, `return;`; every expression in it is read as an annotation expression.
    Refused in it: a write to memory, a parameter or a local; a call of anything but a lemma; a loop, `goto`,
    `switch`. **The call** in an ordinary function is `CERASTES_GHOST(f(a_1, …, a_m));` and nothing else (not in
    a contract, an invariant or a `check`): each argument an annotation expression of the parameter's type, a
    pointer argument a pointer variable (0069 item 4's rule). A loop that holds a lemma call whose contract holds
    an instance is a predicate loop (0070 item 11). **Owed by Part L (Audit F, session 2), each with a must-fail test:** a lemma stands at
    file scope, in no namespace (B5), with a name nothing else declares; refused, though EDG accepts them in spec-only
    code: `= delete`, `static`, `inline`, `constexpr`, `consteval`, `_Noreturn`/`[[noreturn]]`, a trailing return type,
    `noexcept`, default arguments, a variadic or function-try-block form, a ghost `main`, and arrays, references,
    `volatile` and `auto` in its parameters or locals; a call of a `_Noreturn` function in ghost code. **Settled before
    Part L's code (session 4; the design notes `internal/pending/m4.5f3/s4/` `l-vir-form.md` and `l-reader.md`, the
    advisor's reading; for the owner's review in `internal/questions.md`, "M4.5f3 session 4"):** (a) **a lemma is not a
    specification function** in the encoder's sense (`is_spec_routine`: never run, body never encoded); its body is
    encoded. What keeps every other use of its name out: EDG's name rule (14 (iv), #3628) in code; the back end's reverse
    sweep, which refuses any reference to a lemma (an expression node, an address, an attribute's argument) other than
    the callee of a lemma call the reader accepted, in every place: a `requires`, an `ensures`, a loop invariant, a
    `decreases`, a `check`, a ghost initializer or assignment, a lemma's own contract, a sub-expression of a lemma body's
    statement (until now every node under a registered attribute's argument was exempt there); and the encoder's call
    reader. (b) **The name is unique over the whole IL**, every routine and every variable outside a function (a local
    or a parameter of that name only hides the lemma in its own scope, where a call of the lemma is then an EDG error),
    implicit declarations included:
    in C23 a call of a lemma before its definition makes EDG declare an implicit real function of that name (a warning
    only), beside the lemma (`pr/s01`, `pr/u01`; in C++ EDG's #20). The fork's name rule is order-dependent there (a
    note for M5b, `internal/notes/m5.md`). Prototypes are refused by EDG in every spelling (#3617, #3618, #3629), so
    mutual recursion cannot be written; the reader also requires a callee's declaration to precede its caller's. (c)
    **A lemma's locals** are ordinary declarations with an initializer of the local's own type (converted, with its
    `conversion` row, as in code), one declarator each, never assigned again: an integer, a sequence or a pointer; a
    pointer local's initializer is a pointer variable, a pointer-typed member read or the null constant (an address `&x`
    or pointer arithmetic is refused, M8). No ghost statement (`CERASTES_GHOST`) stands inside a lemma. An unbraced `if`
    arm in a lemma body is accepted (read as a block of one statement). (d) **A lemma call's arguments**: each an
    annotation expression of the parameter's exact type; every pointer argument a pointer variable or the null constant
    (0069 item 4's rule as the encoder implements it, `instance_call_argument_ok`), whether or not the lemma's contract
    holds an instance; the clauses of the code-call rule `instance_call_rules` are each kept or shown unneeded for a
    lemma call before it is built (the il-analyst's table; Audit L reads it), with a must-fail test of an argument that
    reads through the instance the lemma consumes (`lem(n, node_values(n))`). (e) **`auto` struck from the owed
    refusals for locals:** EDG's IL keeps a deduced local's type as the type it deduced and marks only a parameter
    (`il_def.h`: `is_auto_param`), so `auto v = 1;` reads as `int v = 1;`, harmless (the deduced type is read and
    checked like a written one); pinned as accepted. An `auto` parameter stays refused. (f) **Also refused** (not in the
    list above; fail closed, M8): a lemma inside an `extern "C"` block (found by the linkage-specification block around
    it: the routine's own linkage reads `C++` there), a GNU attribute on a lemma, a multi-declarator local declaration,
    an
    unnamed parameter, a lemma whose contract or body holds an instance of a node predicate cerastes writes (record
    0073; the plan's §1), a parameter or local with a marker (`restrict`, `owning`, `ref_to_uninit`, `must_init`,
    `not_invalidating`). (g) **A lemma's method** keeps the prefix of every function's method (`f_`; item 19: an
    ordinary method), and the lint already refuses `decreases _` on a method with a body (`scripts/lint_viper.py`, its
    header's rule list), a second net behind (iii) of item 18. Its comment line reads `// C/C++ lemma `<name>`` (an
    ordinary function's `// C/C++ function `<name>``): the lint's positive identification of a lemma's method (Part L's
    lint, session 4). **As built (session 4; reports in `internal/pending/m4.5f3/s4/reports/`):** VIR:
    `Function::lemma`, `Stmt::Kind::GhostCall` (its `expr` an ordinary `Call` of the lemma: `calls_in_stmt`,
    `compute_cycles` and `check_cycles` see it unchanged), `Builder::ghost_call`; `check.cpp`'s `lemma_rules`,
    `lemma_decl` and `ghost_call` are the backstop of the reader's rules (a pointer argument exactly `Null` or an
    unmarked pointer `Local`; a lemma callee refused outside a `GhostCall`; a cycle of two lemmas refused); a
    `GhostCall` whose callee holds an instance makes its loop a predicate loop. Lowering: the lemma's method by the
    verified-method path (never `decreases_assumed`), its sequence parameters' `requires sq_in`, its body read in
    annotation mode, the call a method call with one `precondition` row `sq_in(arg, lo, hi)` per sequence argument
    before the callee's own rows. The reader: `encode.cpp`'s lemma block (signature rules, `lemma_value`,
    `lemma_call_statement`, `lemma_statement`), `annotation_checks.cpp`'s routine rules (R1 to R9, an unnamed parameter,
    `extern "C"` through the linkage-specification block), the placed call statement by shape, a ghost statement inside
    a lemma refused, the reverse sweep's net over every reference to a lemma that is not an accepted call's callee
    (`check_lemma_references`), the scan of a lemma body's roots and of a lemma call's arguments, the sweep's set of
    read routines filled where a lemma is accepted. **Accepted beyond the lists (deviations, each pinned):** a lemma
    whose contract holds the member atom `cerastes_owns(n->value)` of an owning-field node, called where the caller
    holds the instance cerastes writes (Audit L note 8: verified correctly, its twin fails;
    `tests/memory/lemma_owning_field_member.c`); `auto` locals (e); `x ?: y` and a compound literal in an argument
    (annotation expressions). **Listed limits:** a lemma local read only in a `check` draws EDG's discretionary warning
    #550-D (`set but never used`); some refused forms print their `ghost` error two or three times at one line; R9 (a
    bodiless lemma in the verified file) is reached by no program (EDG's #3617 and R2 come first: a second net).
    **Fixed in session 6** (the owner's answer to session 5's question 1 and its follow-up; once a listed limit, found by
    session 4's mutation lane; Audit Q1 and its re-read): a sequence row inside a lemma (the `out-of-bounds` rows of
    `_at`, `_take`, `_drop`, item 6's `conversion` row of a length, and the conversion of either value to another
    type), in its contract (a `requires`, an `ensures`, a `decreases`) or its body (a `check`, a lemma local's
    initializer, a lemma call's argument), was reported at the lemma's first line, because the nodes the sequence
    macros make inside the outer macro `CERASTES_LEMMA(...)` take that invocation's position. The reader now gives such
    a row, inside a lemma only, the first of these positions that is **written inside the lemma** (its original
    position in no system file and within the lemma's extent, from the `CERASTES_LEMMA(` invocation to the body's
    closing brace in the same file; an unknown extent accepts none): the node's own; the first operand token inside
    the operation's own parentheses; in a contract, the clause's expression; else the node's own position (the
    lemma's first line) (`encode.cpp`, `seq_row_loc`, `conversion_loc`). An `_of` element's `conversion` row was at
    the element already. **Listed limit:** an operation none of whose operands is written inside the lemma (each made
    by a macro, as `cerastes_seq_at(cerastes_seq_empty(int), 0)`, or taken from the body of a program's own macro or
    from another file) is reported at its clause in a contract, else (in the body, a clause that is the operation
    itself, a `decreases` over macro-made operands, a clause from a program's own macro) at the lemma's first line
    (Audit Q1's `b1.c`, `c1.c`, `c2.c`); a lemma whose closing brace comes from a macro has no extent, so all its
    rows are at its first line; the extent begins at the outermost macro invocation that holds the lemma, so a
    `#define` written inside an outer macro's arguments before the lemma (undefined behaviour in C and C++, accepted
    silently by the front end) can still give a row that line (Audit Q1's re-read, `e4.c`, `e7.c`); a program's own
    cast macro keeps its row where it was before (`e6.c`). It changes where an error is reported, never a verdict, a row or a `.vpr`
    text (the maps of 18 existing tests moved; the pin `tests/annotations/negative/lemma_ensures_at_end.c`
    re-expected from line 11 to line 13 by the owner; the tests `lemma_seq_row_line_*.c` pin each place, the
    fallbacks and the listed limit).
17. **A getter application in a `check` and in ghost code** (lifts `m8.md`'s entry): it may stand in a `check`,
    a ghost initializer or assignment, a lemma's body and a lemma call's argument, over an instance held at that
    point, with the held row at the statement's line.
18. **Encoding, and why erasing ghost code is sound.** A lemma is a Viper method with its body, verified like a
    function's (contract well-formedness, the leak rows at its end); its call is a method call with the
    precondition rows at the ghost statement's line (the rows of an argument expression, as every annotation
    expression's, at the argument's own C position; Audit L note 4 (b)). The program another compiler builds is the
    program without
    every ghost attribute (and with each `CERASTES_LEMMA` read as its static assertion: item 13). The two agree on every
    run because (i) no code can name a spec-only entity (item 14
    (iv)), so no ghost declaration changes what code means, and ghost code writes only ghost locals; (ii) a lemma
    writes no memory, returns nothing and calls only lemmas; (iii) ghost code terminates: ghost expressions are
    total under their rows, a lemma calls only itself (with a measure, else `missing_decreases`) and earlier
    lemmas, and no lemma's method prints `decreases _`; (iv) a lemma cannot drop or forge what it handles: its
    `ensures` is proved from its body and the leak rows hold at its end. The back end also sweeps the IL: every
    spec-only routine and variable (found by its declared entity, its declaration statement being unmarked) and every
    marked expression statement is one its readers accepted, else `ghost`; Part E's interim refusal keys on the
    same. **Item 18 (i) restated (Audit F, session 2):** naming is one channel by which ghost code could
    change what real code means; the others found at the series' first tip are closed as follows: marking a real
    entity (14 (B1)), declaring a type real code sees (14 (ix)), hiding a real function by lookup (14, B5, and item 16's
    file-scope rule), executing in constant evaluation (14 (x)), and code compiled from inside ghost code (14 (B2)). **The
    back end's sweep goes both ways** (Parts E and G): besides every spec-only entity and statement being one its
    readers accepted, any reference in the IL to a spec-only routine or variable (an expression node, a new/delete
    routine, an attribute's argument) from a statement that is not marked and not inside a spec-only routine is refused
    (`ghost`), and so is ghost code inside a `constexpr` or `consteval` function, whatever EDG accepts. From Part L
    (item 16 (a)) a reference to a lemma is refused in a registered attribute's argument too, unless it is the callee
    of a lemma call the reader accepted.
    **The preprocessor channel (Audit G, session 3; the owner's answer to question Q-s3-4, 2026-12-11; amends 0008
    item 2 for every annotation macro).** Every macro of `<cerastes.h>` (`CERASTES_GHOST` and `CERASTES_CHECK` alike)
    expands its argument under cerastes and is empty for another compiler, so a preprocessor operation whose expansion
    changes the preprocessor's state, written in an annotation's argument or reached from it through a macro, changes
    the program cerastes reads and not the one another compiler builds: `__COUNTER__` (each expansion increments it)
    and the `_Pragma` operator (`push_macro`/`pop_macro` redefine a macro for the rest of the file; other pragmas
    change packing, names or diagnostics). Audit G made a wrong program verify through each (`CERASTES_GHOST(int g =
    __COUNTER__);` before `int x = __COUNTER__; return x;` under `ensures r == 1`; a `_Pragma("push_macro(\"N\")")`
    and its `pop_macro` in two ghost initializers around a real `#define N 2`), and the `check` forms the same way
    since M2 (a preprocessing directive inside a macro argument is no channel: EDG and gcc process it while the
    argument is collected, whether or not the macro expands it, and clang refuses it, so a native build either agrees
    or fails; Audit G2). **Rule:** a program whose own files (the main file and every header that is not a system
    header) hold the identifier `__COUNTER__` or the operator `_Pragma` anywhere, in code, an annotation or a macro
    definition, is refused (fail closed: no existing test or documentation example uses either). **As built** (session
    3, six rounds after Audits G2 to G6; re-read after Commit 5 by Audit G7; tags `preprocessor_state_change` and
    `preprocessor_scan_incomplete`). `src/backend/pp_scan.cpp` scans each own file's preprocessing tokens (splices,
    comments, string and character literals, raw strings, header names, a leading BOM; a token in a skipped group
    counts). All widenings fail closed. (a) **Tainted names:** a macro is tainted when its replacement list holds
    `__COUNTER__`, `_Pragma` or a tainted macro's name, over every macro of the IL's list whatever its origin (a
    system header, one included by an absolute path, the command line's `-D`, a predefinition; one predicate for "own
    file"); a tainted name written in an own file is refused where it is written (`#ifdef`, `#undef` and `#define`
    lines included), or at its own definitions when all of them are in own files (Audit G2). (b) **Identifiers the
    preprocessor can form:** by pasting, and by lexing the joined text of a paste again. The front end records a paste
    for its invalid-paste diagnostic #1665 only when both operands are text, the right one is not a variadic argument
    in GNU mode, and the operand section before it is not empty (`macro.c` 8262-8277); #1665 is an error in `cerastes
    verify` and the default of `cerastes-fe` (a diagnostic pragma in a verified file is rejected, so none can lower
    it), which covers the pastes it checks. For the others the scan (i) refuses a `##` whose right operand is
    `__VA_OPT__`, `__VA_ARGS__` or a named variadic parameter (the GNU `, ## __VA_ARGS__` kept), in an own file or in
    a macro the program can reach; (ii) reports every maximal run of identifier characters inside a pp-number, inside
    a raw string literal's delimiter and content, and inside a character literal's content, a letter-led run as an
    identifier at its own place and a digit-led run as a number piece, because those three token kinds are lexed again
    differently from the way they were first read (`CAT(X, 1e+_Pragma)`; `X ## R"x(") _Pragma("p") )x"`; `CAT3(0x1, ,
    'a _Pragma("p") Q \'x')`, the `'` a digit separator; Audits G4 to G6); (iii) computes, as a fixpoint, an over-
    approximation of every identifier the preprocessor can form from the own files: a pool of the own files'
    identifiers and number pieces (a number being digits and the identifier characters after them, since the front end
    makes numbers no file holds, `__LINE__`, `201907L` of `__has_cpp_attribute`), a macro of any origin reachable when
    its name is in the pool or a concatenation of two or more pool tokens, a reachable macro adding its replacement
    lists' tokens (parameter names left out), until nothing changes; `__COUNTER__`, `_Pragma` and a tainted name
    formable by concatenation are refused once each, at the earliest own-file place that supplies a piece. (c) An
    unterminated literal is read both ways (and, from round 7, refused). **Amended in M4.6 session 10 (question 676, the owner's answer (a);
    Audit A2's B2, `internal/pending/m4.6/s10/`):** the reader took a `'` inside a pp-number for a digit separator
    before any identifier character, `$` and bytes from 0x80 included, where gcc and clang do not; after `0'$'` it paired
    the quotes one off and read the live tokens that follow as a string literal, so `int a = DROP(0'$' '"') __COUNTER__
    DROP('"' '9'9);` reached Viper (older than session 10, at the tip it began from). The reader now continues a
    pp-number with `'` where EDG's lexer does in live text (EDG's `skip_digit_separator`: before an ASCII letter,
    digit or `_`), and where the next character is `$`, a byte from 0x80 or a universal character name it takes both
    readings; a `'` right after a number that holds one of those, a shape where gcc and clang disagree (`0$'x'`), is
    refused (`preprocessor_scan_incomplete`), and so is a macro's replacement text of any origin (the command line, a
    verified file, a system file) that the reader cannot read, which before was read up to the failure (Audit A3's B1). The same reader serves
    record 0011 item 4's configuration-macro scan. **Shapes read otherwise than the compilers read them (Audit A3; stated open in session 10 by the owner's
    answer (a) to question 677; refused in session 11, the next paragraph).** The scan's reader and the front end read
    three shapes differently, and there a hidden `__COUNTER__` (and, under record 0011 item 4, a hidden configuration
    macro) reached Viper: a header name followed by a comment opener (`#include <a//b> /*` in a skipped group, where the
    front end and clang read a line comment; `#include "a\"b" /*` with a file named `a\`, where the front end and gcc
    read the header name `"a\"`) (B3), a non-identifier UTF-8 character glued to a name or to a piece of one inside a
    computed `#include` (B2), and `#warning ... /*`, which clang alone reads without a comment (B4). The front end
    itself reads two shapes differently from gcc and clang: in a skipped group it reads the quote of `1'0 /*` as the
    start of a character literal where they read a comment (X1; `lexical.c`, `skip_digit_separator` with
    `currently_in_pp_if_skip`), and a lone carriage return does not end a line for it (X2); a wrong program verified
    through either with no macro at all (Audit A3's `q07v_value.c`, `cr2_nomacro.c`; the stock build of the fork's
    source reproduces both, gcc 16 does not). The `__COUNTER__` forms of B2, B3, X1 and X2 are older than session 10.
    **The rule for them (M4.6 session 11, question 679, the owner's answer (a); as built).** Most misread lines change the program after them through one thing, where the
    next lines start: a block comment, or in C++ a raw string literal, that one reader opens and another does not. So the
    scan compares readings there, and lists the shapes in which the readings share an assumption that a compiler does
    not. Every verified file is refused (new tag `ambiguous_source_text`, at the line named) when
    (1) **a line's end is read in two ways.** After line splices are removed, the text is read five times, once for each
    way in which the front end, gcc 16 or clang 21 reads a line (each probed, session 11):

    | reading | `'` after a pp-number, before a letter, digit or `_` | header names on a `#include`, `#include_next`, `#import` or `#embed` line | a `#warning`, `#error` or `#pragma mark` line |
    |---|---|---|---|
    | the front end, live text | a digit separator | the first token after the directive's name: `<...>`, or `"..."` without escapes | tokens |
    | the front end, a skipped group | opens a character literal | none | tokens |
    | gcc, live or skipped | a digit separator | every `<...>` of the line up to a macro it expands there; every string and character literal of the line without escapes (`#include <stddef.h> '\'' /*`) | tokens |
    | clang, live text | a digit separator | the first token: `<...>`; `"..."` is a string with escapes | the rest of the line is raw text: no comment, no literal |
    | clang, a skipped group | a digit separator | none | tokens |

    (a `<` with no `>` on its line is an ordinary token in every reading; a character or string literal that is not
    closed takes the rest of its line). At each newline character, and at the end of the text, a reading is in code, in a
    block comment or in a raw string literal (with its closing delimiter); the file is refused at the first newline where the five states are not
    all equal, at that physical line. All five readings are applied to every line, whether or not it is live (the scan
    does not know): since they agree on every earlier line's end, the comparison is exact line by line. A line comment
    and a comment that closes on its line are read alike and accepted; `1'000 /*` with the comment running on past the
    line is refused even in live text (fail closed: the comment goes on a line of its own);
    (2) **a line on which the three lexers have modes of their own** (`#include`, `#include_next`, `#import`, `#embed`, `#warning`,
    `#error`, `#pragma mark`; live or skipped) holds a block comment that does not close on the line, or, on the first four, a
    backslash after the directive's name. This floor is the owner's answer in its own words and does not rest on the table
    (the advisor's condition); it reads the characters of the line, those in a `//` comment and a line inside a block comment or
    a raw string included (a listed limit, fail closed). On the first four, a `<` that is not the first token after the directive's name is
    refused too: after a macro that expands to nothing, or in a macro's argument, clang still reads one header name there and
    expands nothing in it (`#include EMPTY <qqqq.h>`, Audit A's B3, verified). A backslash is an escape for clang in `<...>` and `"..."` and for nobody else in a header name:
    `#include "a\"b"` and `#include <a\>b>` name two different files with no comment at all (both reached Viper);
    (3) **a carriage return is not followed by a newline** (a CR LF line end is read alike by all and accepted), or **a
    null character** occurs: the front end, gcc and clang skip a null character with a warning, the scan did not, and
    `<NUL>#embed "f"` passed record 0075 item 10 (h)'s refusal (session 11's probe; older than session 10);
    (4) **where a token starts is read in two ways** (the generated comparison's and the implementer's finds, before the
    code was done: all five readings share one view of these characters, so they agree and are all wrong). (a) Outside
    comments, literals and header names, a universal character name in any spelling (`\u`, `\U`, `\u{`, `\N{`), a
    character outside ASCII that the front end, gcc 16 and clang 21 do not all take for a character of a name (a table of
    ranges, `pp_scan.cpp`, letters only, chosen from what a sweep of every code point in both languages found all three to join to a
    name and to take as its first character: Latin, Greek, Cyrillic, Armenian, Hebrew, Arabic, Devanagari, Georgian, kana, CJK
    ideographs, Hangul; combining marks, other scripts and digits are refused, fail closed), and invalid UTF-8. The compilers take U+00D7 or U+00A0 apart from what follows: in
    `×1'0 /* '` they read a number and the start of a comment, `#include×<a//b> /*` is an `#include` line for gcc, and with
    `#define qqqq 7` clang alone makes `×7` of `\u00d7qqqq` (a computed `#include` then names two files; verified on the
    tip: a wrong program). A name such as `größe` is one name for all three and stays accepted; (b) in C++, a raw string's
    prefix (`R"`, `LR"`, `uR"`, `UR"`, `u8R"`) right after the closing quote of a literal (`'a'R"(`: clang reads a raw
    string in a skipped group, the front end and gcc a literal's suffix) or right after a number (`1p+R"(`, `1$e+R"(`: the
    three end the number in different places); (c) in C++, a raw string's prefix whose quote no
    delimiter of at most 16 basic characters and no `(` follow, with no line splice before the `(` (`R""(`: a string for the reader;
    the front end refuses it, clang does not in a skipped group or on a `#warning` line; and the front end alone takes a byte from
    0x80, a control character or a splice in a delimiter in a skipped group: Audit A's B2, verified), and a raw string literal whose
    end is read in two ways: the front end takes `)delimiter`, line splices and the quote for the end, gcc and clang undo the splice
    (Audit A's B1, verified in live and in skipped text); a raw string that merely holds a backslash and a newline is accepted (one with a splice inside its closing `)delimiter` is refused
    too, though the three agree there); (d) in a number, a `+` or `-` after an `e`, `E`, `p` or `P` that comes right after a
    digit separator (`1'e+'x'`: the front end goes on with the number, gcc and clang end it).
    (5) **a `#` that only the front end takes for a directive** (the advisor's find): a `#` or `%:` that is the first token of its
    line after the end of a block comment or a raw string literal that began on an earlier line with a token before it (`x /*`, then
    `*/ #else`): the front end asks whether a token came from this source line, gcc and clang whether the logical line began.
    A comment that itself begins a line (`/* ... */ #define`) is read alike and accepted;
    (6) **a directive that one of them does not have**: in C++20, `#elifdef` and `#elifndef` (g++ 16 passes over them in a
    skipped group without a word, the front end and clang take the branch; the three agree in C23); and a gcc
    assertion (`#if #cpu(x86_64)` is true for gcc and false for the front end, clang refuses it): a `#` token on a `#if` or
    `#elif` line after the directive's name, and a `#` token in the replacement list of
    an object-like macro of a verified file or the command line, through which an `#if` line can reach one, and, since a paste can
    make a `%:` (`#define H % ## :`, or `CAT(%, :)` on the `#if` line), a `%` with no operand after it: followed by `,`, `)` or a
    paste operator, or last on a `#define`, `#if` or `#elif` line. A `%` whose operand vanishes on expansion can
    still reach a `:` (`#if H(% E) cpu(x86_64)` with an empty `E`, session 11's second comparison), so the names of gcc's
    predefined assertions, `cpu`, `machine` and `system`, are refused on an `#if` or `#elif` line and in the replacement list of a
    macro that the names on it reach (built with question 683's commit). Stated: a line that forms both the `%:` and the name
    itself by pasting is not seen.
    A macro's replacement text is read by (4) and (6) too, and by (3) for a carriage return: a verified file's in the file's
    text, a system file's as the IL spells it (a letter as `\u00e9`: decoded, then judged by the table), and refused at its
    `#define`. A macro of the command line (refused with no position: it is in no file) may hold no byte from 0x80 and no
    universal character name outside its literals: there the front end reads the bytes of a `-D` value one by one, not as UTF-8, so `-DX=ê` names another variable than for gcc and
    clang (verified on the tip: a wrong program; the implementer's find).
    With (4) (a), B2 and Audit A4's N1 are refused as a whole: a non-identifier character glued to a name, to a piece of
    one or to a directive's name is refused where it stands, whatever the name is.
    Both modes (`cerastes verify` and `cerastes-fe`) report it, beside the scan's other refusals; a macro of the command line only
    `cerastes verify` does, at its last gate and only when nothing else was reported, so that a program refused for another
    reason keeps its errors. **Still a scan of the
    text** (M8's preprocessor work replaces it by the front end's token stream): these are the
    differences known at this commit, from the lexers' sources, probes and a generated comparison of the three
    preprocessors (session 11, `internal/pending/m4.6/s11/`, its seeds and counts there), not a proof that there is no
    other; the comparison found ten shapes in its first hour and the audit three more by reading the lexers, so another one is
    likelier than not (clang also reads a
    header name on a live `#pragma GCC dependency` or `#pragma clang dependency` line, which verify refuses as an
    unrecognized pragma, the front end's errors #1675 and #161). The rule is made for the
    two languages of `cerastes verify` (`--std=c23`, `--std=c++20`); other compilers, gcc's GNU C modes (raw strings in
    C), `-trigraphs` and the older standards that only `cerastes-fe` takes are outside it. The pinned headers hold no `__COUNTER__`, no
    diagnostic pragma, no paste onto a variadic argument and no unterminated literal; no existing test changed outcome
    in session 3 (10,403 regenerated, every front-end-only test unchanged). Not identifier-forming: stringizing,
    `defined`, `__has_include`; comments do not re-split (probed); an ordinary string literal is one token for the
    reader, which holds when the text before it is a complete token (Audit G6's t05) and fails after an unterminated
    literal or a stray quote that an unchecked paste joins to it (Audit G7): both shapes are refused by round 7.
    **The unchecked paste (session 4, round 7; the owner's answers to handoff question 1 and Q-s4-1, 2026-12-14).**
    Audit G7 made a wrong C++20 program verify through a fourth re-split: a lone `'` as the LEFT operand of an
    unchecked paste re-splits an ORDINARY STRING literal (`CAT3('` at a line's end, then `, , "' X Q \" ")`: the
    joined text is the character literal `'"'` and then live tokens, here a libc++ `_LIBCPP_PUSH_MACROS`), which the
    scan reads as one string. The orchestrator's probes (`internal/pending/m4.5f3/s4/probes/r7/`, the front end's
    `-E`): the same tokens with no `##` do not re-split; `'ab`, `u8'` and a lone `"` on the left re-split alike; and a
    quote FORMED by an earlier unchecked paste (`CAT3(1, , 'a')` is the pp-number `1'a` and a stray `'`), passed on
    through a second macro, re-splits a string with no unterminated literal written in any file. The cause is the
    unchecked paste itself: the front end checks a paste for forming one token (#1665, an error under cerastes) only when
    the operand section before it is not empty (`macro.c:8262`), so in `a ## b ## c` with `b` an empty argument the
    paste onto `c` is not checked and the joined text is lexed again. **Rule:** a function-like macro whose replacement
    list holds `## p ##` (`%:%:` alike; `p` a parameter of the macro between two pastes), in an own file or reachable
    from one (round 6's reachability, every origin), is refused, **except exactly when both outer operands are
    identifiers written in the replacement list** (`pre ## b ## post`): with `p` empty, two identifiers join into one
    identifier (nothing re-splits) whose formation the fixpoint's pool already covers ((b)(iii)), and with `p` not
    empty both pastes are checked. With round 6's refusal of a paste onto a variadic argument, no paste the program
    can reach is left unchecked but those two-identifier joins. A second guard: an unterminated character or string
    literal token (any prefix, lone or not) in an own file or a reachable macro is refused. Reported at the `## p ##`
    site in the own file that defines the macro, or at the earliest own-file place that reaches a macro defined
    elsewhere; tag `preprocessor_state_change`. Cost (owner, Q-s4-1): `tests/annotations/pp_char_sep_harmless.c`
    (`CAT3(L, , 'a')`, harmless) becomes a rejection pin, three negative pins gain a line; glibc's `__ ## f ## _alias`
    and `__ ## function ## ieee128` keep their identifier outer operands and stay unrefused. **The cap (Q-s4-1):** one
    fix and one re-read; a route found after that is recorded open under Q-s3-8 (M5b's precise rule), with no eighth
    round. **As built** (`src/backend/pp_scan.cpp`, `annotation_checks.cpp`; `internal/pending/m4.5f3/s4/reports/
    edg-backend-r7-report-2.md`): the scan tracks each function-like macro's replacement list and flags a parameter
    `p` between two pastes (`##` or `%:%:`) at `p`'s own token unless the token before the first paste and the token
    after the second are identifiers of the list (not a parameter, `__VA_ARGS__`, `__VA_OPT__`, a named variadic
    parameter, a stringized parameter, a number, a literal or a punctuator); a chain is read middle by middle, one report
    per middle with a parameter neighbour (`a ## p ## q ## c`: two; `pre ## p ## mid ## q ## post`: none); a paste with
    no right operand, and a parameter list the reader cannot read, are refused (every identifier then a parameter);
    an object-like macro has no parameters and is never flagged; `, ## __VA_ARGS__ ## x` is now refused (a punctuator
    outer operand). An unterminated character or string literal (any prefix; closing nowhere on its line, either
    reading) is flagged at its start. Own files: where written, a use or not; a reachable macro of another origin:
    once per name and rule at the earliest own-file place that reaches it. Two new message texts, tag
    `preprocessor_state_change`; every older message unchanged. **Proofs** (frozen `r7` against the session's base,
    `internal/pending/m4.5f3/s4/`): regeneration 10,403 written, 10,401 identical (the re-expected
    `pp_char_sep_harmless.c` no longer written; the new control byte-identical to the base's output); the VIR self-test
    identical; rejections: only the 18 files of Q-s4-1 and the new pins changed; walker listings and the front-end and
    walk sweeps: only those files; every earlier audit probe still refused (131 files, 789 runs); the attack script 185
    cases, 0 failures (the base fails 82 runs); the fuzzers 1,166 live programs, 0 misses (the base misses all 500 live
    lone-quote programs); Audit G7's y03 verified on the base, refused now. **Measured on the pinned headers:** no
    unterminated literal; the only `## p ##` shapes outside the exception are `<link.h>`'s `_ElfW_1` (reached through
    `ElfW`, pinned `tests/annotations/negative/pp_system_paste_middle.c`) and clang's freestanding `stdint.h`
    `__stdint_join3` (not defined in the hosted configuration). Over-refusals (fail closed): any quote that closes nowhere
    on its line in an own file, a skipped group and an `#error` line included; a three-operand paste macro whatever its
    use. **Still open:** the premise that only these token kinds re-split is probed, not proved (header names not
    probed; a user-defined-literal suffix is read as an identifier, so `"x"_Pragma` is refused, an over-refusal); a
    left operand `__VA_OPT__(...)` of an unchecked paste is not probed; a text-forming operator the checks do not list (none known); a file
    changed on disk between the front end's read and the scan's; a macro the IL's list does not record (none known);
    walk mode treats a system header included by an absolute path as own (it over-refuses). **The
    precise rule** (EDG reporting a `__COUNTER__` expansion and a `_Pragma` execution itself, which would replace the
    scan) is fork work for M5b (owner, Q-s3-8); **it is the second net since 2026-12-26, M5b's pin move:** the last section of this record. **Correction (Audit G2 note 5):** "a directive inside a macro argument
    is processed by every compiler alike" is wrong: EDG and gcc run `#pragma push_macro` at argument collection, clang
    refuses `#pragma` and `#include` there and gcc refuses `#include`; where they differ a compiler refuses the
    program, so a native build either agrees or fails.
    **By design, not this rule's:** code under `#ifdef __CERASTES__` is what cerastes reads (Audit G2 note 6: a program
    can make the two builds differ on purpose that way; the header itself relies on it).

**The lint, the map row**

19. **The lint** (record 0067; questions 575 and 578). The token list gains `Seq`, `|`, `++` and `..`; the
    bracket gate gains exactly two shapes: the type `Seq[Int]` in a declaration, and the prelude block, compared
    with its fixed text (printed in the layout of the existing prelude functions, one clause or body per line:
    record 0067 item 17's one-thing-per-line rule). Once compared, the block is exempt from every other rule (its
    quantifier in `sq_in` and its empty `decreases` lines included), and the eight `sq_` names are declared only
    by it. `sq_*` is a prelude family; `pf_`, `pg_` and `hva_` rules take `Seq[Int]`; a lemma's
    method and call, a ghost local and its assignment are an ordinary method's, call's, local's and assignment's.
    Every new rule is positive identification with its mutation battery; no lint change ends a session unread. **Part B's
    rules (session 2; Audits AL-style reads B2 and B3):** a `Seq[Int]` getter has exactly one `ensures`, `sq_in(result,
    lo, hi)`; its value is identified by its parts (a guarded unit over the predicate's leaves, as `sq_one`'s argument,
    either argument of `sq_cat`, the first of `sq_take`, `sq_drop` and `sq_at`, an argument of `c_div`, `c_rem`,
    `c_udiv`, `c_urem` (the last also for an integer getter: the encoder's printer writes it there, which the base lint
    refused), integer arithmetic that reads a leaf, a condition of `bool` leaves, `!`, `&&`, `||` and comparisons); the
    guard default of a sequence application is `sq_empty()`; fact (i) of a sequence application is `sq_in(<ghost>, lo,
    hi)`; the measure `sq_len(G ? pg(a) : sq_empty())` stands alone; a value clause compares `sq_len(g(link))` with a
    non-negative integer constant or a getter on the link with another or `sq_empty()`, at its three sites; item 10's
    one assertion with both conjuncts pinned, for exactly two instances of one nullable user predicate, its counted
    leak rows, and the plain held row of the later instance refused there; the `forperm` exemption chain of the leak
    rows for three to eight instances, left-nested (the encoder's first loops with three instances of one predicate,
    which the base lint refused); the `__wf` framing rows one per occurrence of an application, as before, but the
    guard copy of a `pure` application's `sq_in(X, lo, hi) ? pf(X) : d`, identified positively. Open, pinned in
    `internal/notes/s9.md` (fail closed or harmless, neither met by a test): the guard-copy exception refuses the
    encoder's output for a `pure` function of two sequence arguments; a condition that compares constants only is
    admitted in a getter's value.
    **After Part M (Audit MR, session 4):** a lemma method names a node predicate (`PL_`) only in the leak row at its
    end, `assert forperm x: Ref [PL_<p>(x)] :: x == null` (rule L5; item 16 (f): the encoder refuses a lemma that holds
    a node instance); the row above a lemma call that states the callee's `requires` at its arguments is not compared
    with that `requires` (Audit MR note 7: a wrong or missing row is admitted; fail closed, since Silicon checks the
    precondition at the call itself and the driver refuses its `internal` row; `internal/notes/s9.md`). Session 5 built a
    comparison (rule G6) and set it aside, not committed, after Audit LC: it refused the encoder's output for verifying
    programs in three shapes no test held (a range atom's temporaries, a range count with a condition, a user clause
    shaped like a standard range in C++) and left four classes uncompared; its patch, tests and the audit's probes are in
    `internal/pending/m4.5f3/s5/lint-g6/`, the redesign (identify the callee's rows by their map entry) in
    `internal/notes/s9.md`.
20. **The measure's instance at a recursive call** (question 570; `internal/notes/m4.5f.md`, "An unmapped Silicon
    error"). The `decreases` line of a method with an instance measure gains a second row for Silicon's permission
    failure on the measured instance (P91 (c): the id `predicateinstance.no.access`, the reason
    `insufficient.permission`, "Accessing predicate instance might fail", at the method's `decreases` line), reported as
    `termination` at the measure's C position (the function's first line when the measure is implied): "at a recursive
    call the list or tree this measure counts is open, or is not the one passed on, so the call cannot be shown to
    descend". The registries: `cold-read.md` note 8. The `.vpr` text does not change. **A loop's `decreases` line** (the
    plan's §2 said a loop's too): P91 (c) could not produce the error at a loop (four loops made to fail the same way
    each gave one mapped error: Silicon reads a loop's measure at its head with the invariant held), so a row there
    would have no must-fail test (invariant 2). Whether the loop's line still gets the row was open for the owner
    (question Q-s1-1, which narrows question 570). **The owner's answer (2026-12-11, session 3): the loop's line too**,
    the recommendation (a method's line only) not taken: a loop's `decreases` line with an instance measure gets the
    same second row, with the same text at the measure's C position; it has no must-fail C test (no known program
    reaches it), only a hand-made `.vpr` pin in `tests/viper-smoke/` that makes Silicon report the error at a loop's
    line and checks the map. Fail closed either way: an unmapped error stays exit 3, never a verification.
    **As built (session 4, Part M; reports in `internal/pending/m4.5f3/s4/reports/`):** the lowering gives the
    `decreases` line of a method and of a loop with an instance measure a second check, id `predicateinstance.no.access`
    (no reason in brackets), category `termination`, the text above, at the measure's C position
    (`instance_measure_row`, `lower.cpp`); the emitter writes both map rows on that line; the driver knows the message
    "Accessing predicate instance might fail." as that id and accepts it only with the reason `insufficient.permission`
    and only by a row of that id (a `termination.failed` row at the same line does not explain it: exit 3 as before);
    the harness's tables name the same id with the category `termination`. Proofs on the frozen `m1`: every `.vpr`
    byte-identical; 538 maps gained 782 rows (540 maps and 786 rows with the new test's two), each on an
    instance-measure `decreases` line beside its `termination.failed` row with the same C position, and every such line
    (326 at a method, 460 in a loop) has one, no getter line; the VIR self-test's 26 maps gained 37 rows (the case
    `listpc_never_opens` now counts two rows at its line: F2) and six new cases; the driver's self-test 15 new checks;
    the reproducer `P3_both_swapped.c` (now `tests/annotations/negative/decreases_tree_swapped.c`) ends in exit 1 with
    two `termination` errors where it ended in exit 3: the swapped call's, at the call, and a second one Silicon reports
    at the measure's line once that check has failed, for the LATER, correct recursive call (Audit M: with the second
    call removed, or with one error reported, it does not appear; Silicon's message names the caller's own measure under
    `old`), so the row's text names a cause this witness does not show; the cause it names (the callee's instance
    missing at the call) is pinned by `tests/viper-smoke/termination_instance_method.vpr`. Any
    `predicateinstance.no.access` with `insufficient.permission` at an instance-measure `decreases` line is now a
    `termination` error where it was exit 3, also if an encoder defect caused it: fail closed both ways (records 0071
    and 0073 said the id stays `internal`; this item supersedes that for these lines). **The loop form** has no C
    program that reaches it (P91 (c)); its map row is checked by the VIR self-test case `partm_loop_nodes_dispose` and
    the driver's self-test, and Silicon's report at a loop's line by the hand-made pin
    `tests/viper-smoke/termination_instance_loop.vpr` (a `.vpr` pin carries no map). The method-form pin
    `termination_instance_method.vpr` needs a second recursive call on a consumed instance: a swapped argument alone
    gives only the ordinary termination error. **Not reachable:** a lemma with an instance measure (item 16 (f) and
    record 0073 item 10 refuse it first); the lemma shares the method path, so it would get the row.
    **The lint** (item 19; `scripts/lint_viper.py`, Commit 7) admits the id only on a line that the method-head
    `decreases PL(p)` rule or a list loop's measure rule accepted, beside exactly one `termination.failed` row: at most
    one second row, with the same file, line and column, the category `termination`, exactly the text above and no note;
    it refuses the id by name on every line that is not a check line. The second row is admitted, not required (a
    dropped row leaves Silicon's error unmapped: the driver's exit 3). Its committed maps
    (`scripts/testdata/predicates/`, 22 files, 30 rows) gained the rows by splice into the committed rows, and
    `scripts/testdata/part_m/` holds the six new self-test cases. The differential against the base lint: 14,988 files,
    0 newly refused; the 786 lines the base refused on `m1` are all "unknown Viper error id".
21. **Categories:** none new (`out-of-bounds`, `conversion`, `termination`, `precondition`, `postcondition` gain
    texts). **Tags:** `sequence`, `ghost`, `preprocessor_state_change` (each with its `diagnostics.def` line and a
    rejected test) and `preprocessor_scan_incomplete` (reached only by a source read from standard input or an include
    chain deeper than 256: the harness's list of tags without a test file, with its self-test). **Facts:** P91,
    P92, S60, FP.

## Facts and the branches taken

Each probe and spike of the plan's §2 (P91, S60, FP, P92), its outcome, the branch of its decision table, and the item
it revised. An outcome outside its table stops the session and asks the owner. The probes' files: kept in
`internal/pending/m4.5f3/s1/` (P91's probe files in `probes.tar.gz`, `probes/p91/`; the reports in `reports/`); S60's
fixtures as `tests/viper-smoke/memory/s60_*.vpr`.

| Row | Outcome | Branch taken | Item revised |
|---|---|---|---|
| P91 (a) the IL of the type and the operations (`--il_display`, `--cerastes_walk`; C23 and C++20) | the type is a pointer to a routine type whose one parameter is a pointer to the incomplete structure `cerastes_seq_tag_`, declared at the header's own position; each operation is a call of one header routine: `cerastes_seq_len_`, `cerastes_seq_at_` (under a cast and an indirection), `cerastes_seq_new_` with a constant first operand (0 empty, 1 of), `cerastes_seq_op_` with a constant first operand (0 concat, 1 take, 2 drop); the constants are not folded; the operands through `...` arrive as written but for the default promotions (`char`, `bool`, `unsigned char` to `int`); the two modes differ only in the structure's spelling, `int` against `bool` for comparisons and an `eok_bool_cast` on a `?:` condition in C++ | each positively identifiable in both modes: items 1 and 2 as written, no distinguishing parameter; the specification-function list (`il_query.cpp`) and the protected names (`annotation_checks.cpp`) gain the `cerastes_seq` names (A2) | 1, 2 |
| P91 (b) the native check (gcc 16, clang 21, C23 and C++20, `-Wall -Wextra -Wpedantic -Werror -U__CERASTES__`) | correct code silent 12 of 12, and compiles, links and runs at `-O0` and `-O2` 16 of 16; refused natively in all four: `_len` of an integer, `==` and `?:` of two element types, `a + b`, `a[0]`, `*a`, a sequence to an integer, a pointer to a sequence, `_at` of a non-sequence; accepted natively (the operands through `...`): `_concat` of two element types or with an integer, a sequence as an index or a count, a pointer as `_drop`'s count, a pointer or a sequence as an `_of` element, `cerastes_seq(int *)`, a call of a sequence | as written; `_concat`'s cast type becomes `__typeof__(1 ? (a) : (b))`, which makes a mismatched `_concat` refused natively with the IL unchanged; the other operands cannot be refused natively without an extra IL node: the reader refuses them (item 2) | 2 |
| P91 (c) the unmapped error at an instance measure | `P3_both_swapped.c` (exit 3, both modes): `predicateinstance.no.access` with the reason `insufficient.permission` ("Accessing predicate instance might fail") at the method's `decreases PL_tree__0(p_t__0)` line, beside the mapped `termination` at the call; **the loop half was not reproduced**: four loops with an instance measure made to fail the same way each give one mapped error (termination or leak) and no unmapped one (Silicon reads a loop's measure at its head with the invariant held) | method: item 20; loop: outside the table, question Q-s1-1 (handoff §8, open for the owner) | 20 |
| P91 (a2) the `typeof` copies (edg-backend, after the advisor's question; `internal/pending/m4.5f3/s1/reports/edg-backend-report-4.md`; a temporary build with the four routines on the specification list, reverted) | `spec_call_in_code` at the operand's own position whenever a `pure` function, a getter or `cerastes_old_value(getter(p))` is the operand of `_take`, `_drop`, `_concat` (either side) or `_at` (its sequence), in a `requires`, an `ensures`, a `check`, an invariant, a `pure` body and a `pure` contract, both modes, nested forms included; clean for `_len`, an `_of` element, an index or a count, `==`, `!=`, `?:`; a fixed cast type `(cerastes_seq(int))` is clean, so the cause is the `typeof` copy, whose call has exactly the operand's position (`_concat`'s and `_at`'s copies have the header's position at their root and constants, the operand's at the operand) | item 2 gains its excusal rule (by shape and position, as 0069 item 11), built with A2 | 2 |
| FP how the fork parses `G`, and where spec-only lives (edg-fork, session 1: 47 minutes of the 5-hour box; `internal/pending/m4.5f3/s1/reports/edg-fork-report-1.md`, prototype on the fork branch `cerastes-ghost-fp`) | **approach 1** (the argument's tokens kept in an `a_token_cache` with a `;` and an end of source appended, queued on the scope's existing `injections` queue where the attribute stands alone, and scanned once by the ordinary `declaration()`/`statement()`) shows the three results in C23 and C++20, with a stock test attribute (`edg::r_ghost`, signature `(D)`) and with `cerastes::ghost`: a lemma definition with its own contract attributes at file scope and a ghost local in a block parse; `il_display` shows them at their tokens' own positions, marked; `sizeof` of a ghost name in code is an error ("is spec-only: its name can only be used in spec-only code"); approach 2 not built; **the mark is a copy of the registered attribute on the routine, the variable or the expression statement** (a ghost local's `stmk_decl` statement is unmarked: a reader tests the declared entity); `il_def.h` and `il_display.c` unchanged; (i) about 30 refused shapes, (ii) placement, (iv) names in every context run (overload resolution included), (v), and (vi) for the C generator built; `cp_gen_be` and IL lowering not yet; the fork's 408 `changes` cases and 7,050 of cerastes's 7,054 walker listings identical (4 differ only by the include path compiled into each binary); 26,000 token mutations, no hang, no crash from the prototype. **Session 2** (`internal/pending/m4.5f3/s2/reports/edg-fork-report-1.md`): at the series' tip `142bd33bd4` the class refusal (`ec_spec_only_class_type`, a trivial class required) fires on every ghost local of a model of item 12's class (declared-only constructors, no destructor), and a lemma parameter of it is accepted; with the class refusal relaxed to a trivial destructor, neither generator emits a ghost declaration, initialization or call (block, file and namespace scope); a block-scope `static` or `thread_local` ghost local with a dynamic initializer crashes the C generator (freed memory in `prune_needed_flag_il_walk`) | item 14 by approach 1, no IL layout change; the clean series built on `cerastes-ghost` (session 1, ahead of the plan); session 2 adds item 14 (vii) and (viii) as two commits | 14 |
| S60 (a) the total prelude and the element range (`internal/pending/m4.5f3/s1/reports/il-analyst-s60-report-1.md`; Silicon pin `6b540aa4`, cerastes's command line, load 2 to 5) | the prelude, the getter `node_values`, `seq_reverse`, `seq_sum` and `seq_of_range(a, n)` with `sq_in` as each sequence parameter's implied `requires` and each result's implied `ensures` verify (3.0 s); `reverse.c`'s loop in its real shape (`unfold stack(s)`, two instances, item 10's rows, no lemma) verifies in 6.9 to 7.1 s with the instance measure and 4.7 to 5.1 s with `sq_len(node_values(n))`; the `__wf` method of `r == seq_sum(node_values(n))` and `stack_values(s) == seq_reverse(<entry value>)` with `Seq[Int]` ghosts and fact (i) verifies (3.1 s); each of ten twins fails once at its line (a getter claiming non-negative elements, a function without its implied `requires`, an element off by one, the invariant's operands swapped, no value invariant, fact (i) left out for the application and for the entry value, a row the facts do not imply, `sq_at(s, -1) == 1`). **`sq_in` written over an index** (`forall i :: { s[i] } …`) made the loop's termination check run past 300 s (a matching loop among Silicon's `Seq_append_index1`, `Seq_contains_trigger` and the quantifier); **written over membership** (`forall x: Int :: { x in s } (x in s) ==> (lo <= x && x <= hi)`, equivalent under Silicon's sequence axioms) it gives the times above. Fact (i)'s argument (0062 item 8) holds for a sequence-valued application with one phrase changed: the element range is proved by Silicon's own check of the function's implied `ensures sq_in(result, lo, hi)` (a getter's from its predicate's cell facts) rather than by the `__wf` rows | all verify within 8 s: items 4, 5 and 11 as written, the prelude's `sq_in` over membership (its fixed text: `the code block of item 11 (S60's `prelude.vpr`)`, below in item 11); the fallback row ("`sq_in` only on results") not needed | 4, 5, 11 |
| S60 (e) `Seq[Int]` ghosts and entry values | an `hva_` ghost function of type `Seq[Int]` in a `__wf` method, `old(<sequence getter>)` in a loop invariant (the instance unfolded in the loop and held) and `old[lh_0](<sequence getter>)` at a loop label verify (3.3 s); the twin `old[lh_0](…) == sq_empty()` fails once at the invariant's entry | accepted: items 8 and 11 | 8, 11 |
| S60 (c) item 10 on `reverse.c`'s shape | the user's `fold nodes(m)` with `m` null, the pair row `(n != m) \|\| (n == null)` and the counted row `perm(P_nodes(m)) >= ((n == m) ? 2 * write : write)` at the entry and the back edge, no fold inserted, an `ensures` naming `stack` and not `nodes`, the end leak rows: verifies (5.5 s, load 7 to 8); twins fail once each at their row: `assert false` after the entry rows and after the back-edge rows (the rows are not vacuous), `m := n` with `n` not null at the pair row, one instance held where two are named (`n == m == null`) at the counted row | item 10 as written | 10 |
| S60 (b) `sum_full.c` whole in emitted form (`s60_b_sum_full.vpr`, built from the emitted `tests/memory/verifast/sum.c` with the count getters replaced by sequence getters) | verifies (6.2 s, load 3): the predicate with the length clause `sq_len(pg_node_values(next)) < INT_MAX`, the getters `node_values` and `stack_values`, `seq_sum` written total (its guard `len == 0 \|\| INT_MAX < len` inside its body, no `requires`), `create_stack`, `nodes_get_sum`, `stack_get_sum`, `stack_push`, `stack_pop`, `stack_dispose` and `main`, each contract's `__wf` and `seq_sum`'s definition check; `seq_sum`'s `ensures` needs the guard `INT_MAX < len \|\| (INT_MIN * len <= r && r <= INT_MAX * len)` (item 6's row "the length fits `size_t`" is not provable unguarded: twin), `main` two written steps (`seq_sum([10]) == 10`, then `seq_sum([20, 10]) == 30`; without them `sum == 30` fails); eleven twins each fail at their row | the port so (Part P), with the guarded `ensures` and the written steps | — |
| S60 (d) items 15 to 18 (`s60_d_lemmas.vpr`, 5.0 s; `s60_d_lemma_wf.vpr`, 3.2 s) | a recursive lemma over sequences (`seq_sum(a ++ b) == seq_sum(a) + seq_sum(b)`, `decreases` the length of `a`: the recursive call needed, no written step), one over a predicate (`unfold`, a local, the recursive call, `fold`), a predicate loop that calls a lemma before the loop and in each iteration, a ghost local of type `Seq[Int]` assigned in a loop and named in its invariant with a lemma call per iteration (the call needed), and the lemmas' contract `__wf` methods verify; **a lemma with `ensures false` that calls itself with an empty `decreases` fails termination** ("Termination measure might not decrease", at the call's line), and so does `decreases n` with the same argument; an empty body fails its postcondition | as written | 15 to 18 |
| P92 the IL of `cerastes::seq<int>` (il-analyst, session 6: `internal/pending/m4.5f3/s6/reports/il-analyst-p92-report-2.md`; a draft header, 13 probe files, `--il_display`, g++ 15.2, clang++ 23, EDG) | every construction a `dik_constructor` naming a header constructor, every member and operator use an `eok_dot_member_call` naming the member (`!=` an `eok_not` over a compiler-generated `==`, a mixed `==` reversed), no null constant converts (18 forms, the three compilers agree); **a copy names no routine**: the class being empty, EDG represents a copy as a plain variable, a temporary, a call result, or an aggregate constant whose source is only in `constant.expr` ("for front end use only", may be NULL), and an assignment as a class-typed `eok_assign`; today's reader accepts a local and a data member of the class unread | outside the table's rows taken literally (a positive identification, but not of every copy by its routine): the advisor (session 6) sent it to a follow-up probe before any outcome was taken | — |
| P92b P92's follow-up (a fresh il-analyst, session 6: `internal/pending/m4.5f3/s6/reports/il-analyst-p92b-report-1.md`) | with the copy constructor and copy assignment declared and never defined (V1): 0 aggregate constants over 174 function bodies (76 before), every copy a `dik_constructor` of the header's copy constructor, every assignment a call of its `operator=`; a data member alone (V2) removes the folding but a copy still names no routine; move members would add a second routine for a `return`; a declared destructor makes the fork refuse a ghost local; native 16 of 16 for each variant (g++ 15.2 and 16, clang++ 21 and 23, `-O0`/`-O2`); `back()` and `last(n)` as C compositions give the `conversion` and `overflow` rows, discharged by a stated length bound; the real header's class, member and variable templates are exempt from the reader's template refusal (a byte-patched copy of the binary reading the drafted header as the real one) | row 1 literally, with V1's header: item 12 revised ((a) to (e) above); no member becomes a free function | 12 |

## As built (sessions 1 to 6: Step 0, Commit R, Parts A, B, P, the fork series, E, G, L, M, D and X; the row's close)

- **Status line.** Items 1 to 21 are built as stated above, with each amendment the status header and the items'
  own "As built", "Superseded" and "Revised" paragraphs record; every form of the plan's "Not built" is refused at
  its C line and pinned with its home; every listed limit is pinned as it behaves. No wrong program that verifies is
  known after the audits of the six sessions (session 1: A1, A, AL and the re-reads A2r, A4r; session 2: B, B2, B3,
  F, F2, F3, F4, P; session 3: E, G, GL, GL2, G2 to G7; session 4: G8, L, L2, LL, LL2, M, MR; session 5: R10, LC, D;
  session 6: Q1 and its re-read, X, X2 and its third round), each gap they found closed fail closed or pinned with a home. Reports:
  `internal/pending/m4.5f3/s1/` to `s6/` (`audits/`).
- **Commits** (branch `m4.5f3`): `0f3f546a` (this record filed), `9b6f7017` Commit R (every text that named M4.5f3
  as a home names its real one), `796165d7` Commit 1a (the plumbing), `1a9b4eee` Commit 1 (Part A), `96c7c94d` Commit
  2 (Part B), `b57c25e8` Commit 3 (Part P: `reverse.c` and `sum_full.c`), `6cbd327f` Commit 4 (Part E: EDG pinned at the
  series' tip `f6ef17b29e`), `4813b112` Commit 5 (Part G; the preprocessor channel), `d864aa94` (the unchecked paste,
  the owner's Q-s4-1), `8d59a159` Commit 6 (Part L), `ead06bdc` Commit 7 (Part M), `a6de8fc8` (Audit MR), `fe215dc8`
  (rule R10: a lemma is written `CERASTES_LEMMA(...)`), `4d5af5ff` Commit 8 (Part D), `a79d01a1` (a sequence row
  inside a lemma is reported where it is written; item 12 revised by P92 and P92b), `59ec3976` Commit 9 (Part X:
  the class `cerastes::seq<T>`), and the close; the sessions' fixes between them are in `git log --grep M4.5f3`.
- **Part X** (Commit 9, session 6): P92 and P92b (above) fixed the header (V1: declared copy members, member-template
  indices, the constrained element constructor and conversion in, the owner's `subseq(i)`); the reader
  (`src/backend/seq_class.{h,cpp}`, the identification shared by `encode.cpp`, `annotation_checks.cpp`,
  `expr_tree.cpp` and `il_query.cpp`) reads the class into the C spelling's VIR with no change to `src/vir` or
  `src/viper`: every existing `.vpr` and map byte-identical (10,605), the VIR self-test identical, the rejection
  corpus unchanged in tag and line (its texts: two warnings that cite a line of `<cerastes.h>` moved with the header);
  ten C tests of Parts A and B rewritten with the class line for line give identical Viper and map rows; 122 `.cpp`
  tests, two `.c` twins and two doc examples; Audits X, X2 and X2's third round: no wrong verification, their
  should-fix items taken (item 12 (f) and its listed limit); the mutation lane's new groups closed by five twins and
  stated reasons (`internal/pending/m4.5f3/s6/mutation/`); the page section "The C++ class" in `annotations.adoc`.
- **Owner decisions in session 6:** question 1 of session 5's handoff (a sequence row's position in a lemma's
  contract) built and widened to the body; the one-argument `subseq(i)`. Settled with the advisor: P92's outcome taken
  only once P92b made it literal (V1); P92's header choices (member-template indices, the integer-only element
  constructor, the constrained conversion in, no class-level constraint, `{}` as the empty sequence); the
  header's template parameters renamed (a program's one-letter macros); the mutation lane's closure
  (`internal/questions.md`, "M4.5f3 session 6").
- **The row in numbers:** 807 test and example files added (53 of them Viper smoke fixtures, 26 doc examples) and one retired (F3, which git
  records as a rename), 40 commits in this repository (from the planning's `476db9fc` to session 6's close-out
  corrections, the close-out commits included); six sessions, the plan's "six, likely seven".

## Consequences

- A contract, a loop invariant or a `check` can state what a list or an array holds, as a sequence of integers, and
  a recursive `pure` function can compute over it (a reversal, a sum, a prefix); no sequence is ever evaluated by a
  compiled program.
- Every partial operation on a sequence is an explicit row at its C position; Silicon's own sequence checks never
  fire, and the length of a sequence never reaches a place that assumes a type's range without a row.
- Code verified with ghost locals and lemmas compiles unchanged with any other compiler: the attribute and its
  macros are nothing to it, and the EDG fork makes any use of a ghost name from real code an error.
- What is not built (§1 of the plan, "Not built") is refused at its C line, each with a pin and its home.

*2026-12-21, amended in M4.6 session 10 (question 676): item 18 — the scan's reader continues a pp-number with `'` as EDG's lexer does, and next to `$`, a byte from 0x80 or a universal character name it takes both readings or refuses (Audit A2's B2).*
*2026-12-22, amended in M4.6 session 11 (question 679): item 18 — the shapes the reader or the front end reads otherwise than gcc and clang are refused (`ambiguous_source_text`: a line's end or a token's start read in two ways, a backslash in a quoted header name, a lone carriage return, a null character, a character that is not part of a name for all three, a `#` after a comment's end, a directive that one lacks).*

## Amendment (2026-12-26, M5b's pin move): what the front end itself reports (items 13, 14, 16 and 18)

Decided before the code; in force from the pin move's Commit 1, which pins the merged fork (record 0001). Four of the fork's rules amend this record.

**Item 18, the preprocessor channel: the front end's events are the second net** (the fork's `EDG_PREPROCESSING_EVENTS`; question 1038). cerastes asks for them before the front end runs (`request_preprocessing_events`), in every mode, and reads the list in the back end in verify mode only. The list holds every expansion of `__COUNTER__` and every execution of a pragma operator,
in order, each with its position and the macro invocations it stands in, outermost first. The event is raised where the counter increments and where the operators run, so no paste, second lexing, `-D` macro or system header hides that it happened; a skipped group raises none. The rule of the chain: every invocation whose expansion can have
contributed, removed or enabled the event's token, or a token of the text that led to it, is in it; it can hold more. One exception, the fork's own: a macro that stands between a function-like macro's name and its `(` decides whether the event happens and is in no chain (rule 5's comparison is what sees it). **The macro invocation records of the IL are not used for this:** in `#define W(x) ANN(__COUNTER__ >= 0)`, `W(1)` they give `__COUNTER__` the parent `W` and leave the annotation out, and a `_Pragma` in an argument runs after the invocations around it have ended.
1. **The rule of this item stays:** the identifier `__COUNTER__` and the operator `_Pragma` in a program's own file are refused, outside annotations too, by the scan and with its texts (the owner, 1038; accepting them outside annotations: M8). The events stand behind it.
2. **Accepted is an event that the program's text had no part in: its chain is not empty, and every position it carries lies in a system file that is neither `<cerastes.h>` nor vlibc's:** its own (the place of the outermost invocation and the token's own), and for each member of its chain the place where it is *invoked* and the place where it is *defined*. A null position, one that cannot be classed, a predefined macro and a macro of the command line count as the program's.
   An empty chain is refused in a system file too (a header that writes `_Pragma` outside every macro; *since 2026-12-27, version 2 of the events, the chain holds the operand's macros too, so "outside every macro" is read from the operator's two places: record 0084 C5*): the program can supply its operand, by a macro, or by a `("...")` behind an `#include` whose header ends in the operator (found by `counsel` before the commit: the program's `("STDC FP_CONTRACT ON")` ran, with no macro and no `_Pragma` in its text, and verified on the builds before; `tests/memory/negative/system_pragma_operator_tail.c`). No header of the corpus has one (table T-E).
   Where the macros are defined is not enough: glibc's `__glibc_macro_warning1(message)` is `_Pragma (#message)`, and `__glibc_macro_warning1(GCC ivdep)` in the program runs the pragma with a chain of system macros only (the advisor's finding, before any code; the scan refuses the name today).
   Every other event is refused with this item's tag: as "inside an annotation" when a macro of `<cerastes.h>` is in its chain, else as the program's own; at the outermost position that lies in a verified file, or, where it has none, at the `#include` of a verified file that reaches it, or without a position.
   **What the chain does not cover: the operand of a pragma operator** (Audit V, 2026-12-26). The fork records the event before it reads the `(`, the string and the `)`, with macro expansion on, so a macro invoked there is in no chain: with `-Dignored=once`, libc++'s `_Pragma(_LIBCPP_TOSTRING(clang diagnostic ignored str))` runs a pragma with the program's word in it, and the event is accepted. What refuses the program is
   record 0011 item 4's rule that no program macro is invoked from a system file's text (`program_macro_in_system_file`), so **that gate stands before this one and must stay there;** a test pins both. The next fork session collects the chain after the operand (`internal/notes/m8.md`). *Done on 2026-12-27 (M5b keep-written, the pin `27b2162025`): the chain holds the operand's macros, and the reader itself calls such an event the program's own; the gate of record 0011 item 4 still reports first (record 0084 E and C5).*
   **An operator and its operand stand in one system file** (re-read R3, 2026-12-26, before the commit). The empty chain is one shape of a class: a system header that ends in a macro for `_Pragma`, or in `_Pragma (`, takes the program's `("GCC ivdep")` behind the `#include`; gcc and clang run the pragma, the event has system positions only, and the program verified (no installed header has the shape: 8,294 searched). What shows it is the annotated reading of
   record 0011 item 4, whose tokens keep their files (those of a function-like macro's expansion stand under the file of its closing `)`; an invocation that begins in one header and ends in the next is built by neither gcc nor clang: R4): there every `_Pragma` and the three tokens of its operand, `(`, one string literal and `)`, stand in one file, and that file is not a verified one; anything else is refused with this item's tag, behind the comparison of the two readings and before the refused pragmas. The event alone cannot say it: it has no position of its operand (owed to the fork, `internal/notes/m8.md`).
   A rule that refused every event would refuse correct programs: libc++'s own headers run `_Pragma` (2,126 runs of the corpus).
3. **A kind of event that the reader does not know is an internal error** (exit 3) that names it: a later merge that adds one stops here and is not passed over.
4. **A last gate:** the events are judged only in a run that has no other report. The order of the gates is fixed: in the back end, after the encoder, the program macros in protected files and the configuration macros (record 0011 item 4), this item's texts of the command line, record 0011 item 4's texts that are evaluated otherwise, then these events, then the attributes' (record 0011); in the driver the comparison of the two readings, the refused pragmas of record 0076 item 8, then
   the closed list of record 0017. "Another report" is an error that cerastes counts or a run that has already ended with status 2 or 3; a warning is none.
5. **What no event shows** is what another compiler expands and this reading does not (an annotation between a macro's name and its parenthesis; `__VA_OPT__`): `ID(void F ANN(1) (int x);)` with `#define F(p) _Pragma("pack(1)") F(p)`. That is the comparison of the two readings (record 0011 item 4, question 1020), which stays as it is.
Why it is sound, and what is trusted: the trusted base grows by the fork's list. An event too many refuses; one too few is not known in the modes cerastes uses (three positions of Microsoft mode raise none). The kind for attributes: record 0011, the amendment of this day.

**Item 13: a lemma's attribute-declaration, and a ghost statement, stand alone.** An attribute-declaration, or a null statement, whose attribute has spec-only code carries nothing else: another attribute (in the same or another list, standard, GNU or Microsoft), an alignment specifier, `__extension__` or a linkage
specification without braces is EDG's one error at it (`spec_only_not_alone`), in C23 and C++20. `[[]]`, a trailing comma and a `using` prefix are no attribute; a label or `case` before the statement stays; in C also with a GNU attribute behind its colon (the label's in both readings; in C++ g++ and clang++ give it to the next declaration, and it is the error). Before, the front end took each of them and
dropped it, and another compiler, for which the macro is nothing, bound it to the next declaration: a wrong program verified (2026-12-14), closed since by the anchor of `CERASTES_LEMMA`. The rule holds without the anchor, which is the second net now.

**Item 14 (i): spec-only code cannot declare a structured binding.** `[[cerastes::ghost(auto [c, d] = arr)]];` at file or namespace scope was accepted by the front end and the names were not marked: real code in the namespace could name the ghost `c` where the erased program names `::c`. cerastes refused every such program by its own rules (no ghost global; the net over references).
It is the error of a wrong form now, as in a block. Of all the other forms of a simple declaration tried (several declarators, tags, anonymous unions, `extern`, `auto`, a variable template, C++26's `_`), none leaves a name unmarked.

**Items 14 (iv) and 16 (b): in C, spec-only code cannot declare a name that a declaration out of sight holds.** Where a call of an undeclared function is only a warning (the C modes that emulate gcc and clang, cerastes's among them), the call declares a real function implicitly. A lemma of that name defined afterwards was a second function, with a warning, and the earlier call named the real
one: `int g(void) { return b(1); }`, then the lemma `b`. It is now the error "was declared before: spec-only code cannot redeclare it" (`spec_only_redeclares`), at the ghost declaration, for functions and variables, wherever the earlier declaration stands (a body, an operand that is not evaluated, a contract, another lemma, the lemma's own parameter list). In C++ no such declaration
exists. The uniqueness rule of item 16 (b) over the whole IL stays as the second net. No program reaches either of the two second nets of Audit F3 (notes n1, n2): the reasons stand in the fork's comments; over EDG's own tests the first was asked 358 times and never fired. **What stays:** a call of an undeclared function, or a block-scope `extern` declaration, inside a lemma's body declares a real
external name; cerastes refuses both (a lemma's body holds neither).

**Items 14 ("Hiding by lookup") and 16: a set of functions that mixes ghosts and real ones.** Outside ghost code and contracts, in C++ (and in C with `overloadable`):
- **A call** of a set that holds a ghost must select a real function; no viable function, an ambiguity, or a selected ghost (a deleted one too) is the error at the name, a hard one also in a requires-expression and SFINAE.
- **Any other use of the name** of such a set is the error where it stands: an argument (`apply(h)`), `&h`, an initializer, a template argument, and also a parenthesized callee, `(h)(x)`. The number of functions in the set changes what deduction and a target type do, though no ghost is selected by anything.
- **A real function counts only where ordinary lookup sees it.** A friend that only argument-dependent lookup finds does not: the erased program's lookup goes on to the enclosing scope, so a set of ghosts and such a friend is refused like a set of ghosts alone (Audit O and C, item 1: `h(K())` called the friend, the erased program the outer `h`).
- **A using-declaration that names only ghosts** is the error where the named namespace has a using-directive: the erased lookup goes on through it and can name another function (item 2 of the audit; the first form of the part had left the rule out for a wrong reason). Without a using-directive the erased program does not compile, and nothing is refused. A using-declaration of a set with a ghost leaves out its hidden friends, which the front end would make visible (EDG bug 0034; the re-read's finding).
- **The `cleanup` attribute** with such a set is the error (the front end had dropped the attribute with a warning, and the erased program cleans up).
- **In a template,** a set with exactly one real function is that function, as in the erased program. A set and a single function differ when a template's expression is scanned again for an instance: the set shows functions declared after the template (EDG bug 0033). Without this a real function was selected that the erased program does not see, and no refusal can notice that (found by a random comparison of programs with and without their ghosts).
- **Ghost code declares no real entity:** a function, a friend function or an `extern` variable declared in a block of ghost code is an error (`extern alignas(64) int v;` in a lemma's body changed the alignment of the real `v`), and so is a generic lambda in ghost code, where the rule does not look. cerastes refuses all of them already (item 16: a lemma's locals).
**What is refused though the erased program compiles:** `(h)(x)`; a requires-expression over a mixed set where nothing at all is viable (a lemma named like a customization point, `size`, reaches into the library that way); a template that uses the set as a value and is instantiated after a later ghost overload.
**What still differs silently, and is owed before item 16's refusals, or M5's and M7's, are lifted** (none verified a wrong value at the old pin: 120 programs run at `c8a18a5c47` on 2026-12-24, one line each in `internal/pending/m5b/s3/probes/results.txt`; 100 are refused, 20 accepted, each of these with the value of a native build or without a native build at all): (1) an instantiation, or a concept's or trait's value, that ghost code or a contract makes first is kept (`internal/notes/m5b.md`, "Owed by M5" 6); (2) an attribute on `struct Y *` before `Y` is defined (`packed`, `aligned`)
changes `Y`, in ordinary code too (clang and gcc: no), so cerastes has to refuse the attribute everywhere, and does; (3) a function, friend or `extern` variable declared in a lambda of a contract of a template, or in a generic lambda of any contract; (4) a ghost that hides a class template of an outer scope changes how `t.h < 3 > (0)` is read; (5) in C, a call of an undeclared function in ghost code declares a real function `int f()`; (6) a pragma between an annotation's parentheses: `_Pragma` is refused; a `#pragma` line in a macro's argument is read as gcc
reads it and refused by clang; in a hand-written `[[...]]` clang and g++ ignore `#pragma pack` and EDG applies it (cerastes refuses every `#pragma pack`, record 0011 item 4 (e3), and every other pragma off record 0017's closed list).
**No list of forms is known to be complete:** three audit rounds found new ones each time. A candidate that would close the class, **not measured**: the front end run again over the program without its annotations and the results compared, as question 1020 does with the tokens. What it would not show, and what it costs: `internal/notes/m5b.md`, "Owed by M5" 6.
**For the session that lifts item 16's refusals** (a lemma in a namespace, a lemma that shares its name, templates): these rules, the all-ghost rule and the single-name rule are what it stands on; the encoder's own sweep stays as the second net until then. 23,500 random programs on the final code, each with its ghosts and erased (about as many on earlier states): none different but where EDG's own bug 0034 shows, and one that clang and g++ reject.
