# M4.5f3 Lemmas and ghost sequences (six sessions, likely seven): plan

Planned 2026-12-10, approved by the owner the same day.

## Context

M4.5f5 is closed. This row (`plan.md`, "The order of what is left", row 4) gives cerastes **ghost sequences** (a
value type for content specifications: what a list holds now, what a buffer holds in M4.6), **ghost code** that
every other compiler ignores (ghost locals and lemma functions, written inside `[[cerastes::ghost(…)]]`, which
needs a series on the EDG fork and a pin move), ports VeriFast's `reverse.c` and `sum_full.c`, and maps one Silicon
error that reaches the user unmapped. Behind it, in `internal/pending/m4.5f3/planning/`: `ports.md`, `backend.md`,
`edg.md` (the surveys, by file and line); `spike-seq.md`, `syntax.md` (what was run); `cold-read.md`,
`cold-read-2.md` (two fresh agents' attacks on the drafts; their items are taken and some are cited below as
binding lists); `spike-wand.md` and `spike-str.md` are S14's and M4.6's inputs.

**What the planning ran** (`spike-seq.md`, `syntax.md`): a sequence-valued getter with `cerastes_old_value` states
both ports' contracts; `reverse.c`'s loop verifies with **no lemma**; a concrete fact needs written steps; Silicon
checks an index but **clamps a slice silently**; the sequence surface compiles natively and in today's EDG; a lemma
as an ordinary function **fails** the native check, while gcc and clang ignore everything inside the attribute;
today's reader accepts `stack_reverse`'s loop with integer getters but for the two-null pair row (item 10).

**Settled with the owner at this planning** (questions 570 to 579, `internal/questions.md`, "The planning of
M4.5f3"; every option of every question was fail closed):
- **570** the unmapped Silicon error at an instance measure (the handoff's question) is this row's (Part M).
- **571** magic wands are a new flat row **S14** (a walk that keeps its list or tree, `push_all.c`, the pinned
  `leak` of `own_list_loop_walk_keeps.c`; `internal/notes/s14.md`).
- **573** both spellings of the sequence type: `cerastes_seq(T)` and the C++ class `cerastes::seq<T>` (Part X).
- **574, 577** lemma functions and ghost locals are built, inside the attribute, with the fork work in this row
  (577 supersedes 572's "build with the first consumer"). The three termination limits and D5 go to M8.
- **575, 578** the lint admits the type name `Seq[Int]` and one fixed prelude block of eight functions, nothing
  else with a bracket. (Within that answer, after the cold read: the block's functions are total, as every prelude
  function is, and the bound checks are explicit rows: item 5.)
- **576** a predicate's value parameter and VeriFast's `?x` binders are not built (a getter instead; M8).
- **579** the ghost series is built on **today's pin**; cerastes pins the series' tip. The fork's unpushed
  upstream merge, its three suite mismatches and what it changes in cerastes stay M5b's. **No upstream merge in
  this row** (a recorded departure from `CLAUDE.md`'s session-start rule).

Record **0074 (Ghost sequences and ghost code)**, or the next free number, is filed by session 1 from §2 before
code (invariant 6); from then on the record wins over this plan.

**Size:** this plan is about 48 KB against the 40 KB budget, because §2 carries the rule text of a record with
three subjects (question 444: "the plan carries it"); the owner approved the plan in this form, and the alternative
that was on offer (§2 as a separate planning file) was not taken up. The start-up reading is held at the 120 KB
target by leaving the lowering's record items and the cold reads to the briefings (§0).

## 0. Start (session 1)

- **The owner's commands:** merge the planning (`git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only
  m4.5f5`), then `git -C /home/mborland/Documents/cerastes/cerastes worktree add .claude/worktrees/m4.5f3 -b m4.5f3
  main`, then `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3 && claude --agent orchestrator
  --model opus --effort xhigh`, first message `M4.5f3, session 1, from Step 0
  (.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md)`. Later sessions: the same worktree, `M4.5f3, session <n>,
  from Part <X>` as the handoff says.
- **Worktree** `.claude/worktrees/m4.5f3`, branch `m4.5f3`; no submodules and no build yet (Step 0). Session
  directory `build/m4.5f3/s<n>`.
- **The fork.** The clone `~/Documents/compiler` stays on the owner's branch `219`, untouched. The series lives on
  a new branch `cerastes-ghost` from the pin `f0ed5525af`, in a worktree of the clone at
  `.claude/worktrees/m4.5f3-fork` (beside this worktree, outside every `build/`). cerastes is built against it
  only in a second cerastes worktree, `.claude/worktrees/m4.5f3-edg`, with its own `build/` (`CERASTES_EDG_SRC`
  rewrites `build/env.sh`, which would stop every other lane). The suites run on the box
  (`internal/notes/side-sessions.md` lines 59 to 125: the recipe, the known differences; within the box's job
  cap; never beside a box full check). Never rebase or force-push; the owner pushes. Both extra worktrees are
  removed at the row's close.
- **Read at start (about 120 KB, measured; later sessions read record 0074 in place of the records below):**
  this plan; `internal/handoff.md`; record 0062 items 3 and 4; record 0069 items 8 to 11; record 0070 items 7 to
  12; record 0067 items 1 and 17; `backend.md` sections 1, 2 and 7; `spike-seq.md`; `syntax.md`. Record 0062
  items 6 to 8 go to the il-analyst's briefing; both cold reads to the auditor's; `edg.md`, `cold-read-2.md` and
  the side-session lines to the fork lane's; the rest to the agents that need it.
- **Tests** on this workstation; the full check the fastest way (handoff §4; after Commit 4 the box lane needs
  the fork's bundle as its `fork-local` until the owner pushes). **Builds:** `flock build/m4.5f3/build.lock cmake
  --build build/cmake`.
- **Machine limit (handoff §4): 12 concurrent verifier runs in all.** Shares: test-mutator 5, il-analyst 3, the
  second il-analyst 1, edg-backend 1, lint-owner 1, edg-fork 1; the auditor 4, only while no `run_tests.py` or
  `viper_mutate.py` run is active; batches through `xargs -P` or `--jobs` only.
- **Advisor checkpoints:** before record 0074 is filed; before Commits 1, 2, 4, 5, 6 and 9; before each close.
  **Audits early.** **A part not started by hour 10 opens the next session.**

## 1. Scope, with each form's consumer

**The consumers:** **(R)** `tutorial_solutions/reverse.c` and **(S)** `tutorial_solutions/sum_full.c` (VeriFast at
`0fb63506`; in full in `ports.md`), written over `nodes(n)`, `stack(s)`, the getters `node_values(n)` and
`stack_values(s)`, the `pure` functions `seq_reverse` and `seq_sum`; **(M46)** M4.6's content contracts, a later
session's stated input: sequences of `char`, a `pure` function from a range to a sequence; **(O)** the owner's
answers 573, 574 and 577; **(T)** the tutorial chapter (record 0049 item 4).

| Form built | Consumer |
|---|---|
| The type `cerastes_seq(T)`, T an integer type, as a `pure` function's parameter or result, a lemma's parameter, a ghost local | R, S, M46, O |
| `cerastes_seq_empty`, `_of`, `_len`, `_at`, `_concat`, `_take`, `_drop`, `==`, `!=`, with their rows | R, S (`_take`: M46's prefix, the class's `first`) |
| Sequence expressions in `pure` bodies and contracts, `requires`, `ensures`, loop invariants, `check`s; as arguments of applications, getter applications and entry values among them | R, S |
| Recursive sequence-valued `pure` functions; `cerastes_seq_len(s)` as their measure; a `pure` function from a range to a sequence | R, S; M46 |
| Sequence-valued getters; a sequence length or equality in a predicate's value clause; `cerastes_old_value` of a sequence-valued getter application | R, S |
| `cerastes_seq_len(g(p))` as a loop's or a function's measure | R's loop, S's `nodes_get_sum` |
| Two instances of one user predicate in a loop invariant that may both be null | R's loop (`nodes(n) && nodes(m)`) |
| The fork series (a declaration or statement inside a registered attribute, spec-only) and the pin at its tip | O (577, 579) |
| Ghost locals and ghost assignments; lemma functions and lemma calls; a getter application in a `check` and in ghost code | O (574, 577); T |
| The C++ class `cerastes::seq<T>`, read in C++ mode | O (573) |
| The map row for a measured instance that is not held at a recursive call | 570 |
| The pages, a tutorial chapter, the two ports as tests | invariant 8; record 0049 item 4 |

**Not built: each rejected at its C line, pinned, with this home** (or pinned as it behaves, where it says so):
- **S14:** a loop that walks a list or tree and keeps it (stays `leak`, pinned); `push_all.c`. **M4.6:** strings.
  **M5b:** the fork's upstream merge and everything it changes.
- **M8:** a predicate's value parameter, second pointer, binders (576); a sequence whose elements are not integers;
  a sequence anywhere but item 1's places (a member, a global, an ordinary local, parameter or result, behind a
  pointer or a cast, in code); `_at`, `_take`, `_drop` in a value clause; the direct form with a sequence; sets
  and multisets; ghost code beyond item 13's three shapes and items 15 and 16 (a ghost global, type, field,
  parameter, `pure` function or predicate; a ghost `if`, loop or block; mutual recursion among lemmas; anything
  ghost in a template); a getter, a sequence or a lemma over a node predicate cerastes writes (record 0073);
  array values as sequences; two null instances at a call or in a contract; every class use but
  `cerastes::seq<T>` (M7).
- **Listed limits, pinned as they behave, M8:** the three termination limits of record 0073 and D5; a concrete
  fact about a recursive `pure` function needs written steps (`pure_check_unfold_limit.c` stays).
- **Inside the row:** a form a later part builds is refused until its part lands, with a message naming the part.

**Flips (pre-approved; any other `expect:` line that would change is a stop).** (F1, Commit R) every message,
comment and page sentence that names M4.5f3 names its real home (`backend.md` section 3: 26 lines of `src/`, 5 of
`doc/`, 19 test comments; `internal/notes/m8.md:414`; string-only, proved by `rejections.py --base` and
`internal/pending/m4.5f5/s4/tools/rejtexts.py`). (F2, Part M) the map of every function or loop with an instance
measure gains one row, its `.vpr` unchanged; the lint's committed maps under `scripts/testdata/` are regenerated.
(F3, Commit 2) `tests/memory/negative/pred_loop_pair_two_nulls.c` (item 10's pinned false alarm) is retired and
replaced by new tests; `pred_loop_pair.c`, `pred_loop_pair_alias.c`, `pred_loop_pair_back_edge.c` and
`pred_loop_back_edge_two_chunks_dropped.c` change their Viper (the counted row) and keep their outcomes;
`memory.adoc:2720-2722` follows. (F4, Commit 4) the pin move changes no Viper, verdict, golden file or `expect:`
line: the series only adds parsing that nothing used. **No other existing program's Viper changes:** the prelude
is printed only for a program that uses a sequence; ghost code is new statements and methods.

## 2. Record 0074: rule text (revised only by the tables below and the audits)

**Sequences (the C spelling, read in C and in C++)**

1. **The type.** `cerastes_seq(T)` (`<cerastes.h>`) is the type of finite sequences of values of the integer type
   `T` (character types included). It is a pointer to a function type that returns `T` and takes a pointer to the
   header's `struct cerastes_seq_tag_`: distinct per `T` in both languages, complete and scalar to every compiler,
   never called. The back end reads that shape as a sequence type only when the tag is the header's own; any other
   function-pointer type stays refused. No sequence expression is ever evaluated by a compiled program
   (annotations are erased, `pure` functions are never called, ghost code is inside the attribute), which is why
   `==` on it may mean equality of sequences.
2. **The operations** (macros over functions declared and never defined, read by their shape as `cerastes_old`
   is): `cerastes_seq_empty(T)`; `cerastes_seq_of(T, e_1, …, e_n)`, n at least 1; `cerastes_seq_len(s)`;
   `cerastes_seq_at(s, i)`, of type `T`, never an lvalue to the reader; `cerastes_seq_concat(s, t)`,
   `cerastes_seq_take(s, n)` (the first `n`), `cerastes_seq_drop(s, n)` (all but the first `n`); `s == t`,
   `s != t`; `c ? s : t`. **The reader types every operand itself** (the header passes them through `...`, so
   EDG checks none): both operands of `_concat`, both arms of `?:` and both sides of `==` are of one
   `cerastes_seq(T)`; `i` and `n` are integers; each `e_k` is an integer converted to `T` with a `conversion`
   row. `check.cpp` checks the element type at every sequence node. Every other operator, conversion or use of a
   sequence is refused (tag `sequence`).
3. **Where a sequence expression may stand:** the body and contract of a `pure` function, a getter's
   `cerastes_unfolding(P, E)`, a function's `requires` and `ensures`, a loop invariant, a `check`, a `decreases`
   (as `cerastes_seq_len(E)`), ghost code. In a predicate's value clause only `cerastes_seq_len(g(p->m))` against
   an integer and `==`/`!=` of sequence expressions without `_at`, `_take`, `_drop` (a clause holds no operation
   with an obligation: 0070 item 1). In code it is refused (`spec_call_in_code`).
4. **Element range.** Every sequence of type `cerastes_seq(T)` holds only values of `T`: `_of` checks each
   element; the other operations keep it; a sequence parameter carries it as an implied `requires` and a sequence
   result as an implied `ensures`, proved with the body (a getter's from its predicate's cell facts). In Viper it
   is the prelude function `sq_in(s, lo, hi)`. Where a contract's well-formedness is checked (`__wf`), a
   sequence-valued application carries its element range exactly as an integer-valued one carries its type's
   range today (0062 item 8's fact (i), for `pure` functions and getters alike; a getter's written `ensures` is
   not known there, `syntax.md` §4), on the same argument: the definition check proves it wherever the
   application is defined. Without it `seq_sum(node_values(n))` in an `ensures` would be a false alarm. Nothing
   else is assumed.
5. **Rows.** `cerastes_seq_at(s, i)`: `0 <= i && i < len(s)`; `_take` and `_drop`: `0 <= n && n <= len(s)`; each
   an explicit row before the operation, at its C position, category `out-of-bounds`, with its own text. The
   prelude functions are **total** (`sq_at` yields 0 out of range; `sq_take` and `sq_drop` clamp as Viper does),
   so the rows are the only check and Silicon's own never fires, as for `c_div`.
6. **The length is the mathematical length.** `cerastes_seq_len(s)` (C type `size_t`) carries no range fact. As
   an operand of a comparison, as a measure and as the bound of item 5's rows it is exact. In any other position
   (arithmetic, a `return`, an argument, a conversion, an initializer) it first gets a `conversion` row, "the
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
9. **Loops and measures** (amends 0070 items 10 and 12, 0013 item 1). A loop invariant may hold sequence
   conjuncts beside its instances. `cerastes_seq_len(g(v))`, `g` a sequence-valued getter over an instance of the
   invariant (a loop) or of the `requires` (a function), is a measure component where a getter application is one.
10. **Two instances of one user predicate in a loop invariant** (amends 0070 items 4 and 10). Between `P(a)` and
    `P(b)` of one nullable predicate the pair row becomes `a != b || a == null`, and the later instance's held
    row counts the earlier one when they are equal (`perm(P(b)) >= 2 * write` then), at the loop's entry and back
    edge; **no fold is inserted** (a user predicate's null instance is held and leak-checked like any other: 0070
    item 7). At a call and in a contract the strict row stays (M8).
11. **VIR and Viper.** `vir::Type::Kind::Seq` with its element type (`Type::operator==` compares elements);
    `LType::SeqInt`, printed `Seq[Int]`; `Expr` kinds for the operations and for sequence equality. Every site of
    `backend.md` section 7 (T1 to T5, E1 to E4, S1 to S3) gets an explicit branch or an internal error before any
    sequence can reach it. **The prelude**, printed once, only in a program that uses a sequence, always the same
    text, each function total with its empty `decreases` line: `sq_empty`, `sq_one`, `sq_len`, `sq_at`, `sq_cat`,
    `sq_take`, `sq_drop`, `sq_in`. Everywhere else a sequence is the type name `Seq[Int]` in a declaration and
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

**Ghost code (questions 574, 577, 579)**

13. **The attribute.** `[[cerastes::ghost(G)]];` stands (a) at file scope, `G` one function definition, a
    **lemma**: the macro `CERASTES_LEMMA(G)`, which carries the `;` (a `;` left at file scope is a pedantic error
    to a C compiler); (b) as a statement directly in a block of a function's body, where `fold` stands, loops
    included, never as the unbraced body of an `if`, `else` or loop (another compiler would see an empty body):
    `CERASTES_GHOST(G);`, `G` a declaration of one variable with an initializer (a **ghost local**), an
    assignment `x = e` to a ghost local, or a call of a lemma. Both macros are nothing to another compiler. Any
    other `G` or place is refused (by EDG under item 14, else tag `ghost`).
14. **The fork series** (branch `cerastes-ghost` from `f0ed5525af`; small commits, each failing on its parent and
    passing on itself, with tests in C23 and C++20 under a test attribute; no `cerastes` string in EDG; merged
    into the fork's `cerastes` when done; documented in `internal/upstream/attribute-registration.md`). A
    registered attribute may declare that its argument is a declaration or a statement. The front end then
    (i) accepts as the argument **only** a simple declaration of variables, an expression, or a function
    definition; anything else (`using`, a typedef or alias, a type definition, `static_assert`, a namespace, a
    linkage specification, `asm`) is an error; (ii) parses it once, in the scope where the attribute stands: an
    attribute-declaration at file or namespace scope (C23's and C++'s) and a null statement in a block, and
    nowhere else; (iii) records what it declares as the ordinary function, variable or statement it is, marked
    **spec-only** with the attribute's namespace and name, at the tokens' own positions; (iv) makes **any use of
    a spec-only entity's name** outside spec-only code and registered attributes' arguments an error, in every
    context, unevaluated and constant ones included (R7's "in name lookup"); (v) rejects it inside a template and
    at member scope; (vi) leaves spec-only entities out of EDG's own code generators. The implementer's list
    (kept tokens, the terminator, error recovery, redeclarations, the C23 file-scope change, the IL
    representation): `cold-read-2.md`, should-fix 3 (a) to (j), binding.
15. **A ghost local** has an integer type or a sequence type, no qualifier or storage class, no array type; it
    lives to the end of its block and, by item 14 (iv), no code can name it. Its initializer and an assigned
    value are annotation expressions with their rows at the statement's line. A ghost statement writes a ghost
    local and nothing else. In a loop a ghost assignment is a write of that loop, like a local's. In Viper: a
    local and an assignment.
16. **A lemma** returns `void`, has its body in the verified file, is an ordinary named function with no other
    declaration of its name (no overload, operator, template, member or variadic function), and takes integers,
    pointers and sequences. Its contract is an ordinary function's, with a `decreases` when it calls itself. Its
    body is all ghost: `if`/`else`, blocks, declarations of locals with an initializer (integers, pointers,
    sequences; never assigned again), `CERASTES_FOLD`, `CERASTES_UNFOLD`, `CERASTES_CHECK`, plain calls of itself
    and of lemmas defined before it, `return;`; every expression in it is read as an annotation expression.
    Refused in it: a write to memory, a parameter or a local; a call of anything but a lemma; a loop, `goto`,
    `switch`. **The call** in an ordinary function is `CERASTES_GHOST(f(a_1, …, a_m));` and nothing else (not in
    a contract, an invariant or a `check`): each argument an annotation expression of the parameter's type, a
    pointer argument a pointer variable (0069 item 4's rule). A loop that holds a lemma call whose contract holds
    an instance is a predicate loop (0070 item 11).
17. **A getter application in a `check` and in ghost code** (lifts `m8.md`'s entry): it may stand in a `check`,
    a ghost initializer or assignment, a lemma's body and a lemma call's argument, over an instance held at that
    point, with the held row at the statement's line.
18. **Encoding, and why erasing ghost code is sound.** A lemma is a Viper method with its body, verified like a
    function's (contract well-formedness, the leak rows at its end); its call is a method call with the
    precondition rows at the ghost statement's line. The program another compiler builds is the program without
    every ghost attribute. The two agree on every run because (i) no code can name a spec-only entity (item 14
    (iv)), so no ghost declaration changes what code means, and ghost code writes only ghost locals; (ii) a lemma
    writes no memory, returns nothing and calls only lemmas; (iii) ghost code terminates: ghost expressions are
    total under their rows, a lemma calls only itself (with a measure, else `missing_decreases`) and earlier
    lemmas, and no lemma's method prints `decreases _`; (iv) a lemma cannot drop or forge what it handles: its
    `ensures` is proved from its body and the leak rows hold at its end. The back end also sweeps the IL: every
    spec-only entity and statement is one its readers accepted, else `ghost`.

**The lint, the map row**

19. **The lint** (record 0067; questions 575 and 578). The token list gains `Seq`, `|`, `++` and `..`; the
    bracket gate gains exactly two shapes: the type `Seq[Int]` in a declaration, and the prelude block, compared
    with its fixed text. `sq_*` is a prelude family; `pf_`, `pg_` and `hva_` rules take `Seq[Int]`; a lemma's
    method and call, a ghost local and its assignment are an ordinary method's, call's, local's and assignment's.
    Every new rule is positive identification with its mutation battery; no lint change ends a session unread.
20. **The measure's instance at a recursive call** (question 570; `internal/notes/m4.5f.md`, "An unmapped Silicon
    error"). The `decreases` line of a method, and of a loop, with an instance measure gains a second row for
    Silicon's permission failure on the measured instance (its exact id and reason: P91 (c)), reported as
    `termination` at the measure's C position (the function's first line when the measure is implied): "at a
    recursive call the list or tree this measure counts is open, or is not the one passed on, so the call cannot
    be shown to descend". The registries: `cold-read.md` note 8. The `.vpr` text does not change.
21. **Categories:** none new (`out-of-bounds`, `conversion`, `termination` gain texts). **Tags:** `sequence`,
    `ghost` (each with its `diagnostics.def` line and a rejected test). **Facts:** P91, P92, S60, FP.

**P91 (edg-backend, Step 0; `--il_display` and the native compilers).**

| Probe | Outcome → what is built |
|---|---|
| (a) `syntax.md`'s header (`cand_b.h`, `size_t` as `__typeof__(sizeof 0)`), each macro in a `pure` body, a contract, an invariant, a `check`, in C23 and C++20: the IL shape of the type and of each operation | each positively identifiable in both modes → items 1 and 2; a shape EDG folds away → that function gets a distinguishing parameter; none → stop |
| (b) the same file, with `CERASTES_LEMMA` and `CERASTES_GHOST` (`syntax.md`'s `ghost_final.c`), through gcc and clang, both modes, `-Wall -Wextra -Wpedantic -Werror -U__CERASTES__`, linked with a `main`; a mistyped operand | silent, and the mistyped operand refused natively too where a macro can make it so → as written; a diagnostic on correct code → the header changes until silent; none → stop |
| (c) `internal/pending/m4.5f5/s4/probes/P3_both_swapped.c`, and a loop with an instance measure made to fail the same way: Silicon's raw id, reason, position | one id and reason at the `decreases` line → item 20; anything else → stop |

**FP (edg-fork, session 1, 5 hours): how the fork parses `G`, and where spec-only lives in the IL.**

| Approach | Outcome → what is built |
|---|---|
| the argument's tokens are kept (the token cache, not strings) and scanned once as an ordinary declaration or statement when the attribute is applied | a lemma definition with its own contract attributes at file scope and a local in a block parse in C23 and C++20, positions are the tokens' own, a `sizeof` of a ghost name in code is an error → item 14 that way |
| parsed in place from the attribute's argument hook (the condition-declaration entry point; the statement parser) | the same three results → item 14 that way |
| spec-only as the registered attribute kept on the entity or statement (no IL layout change) | suffices for item 14 (iii) and (iv) → so; else a new IL bit, printed only when set, with `il_display` and the IL documentation |
| no parsing approach in the time box | stop and ask (on offer: ghost code moves to a row of its own after this one, the pin stays) |

**P92 (the second il-analyst, before Part X): the IL of `cerastes::seq<int>`** from a scratch header in C++20:
construction, copies, each member and operator, both conversions, mixed spellings, a ghost local and a lemma
parameter of the class type, and `f(NULL)`, `f(nullptr)`, `f(0)`, `f({})`, `f({1, 2})`, `s == nullptr`. **Table:**
every use is a constructor call, a member call, an operator call or a trivial copy that names its routine, and no
null constant converts → item 12, the table listing the shapes; a temporary or reference the reader cannot tie to
a sequence → that member becomes a free function and the page says so; no positive identification → stop and ask.

**S60 (the second il-analyst, Step 0; Silicon in emitted form, `--exhaleMode=2`; fixtures for
`tests/viper-smoke/memory/s60_*.vpr` with twins, committed by the test-mutator; `spike-seq.md` has the starting
files).**

| Spike | Outcome → what is built |
|---|---|
| (a) the total prelude with `sq_in` as the implied `requires` and `ensures` of the getter, `seq_reverse`, `seq_sum`, the range function, in `reverse.c`'s loop, and in a `__wf` method of the emitted shape for `r == seq_sum(node_values(n))` and `stack_values(s) == seq_reverse(<the entry value>)` with the element range as fact (i) | all verify, the loop within twice 4 s → items 4, 5, 11; slower or unproved → `sq_in` only on results, an element read gets a row instead of a fact, recorded; still not, or fact (i)'s argument does not hold for a sequence-valued getter (the il-analyst's reading of `wf_application_facts`, checked by Audit A) → stop and ask |
| (b) `sum_full.c` whole in emitted form: the length clause in the predicate, `seq_sum` written **total** (its length guard inside, no `requires`: a getter's facts are not known in a contract's well-formedness, probed at planning, `syntax.md`'s `wf_probe.c`), its `long long` bounds under item 6, `main` with its steps | verifies → the port so; a content clause of `stack_push`, `stack_pop` or `nodes_get_sum` that no form supports → stop and ask (those clauses are what the port is for); any other clause → the port's "Left out" line with a pin |
| (c) item 10 on R's real shape: the user's `fold nodes(m)` with `m` null, the counted row, an `ensures` without `nodes`, the end leak rows; twins: `assert false` after the entry rows, `a == b` not null, one instance held where two are named | R's shape verifies and each twin fails at a mapped row → item 10; not → the port's loop is rewritten to hold one instance, item 10 not built, the pin stays |
| (d) items 15 to 18: a recursive lemma over sequences and one over a predicate (`unfold`, a local, the call, `fold`) as methods; a call per loop iteration; a ghost local assigned in a loop; a lemma with `ensures false` that calls itself with no decrease | the last fails termination, the rest verify → as written; the termination twin verifies → stop |
| (e) an `hva_` function and an `old(...)` at a loop label, of type `Seq[Int]`, in a `__wf` method and a loop invariant | accepted → items 8 and 11; refused → stop |

## 3. Session 1: Step 0, Commit R, Part A; the fork lane starts

Hours: Step 0 with P91 and S60 to 4; record 0074 filed by 4.5; Commits R and 1a by 6; Part A to its audits by 9.
**If Commit 1 is not cut by hour 10, session 2 opens with it.**

**Step 0.** edg-backend: the submodules with `--reference`, `scripts/bootstrap.sh`; the baseline into
`build/m4.5f3/s1/base` (`scripts/regen_vpr.py`, the VIR self-test, `scripts/rejections.py`); P91. The second
il-analyst: S60. test-mutator: the Flips' lists by rule (a pin the lists miss is a stop); Part A's tests
pre-registered. lint-owner: every lint case that asserts a rule item 19 changes. The orchestrator files record 0074
when P91 and S60 are in (advisor first).

**The fork lane (edg-fork: an edg-backend instance that owns the fork worktree, its tests, the box, the worktree
`m4.5f3-edg` and `internal/upstream/attribute-registration.md`; no file of this worktree's `src/`).** Session 1:
FP. Session 2: item 14's commits with their tests and the suites on the box (on `cerastes-ghost`: no difference
beyond the pin's own), then cerastes's regeneration, rejections and walker goldens against the series in
`m4.5f3-edg` (F4: no difference), then the merge of `cerastes-ghost` into the fork's `cerastes` (the pin guard,
`scripts/edg_tree.py`, wants the pin to be an ancestor of that branch; upstream rewrote the same files: 3 hours,
suites with no difference beyond that tip's known ones; not done in the time box → stop and ask). **Audit F**
(90 minutes, before Part E): item 14 (i) to (vi), each attacked with a program (a shape outside the three; a ghost
name reached from code through `sizeof`, `_Generic`, an array bound, a `case`, a default argument, a macro,
overload resolution; a template; a member); nothing but a declaration-argument attribute is parsed this way.

**Commit R (F1; string-only).** Each owner rewords its own files; proof as F1 says; the auditor reads the diff
with Audit A1.

**Part A: sequences without predicates (items 1 to 7, 11, 19).**
- **A1, loud plumbing, behaviour-neutral** (il-analyst, the one holder of `lower.cpp`; edg-backend the reader's
  side): the type kind, `LType::SeqInt`, the `Expr` kinds, item 11's branch or internal error at every site of
  `backend.md` section 7. Proof: byte-identical regeneration, the self-test and the rejection corpus unchanged.
  **Audit A1** (45 minutes: the sites against a fresh grep for default arms). **Commit 1a. Split point.**
- A2 (edg-backend): `<cerastes.h>`; the type's recognition; item 2's operand typing; items 3, 6 and 7 in the
  reader; the name lists and checks of `cold-read.md` S3. The refusal of a sequence is lifted last.
- A3 (il-analyst): the prelude, items 4 to 6 in the lowering, `pf_` and `hva_` with `Seq[Int]`, the emitter,
  `check.cpp`'s rules; each step with self-test cases.
- lint-owner: item 19's sequence rules, each with its mutation battery; the token corpus test before Commit 1.
- test-mutator: about 60 files (`tests/annotations/seq_*.c`, twins and pins in `negative/`): each operation with a
  twin failing its row at its line; mistyped operands; the length in each position of item 6; `seq_sum`,
  `seq_reverse` and the range function with a twin each; a sequence of `char`; one pin per refused form of §1
  that Part A owns; a harness self-test case compiling the header with `-Wpedantic`.
- **Proofs** (each part's, before its commit): `vprdiff` against the base (only the Flips' files change);
  `rejections.py --base`; the VIR self-test; both lint commands 0 refused; `run_tests.py --check-headers`;
  `scripts/format.sh --check`; `check_doc_examples.py` when a page or example changed; `viper_mutate.py` on the new
  must-fail tests.
- **Audit A** (one full round, 90 minutes; a fix gets a 30-minute re-read): nothing is assumed about a sequence
  (item 4 at every producer; vacuity probes); every place the encoder assumes or `internal`-asserts a type's range
  (grep `range_check(app`, "by type", the `cerastes:result` tag) against items 2 and 6; every partial operation
  has its row; a sequence cannot reach code, memory or an integer place. **Audit AL** (60 minutes, in parallel):
  hand-written Viper that passes item 19's rules while holding a bracket, an operator or a `Seq` use the encoder
  never writes. **Commit 1. Split point.**

**The full check and the close** (every session): `CERASTES_LONG=1 scripts/check.sh` once, after the last code
change; red: one targeted fix (a 30-minute re-read if it touches `src/`) and one more run; still red: the owner at
once. Cleanup on every machine (the box included) and documents: `.claude/agents/orchestrator.md`, "Closing the
session".

## 4. Session 2: Part B, Part P

**Part B: sequences over predicates (items 8 to 10).** edg-backend: `getter_body`, the value-clause reader,
`cerastes_old_value`, the loop and measure readers. il-analyst: `pg_` functions of type `Seq[Int]`, the entry-value
ghosts, the measure rows, item 10's rows (F3's file list first). test-mutator: about 50 files
(`tests/memory/pred_seq_*.c`), the first three being `stack_reverse`, `nodes_get_sum` and `stack_pop` whole,
run before the rest is written (a refusal or false alarm there is a finding for the same day): getters with and
without recursion; push, pop and peek contracts over entry values, each with a twin; loops that consume a list
under a sequence invariant; the length measure on a loop and a function with a twin that does not descend; item
10's two empty lists (verify), its twins of S60 (c), its pin at a call; F3. **Audit B** (90 minutes): the getter's
implied `ensures` against the predicate's cell facts; entry values against writes between entry and use; item 10
against Viper's own exhale in every null and equal case, its vacuity, the leak of a stray null instance.
**Commit 2. Split point.**

**Part P: the ports.** test-mutator: `tests/memory/verifast/reverse.c` and `sum_full.c` from `ports.md` and S60
(b), each with its Adaptation paragraph, "Left out" line and line map as `verifast/sum.c` has them, and about five
twins each. **Audit P** (30 minutes: each port's claims against VeriFast's original). **Commit 3. Split point.**

## 5. Session 3: Part E, Part G. Session 4: Part L, Part M

**If Audit F is not clean by hour 2 of session 3,** that session runs Part M, then Part D for what is built, and
Parts E, G and L follow in the next; the status entry says so.

**Part E: the pin (Commit 4).** edg-backend: `third_party/edg` to `cerastes-ghost`'s tip (contained in the fork's
`cerastes`; unpushed until the owner pushes: the handoff asks, `fork-local` serves meanwhile, the box lane gets a
bundle); the registration row `ghost`; **every spec-only entity and statement is refused** (`ghost`, the message
naming Parts G and L) with a pin. The orchestrator: record 0001's pin row and history, record 0007's amendment,
`internal/il-inventory.md`. Proof (F4): byte-identical regeneration, walker goldens unchanged, `rejections.py
--base` with `rejtexts.py`, the VIR self-test, the suites' reports. The handoff names the three CI profiles to
watch after the push. **Audit E** (30 minutes: nothing spec-only is encoded). **Commit 4. Split point.**

**Part G: ghost locals (items 13, 15, 17).** edg-backend: the spec-only declaration and expression statements;
the checks of `cold-read-2.md` should-fix 4 (the exemption and the annotation-mode scan for spec-only statements,
the side-effect scan, the positive sweep of item 18, the variable-use collection as a backstop behind item 14
(iv)); item 17. il-analyst: the local, the assignment, `writes_in` and the statement walkers of `backend.md`
section 7. test-mutator: about 40 files (`tests/annotations/ghost_*.c`, `tests/memory/ghost_*.c`): integer and
sequence ghost locals; a prefix sequence kept by a loop and named in its invariant; twins and one pin per refusal
of items 13 to 15 and §1; the raw attribute and the macro; the native check. **Audit G** (90 minutes): condition
(i) of item 18 attacked (a ghost value reaching code through an initializer, a condition, an argument, an address,
a macro, `sizeof`; a ghost statement with an effect on memory or a real local; a ghost name that shadows or is
shadowed; a real call, `++` or allocation inside `G`); a ghost assignment a loop's havoc misses.
**Commit 5. Split point.**

**Part L: lemmas (items 16 to 18).** edg-backend: the spec-only function as a lemma (its body rules, every
expression in annotation mode), the call in ghost statements and in lemma bodies, the calls in `edges_`,
`is_spec_routine` without the exemption in contracts. il-analyst: the VIR flag, the method, the call's rows,
`check_cycles`. lint-owner: a shape the lint refuses is a finding, not a rule to add unread. test-mutator: about
45 files (`tests/annotations/lemma_*.c`, `tests/memory/lemma_*.c`): an inductive fact over sequences used by a
prefix-form loop (and the twin without the call); a lemma over a predicate that relates two getters; a lemma
called in each iteration; `pure_check_unfold_steps.c`'s steps as a lemma; must-fails: a false `ensures`, a
recursion with no measure and with one that does not descend, a precondition failing at the call, a dropped
instance; one pin per refusal of item 16. **Audit L** (one full round, 90 minutes): item 18's conditions, each
attacked with a program (`false` proved by non-termination, by a missing body, from a header; memory changed
through an alias or a parameter; a call whose erasure changes a run); attribute traps A1 and A2 of `backend.md`
section 7. **Commit 6. Split point.**

**Part M: item 20.** edg-backend: `silicon_output.cpp`, `report.cpp`; il-analyst: the second row; lint-owner:
`KIND_IDS` and F2's maps; test-mutator: the harness's tables with their samples (`test_run_tests.py`),
`tests/annotations/negative/decreases_tree_swapped.c` from the reproducer, a viper-smoke pin. Proof: the
regeneration differs in maps only (F2). **Audit M** (30 minutes). **Commit 7. Split point.**

## 6. Session 5: Part D. Session 6 (7 by the overflow rule): Part X, the row's close

**Part D: Commit 8, the pages and the tutorial for everything built so far.** test-mutator: about 20 doc examples,
each derived from an existing test. The orchestrator (every example a test): `annotations.adoc` ("Ghost
sequences"; "Ghost code": the raw attribute and the macros side by side, what another compiler sees, the braces
rule); `memory.adoc` (sequence getters; two lists in one loop; F1's and F3's sentences); `error-messages.adoc`
(the new texts and tags); `verifying.adoc`; a tutorial chapter `tutorial/sequences.adoc`, "What a list holds",
after the trees chapter (the reversed stack; a written step; a ghost local; one lemma), and `nav.adoc`.
**Audit D** (30 minutes). **Split point.**

**Part X: the C++ class (item 12; Commit 9).** P92 first. edg-backend alone in `src/` (`<cerastes.h>` and the
reader; a change to `src/vir` or `src/viper` is a stop); `internal/il-inventory.md` gains P92's shapes.
test-mutator: about 35 `.cpp` files (`tests/annotations/seq_class_*.cpp`, `tests/memory/pred_seq_class_*.cpp`):
each member and operator with a twin at its row; `reverse.c`'s functions, a ghost local and a lemma parameter
with the class; a mixed-spelling file; pins for a user's own `seq`, a specialization, a null constant, any other
use of the class. Proof beside §3's: for ten C tests of Parts A and B a `.cpp` twin written with the class gives
the same verdicts and errors at the same lines, and the auditor reads the Viper of three pairs side by side. Its
page section (both spellings, operation for operation) lands with it. **Audit X** (60 minutes): positive
identification; each member's rows against item 12; no class IL read that P92 did not list. **Commit 9.**

**The row's close:** record 0074 accepted with its As built section; `plan.md`'s row to Done; `internal/notes/`
(`s14.md`, `m4.6.md`, `m8.md`, `m5.md`'s M5b block: the series is in the fork's `cerastes`, the pin is not its
tip) updated; both extra worktrees removed; the full check; the close. **Overflow:** a part not started by hour 10
opens the next session; Part X is the last part and the pre-agreed overflow into session 7.

## 7. Ensemble

The orchestrator (Opus at `xhigh`: record 0074, the pages, every commit, each briefing at spawn), the
soundness-auditor (Fable at `xhigh`, a fresh instance per round), and Sonnet agents with disjoint files:
- **edg-backend:** `src/backend`, `src/driver`, `include/cerastes.h`, `third_party/edg`'s pin, the build; P91;
  baselines, regenerations, `rejections.py`; `internal/encoding.md`, `internal/il-inventory.md`.
- **edg-fork** (an edg-backend instance): the fork worktree, its tests and suites, the box, the worktree
  `m4.5f3-edg`, `internal/upstream/attribute-registration.md`, `internal/edg_bugs/`; alive from session 1 until
  Audit F is clean and the series is merged into the fork's `cerastes`.
- **il-analyst:** `src/vir`, `src/viper` (one holder of `lower.cpp`); the self-test cases. **A second instance**
  with no file of `src/`: S60 and P92, under `build/`; its fixtures go to the test-mutator.
- **test-mutator:** `tests/` (viper-smoke included), the doc examples, the harness and its tables, pins, twins;
  `viper_mutate.py` runs.
- **lint-owner** (a test-mutator instance): `scripts/lint_viper.py`, `scripts/viper_tokens/`, their tests and
  testdata (the committed maps included).
Agents never call the advisor, write each report to `build/m4.5f3/s<n>/<role>-report-<k>.md` too, keep to their
share of the 12 verifier runs, are replaced from their state file at about 350k tokens, and stop every process and
container they start. Every reader and lint rule is briefed as positive identification.

## 8. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline (`regen_vpr.py`, VIR self-test, `rejections.py`) | Step 0; each session's start | recorded |
| P91's probes; S60's fixtures; P92's probes; FP's probe programs | Step 0; before Part X; session 1 | §2's tables |
| the fork: each commit's test on its parent and on itself; the two 64-bit suites on the box with the new tests' recordings | per commit; after the series, after each Audit F fix, after the merge into `cerastes` | fail then pass; no new difference |
| cerastes against the series in `m4.5f3-edg` (regeneration, rejections, walker goldens) | the fork lane's end; Part E | no difference |
| the proofs of §3 (Part A's list) | before each commit | as §3 says |
| the lint's tests (`test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py` with the token corpus) | before Commits 1, 2, 5, 6, 7 | pass |
| `scripts/test_run_tests.py` | before Commits 1 and 7, and whenever the harness changes | pass |
| new and changed tests through `run_tests.py`, once each, timed | at their part, on a build no queued fix replaces | as written (question 160) |
| `viper_mutate.py` on the new must-fail tests | each part's end, in a background lane with its own `--vpr-dir` | each new check row killed |
| an auditor's probes, on its audit worktree's build, in its time box and share | each audit | reported |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc` | each commit that changes a page | clean |
| `CERASTES_LONG=1 scripts/check.sh` | once per session, after its last code change | green |

No other run.

## 9. Questions and stop rules

Settled before the session: 570 to 579 (Context). A question goes to the advisor first; one that blocks a commit or
a part goes to the owner at once (the question dialog, a push notification first); the handoff's 15-minute rule
holds. **Stop and ask:** an outcome outside a table of §2; an `expect:` line outside the Flips, or a golden file,
that would change; an existing program's Viper or map that changes outside F2 and F3; a wrong program that
verifies and has no fix inside the item; a suite difference the series causes; a fork change beyond item 14; an
upstream merge; a change to `src/vir` or `src/viper` in Part X; a fixture or test over 120 s that no narrowing
brings down. A form the work turns up that is not in §1 is pinned at once with M8 as its home and listed as a
deviation.

## 10. Acceptance

Session 1: record 0074 filed; Commits R, 1a and 1 (or 1 opening session 2); FP reported; the full check green; the
cleanup reported per machine; the status entry (60 lines at most, the start-up reading measured, sessions used
against 6, likely 7) and the handoff (250 lines at most). Session 2: Commits 2 and 3; the series with clean
suites. Session 3: Commits 4 and 5. Session 4: Commits 6 and 7. Session 5: Commit 8. Session 6: Commit 9; record
0074 accepted; the row closed in `plan.md`; the notes written. An eighth session is a question to the owner the
moment it is foreseen.
