# 0065 — Pointer arithmetic and heap arrays (M4.5e2)

- **Status:** filed (Commit 1 of M4.5e2's first session, after advisor checkpoint 1); accepted for the items built
  at each session's close. **Session 1 (2026-12-02/03, commits `10c2f460`, `fbe80ecf` and `f9774f1b`): accepted for
  items 2 to 6 (pointer arithmetic, differences and orderings in code; Flips P; the updates) and for item 1's rows of
  those forms (their rejections and homes, as amended); item 25 needed no new lint shape for them and item 26 holds
  (no new category). Item 18 is amended (its argument restated, question 485) and stays filed: it is Part H1's.
  Every other item stays filed.** **Session 2 (2026-12-03, Part X's commit): accepted for item 11 as built (question
  343's explicit row, uniform; Flips X; its "As built" paragraph) and for item 25 as far as item 11 goes (no new
  lint shape was needed). Items 1, 7 to 10 and 14 were amended in that session (the edges of Part C, settled
  before its code; spike S52's facts) and stay filed: Part C was not built in session 2 and is session 3's.**
  **Session 3 (2026-12-03), before any code: items 1 and 8 to 10 amended again (the offset's VIR shape and the
  encoder half's seven open edges, questions 508 to 513, settled with the advisor; each edge fail closed) and item
  11 amended (the owner's answer to question 499: the leaves of a by-value structure, "Flips X2", after Part C's
  commit). The owner's answer to question 501 (the four staging pins of session 1 are retired with Part C) is in
  item 7.** **Session 4 (2026-12-04, Commit 1): accepted for items 7 to 10 as built (Part C; their "As built"
  paragraphs; item 10 with the owner's option (3) for audit round C-f's F1, the cast form pinned and listed in M8)
  and for item 25 as far as Part C goes (question 532's three lint patch pairs, the owner's "Admit", read by audit
  A1L).**
  **Session 4, Commit 2: accepted for item 11's Flips X2 as built (its "As built (session 4, Commit 2)" paragraph;
  audit A2). Commit 5: accepted for item 13 as narrowed (D2: no rule built; the counter form needs none) and for item
  14's `cerastes_old(a[k])` under a binder in a loop invariant as decided and amended (D3; audits A4 and A4r); the
  rest of items 13 and 14 stays rejected with M8 as its home (item 1's amendment).**
  **Session 5 (2026-12-05), the row's close: accepted for items 16 to 19 as narrowed by item 1's amendment (Part H1:
  `(T *)malloc(n * sizeof(T))` for the eight standard integer types, `free` of the whole block, loops over it, in one
  function; the "Decided before the code (session 5 ...)" paragraph and its two "As built (session 5 ...)" paragraphs;
  audit round H1 and its re-read H1r) and for item 25 as far as H1 goes (the lint-owner lane's exact admissions). Item
  18 is accepted as re-argued for n slots (the `len == 1` owner rows). Question 453 is moot (`calloc` is M8); question
  454 was decided by spike S53 (per type). **Every item not accepted above is rejected with its home in item 1's table
  and amendment (M8 unless the table names M4.5f1, M4.6 or M4.8); its text stays as the design for that home. The row
  M4.5e2 is closed.**
  **S11 (2026-12-21/22): item 19 amended and accepted as built (19a, the cell place of a pointer local of an
  array-allocated type; 19b, the null test on the other root; 19c, the third residual closed by an argument).**
  Written on 2026-12-02 by the orchestrator of M4.5e2's first execution session, before any code
  (invariant 6), from the rule text in section 7 of the approved plan
  `.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md` (the owner, question 444: "Plan carries it"). It is
  revised by probe P86 and spike S51 before the first `src/` change is briefed, and becomes "accepted for the items
  built" at each session's close. **From its filing this record is the rule text: where it and the plan's section
  7 differ, this record wins.**
- **Sessions:** one plan for every session of the row M4.5e2, five expected, six to seven likely (the owner,
  question 446: "One row, consecutive"). Session 1: Step 0, Parts A and B. Session 2: Step 0 with spike S52, Part
  X (Part C moved to session 3 by the plan's split rule). The plan's section 9 has the order.
- **The owner's answers at the planning** (2026-12-02, question dialogs; `internal/handoff.md` §8):
  444 "Plan carries it"; 445 "Keep the lint-owner"; 446 "One row, consecutive"; **447** (question 229) "Keep
  `permission`" for a plain `*p` one past the end, while `*(p + i)` and `p[i]` get `out-of-bounds` (item 3);
  **448** (question 343) "Uniform, narrow fallback" (item 11); **449** "All four now" (`realloc`, `free_sized`,
  `aligned_alloc`, `free_aligned_sized`: items 23 and 24); **466** "All four as planned" (item 1's deferrals);
  **467** (question 237) "Pre-approve, narrow fallback" (item 12). Standing: 236 (an atom on one element: item 9),
  260 (`cerastes_old` in loop invariants: item 14), 354 (the `calloc` cap: item 16), 427 (no seam), 420 (c) ("M8
  unless needed"), 443 (b).
- **The planner's defaults 450 to 465, and the owner's inline answers of 2026-12-02** (committed as written in
  `b9a35f5c`): **450** "Follow recommendation" (item 7: an ordering in an annotation is a statement); **451**
  "Decide in M4.5f1" (the alternative: pointer arithmetic, differences and ordering in a `pure` body stay rejected,
  and their home is M4.5f1, not M8: item 1); **452** no answer, stands (item 9); **453** "I want calloc to be able to
  represent more than 24 values so if the alternative is that path than take it." (**open**: both the default and
  the alternative lift the cap of 24 for counted views and array members above it, so the condition does not
  choose between them; re-asked in full, item 16); **454** the owner points to Eilers, Schwerhoff and Müller (2024)
  and asks for the most efficient encoding "even if it requires us to go back and rework" (**open**: re-asked in
  full, items 17 and 19); **455** "Keep" (item 18); **456** "Keep as is" (item 22); **457** "Concur" (item 16);
  **458** "Keep for now, but we should address this later" (item 2, S51 (b)); **459** "Keep as is" (item 23);
  **460** "We need to discuss this further as I'm not sure what you are asking or presenting here." (**open**:
  re-asked in full with S51 (c)'s facts, item 13); **461** "Keep"; **462** "If we are able to do sorting by the end
  of this milestone I would like to pull it here rather than in M4.8." (the sorting ports of VeriFast's
  `mergesort_and_binarysearch.c` and `quicksort.c` join the row's close if what they need is built by then);
  **463** "Concur" (item 24); **464** "Ok"; **465** "Ok". The owner also asked that questions be written out in
  full with their options.
- **Facts:** P86 and S51 (session 1), S52 (the session that starts Part C), S53 (before H1), S54 (before H4);
  `internal/il-inventory.md`, chapter "M4.5e2"; the tables at the end of this record.
- **Amends** (each with a dated amendment line in the amended record when its part lands): 0028 (items 2, 3, 6,
  11), 0032 (item 7), 0037 (item 12), 0038 (item 3), 0039 (items 3, 5), 0047 (items 1, 2, 4, 6, 7, 10, 11), 0050
  (items 3, 6), 0052 (item 3), 0054, 0059 (items 1, 4, 10), 0060 (items 1, 3, 11, 13), 0061 (items 3, 12), 0063
  (items 1, 9), 0064 (items 7, 15).

## Context

cerastes rejects every `p + i`, `p - q`, ordering comparison of pointers, `p++` and `p += i`, and allocates only one
object per `malloc`. M4.6 (strings) cannot start without pointer arithmetic in code and in contracts, and M4's goal
("every C23 construct that VeriFast verifies in C") includes `malloc(n * sizeof(T))`. Record 0028 decided the core
semantics in M4.5a (items 2, 3 and 6: `p + i` is `loc(block_of(p), offset_of(p) + i)` after a null, liveness and
bounds check; ordering and difference need one block; a heap block's token and `free`) and pinned them with
hand-written fixtures. This record builds them and decides what 0028 left open: how the forms are spelled in VIR
and in messages, what they mean in annotations, how a pointer that moves is specified in a loop, global
initializers with an offset, heap blocks of n slots, `free` of one, `calloc`'s zeros, `realloc`, the sized and
aligned frees, and counted ownership. Before it (the tree at `d3438ec6`): `a[i]`, `&a[i]` and `p[i]` are VIR
`ElemAddr` nodes; VIR has no pointer add or difference; a heap block has exactly one slot. Nothing unsound is
known; every form this record builds is rejected with a diagnostic, except question 343's internal error (exit
3), question 237's false alarm, and `p++`/`p += i`, whose rejections name no session.

## Decision

**1. Scope.** In: the parts of the plan's section 1 table (A, B, X, C, D, E, H1 to H4). Rejected, each with a diagnostic naming its home and a pin:

| Construct | Home |
|---|---|
| two range atoms, or a range atom and a cell atom, on one parameter (so `owns(a[i]) && owns(a[j])`, `owns_range(p, k) && owns_range(p + k, n - k)`) | M4.8 (record 0060 item 1) |
| an element atom or a range whose base is the result, a global, a member or a loaded pointer; an atom on a member of an element (`owns(p[i].x)`); a base offset that reads memory | M8, theme (c), the rest |
| pointer arithmetic, a pointer difference or an ordering comparison inside a `pure` function's body, or in a function a quantifier names other than as the read's index (such a function is a `pure` function); the same forms in a `pure` function's own `requires` or `ensures` (they become the precondition and postcondition of the one Viper function, so question 451's reason covers them: question 493, session 2) | **M4.5f1** (the owner, 2026-12-02, question 451: "Decide in M4.5f1") |
| in a contract, `p ± i` or `&p[e]` as a value over a base that is not a pointer parameter (a global or `static` array, an array member, a row, the result: `g + 1`, `&s.a[1]`, `result + 1`; question 491); a range or an element atom based below its pointer (`owns_range(p - k, n)`, `owns(*(p - i))`, `reads(*(p - i))`; question 494); `live` of an element or of an offset pointer (`live(p + i)`, `live(&p[i])`, `live(p[i])`; question 496); a row-pointer parameter at an offset as the base of an atom or as a contract value (the row-pointer row below applies before the atom is read: question 492); a read at an offset over a base that is not a pointer parameter (`*(g + 1)` in a contract, though `g[1]` is accepted: question 502) | M8, theme (c), the rest (session 2, 2026-12-03) |
| a member read through pointer arithmetic in a contract (`(p + i)->x`; write `p[i].x`: item 7) | M8, theme (c), the rest (session 3, 2026-12-04) |
| an array or an element address under a written pointer cast (`mu(a, (const int *)b, 3)`, `(const int *)&b[1]`) passed, in a `check` or a loop invariant, for a parameter that no atom and no quantified clause of a `pure` callee with a `cerastes_forall` clause names: the base verified it (item 10, "Decided", option (3); audit round C-f's F1; a pointer variable works) | M8, theme (c), the rest (session 4, 2026-12-04) |
| a range atom whose base is written `k + p` (`owns_range(k + p, n)`: item 8 names `p + k` and `&p[k]`; question 508); a CONSTANT NEGATIVE offset in the base of a range or element atom or in the pointer argument of a quantifier or of a `pure` application (`owns_range(&p[-1], n)`, `owns_range(p + -1, n)`, `owns(p[-1])`, `forall(f, &q[-1], n)`: refused at the C line as `p - k` is, question 512; the value form `result == p + -1` is item 7's and is not refused; a symbolic `k` is the shape line's `0 <= k`); `p - c` as the pointer argument of a quantifier or of a `pure` application (question 509; item 10 names `&a[c]`, `&p[c]`, `a + c`, `p + c`); C++'s `&*(p + c)` as such an argument (C23 folds it to `p + c` and accepts it: item 2's mode difference; question 509); an `ensures` atom spelled as a range of one against a `requires` element atom or the reverse (`owns(p[0])` against `owns_range(p, 1)`: the same range by item 9, refused with a text that says to write the pair with one spelling; question 511) | M8, theme (c), the rest (session 3, 2026-12-03) |
| in a contract, `p ± i` as a value, a pointer difference or a pointer ordering INSIDE a count, an atom's offset, an index or a quantifier's trailing argument (`owns_range(p, q - p)`, `p[q - p]` in a `requires`, `owns_range(p + (q - p), n)`): refused by the encoder and by `check.cpp` (question 515; the count's rule of record 0060 item 3 names parameters and constants, and these forms carry an obligation of their own); the same forms inside an INDEX in a `check` or a loop invariant (`check(a[q - p] == 0)`: item 7) | M8, theme (c), the rest (session 3, 2026-12-03) |
| arithmetic, a difference, an ordering or an update on a row pointer (`m + i`, `m - i`, `m++`, `m1 - m2`, `m1 < m2` of a parameter that takes rows), each rejected at its C line (question 479: no position takes `&m[1]` as a value today, so `m + i` would have no consumer and no positive test; question 473 reversed); arithmetic or ordering on `void *`, on a function pointer, on a pointer to an array other than a row parameter (item 2); a comparison of a pointer with an integer other than a null constant (P86 (a), R-a1: the front end accepts `void *` and function-pointer arithmetic with warning #1143-D only, in C23 and, for `(void *)p + 1` and a function pointer plus an integer, in C++ too (Task 6's measurement), so the IL reaches the encoder and the rejection is the encoder's; C++'s front end refuses only the difference of two `void *` pointers, #852) | M8 |
| `malloc(n)` and `calloc(n, 1)` for a `char` type | M4.6 |
| a heap array of structures with an array member, an `owning` member or a marked member; a heap array of owning pointers; `owns_block` of an element's value (`owns_block(pp[i])`) | M4.8 |
| an `owning(n)` count that reads memory or names a local or an assigned parameter; `owning(n)` on a member or a global with a count that is not a constant | M8 |
| a non-constant alignment argument | M8 |
| the theme (d) and (e) forms of `plan.md`'s table | M8 (M4.5e4 for question 397) |

**Amended by the re-plan of 2026-12-04** (the owner's decisions 1 and 2, `.claude/plans/m4-replan-2-efficiency.md`;
the consumer audit `internal/notes/consumer-audit-2026-12-04.md`). A form is built only when a consumer needs it.
**Kept, narrowed:** item 13 for one local copy of a range parameter stepped by `++` (the tutorial's "Pointer
arithmetic"; a probe first decides whether the counter form `q == a + i` needs any new rule); item 14's `cerastes_old`
only in the form of the tutorial's `inc_all` (`cerastes_old(a[k])` inside the `pure` function a loop invariant's
`cerastes_forall` names, `a` a range parameter the function never assigns); items 16 to 19 for `malloc(n * sizeof(int))`
of one scalar type, `free` of the n-slot block and loops over it, in one function, with item 18's re-argument and the
traps (the tutorial's "An array on the heap", the owner's merge sort of question 462); the array insertion sort and the
sortedness-only quicksort and merge sort of question 462 (tests; they need none of items 12 to 14). **Rejected and
listed in M8, each fail closed, its current pin or rejection unchanged:** item 12 (a function that assigns its range
parameter; question 237's pin keeps its false `lifetime` row), item 14's range atom written in a loop invariant, a
measure with a pointer difference, item 15 (global initializers with an offset), item 20 (heap arrays of
structures), items 21 and 22 (`owns_block(p, n)`, `owning(n)` beyond parameters), items 23 and 24 (`realloc` and the
sized and aligned forms), and `calloc(n, sizeof(T))`'s zero line for a non-`char` `T` (M4.6 builds the `char` case if
its planning keeps it). The text of those items stays as the design for M8.

**2. `p + i`, `i + p`, `p - i` in code** (0028 item 2). VIR's `ElemAddr` gains a form (`Subscript`, `Add`,
`Sub`) that says how the offset is computed and how the place is spelled; no other node is added for them.
The value is `loc(block_of(p), offset_of(p) + i)` (`- i` for `Sub`: exact subtraction, never a negation).
It is accepted exactly where `&p[i]` is accepted as a value, with the same rows in the same order: for a
base that is not a named array, `null-dereference` ("adds to `p`, which may be null"), `lifetime`, then
`out-of-bounds` with one past the end allowed ("forms `p + i` before the start or beyond one past the end of the
object `p` points into": audit round A2's note 4, so an offset before the start is not described as past the end). `a + i` on a named array is built over the array's address and draws the bound row only. The
integer operand is any integer type, its value the offset (no conversion; a plain `char` operand is not
`char_subscripts`: no compiler warns); an enumeration or `bool` operand follows the subscript's rule. **C++'s
`null + 0`** (0028 item 2) is S51 (b)'s row: built as 0028 says if the conditional value costs nothing
measurable; otherwise both modes require a non-null pointer and the limit is listed. *S51 (b): the conditional
value verifies, and its twin fails once; its cost was measured under a box load of 5 to 67 from another tenant
(medians of C++ against C: 0.94 to 1.07, a spread of ±25% between rounds), which does not decide the branch. It is
re-timed inside the box's window on interleaved C and C++ pairs (other tenants load the box inside the window too),
before Part A's commit. **The lowering builds the non-null form first** (both modes require `p != null`); 0028's
conditional form for C++ is a sub-step of its own, built only if the re-timing shows no more than 10% (question
468). **The re-timing** (2026-12-02, 21:01 to 21:05 UTC, inside the window but at the capped 4 jobs, interleaved, five rounds, a
spread of up to 28% between rounds of one language) gave medians
of C++ against C of 1.127 (`b1_loop`), 1.076 (`b2_writes`) and 0.977 (`b3_walk`) at a box load of 24 to 45 from
another tenant: one program over the line, on a measurement that is not clean. So the non-null form stays in both
modes and C++'s `null + 0` and `null - null` are reported (`null-dereference`), a listed limit (M8's entry; the owner's
458: "Keep for now, but we should address this later"); whoever lifts it re-times on a quiet box first (question
481).* Other choices of the lowering (question 476): the null row of `p - i` says "subtracts from `p`, which may be
null"; a null constant operand of an ordering or a difference is also refused by `check.cpp` (a variable holding
null is accepted and fails the one-object row); a `PtrDiff` result has a signed integer type that is not an
enumeration; an annotation's refusal names item 7 (Part C). The text and rows of an
existing `&p[i]` do not change in either mode.
- **What the front end gives** (P86 (b) to (f), the expected branch of each row): `p + i` is `eok_padd(p, i)`,
  `i + p` is `eok_padd(i, p)` (operands as written, `pointer_operand_is_second`), `p - i` is `eok_psubtract`; **no
  conversion is inserted on the integer operand** whatever its type (`unsigned`, `long`, `char`, `short`, `bool`,
  an enumeration, a constant), so the operand's own value is the offset and the encoder strips nothing. `a + i` on
  a named array, an array member or a row is `padd(array_to_pointer(a), i)` with no folding, and is built over the
  array's address (`AddrOf(a)`, never over the decay `ElemAddr(AddrOf(a), 0)`), so a named array draws the bound
  row only; `(a + i) + j` composes the offsets, the second step a value with item 2's rows. A row parameter
  (`int m[][3]`, `int (*m)[3]`) and a pointer to structures reach `padd` and `pdiff` as bare variables, as an
  `int *` does (P86 (d)): `p + i` over structures is `&p[i]`, with its rows. **A row parameter's pointer
  arithmetic is rejected** (item 1, M8; question 479): no position takes `&m[1]` as a value today (a call argument,
  an initializer and a comparison are each `unsupported_type`), so `m + i` would have no consumer. `m[i] + j`, an
  `int *` into a row, is ordinary pointer arithmetic and is built.
- **Folded forms** (P86 (c) R-c1, R-c2 and (f) R-f1). C folds `&*(p + i)` to the `padd` (C++ keeps
  `address_of(indirect(padd))`, which is `&*e`, the same value). A global array plus a constant (`ga + 2`) is a
  `ck_address` constant with a byte offset, and the front end folds a difference or an ordering of two addresses
  inside one global object (`&ga[3] - ga`, `&ga[1] < &ga[2]`, `&gs.x < &gs.y`) to an integer constant. **What
  today's encoder does with each folded form is read first** (Part A's first step: whether the folded constant's
  original expression is encoded, rejected or taken as the constant), and the rule is written here then; until
  then each folded form keeps exactly today's behaviour. If a fold verifies today as a plain constant, any rule
  that changes its Viper or its outcome is the owner's question before it is built. **The read (edg-backend,
  Part A's first step, at `b9a35f5c`): no fold verifies today.** A folded integer constant that records its original
  expression is encoded from it (`constant_value`), so `&ga[1] < &ga[2]` and `&gs.x < &gs.y` stop at `&` in a folded
  context and `&ga[3] - ga` at the difference, in both modes, in code, in global initializers, in an array bound and
  in a `case` label; an address constant (`ga + 2`) is encoded from its original expression too and stops at the
  addition. **Part A opens its forms in code and in an address constant the front end folds** (`const_depth <=
  addr_const`, question 474) for `p + i` and `p - i` only: an address constant the front end folds (`int *q = ga +
  2;`, `set(ga + 2)`, C++'s `&g + 1` as an initializer; `return ga + 2;` is not folded, a plain `padd`: audit round A
  note 5) is read from its original expression as `&ga[2]` is, with item 2's rows, never from its byte offset; a difference and an ordering stay closed inside any
  folded constant (`const_depth == 0`; question 478). A folded *integer* constant over addresses (`&ga[1] < &ga[2]`,
  `&gs.x < &gs.y`, `&ga[3] - ga`, and C++'s whole `&g + 1 == &h`, which C++ folds to an integer constant while C does
  not) keeps today's rejection and text (its original expression is read inside the fold, where the forms stay
  closed): a completeness limit, fail closed, M8 (P86 (c)'s "or rejected" branch; question 478). So the plan's
  Flips A row for `global_address_arith_cpp.cpp` does not happen: that C++ pin stays, and the same program in C
  gives `pointer-comparison`.
  A difference or an ordering of two different globals' addresses is not folded and is items 4's and 5's
  (`pointer-comparison`). Part A's end-to-end probe found two more of the same family (question 477): C's front end
  also folds a difference of two addresses inside a *local* array (`&a[3] - &a[1]`) to an integer constant, which
  keeps today's rejection in C (C++ does not fold it, and it verifies); and C++ keeps `&*(p + i)` as `&*e`, which
  the encoder rejects in C++ as it rejects `&*p` today ("taking the address of anything but a local variable or a
  member of a struct is not supported", record 0012; measured with the frozen binary), while C folds it to `p + i`. Both are fail closed, M8.
- **The pointee is tested** (P86 (a), R-a1; record 0028 item 1, soundness): C23's front end accepts arithmetic
  on `void *` and on a function pointer with only warning #1143-D, so `padd`, `psubtract`, `pdiff`, an ordering and
  item 6's updates over such a pointer reach the encoder. Once these kinds have cases, the default rejection no
  longer stops them: every case tests the pointer operand's type and rejects `void *`, a function pointer and a
  pointer to an array (`unsupported_expression`, M8), with a must-reject pin for each kind. (C++'s front end lets
  `(void *)p + 1` and a function pointer plus an integer through with the same warning, and refuses only the
  difference of two `void *` pointers, #852; Task 6's measurement.)
- **EDG's warning #170-D** (`pointer_outside_base_object`, discretionary) fires on a constant offset that leaves its
  object, `g + 5` over `int g[4]`, which cerastes reports as `out-of-bounds` at the same line, and also on the correct
  `a + 4 - 2` (a step through a value past the end): a test of such a program lists it as a `frontend-warning` row
  (`run_tests.py`'s list of warnings a verified or failing test may carry gains the tag; question 480).
- **A structure copy from a pointer formed by arithmetic** (`struct Q t = *(p - 1);`, `*(p + 1)`, at any depth of the
  source place) whose structure has an array leaf is rejected at its C line (`unsupported_expression`, M8; question
  480), and `check.cpp` refuses such an array copy as the backstop: its Viper (the source slot `loc(block_of(..),
  offset_of(..) ± k)` beside the member copy, with a minus sign or a nested base) is correct (audit round A: the
  program verifies and its wrong twin fails) but outside the shapes the Viper lint admits, and no accepted shape may be
  one no test can hold (invariant 2). A copy whose structure has no array leaf, a `q[-k]` subscript source and a form
  destination are built. **What the guard covers** (question 484): the place steps of the source (a member, a macro's
  wrapper, a subscript), not a source whose root is a value: a copy through a pointer local (`r = p - 1; t = *r;`, and
  the older `r = &p[-1]`) and through a comma (`*((void)0, p - 1)`, C23) verify correctly and their Viper is refused
  by the lint (listed for S9 with question 442; no test may hold them); a copy through `?:` (`*(c ? p - 1 : &v[0])`)
  verifies and lints clean only because the copy's base local is opaque to the lint (a lint admission, S9's; pinned
  as a test).
- **Shapes the compilers warn about** (the compiler cells of Step 0: clang 21 and GCC 16, both modes, three
  tiers; record 0020 item 5's union of the first two tiers; the stricter compiler where they differ): `p + i` and
  `a + i` in a truth test or compared with a null constant (`if (a + 1)`, `p + 1 != NULL`, `!(p + 1)`: GCC's
  `-Waddress` at `-Wall`, both modes) are rejected exactly as `&p[i]` is there (`array_address_null_test`, record
  0064 item 5, question 322); `return a + 1;` and `return &a[0] + 1;` of a local array are `return_local_address`
  in both modes (clang's `-Wreturn-stack-address` in both, GCC's `-Wreturn-local-addr` in C); a comparison of a
  pointer expression with itself (`p + 1 == p + 1`, GCC's `-Wtautological-compare` at `-Wall`; `p < p`, clang's
  `-Wtautological-compare` by default) is `self_comparison`, as `x == x` is. Accepted, since no compiler warns:
  `i + p` with a `char` or `bool` `i`, `p - p`, `&a[1] + 1`, `(a + 1) + 1`, `(p + i)->x`, `p + u` and `p - u`
  with an `unsigned u`. (`i - p` is refused by clang and GCC; what cerastes' front end does with it is pinned by a
test.)

**3. `*(p ± i)`** is `p[±i]`: one node, the place rows of record 0059 item 4 (`out-of-bounds` with `len <=
off`), spelled as written; `(p ± i)->m` is `p[±i].m` (record 0064's element member, its rows and its limits).
`*(m ± i)` of a row parameter stays rejected, as `*m` is (record 0064 item 13; M8; question 477).
**A plain `*p` keeps its rows** (the owner, 447): one past the end it is `permission`, and the message of that
row gains "…, or `p` may be one past the end of its object" (Flips P), where `p` is the pointer expression
whose dereference the place is, spelled as the row's message spells it: "`p->q` may be one past the end of its
object" for `p->q->m`, and "the pointer may be one past the end of its object" for an unnamed object. The choice
is keyed on the VIR node (the place is a dereference of a pointer value with no bound row before it), never on
the message text (the map's counts by message group `s.x` with `p->x`). **Which rows** (Step 0's count over the
baseline's maps; settled at checkpoint 1): the `permission` row of a place reached by dereferencing a pointer
value with no bound row before it, at `deref`, `store` and `cell_write` (and the leaf-store loop beside them): `*p`,
`p->m` (and the last step of `p->q->m`), and an unnamed object (`*f()`). Not a `p[i]` place (its `out-of-bounds` row
comes first, so one past the end is reported there), and not a place by name (a cell, a named array, a global:
their rows say "a callee may have kept its object" or "`f` needs … in its contract", and the place cannot be one
past the end). Settled with the advisor (question 469).

**4. `p - q`** (0028 items 2 and 3). A new VIR node, `PtrDiff`, of the IL's result type. Both operands have
one pointer type. Rows: `lifetime` for each operand; `pointer-comparison`, "subtracts `q` from `p`, which
may not point into one object" (`p != null && q != null && block_of(p) == block_of(q)`); `overflow` for the
result type. Value `offset_of(p) - offset_of(q)`. C++'s `null - null` follows item 2's branch. The front end gives
`eok_pdiff`, minuend first, of type `long` (P86 (f)); the row order that gives one error per twin is lifetime of
`p`, lifetime of `q`, one object, overflow (S51 (a)): a null operand and two different blocks share the
one-object row. For two pointers into different objects the `overflow` row fails as well, on the same line
(Silicon assumes the failed one-object row and goes on, and nothing bounds two unrelated blocks' offsets): the
tests expect both (question 477).

**5. Ordering** (`<`, `<=`, `>`, `>=`; 0028 item 3). In code: `lifetime` for each operand; `pointer-comparison`,
"compares `p` and `q` for order, which may not point into one object" (both non-null, one block); value the
comparison of the offsets; the rows in that order (S51 (a)). The front end gives `eok_lt`, `le`, `gt`, `ge` over two
pointer operands (C++ wraps the result in a generated conversion to `int`: P86 (e)). An ordering against a null
constant (`p < NULL`, `p <= NULL`, `NULL < p`, `p < (int *)0`) is rejected by the encoder in both modes
(`unsupported_expression`): cerastes' front end accepts it in both modes with no diagnostic, the null constant
being `const[integer 0]{int *}` (P86 (e)); clang and GCC warn by default in C (`-Wcompare-distinct-pointer-types`)
and refuse it in C++. `&s.x < &s.y` is reported
(members are different blocks: 0028 item 16's listed gap). `==` and `!=` are unchanged.

**6. Updates** (0039 items 3 and 5). `p++`, `++p`, `p--`, `--p`, `p += i`, `p -= i` on a pointer that is a
Viper local, a parameter's copy or a cell (an address-taken pointer, `*pp`, `s->p`, a global pointer, an
element of an array of pointers) are the assignment of item 2's value, built as `Assign`, `AssignE`, `Store`
or `StoreE` and nothing else; the postfix value is the old pointer. Sequencing is the integer forms': `*p++
= v` is accepted (the address is the old value); `*p++ = *p`, `p = p++` and `*q++ + *q` are rejected in both modes
(`unsequenced_modification`, record 0039 item 3: GCC's `-Wsequence-point` at `-Wall` in both modes, clang's
`-Wunsequenced` in C). The front end gives `eok_padd_assign` and `eok_psubtract_assign` with the target first and
the four increment kinds with the target alone, on every target (P86 (a)); C++ makes the compound and prefix forms
lvalues, and the encoder's value is the new pointer (`+=`, `++p`) or the old one (`p++`) by the node's kind. **`bool
+= p`** (C++ only: `padd_assign` with a `bool` target, P86 (a) R-a2) is rejected (`unsupported_expression`, M8): the
encoder tests the target's type. **A marked pointer that is not a parameter** (a `ref_to_uninit` local, global or
member) follows its assignment rule (record 0052 item 3: only a null pointer, a marked call, `&x` of an `uninit`
local or another marked pointer): a step BY NAME is none of these, so under `--strict-init` it is
`uninit_ref_initialized` at the update (question 475). A marked local stepped through an alias (`int **qq = &q;
(*qq)++; init(q);`) is not refused, as `*qq = &y;` was not before this record: `--strict-init` only adds rejections
(record 0042 item 8, where the route is listed; M4.8), so no verification outcome depends on it (audit round B,
finding 4; question 482). **An owning
pointer cannot be stepped:** the update is reported at its line. As built (Part B's lowering), for an owning local, a
cell, a global and a local structure's member the first row to fail is the owner's ending row, `leak` (the block the
owner held is lost by the update), which comes before the value row; for an owning member reached through a pointer
(`p->q++`) it is the value row, `permission` ("owning field `p->q` receives a pointer that is not the start of a block
the function holds"). One fault, one report, at the update (question 160 for the tests). A `ref_to_uninit` or `must_init`
parameter that is stepped and then passed on is `uninit_ref_initialized` under `--strict-init`.

**7. Annotations: values.** In a `requires`, an `ensures`, a loop invariant, a `check` and a measure:
- `p ± i` and `&p[e]` as values are item 2's term, with **the null and bound rows as obligations of the
  position**: rows of `f__wf` under the clauses before them for a contract (as a conversion's row is), an
  obligation line for an invariant ("this loop invariant forms `p + i` beyond …"), check rows for a `check`.
  No liveness row (a contract has no heap: 0037 item 7).
- **An ordering comparison in an annotation is a statement, not a check:** `p < q` means "both non-null, in
  one object, and `p` before `q`", and draws no row. So `p <= q && q <= p + n` says that `q` points into
  `p`'s range, **and `!(p < q)` does not give `q <= p`** (a must-fail test and a sentence on the page say so).
  `==` stays identity (0037 item 12).
- `p - q` in an annotation is the offsets' difference with the one-object row as an obligation of the
  position (`pointer-comparison`), so `q - p == k` is written after `p <= q`.
  **Its `overflow` row** (session 3, 2026-12-03; questions 522 and 528, settled with the advisor after the first
  end-to-end probe and audit round C-a; fail closed either way). As first built the difference kept the code's
  `overflow` row (item 4) in every annotation, and a correct `ensures(p <= r && r - p == k)` was reported: in
  `f__wf` the only facts are `0 <= offset_of(x) <= len(block_of(x))`, and nothing in the model bounds a block's
  `len`, so the row cannot be proved from an ordering alone. **The row is not written where the difference is the
  DIRECT operand of a comparison** (`==`, `!=`, `<`, `<=`, `>`, `>=`) **whose other operand is a signed integer of
  the difference's type or a wider one** (`q - p == k`, `r - p <= n` with an `int` or `long` `n`): the comparison
  then reads the exact difference of the two offsets and nothing else consumes the value, so nothing false can
  verify and no value outside its type exists. "Direct" means the `PtrDiff` node is itself the comparison's
  operand: a conversion on the difference is not peeled, so a comparison with an unsigned operand (`q - p == n`
  with a `size_t` `n`, where C converts the difference) keeps its rows. **Everywhere else in an annotation the
  `overflow` row stays, as a user row** (`(q - p) + 1`, `(int)(q - p)`, `-(q - p)`, a bitwise operator, the
  difference as a `pure` application's argument or as a count), because the lowering relies on every integer
  value lying in its type once its own row has been asserted: the application's parameter-range row is an
  `internal` row with exactly that premise (audit round C-a, read in `lower.cpp`), and conversions to a wider
  type, unary minus, `~`, `/`, `%`, `>>` and the prelude's bitwise functions pass their operand on unchecked.
  Dropping the row in every position (this paragraph's first version, commit `3915a8a5`) was withdrawn for that
  reason before any code. There the row is provable when a range bounds the two pointers (`p <= q && q <= p + n`
  under a range atom of `p`). **In CODE the difference keeps item 4's `overflow` row**, and `return q - p;` under
  only a stated ordering is reported (`overflow`): a known limit, since the model does not say that an object
  has at most `PTRDIFF_MAX` elements. Saying so (in every pointer's shape or as an axiom) would change every
  program's Viper and is the owner's question (handoff §8).
- **"One object" in an ordering or a difference is one BLOCK of the model** (audit round C-a, finding 2; question
  529): the same array, or the same single variable or member. Two members of one structure, two rows of a
  matrix and members of two elements of an array of structures are different blocks (record 0028 item 16, which
  lists `&s.x < &s.y` in code as a completeness gap). So in an annotation `&s.x < &s.y` is false as a statement
  (`check(&s.x < &s.y)` is reported) and **`!(&s.x < &s.y)` holds, although C orders the members of one
  structure**: an annotation that C makes false is accepted there. No code is affected (a comparison in code
  across two blocks is reported, `pointer-comparison`), and no wrong program verifies by it, but a reader of
  such an annotation is told something C contradicts. Kept as built in session 3, said on the page with its
  consequence, pinned on its fail-closed side only, and put to the owner with the alternative (the statement
  left undecided across the blocks of one enclosing object).
- **Across qualifiers** (audit round C-a, finding 8; question 531): record 0040 item 2 refuses a comparison of
  an `int *` with a `const int *` in a contract (it would let a contract hand back a writable pointer to a
  `const` object). A difference of the two is refused the same way, by the encoder, with a pin:
  `ensures(r - p == 0)` states the same identity.
- **The value form over a pointer to structures** (audit round C-a, finding 6; question 530): `result == p + i`
  and `q == p + i` in a contract and a loop invariant over `struct S *p` are item 7's forms; record 0064's rule
  ("the element of a pointer to a structure in a contract other than the read of one of its members") is lifted
  for the VALUE form, with cases, if the lift is that rule alone; if the il-analyst finds it needs more, the
  form is refused with a text that names it (M8), pinned, and this bullet says so.
- The front end gives the code's operation kinds in every position, unfolded; a contract's parameters are
  `enk_param_ref`, a loop clause's and a `check`'s are `enk_variable` (P86 (j)).
- Rejected in a `pure` function's body and in the function a quantifier names (item 1; home M4.5f1, question 451).
- Until Part C lifts it (item 10), `p + c` and `&p[c]` stay refused as the pointer argument of a quantifier and of a
  `pure` function's application, in code as in annotations, whether or not the function reads through the
  argument (today's guards refuse `p + 1` only when the callee reads through it: Part A extends them).
- **Amended before Part C's code (session 2, 2026-12-03; questions 490 to 493, settled with the advisor; each fail
  closed):**
  - **The positions Part C builds** are a `requires`, an `ensures`, a loop invariant and a `check`. **A loop measure
    and a function's `decreases`** take these forms in Part D (the plan's sub-step D5, with its test); until then the
    encoder refuses `p ± i` as a value, a pointer difference and a pointer ordering there, with a text that names
    Part D. A function's `decreases` is encoded under the contract flag, so the encoder excludes it by name. The
    refusal has a backstop keyed on the new forms only (an `Add` or `Sub` element address, a `PtrDiff`, an ordering
    of two pointers): `p[e]` and `*p` in a measure are built (records 0039 and 0060) and do not change (question 490).
  - **Bases in a contract** (question 491): the pointer operand of `p ± i` and of `&p[e]` as a value is a pointer
    parameter (`result == p + i`, `p <= r && r < p + n`, `q - p == k`, where a difference and an ordering take the
    result as an operand as they take any pointer value). Every other base of the value form (a global or `static`
    array, an array member, a row, the result) is rejected at its C line (item 1, M8). In a `check` and in a loop
    invariant the bases are the code's (item 2).
  - **`*(p ± i)` and `cerastes_old(*(p ± i))` in a contract** are the element read `p[±i]` (item 3) and take record
    0060 item 5's element path, with its framing row and its refusals (a marked read, a structure element under
    `old`); they are never read as "a pointer read from an element". *As built (session 3):* in a `requires` and
    an `ensures`, over a pointer parameter with a scalar pointee; the element's key carries the form, so `p - i`
    is `offset_of(p) - i`, never a negated index; `p[1]` and `*(p + 1)` are one key and one ghost value, while
    `p[-1]` and `*(p - 1)` are two keys (at worst a false alarm). **A member read through the form,
    `(p + i)->x` in a contract, stays rejected** (M8, item 1's table; session 3, the il-analyst's question after
    audit round C-a, fail closed): the contract's member read is written `p[i].x` (record 0064). In a loop
    invariant `*(p + i)` stays rejected until Part D (it is the loop places' path).
  - **A row-pointer parameter** at an offset is rejected by item 1's row before any annotation form is read
    (question 492): the atom's and the contract value's base recognition tests the pointee first.
  - **A `pure` function's own `requires` and `ensures`** stay closed to all of these forms (item 1, M4.5f1; question
    493).
  - **Each refusal that the encoder's position test makes has something behind it** (the plan's method, item 3): a
    `check.cpp` rule where the checker can tell the position, or a loud lowering site with a case (Part C's first
    sub-step) where it cannot (the measure shares the checker's context with the invariant).
    *Corrected in session 3 (the il-analyst's re-survey, read in `check.cpp`): the checker CAN tell a measure. A
    function's `decreases` and a loop's measure both go through one function, `measure()`, with two callers, so one
    flag set there gives the refusal of the new forms in a measure a `check.cpp` rule, with cases; `p[e]` and `*p`
    in a measure do not change.*
- **The staging pins of session 1** (the owner, 2026-12-03, question 501: "Retire with Part C"):
  `tests/memory/negative/reject_contract_pointer_add.c`, `reject_range_at_offset.c` and
  `reject_range_at_element_address.c` are deleted when Part C lands, and `ptr_arith_reject_pure_arg.c` loses its row
  for `pick(p + 1, 0)` in a `check` and keeps its others, as the plan's Flips C treats the older pins of the same
  forms; each lifted form has a positive test with a failing twin.
- **A global or `static` array plus a constant in a `check` or a loop invariant** (`check(q == g + 1)`,
  `forall(f, g + 1, 3)`, `sum_to(g + 1, 3)`; question 510, settled with the advisor on the encoder's probes of
  session 3): **built, as code builds it.** The sentence above gives a `check` and an invariant the code's bases.
  The probes (gate open, both modes) showed that the plain form is already built where the front end hands the
  encoder a `padd` (`q == g + 1` alone or as the first conjunct; every shape in C++; `forall(f, g + 1, 3)`), and
  refused only where the front end folds `g + c` to an address constant: in C23 as a later operand of `&&`
  (`0 <= i && q == g + 1`), and as a `pure` application's argument in both modes. **The folded and the written
  spelling of one expression get one verdict:** in a `check` and an invariant the encoder reads an address
  constant's ORIGINAL expression, as code does (`const_depth <= addr_const`), for the offset form only, and applies
  the unchanged argument-form test of item 10 to that original (so a nested original, `sum_to((g + 1) + 1, 2)`,
  is refused as the written form is; pinned per mode). **An integer constant folded from addresses stays
  refused** (`check(g + 1 != NULL)`, `&g[1] < &g[2]`: item 1, question 478), with a pin. In a contract nothing
  changes: a global base of the value form is refused by the base rule (question 491).
- **The new forms inside an index or a count** (question 515): in a contract's count, an atom's offset, an index
  and a quantifier's trailing argument they are refused (item 1's row; the encoder's refusal has a `check.cpp`
  backstop built in Part C's first sub-step). **In a `check` and in a loop invariant they are refused inside an
  index too** (`check(a[q - p] == 0)`; M8, item 1's row): the encoder's rule for an index in an annotation
  ("reads no memory and holds none of these forms") refuses it today (session 3's gate-open probes s08 and s09),
  no case shows the difference's obligation at an index, and nothing in M4.5e2 needs the form; a pin holds it.
  Written with a local (`long d = q - p; … check(a[d] == 0)`) it is code's.

**As built (session 3, 2026-12-04; audit round C-b, a note on question 528):** "no conversion peeled" means a
conversion VIR sees. A cast between two types of one width and signedness (`(long long)(q - p) <= n` where
`long` and `long long` are both 64 bits) leaves no node in VIR, so the difference is still the direct operand
and draws no overflow row; its value cannot differ.

**8. Annotations: a range based at an offset.** `owns_range(p + k, n)`, `owns_range(&p[k], n)` and the
`reads_range` forms, `p` a pointer parameter and `k` an expression that reads no memory, in the positions of
record 0060 item 3. Meaning: record 0060 item 4 with the bounds `offset_of(p) + k` and `offset_of(p) + k +
n` and the trigger unchanged (`loc(block_of(p), slot)`); the shape line gains `0 <= k`. One range atom per
parameter stays (item 1): the key is the parameter. Partners need the same `k` and `n`. Call rows, return
rows, `f__wf` framing, the loop's range place (bounds at their entry values) and markers follow the bounds.
**Amended (2026-12-26, record 0081 items 3 and 4):** the amount of a read lend at an offset takes the least share in
a function with a keeping call, and an owned atom's marked rows stand before its shape line.
**Amended before Part C's code (session 2, 2026-12-03; questions 494 and 495, each fail closed):** `k` is held to
the count's rule (record 0060 item 3: parameters and constants; no result, no `old`, no call), since partners need
the same `k`; its type and value follow item 2's operand rule. A base below the pointer (`owns_range(p - k, n)`) is
rejected (item 1, M8). **Every consumer of a range atom that is keyed by the parameter alone reads the offset or
fails loudly** (the partner tests of the encoder and of the lowering, the call rows, the return rows, the framing
interval, the loop's range place, the markers, `owning(n)`'s merge): a pair `requires(owns_range(p, n))` and
`ensures(owns_range(p + 1, n))` is refused, never matched (the plan's trap 5 of Part C: unsound if missed), and the
lowering's first sub-step makes each consumer an internal error on a non-zero offset before the encoder passes one.
*S52 (a), the expected branch (session 2):* with the bounds `offset_of(p) + k` and `(offset_of(p) + k) + n`, the shape
line's `0 <= k` and the trigger unchanged, the callee, a caller whose derived base is bound to a `Ref` local first
(as today), the return rows, `f__wf` and a loop place verify, and each twin fails once at its row. **Silicon is no
backstop for the partner rule:** a contract written with its `ensures` at the `requires`' offset verifies, and the
caller's read of `q[0]` after the call is accepted, so the refusal of a pair whose offsets differ is the only guard.
A read just outside an offset range draws two rows (the bound row and the permission row) unless the test states
room for it (`1 <= k` below, `offset_of(p) + k + n < len` past the end): the tests state the room.
**Amended before Part C's code (session 3, 2026-12-03; questions 508, 512 and 513, settled with the advisor):**
- **The offset's VIR shape** (question 513; unsound if a consumer misses it, since Silicon is no backstop): the
  offset is **an operand of the range `Atom`** (`OwnsRange`, `ReadsRange`) beside the count; **the atom's base
  stays the bare `Formal` of the parameter**, so every rule keyed by the parameter (one range atom per parameter,
  a range atom beside a cell atom, the partners' key) holds as before. An absent offset is zero, and `p + 0` is `p`.
  The offset is an `Int` expression under the count's rule (above); `check.cpp`'s `Atom` rule tests it as it tests
  the count. **The Builder drops a constant-zero offset to "absent"**, so `owns_range(p + 0, n)` and
  `owns_range(&p[0], n)` are `owns_range(p, n)` in VIR and in the emitted text, byte for byte (they pair with it,
  and no rule of the lint sees a second spelling of the zero form). **Every atom with an offset writes `0 <= k` in
  its shape line**, a literal `k` included.
- **The partner rule on the VIR side is `check.cpp`'s `atom_partners`** (the il-analyst's re-survey of session 3,
  correcting "the partner tests … of the lowering" above: the lowering has no partner rule of its own; it pairs an
  `ensures` atom with its `requires` atom by the amount the encoder sets, and `atom_partners` is what checks that
  pairing). So the encoder's pair test (`finish_atoms`) and `atom_partners`, each comparing kind, parameter, count
  AND offset (absent equal to a constant 0), are the two guards, and audit round C-a reads both first.
- **A range over rows at an offset** (`owns_range(m + 1, n)` of a row-pointer parameter) is refused by the
  encoder (item 1's row-pointer row, question 492); `check.cpp` refuses it too, with a rejection case, and the
  lowering keeps an internal error behind both (question 525).
- **Markers** (`ref_to_uninit`, `must_init`) on a parameter whose range atom has a non-zero offset are refused by
  `check.cpp` in Part C's first sub-step and built with the consumers (they follow the bounds, above).
- **The consumers are listed by the compiler, not by this record's names:** the sub-step that adds the operand
  changes the type or the name of what a consumer reads as a range atom's base and bounds, so that every reader
  fails to compile until it is visited. Besides the consumers named above, the list holds whatever the compiler
  shows, and in particular: the call's separation rows (a range against a cell, a range against a range); the "x in
  range r" sum terms at calls, at returns and at loops; the cell place's "not inside r" guard and the entry case
  splits; the Sequencer's interval test for a call beside an access (a missed offset there loses an `unsequenced`
  row); the range leaves of a structure pointee; a quantifier's and a `pure` application's framing against a range
  atom.
- **Each consumer first fails loudly on a non-zero offset** (an internal error with a self-test case that reaches
  it) and is then built; when it is built, **one mutation per consumer drops the offset there and a named case
  fails**. The table of consumers, cases and mutations is audit round C-b's first input.
- `owns_range(k + p, n)` stays rejected (item 1; question 508). A constant negative offset is rejected at its C
  line by the encoder (item 1; question 512); for a symbolic `k` the shape line's `0 <= k` is the guard, and a
  caller that passes a `k` that may be negative fails at the call's shape row (`permission`), with a test.
**Amended (2026-12-29, record 0081 item 6):** a loop's read place at an offset too.

**As built (session 3, 2026-12-04; audit round C-b and questions 536 to 538):**
- **The offset's type** follows item 2's operand rule as it stands for a subscript: a `bool` offset
  (`p + true`, `p + b`) is accepted in both modes with the value 0 or 1; an enumerator is accepted in C23 and
  refused in C++20; an enumeration parameter is refused in both (pinned).
- **A constant negative offset** (question 512) is refused in two places: the encoder refuses a constant as the
  front end delivers it (a literal, a signed or a converted one; so `(unsigned)-1` and `-1u`, whose value is a
  large unsigned number, are refused with the text of a negative constant: the encoder reads the constant
  under its conversion; fail closed, pinned), and `check.cpp` refuses an offset whose value its own constant
  evaluator (`eval_const`) finds negative, which covers the operator expressions the front end does not fold
  inside an attribute's argument (`p + (0 - 1)`, `&p[0 - 1]`, `owns(p[0 - 1])`: audit round C-b's W1).
  `p + (2 - 1)` is an offset of 1. A symbolic offset that is always negative (`p + (k - k - 1)`) stays held by
  the shape line's `0 <= k`: no caller can call the function.
- **An offset built only of constants that the checker cannot compute is rejected** (audit round C-c's V1,
  question 541; fail closed): `check.cpp`'s evaluator gives no value for a shift, a 128-bit operand, an
  overflowing or a converted-out-of-range constant expression and, in C++, an enumerator inside an operator,
  so such an offset could be negative unseen (`p + (-1 >> 1)` made the `requires` unsatisfiable and the
  function verified whatever its body did). The offset is rejected at its C line: write the number. **This
  changes outcomes** (probes in both modes, the lowering agent's report 17): accepted before and rejected
  now: in C++20 a positive enumerator inside an operator or under a cast (`p + (N - 1)`, `p + (N + 0)`,
  `p + (int)N`, `p + static_cast<int>(N)`: the last two verified on the tree before this rule, by a probe),
  so that **in C++20 no spelling of an enumerator is accepted as an atom's offset** (a bare `p + N` was
  already refused there by the subscript's rule): write a number, a macro or a `constexpr` object; C23 folds
  the enumerator and accepts `p + N`, `p + (N - 1)` and `p + ((int)N - 1)`: a wider mode difference; and in
  both modes `p + (1 << 1)` and
  `p + ((__int128)0 + 1)`; an error row before and rejected now: `p + (0u - 1)` and `p + (sizeof(int) - 8)`
  (`overflow`), `p + (-1 << 0)` (`shift`), `p + ((unsigned char)(0 - 1))` (`conversion`), `p + (2147483647 +
  1)`. Unchanged: `p + (2 - 1)`, a `bool` constant, and every offset with a parameter in it (`p + (k - 1)`),
  which stays held by the shape line.
- **A block site beside a range or an element atom at an offset** on another parameter (`owns_block(b) &&
  owns_range(p + 1, n)`, an owning result) verifies: the block rows compare liveness cells, which name the
  block and read no offset (audit round C-b's F1: three readers had been settled as unreachable by reading
  alone and stopped with an internal error).
- **Loops and markers** are built as the first paragraph says; nothing of them stays refused at an offset.
- **`owning(n)` on a parameter beside a range atom at an offset** on the same parameter is refused by the
  encoder (audit round C-b's probes r46 and r47): `owning(n)` is `p == NULL || owns_range(p, n)`, which merges
  only with an explicit `owns_range(p, n)` of the same count (record 0060), so a range at an offset beside it
  is a second range on one parameter (item 1, M4.8); `check.cpp` refuses two range atoms on one parameter
  behind it. So "`owning(n)`'s merge follows the bounds" above means: it never sees an offset.
- **Messages** spell a range at an offset as `p[1..4)` (two numbers) or `p[k..k + n)`, with the caller's
  argument substituted at a call (`q[1..1 + m)`), and never the zero form's `[0..n)`.

**9. Annotations: an atom on one element.** `owns(p[i])`, `reads(p[i])`, `owns(*(p + i))` are
`owns_range(&p[i], 1)` and `reads_range(&p[i], 1)`: the range of one element, under item 8's rules, with the
place spelled as written in every message. For a pointer to structures it is a range over one structure
(record 0064 item 7). It is accepted exactly where item 8's atom is. **Amended before Part C's code (session 2,
2026-12-03; questions 494 to 496, each fail closed):** the index `i` is held to item 8's rule for `k` in what it
names; `owns(*(p - i))` and `reads(*(p - i))` are rejected with item 8's `p - k` base; `live` of an element or of an
offset pointer (`live(p[i])`, `live(p + i)`, `live(&p[i])`) is rejected (item 1, M8): `live` states the liveness of
the object a pointer parameter points into, which `live(p)` already says. *S52 (b), the expected branch (session
2):* the element atom as the range of one verifies with its call rows and a read of `p[i]` in the same clause, at 1.29
to 1.35 times the cell atom's time on the same program (medians of five alternating rounds, 6.2 to 6.6 s against 8.4
to 8.5 s, under another tenant's load of 7 to 27): within the table's "twice".
**Amended before Part C's code (session 3, 2026-12-03; question 511, fail closed):** partners are matched
structurally (record 0060 item 3), and an element atom's count is not a written expression, so `owns(p[0])` in a
`requires` against `owns_range(p, 1)` in the `ensures` (or the reverse) is refused, never matched, although both
name one range; the refusal has a text of its own ("the same range spelled differently: write the pair with one
spelling"), not the text for another count or offset. `owns(p[i])` pairs with `owns(p[i])` and with `owns(*(p + i))`
(the same offset expression: session 2's probes e18 and r12c), with a positive test and a twin.

**As built (session 3, 2026-12-04; audit round C-b's F4):** the refusal of "the same range spelled differently"
holds whatever the count's type: `owns(p[i])` against `owns_range(&p[i], 1L)` was matched until the round found
it (the element atom's count is a `long` 1) and is refused now, in both orders. An element atom is spelled in
messages as it is written: `p[i]`, or `*(p + i)` (also for `*(i + p)`); at a call with the caller's argument
(`q[n]`); for a structure "(the member `x` of the element)".

**10. Quantifier and pure-application bases.** The pointer argument of `cerastes_forall` and of a `pure`
application may be `&a[c]`, `&p[c]`, `a + c`, `p + c` over a base the position already accepts, `c` reading
no memory; the read class's base is the root and the offset joins `i = q0 − offset_of(base) − c`.
*S52 (e), the expected branch (session 2), with a rule it adds:* a quantifier whose base has an offset verifies with
the trigger over the root. **Two pointer arguments over one root** (`forall(f, p, p + 1, n - 1)`; today's
`forall(f, p, p, n)` already verifies in both modes, and its twin that would verify if the two read classes were
independent fails today) are right only with the tie between the classes' slots, `q1 == offset_of(p) + c1 + (q0 −
offset_of(p) − c0)`, under the multi-trigger over the root: with the second class's offset dropped from the tie, or
with no tie, a false claim verifies (two spike mutants). So the lowering's tie reads each argument's offset, the
sub-step that builds it has "the offset dropped from the tie" as its mutation, and audit round C-b reads it.
`forall_base_ok` keeps refusing `&x` of a cell and every base item 7's amendment leaves rejected.
**Amended before Part C's code (session 3, 2026-12-03; questions 509, 510 and 512, each fail closed):** `p - c` as
the argument stays rejected; C++'s `&*(p + c)` as the argument stays rejected while C23, whose front end folds it to
`p + c`, accepts it (item 2's mode difference, pinned per mode); a constant negative `c` (`&q[-1]`, `p + -1`) is
rejected at its C line (item 1). A global or `static` array plus a constant as the argument in a `check` or an
invariant follows item 7's paragraph on that form (question 510).
**Amended during Part C's code (session 3, 2026-12-04; question 536, fail closed):** the offset `c` of a
quantifier's or an application's pointer argument is **an integer constant** (`p + 1`, `&p[2]`, `a + 1`), as in
every example above and in every test written for this item. `p + k` with a variable `k`, which "`c` reading no
memory" could be read to allow, is rejected at its C line (M8): a variable offset would make each read class's
offset, the index `i = q0 − offset_of(base) − c` and the tie between two classes expressions over the state the
quantifier is stated in, which no port needs. A function that needs it states the quantifier over a second
pointer parameter placed by item 7's value form (`q == p + 1 && forall(f, q, n)` verifies: audit round C-b's
probe x11; the form with a variable, `q == p + k`, is the same bare-parameter quantifier and gets a test with
Part C's set). *This amendment followed the code by minutes (the lowering instance built the narrowing and
asked): a deviation from "record before code", listed in the status entry.*
**As built (session 3, 2026-12-04; question 539, audit round C-c's note N3):** the argument may also be written
with the constant first, `c + p` (`forall(f, 1 + p, n)`, `g(1 + a, m)`): the encoder builds one node for both
spellings and the emitted Viper is byte for byte that of `p + c`, in both modes and in every position (the
round's probe pair q539); only a message's spelling follows the source. This differs from an atom's base,
where `k + p` stays rejected (item 1, question 508): refusing it here would have meant new encoder code after
the last audit, and accepting it cannot be wrong. Recorded after the code (a deviation, listed).
**Amended before the code (session 3, 2026-12-04; question 543, fail closed; it replaces the paragraph "As built
... audit round C-c's X1" of commit 5dbfb58f, which the re-read round C-d found broader than the code in one
sentence and wrong in another):** **a `pure` application whose pointer argument is at an offset is rejected at
the application's C line when the callee's contract holds a quantified clause** (`minfirst(p + 1, n - 1)`,
where `minfirst` requires `cerastes_forall(...)`), whatever the clause reads (M8). The lowering instantiates a
callee's quantified clause at each application, and the read classes of that instance would have to take the
argument's offset; a first repair refused only the clause shapes found to stop the lowering (an unindexed read
of the offset pointer), and the re-read found two more that still ended in an internal error (the offset
pointer used as a value inside another pointer's index; another pointer's unindexed read in a `check`): two
findings in one rule, so by the plan's section 13 the construct is rejected, not patched a third time. For a
callee with a quantified clause Part C therefore changes nothing *(corrected in session 4 by the "Decided"
paragraph below, option (3): nothing but one form, an array or an element address under a written pointer cast
passed for a parameter that the callee's atoms and quantified clauses do not name, which the base verified and
which is now rejected, M8)*: an argument at an offset is rejected, as
before this milestone, and a bare argument takes the paths it took (the internal error of such a callee
applied to a bare argument in a `check`, round C-c's note N1, is older than this milestone and is listed for
M4.8). A callee WITHOUT a quantified clause is applied at an offset as the first paragraphs say. *Alternative
not taken:* accept the application when every quantified clause of the callee is in the plain form a written
quantifier at an offset must have (every read indexed by the bound variable, no pointer used as a value): a
predicate over the callee's clause whose completeness only probes can show, the kind of repair that had just
failed.

**Amended before the code (session 3, 2026-12-04; the second re-read, round C-e, finding S1):** the paragraph
above says "for a callee with a quantified clause Part C therefore changes nothing", and the rule as first
built broke that in one form: it rejected EVERY element address among the arguments, and so a matrix row
(`m[1]`) passed for a pointer parameter that neither an atom nor a quantified clause of the callee names,
which the tree before this milestone verified (`mu(a, m[1], 3)`). The rule is therefore exactly "what the base
did not accept" *(not true of the code for one form; corrected in session 4 by the "Decided" paragraph below:
condition (ii) as built rejects any element address that is not a matrix row's decay, and so also an array or an
element address under a written pointer cast, which the base verified)*: the application is rejected when (i)
the argument for a parameter that an atom or a
quantified clause of the callee names is any element address (the base rejected that), or (ii) the argument
for any other pointer parameter is one of Part C's forms (`p + c`, `&p[c]`, `a + c`, `&a[c]`, `c + p`; the
base's encoder rejected those). A row of a matrix for a parameter the callee does not name is accepted as
before, and the lowering's guard is the same condition.
**Open at the close of session 3 (the last re-read, round C-f, finding F1; fail closed; it blocks Part C's
commit):** condition (ii) as BUILT is "any element address that is not a matrix row's decay", which is not
"what the base's encoder rejected": a pointer cast between types of one pointee leaves no node in VIR, so an
array or an element address under a written cast (`mu(a, (const int *)b, 3)`, in a `check` or an invariant)
is the same node as `&b[0]` (and `(const int *)&b[1]` as `&b[1]`; corrected in session 4, audit A1: a bare `b`
as an argument is not that node, the encoder collapses it to the array and other rules reject it) and is rejected, while the tree before this milestone verified it (its
encoder's refusal of `p ± c` and `&p[c]` was syntactic, on the argument's top node). So the sentences above
that say "exactly what the base did not accept" and "Part C changes nothing" are NOT true of the code for
that form. Not decided; the next session's first question to its advisor, before any code: **(2), the
recommended default:** drop (ii): an element address of any kind is accepted for a parameter the callee's
atoms and quantified clauses do not name (the clause's instance never takes that argument; the value form's
own rows apply at it); the rule is then the base's own `apply()` rule; it newly accepts `mu(a, b + 1, 3)`
and a formal named only by an `ensures` quantifier at an offset, so "Part C changes nothing" goes; its
acceptance criterion is round C-f's base-against-now table (accepted→rejected: 0; every rejected→accepted
pair has a failing twin); three pin rows and the `unnamed_*` rejection cases flip; it gets a short re-read
of its own. **(1):** the encoder refuses `p ± c` and `&p[c]` at the argument's top node as the base did, and
the shared predicate is reduced to (i); before calling that "exactly the base", check whether the checker
would then accept VIR that only the encoder refuses (then it needs (2)'s lowering evidence too). **(3), the
owner's:** keep the code, correct these sentences, the comments and the message, and list the cast form in
M8: it knowingly rejects a form the base verified.
**Two older internal errors stand behind the workaround** (the same round's S2; neither is this milestone's;
both fail closed; listed for M4.8 with note N1): (a) a CALL from code of a function whose `requires` applies a
callee with a quantified clause to a pointer parameter that no quantifier WRITTEN in that `requires`
subscripts, when the call's argument is not a variable (`f(a, a + 1, 4)`, also `g(a, 3)` with no offset
anywhere): "the pointer a quantified read subscripts is not a variable"; writing the quantified fact over that
parameter in the contract as well avoids it; (b) note N1 itself: such a callee whose clause has an unindexed
read, applied to a pointer variable in a `check`.
**Decided (owner, 2026-12-04, decision 4 of the re-plan: a finding that fails closed and is still open after three
audit rounds is pinned and committed): option (3).** The code stays; the sentences above that say "exactly what the
base did not accept" and "Part C changes nothing", the comments (vir.h about L1234, check.cpp about L6475, lower.cpp
about L29695), the checker's message and `internal/encoding.md` are corrected to say that an array or an element
address under a written pointer cast, passed for a parameter the callee's quantifier does not name, is rejected
although the base verified it; the form is pinned (`mu(a, (const int *)b, 3)` in a `check` and in a loop invariant)
and listed in M8. A pointer variable works.
*Done in session 4 (Commit 1, 2026-12-04; audit A1):* the comments in vir.h, vir.cpp, check.cpp and lower.cpp and
`internal/encoding.md` say what the code does; the checker's message now reads "the application of 'mu' passes an
element address (`p + c`, `&p[c]`, `a + c`, `&a[c]`, or an array or an element under a pointer cast:
`(const int *)b`), and the contract of 'mu' holds a `cerastes_forall` (line N): a function whose contract holds a
quantified clause cannot be applied to an element address (record 0065 item 10; M8). Apply it to a pointer
parameter or variable that holds the address instead (...)"; the pin is
`tests/memory/negative/ptr_spec_apply_cast_reject.c` (both modes, `unsupported_expression` at the two
applications). The rejection corpus and the regeneration show no other change.

**11. Question 343: the explicit row** (the owner, 448; 0028 item 11). Before a call, for each argument of
structure-pointer type, and before a `return` of a structure pointer: `permission`, "passes `&p[n]`, which
may point outside the structures this function holds" ("returns …"), asserting the `WF_S` that the callee's
`requires` (the function's `ensures`) states. **Uniform form first.** The narrow form (the row only in a
function whose body forms a structure pointer by an `ElemAddr` in value position) is built instead if the
uniform trial changes an existing test's outcome or takes one past 120 s (Flips X's table).

*As built (session 2, 2026-12-03; Part X; audit round X; questions 497 to 500, 503 and 504):*
- **The uniform form stands.** The row is written before a call's rows for each argument whose callee parameter is
  a pointer to a structure, and before a `return`'s postcondition rows in a function that returns one. Its formula
  is the callee's own (`wf_expr` over the argument at the callee parameter's type, null allowed, no guard: what the
  callee's `requires` states for that parameter and what Silicon's own check asserted there), and the result's is
  the function's `ensures`. It reaches the trusted heap routines too (`free(s)` of a structure pointer: their views
  are typed). The formula admits a null pointer and a pointer one past the last structure of its block (it states
  the member shape only below the block's length), so `sink(&v[3])` over `struct P v[3]` verifies. The texts:
  "passes `&p[n]`, which may point outside the structures this function holds", "returns …", the pointer spelled
  as the row's message spells it (`q - 1`, `&s`, `&q->w`, `h->q`; an array argument `v` as `&v[0]`); an argument or
  a result written as a `?:`, with a comma, in parentheses or by a macro is "passes a pointer, …", "returns a
  pointer, …".
- **The binding.** Where the argument is not a plain variable and the pointee's shape holds a quantifier (a
  structure with a member array of structures or a matrix member), the row is written over a fresh `Ref` local
  assigned on the line before it (`var b__<n>: Ref`, `b__<n> := <argument>`): Silicon refuses an address expression
  inside that quantifier's trigger (the first draft failed five older self-test cases with "is not a valid
  Trigger"). The local is assigned once, read by its row only, and has no map entry. A return's row is over the
  result and has no binding.
- **The flip is additions only** (question 503): rows, their map entries and the binding's two lines; no existing
  line changes. Proved by the exact inverse rule (with them removed and the map renumbered, each changed file equals
  its baseline byte for byte): 826 regenerated entries of 7,808 (425 test files: 389 under `tests/`, 36 doc
  examples) by 1,729 rows (1,637 at call arguments, 92 at returns) and 4 bindings; 340 of 3,725 VIR self-test cases
  by 431 rows and 13 bindings; nothing changed that was not expected. **The re-run of all 425 files (826 verify
  runs): every outcome as before, no ordinary test over 120 s.**
- **Where a line now reports twice** (audit round X, issue 2; question 497; fail closed): if the argument (or the
  result) is not provably well-formed AND the callee holds an atom on that parameter (`owns`, `reads`, `live`, a
  range), or is `free`, or the function's `ensures` has an atom on the result, the row fails first and the atom's
  own rows fail after it with their own messages: one report more than before (`own(&p[n])`: one before, now
  "calls `own`, which needs to own `p[n]`, without owning it" and "passes `&p[n]`, …"; a range callee two before,
  now three; `free(&p[n])`: `invalid-free` before, now with `permission` too). The driver prints a line's reports
  sorted by message, not in the rows' order. All the reports are true. No existing test has the shape; two new tests
  pin it. Listed for the owner's review with the alternative the audit names (no row where the callee's own
  unguarded atom row asserts the same formula: it narrows "Uniform" and needs its own argument for guarded atoms and
  for `free`). Where the row stands at a line whose older report had the same category, the printed text can change
  with no test noticing (a count-0 range callee's "calls `none`, which needs to own `(&p[n])[0..0)`, without owning
  it" is now the row's text, seen in a probe). **No existing test's printed text changed:** the 216 must-fail files
  among the 425 (422 runs, both modes; the five long-tier ones were not run and have no such row) print no Part X
  message, and the six `console` blocks that quote one of the 13 changed must-fail doc examples still equal what is
  printed.
- **Listed limits, each fail closed (an internal error, exit 3; M4.8 unless the owner answers question 499
  otherwise):** a pointer formed outside the structures the function holds that is a LEAF of a structure passed or
  returned by value (`takes((struct H){&p[n], 0})`, `return (struct H){&p[n], 0};`) still ends in Silicon's own
  check: this item names arguments and results of structure-pointer type, and a row for leaves would change the
  Viper of existing programs beyond what Flips X pre-approved (the owner's question 499); it is the form written
  in place: through a named local (`struct H h = {&p[n], 0}; takes(h);`) the store is reported (`lifetime`), as
  before. Older than Part X and
  unchanged by it: a correct call whose argument holds a conditional, to a callee whose shape quantifies
  (`gw(&v[c ? 1 : 0])` over a structure with a matrix member: "'if' cannot be used in patterns"; its cure, passing
  the bound local as the call's argument, is not taken while the lint does not read the binding: question 500);
  `sinki(&p[n].x)` after its right `out-of-bounds` error; a loop-assigned `int *` passed or returned in a correct
  program (a false `lifetime` and an internal row: Part D's facts, question 460).
- **The leaves of a by-value structure: "Flips X2"** (the owner, 2026-12-03, in session 3's dialog, question 499:
  "This session, as \"Flips X2\""; amended before its code). The same row is written for each structure-pointer
  LEAF of a structure passed by value (before the call's rows, after the argument rows above) and of a structure
  returned by value (before the `return`'s postcondition rows): `permission`, with the leaf spelled as the
  argument's member (`h.q`; for a structure written in place, "passes a pointer, …"), asserting the `WF_S` the
  callee's `requires` (the function's `ensures`) states for that leaf, null allowed, with the binding of the
  paragraph above where the pointee's shape quantifies. It removes the internal error of
  `takes((struct H){&p[n], 0})` and `return (struct H){&p[n], 0};` (the limit listed below, which then goes).
  **It changes the Viper of every existing program that passes or returns a structure with a structure-pointer
  leaf by value, by additions only** (the owner's answer is the approval; the proof is Flips X's: the exact inverse
  rule, every changed test re-run with its outcome and its printed messages compared; a changed outcome stops the
  flip and goes to the owner). Its own snapshot and its own commit, after Part C's. Leaves at any depth of the
  value (a nested structure's pointer leaf) are in; an array member's elements follow the by-value limit of
  question 309 (at most 7 array elements). If the trial shows a form whose row cannot be written as the callee's
  own formula, that form stays the listed limit (M4.8) and is said here.
  *As built (session 4, Commit 2):* no form was left as the limit. The rows are written after Part X's argument rows
  (a second pass in `struct_pointer_rows`) and before a `return`'s postcondition rows, one per structure-pointer
  leaf of each by-value structure, at any depth and for each element of an array member; the formula is `wf_expr`
  of the leaf at its type (what the callee's `requires`, or the function's `ensures`, states per pointer leaf), null
  allowed, no guard. The binding is a separate `bl__<n>` local (its own counter, so Part X's `b__<n>` are not
  renumbered) with an `internal` obligation for its place. A leaf whose value is read from memory is spelled by that
  read (`h.q` for a structure variable, `v[1].q`, `ph->q`, and `h.q` also inside a structure written in place,
  `(struct H){h.q, 0}`); any other leaf is "a pointer" (an address formed in place, a plain pointer variable written
  in place, a call result; audit A2). The bound row (`bl__<n>`) has no failing case: from C it cannot fail alone (a
  pointee whose shape quantifies cannot be the base of a range or of `p + 1`/`&p[n]` today), as Part X's `b__<n>` row
  (the next bullet); a VIR-level failing case is added with Commit 5. A leaf whose callee also holds an atom
  on it reports twice at the call, as Part X's arguments do (question 497's shape: "calls `takes`, which needs to own
  `*h.q`, without owning it" and "passes a pointer, ..."; both true). Not read, as for Part X: the `pure`
  application path and `wf_method`; a non-structure pointer leaf (`int *`) gets no row, as an `int *` argument gets
  none. The listed limit of the previous bullet ("a LEAF of a structure passed or returned by value ... still ends
  in Silicon's own check") is gone.
- **The quantified row's failing path** is reached from C only together with other errors on the same line (a
  loop-assigned pointer to such a structure): it has a verifying test and no one-error failing test; a failing pin
  is written with Part D, whose items 12 and 13 change that line's rows.
- **The VIR self-test** counts hits of an expectation that names no message without the Part X rows
  (`is_struct_pointer_row`: a `permission` row whose message starts "passes " or "returns " and ends with the
  phrase), so that older cases' expectations stand unedited; an expectation meant for the new row names its message.
- **The lint needed no change** (item 25): the quantified row is admitted and pinned by the existing structure
  rule (its subject is always a variable, the result or a bound local); no rule reads a body's plain `assert` or
  the binding's lines, which is harmless because Silicon's check of the callee's precondition still asserts the
  same formula; the admissions are pinned as tests (`PartXRowTests`, `test_listed_admission_*`; S9's).

**12. A function that assigns its range parameter** (question 237; the owner, 467). *(S51 (d), the expected branch:
a loop that steps the body copy of a range parameter verifies with the range place over the formal, `old(p)` in
the invariant, and a twin whose pointer leaves the range fails once at the access.)* Every `requires` range
atom of a pointer parameter is a range place, assigned or not: its base is the formal, which never moves. A
read or write through the moved copy is framed by the interval test and by nothing else. **This changes the
Viper of existing programs** whose function assigns a range parameter and has a loop (they verify today
when the loop does not use the parameter): Flips D1, its own commit. The narrow form (a range place for an
assigned parameter only in a function with a loop that reads or writes through that parameter's copy) is
built instead if the uniform trial changes an existing test's outcome or takes one past 120 s.

**13. A walking pointer.** *(Answered: the owner's answer to question 460 is "Follow recommendation", option 1:
the automatic `WF(q)` conjunct only for a pointer that a loop assigns with the new forms, and no existing
program's Viper changes. Narrowed by item 1's amendment of 2026-12-04 to one local copy of a range parameter
stepped by `++`, after a probe of whether the counter form `q == a + i` needs any new rule; Part D, session 4.)* **S51 (c), the expected branch:**
the user's invariant `p <= q && q <= p + n` in item 7's meaning (one block, ordered) with the loop's guard places
`q` inside the range, but does not carry `*q`: Silicon also needs `q == loc(block_of(q), offset_of(q))`, which an
automatic `WF(q)` conjunct for a pointer the loop assigns gives (about 8 s alone; a twin without it fails once at
the permission row). Stating that fact as part of an ordering's meaning works too; the lower bound is needed, the
upper bound comes from the guard. A pointer local or parameter copy that a loop steps is related to its range by
the user's invariant (`a <= q && q <= a + n`; `cerastes_old(p) <= p && …` for a stepped parameter). What a
dereference `*q` then needs beyond that invariant (that `q` is the cell at its block and offset) comes from
the place S51 (c) names, **without changing the Viper of any existing loop**: by default a `WF` conjunct in
the automatic invariant for a pointer the loop assigns through item 2's or item 6's forms (the heap-only
conjunct of record 0047 item 10 already covers heap programs).

**14. `cerastes_old` in a loop invariant, and a range atom written in one.**
- `cerastes_old` (question 260): record 0061 item 12's design as written: a place `old` accepts in an
  `ensures`, rooted in a pointer parameter the function never assigns and never takes the address of, or a
  by-value parameter (its entry value, the pointer parameter's own entry value included: `cerastes_old(p)`);
  lowered as Viper's unlabeled `old(…)`; its framing an obligation line (`permission`: "this loop invariant
  reads the entry value of `p[i]`, which the function's `requires` does not own"); under a quantifier's
  binder inside the function the quantifier names; not in a measure, not in a `check`; each refused shape
  with a message of its own. As a quantifier's *argument* it stays rejected (M8, question 443 (b)).
- A written range atom (`owns_range(q, m)`, `reads_range(q, m)`, an element atom) in a `CERASTES_INVARIANT`,
  `q` a pointer local, a parameter copy or item 8's base: S52 (c)'s row. Expected branch: the conjuncts of a
  range place under the atom's guard (the `WArr` shape), the amount taken from the first slot at loop entry,
  an empty range holding the liveness fraction only. **Fallback, by the table:** it stays rejected, its text
  re-pointed to M4.8 with question 79's written atoms on moved pointers.
- *S52 (c) and (d), session 2 (both on the expected branch; nothing is built from them before Part D, and each
  finding below is a fact for Part D's briefing, not yet a rule the owner or the advisor has read):* **(c)** the
  written range verifies at loop entry, at the back edge, for an empty range and for a stepped base, and its twins
  fail at marked rows. Two things the shape needs that this item did not state: **the amounts conjunct is guarded by
  a non-empty range** (`m > 0 ==> aw_v > none && aw_d > none`: unguarded, the entry rows fail for an empty range),
  and **a written range atom over slots that an automatic range place already carries double-counts** (the fixture
  `s52_c_written_range_double_fail` fails at Silicon's own invariant check: a mis-lowering), so record 0064 item
  15's "not automatic" test is not optional for a range atom (with its conjuncts under that test the atom verifies
  beside the formal's place, a stepped base included: scratch runs, the fixture cap being full); the spike's reading,
  not tested further, is that for a pointer local copied from a range parameter the atom then reduces to a
  containment check against the place, and that the carrying shape is needed only for a block no automatic place
  holds. Not run: a written range atom under a guard, at an offset base inside a loop, two written atoms of one
  block, a heap array behind the pointer. A function that steps its base and returns the whole
  entry range needs item 12's place over the formal with `cerastes_old(p)`, not the written atom. **(d)** the
  tutorial's `inc_all` verifies with Viper's unlabeled `old(…)` in both invariants; its off-by-one twin fails once at
  `invariant-entry` only when the function requires `n >= 1` (the tutorial's twin states it); the obligation line
  for `old`'s framing is redundant where the loop's frame rows assert the same range (the program verifies without
  it, and with both the frame row reports first).
- **Decided before the code (session 4, 2026-12-04; item 1's amendment; the il-analyst's study
  `internal/pending/m4.5e2/s4/d3-design.md`, settled with the advisor):** accepted is exactly `cerastes_old(P[K])`
  inside the `pure` function that a `cerastes_forall` in a LOOP INVARIANT names (not a `check`), P a pointer parameter
  of that function and K exactly its bound variable (the read class `a[k]` of record 0061 item 7; not `a[k + c]`, not
  an index from a trailing argument), where the argument bound to P at the invariant is a pointer parameter of the
  verified function that the function never assigns and never takes the address of, and that has a `requires`
  range atom. *Why the last condition:* in the loop the invariant names the parameter by its local, so the unlabeled
  `old(...)` of a read through it is the entry value of `a[k]` only while that local still holds the entry pointer;
  the test is made in `check.cpp` (the encoder meets the invariant before the body's assignments). **Lowering:** the
  read's value is wrapped in Viper's unlabeled `old(...)`, as S52 (d) wrote it; without the wrap `a[k] ==
  cerastes_old(a[k])` would be a tautology, so the lowering and the VIR check land together, with a self-test case
  that shows the `old(` in the lowered text, before the encoder's gate opens (the order: lowering, check, encoder).
  The framing obligation line (`permission`: "this loop invariant reads the entry value of `a[k]`, which the
  function's `requires` does not own") is built; audit A4 decides whether it stays beside the loop's frame rows.
  **Stays rejected:** `cerastes_old` written directly in a loop invariant (the three pins
  `old_loop_invariant_reject_{cell,elem,scalar}.c` keep their two diagnostics and their `expect:` lines; only their
  `Pins:` comments are re-pointed to M8, a fail-closed deviation from "a message naming M8"); under a binder in a
  `check` (as today); under a binder in an invariant in any other shape (a by-value parameter, a cell `*p`,
  `a[k + c]`, a trailing-argument index, a member or a structure element), with a new `unsupported_annotation`
  text naming M8; over a pointer the function assigns or takes the address of, with a `check.cpp` text naming M8
  (items 12 and 14); as a quantifier's argument (question 443 (b)); in a measure. Only the macro spelling is built
  (`cerastes::old` in a `pure` body stays refused by the front end's own check). Expected regeneration differences:
  none (the form was rejected).
- **Amended before the fix (session 4, audit A4, issue 1; fail closed):** the first build reused the loop's own
  framing row for the entry read, re-worded, on the premise that the loop's places are the `requires` range atoms of
  unassigned parameters. That holds of range places only: the row and the value and flag chains range over every
  place of the loop (cells, loaded places, heap places, written atoms), so a program whose loop holds the slot
  through a place the entry state did not own ended in an internal failure (Silicon's own well-formedness check of
  `old(...)`; probe f12b, a trusted callee handing over the cell), and one whose `requires` owns the slot through
  another atom got a false sentence (probe f15). Neither verified a wrong program (Silicon checks permission in the
  old state; every hit condition under `old` is heap-independent). **The entry read's value chain, flag chain and
  framing row range over ENTRY PLACES only: the function's `requires` range atoms over its formals** (the formal never
  moves). The framing row is then the obligation line, worded "this loop invariant reads the entry value of `a[k]`,
  which no range of the function's `requires` owns" (re-read A4r: the wording above, "does not own", would be untrue
  for the next case). An entry read owned at entry only through a cell atom or a loaded place is reported by that row
  although the program is correct (fail closed; M8; pinned). The
  current-state read in the same clause keeps the loop's framing. **The element types:** the encoder accepts an
  element of any integer type (an enumeration, `long`, `unsigned`, `unsigned char` included) or `bool`, as an
  `ensures` does (audit A4, note 3: no wrong result; write twins fail).
- **D2 (item 13 as narrowed), session 4's probe:** a pointer walk over a range parameter whose loop invariant ties
  the pointer to a counter (`q == a + i && 0 <= i && i <= n`) verifies with no new rule (the model's `loc_inv` gives
  `q`'s well-formedness from the equality), and its off-by-one twin fails once at the access; so item 13's automatic
  `WF(q)` conjunct is NOT built. An ordering alone (`a <= q && q <= a + n`) or a difference (`q - a == i`) as the
  only tie still draws a false `permission` report at `*q` (fail closed; M8 with item 13's rule).

**15. Global initializers with an offset.** *(P86 (h), the expected branch: a `ck_address` with a byte offset and a
non-null subobject path for `&g[k]`, `g + k`, `&s.a[k]`, `&g[N]` and a member's decay, alike in both modes; `&g[-1]`
is the front end's #175; a cast keeps the offset.)* A pointer global, `static` local, array element or structure
leaf may be initialized with `&g[k]`, `g + k`, `&s.a[k]` or the decay of a member array, `k` a constant with
`0 <= k <= N`; `program_start` states the cell's value as `loc(B, k)` of the target's block (the member's
block for a member array). The byte offset is converted by the element size the front end reports, and an
offset that is not a multiple of it is rejected.

**16. Heap arrays: the size and the view** (amends 0047 items 2 and 11). *(Question 453 is moot: the re-plan of 2026-12-04 sent
`calloc(n, sizeof(T))` with its zero line to M8 (item 1's amendment), so this item's `calloc` sentences are M8's
design. Built in session 5 only as item 1's amendment narrows it: see "As built (session 5)" at the item's end.)*
- **Accepted sizes** for a `T *` target (`T` not a character type): a product of exactly two factors, one of
  them the element size (`sizeof(T)`, `sizeof *p`, or a constant equal to it) and the other the count, in
  either order, each encoded through its original expression with every existing check kept; `calloc(n,
  sizeof(T))` and `calloc(sizeof(T), n)`; and today's one-object forms. The count is any integer expression
  whose value is non-negative; its conversion to `size_t` and the product keep record 0022's checks (P86 (g)
  names the row a negative count draws). Still rejected: a bare constant that is not `sizeof(T)`, a bare
  variable, a count of more than one factor, a size that is not syntactically a multiple of the element
  size.
- **The view** of a counted call takes the count: `(n: Int) returns (res: Ref)`, `requires 0 <= n`, and its
  block part states `len(block_of(res)) == n`, the token, the liveness cell and, **quantified over `0 <= k <
  n`**, each cell's permissions and `flag ==> range`; `malloc`'s flags stay unknown; `calloc`'s add **the
  quantified zero line** (flag set and value zero over the same range), which lifts the limit of 24 values
  (question 354) for a counted view and for an array member above the cap. A structure accepted today with
  at most 24 values keeps its per-element clauses (no existing Viper changes: question 453). The view's
  reason text says "an array of `T`", and the cache key tells a counted view from a one-object view. A count
  of zero gives a block of length zero (C23 7.24.3: null, or a pointer that is not used to access an object).
- **The front end's trees** (P86 (g)): every spelling of the table has a tree; a constant keeps its original
  expression (`enk_sizeof`, `enk_alignof`, `multiply`, `cast`); `2 * sizeof(int)` is one constant whose `expr` is
  the `multiply`; `malloc(n * 4)` is an `int` product then a `cast`. **A negative `int` count already draws record
  0022's `conversion` row** at its conversion to `size_t`, so no `0 <= n` row is added.
- **Sound because** the model of 0028 item 2 interprets a fresh block of `len` n; the count is the
  mathematical value of the count expression, and a wrapped product was an error before the view was called.

**17. `free` of an array block, and the rows that become reachable** (amends 0047 items 4 and 6). *(Answered: the owner's answer to
 question 454 is "Follow recommendation", option 3: decide by measurement. Spike S53 (session 5) timed both forms
 and the faster is built: see "As built (session 5)" at the item's end.)*
- **A pointee type is array-allocated in a unit** when the unit holds a counted view call, a `realloc` or
  an aligned form for it, or a counted block site of it, called or not; the test is on the VIR type that
  names the value fields (record 0032: `long` and `long long` share one). For such a type, in that unit, the
  deallocation view and the free rows are **length-generic**: the token and offset rows as today, then one
  marked range row per field over `[0, len(block_of(p)))` ("frees `p` without owning all of it",
  `invalid-free`) in place of `len == 1` and the per-cell rows. **Every other program keeps its Viper byte
  for byte.**
- An uncounted `owns_block(p)` keeps meaning one object. In a unit where the type is array-allocated, the
  rows that state `len == 1` for it are user rows: at a call or a return through an uncounted block site,
  `permission`, "passes `p`, which may be an array of objects, where one object is owned"; at a store into
  an uncounted owner, `permission`, "owning `v` receives the start of an array; write `owning(n)`".
- **Sequencing** beside a call that holds an array block uses the range form of 0028 item 13. **Leaks** are
  unchanged (one token per block). **`free(p + 1)`** is `invalid-free` at the offset row, with its C test.

**18. An owner never holds an interior pointer** (re-argues 0059 item 10). The three owner value rows are the
rule: a value stored into an owning local, global or member is null or the start of a block whose token the
function holds. The record lists every write path to an owner (an assignment, an initializer, a compound
assignment and `++`/`--` of item 6, a store through a cell, an assignment inside an expression, a call
result, `p = realloc(p, …)`, a structure copy) and names the function in which each reaches a value row;
the audit round checks the list against the code. **As built after session 1 (audit round B, finding 3; question 483):
the list is not complete.** A store through an `int **` alias into an owning MEMBER (`&s.q`, `&p->q`) or an owning
GLOBAL (`&g`), the step `(*pp)++` included and the older `*pp = &(*pp)[1]` too, reaches no value row at the update
(`owner_alias_rows` covers address-taken owning locals only; the `Store`/`StoreE` paths recognise owners by a
`MemberAddr` or `GlobalAddr` address). In straight-line code every consumer of the interior value reports it: the
hand-back (`permission`), an `owns_block` callee, `free` (`invalid-free`), the end of scope and `main`'s end (`leak`).
**The loop probe (short read B2, question 485) found no missed leak, for a reason other than the one this record and
record 0059 item 10 gave:** each loop-carried exemption term without an offset conjunct exempts exactly the token the
loop's invariant carries, under the same guard and slot (owners against `owner_invariants`, written sites against
`wblock_invariants`, places against their `acc` conjunct), so these terms carry a token and never drop one; and every
row where a token leaves the function's accounting (the leak exemption at an `ensures` site or at `main`'s end, the
hand-back by `ensures`, the entry and back-edge rows of synthetic and written sites, `owner_invariants`) carries
`offset_of == 0`. So an interior value in an owner is reported wherever its block would leave, in a loop as in
straight-line code (B2: `cm3`, `cg3`, `cp3`, `mn_null` and their twins). The premise "every owner update passes a value
row" is false as built (an alias store keeps the held ghosts stale), and the conclusion stands on the argument above;
a stale held ghost only adds false alarms (a correct free-then-`malloc` through the alias is reported). **This is a
trap for Part H1's re-argument (session 4):** the argument must be re-checked for n-slot blocks. On that rule the loop exemption terms without an offset
conjunct, `flag_follows`' premise and the ending leak rows stay as they are, each with a C test that an
interior value is refused at the store. **`owns_block(&p[i])` and `owns_block(p + i)` are rejected at the
annotation** ("an element is never the start of an allocation"). So is `owns_block` of the address of a local object (a local array's
decay, `&s.q` of a local structure's member): no allocation starts there, and the rejection names no session
(question 471). `owns_block` of an element's value (`owns_block(a[1])` of a local array of pointers,
`owns_block(a[1].q)`) is item 1's M4.8 row.

**19. Loops over an array block.** *(Follows item 17's open question 454.)* A loop that touches memory takes a block the function holds through a
pointer local or an owner as a range place over `[0, len)` of the block at the holder's loop-entry value,
with record 0059 item 8's rows (the marked entry rows, the conjuncts, the back-edge rows) beside the token
and liveness carriers of 0047 item 10. **Whether a holder holds one object or an array is not known
statically, so in a unit where the type is array-allocated every holder of that type takes the
length-generic place** (item 17's test); elsewhere the one-cell place stays as it is. S53 (e) is its row.

**Decided before the code (session 5, 2026-12-05; Part H1 as item 1's amendment narrows items 16 to 19).** From the
design notes `internal/pending/m4.5e2/s5/h1-design-il.md` and `h1-design-edg.md`, spike S53 (the "Taken" table) and
the advisor (the element types; the owner and borrow lines).
- **The one accepted spelling.** `(T *)malloc(n * sizeof(T))`: the size is the IL product `multiply(count, sizeof(T))`
  with the `sizeof` on the right, of a type identical to the cast's pointee (typedefs skipped); `T` one of
  the eight standard integer types `short`, `int`, `long`, `long long` and their unsigned forms (not a
  character type, `bool`, an enumeration, a floating type, a pointer or a structure); the count any integer
  expression that is not itself a product (item 16: a count of more than one factor stays rejected) and has no call,
  assignment, increment or `volatile` read (it is read twice: once by the product's rows and once as the view's
  argument, so the two reads must give one value; a `volatile` object is refused today where it is declared), an
  explicit `(size_t)n` included. The product and the count's conversion to `size_t` are encoded through `expr()` with record 0022's rows (a negative `int` count draws
  `conversion`, an unbounded `size_t` count draws `overflow`), and the call is `(product, view(count))`, so both rows
  come before the view (trap T9). Every neighbouring spelling is refused at the call's C line with its own text naming
  its home: a bare variable, `sizeof(T) * n`, `n * sizeof *p`, `n * 4` and other products, `sizeof` of another type, a
  constant size other than `sizeof(T)` (a literal count: `malloc(2 * sizeof(int))`), a count that is a product, an
  effect in the count, `calloc`
  of a count, `vlibc_malloc` of a count (M8); a character element type (M4.6); a pointer element type (M4.8); a
  structure (M8; M4.8 for the three kinds of item 1's table); any other element type (M8).
- **The counted view** (item 16, traps T3, T4). VIR: the view's `ensures` is `r == NULL || owns_block(r, n)` where the
  `OwnsBlock` atom carries the count in `Expr::b` (the VIR printer shows it), an `Int` formal `n` of the view, with
  `requires 0 <= n` (provable at
  every call: the argument is the count after its conversion row). `check_program` accepts a counted `OwnsBlock` atom
  only on the result of a bodiless, trusted, platform (not vlibc) allocation view with `result_init` ref-to-uninit, of a
  pointer to an element type above, and nowhere else (items 21 and 22 stay M8). The encoder's view cache is keyed by
  (routine, pointee, counted) and the counted view's reason text says "an array of `T`" (T3); a counted view without
  its count cannot be built (T4). The lowering writes `len(block_of(res)) == n` and, over `0 <= k < n`, each cell's
  permissions and the range line under the flag; `Uninit` mode (no flags conjunct). A count of zero gives a block of
  length zero with a token: freed or leaked like any other.
- **Array-allocated** (item 17's test) is computed once per unit before any function is lowered: the element types of
  the unit's counted atoms, keyed by the VIR integer type (record 0032: `long` and `long long` share one). With none,
  every new branch is dead and the unit's Viper is byte for byte as before.
- **Form of `free`** (question 454, S53): **per type** (item 17's first form). On 22 existing scalar heap programs,
  Silicon CPU-seconds (min of 3) were 212.9 per type against 237.1 to 255.6 for three uniform variants (11 to 20 %
  more; up to 2.2 times on one program), and the uniform loop place as item 19 words it turned three of them into false
  alarms. The rule fixed before the numbers (uniform only if at least 15 % faster) gives per type.
- **The rows of an array-allocated type** (item 17 as built): `free`'s token, offset and liveness rows stay, in that
  order, then one marked range row per field over `[0, len(block_of(p)))` (`invalid-free`, "frees `p` without owning
  all of it"), in place of `len == 1` and the per-cell rows (trap T1); the deallocation view's `requires` states the
  cells over the same range. Sequencing registers one range access for such a `free` (trap T2). An offset row stands
  before every new row that reads a token (trap T6).
- **`len == 1` becomes a user row everywhere it is stated for an array-allocated type** (item 17, extended: the code
  states it at more places than item 17 names): a call to an uncounted `owns_block` callee ("passes `p`, which may be
  an array of objects, where one object is owned", `permission`); a return under an uncounted block `ensures`
  ("returns `p`, which may be an array of objects, where its contract promises one object", `permission`); the three
  owner value rows (an owning local, global or `static` local, member: "owning `v` receives the start of an array: an
  owner holds one object (an owner of an array: M8)", `permission`, after the existing offset-and-token conjunct); a
  written `owns_block` site's and an owner's loop entry and back edge ("this loop's invariant takes `p` as one object,
  but it may be an array", `permission`). So an owner never holds an n-slot block, and the `internal` rows of trap 8
  are unreachable.
- **Item 18 re-argued for n slots.** The owner value rows refuse an interior pointer (`offset_of == 0`) and now an
  n-slot block (`len == 1`) on every write path the record lists; the `int **` alias store into an owning member or
  global still reaches no value row (as built after session 1), and its consumers report it: free's offset row, the
  uncounted callee's and the return's `len == 1` rows, the loop entry rows, the token-based leak rows. Each consumer
  has a must-fail test with an n-slot block; one that verifies is a stop. `loop_token_exemption`'s terms stay without
  an offset conjunct (trap T5). `flag_follows` returns no conjunct for an array-allocated pointee (trap T7: no n-slot
  block reaches an owner, so "match the slot" has nothing to match; dropping the conjunct can only add a false alarm;
  S11 removes that early return: item 19, "Amended by S11").
- **Loops** (item 19): a pointer local (not owning, not address-taken) of an array-allocated element type takes one
  range place over `[0, len(block_of(bound)))` of the block at its loop-entry value. The place is on only where the
  function holds that block's token (a pointer into a local array, a global or a range parameter keeps today's places),
  no slot is ever held by two places (it is disjoint, BY BLOCK, from every other place of the type: one-cell places,
  range places, array parts and owners; S53's F3: a guard by pointer is not enough), and it carries the AMOUNTS held at
  entry, not full permission (S53's F1: a holder without the cells' permission must not fail a full-permission entry
  row). Its rows are those of the array part of a heap place today: entry rows, the invariant's permissions at the
  entry amounts, flags kept, the range under the flag, values kept where no write reaches, and the back-edge rows.
- **Owners never hold an array.** `owning(n)` is M8 (items 21, 22), so storing an n-slot block in an owning local,
  global or member is reported (the `len == 1` user row above); a program that keeps an array in an owner is M8's.
- **A borrow of the block is no new rule.** Passing `p` to a callee that requires `owns_range(q, n)` is the range rows
  of record 0060 as for any range: the elements are lent and given back, the token stays with the caller (a callee
  that keeps them leaves `free` to report "frees `p` without owning all of it"). The plan's "passing the block to a
  callee" (not built) is the hand-off of the whole block with its token, which the `len == 1` user row reports. A
  pair pins it: a borrow that verifies and a consume followed by `free` that fails.
- **Loud first.** Before the size check opens, each site above raises an internal error for an array-allocated type
  (reachable only from a VIR self-test case); each is replaced by its rows in the same part.

**As built (session 5, H1's first commit).** Built in four steps, each with VIR self-test cases (51 new lowering cases,
4,162 in all): the counted atom and the checker (its rule is narrower than the paragraph above: the view has exactly
one parameter, one `ensures` clause and no other permission atom, on which the readers table
`internal/pending/m4.5e2/s5/ownsblock-readers.md` rests), then every site made loud, then the rows, then the loop place,
and last the encoder. The loop place's guard is the token place's guard and a token ghost `perm(tok) > none` taken
at the loop's entry, before any other snapshot; user invariants that read the block (`cerastes_forall(f, p, i)`) frame
their reads through the place. The encoder peels the generated conversions around a folded `sizeof` (a `long long`
count wraps it in a second constant), never a written cast. **What the runs showed:** a use of the block after
`free` is `lifetime` (the liveness row fails first, as for one object); the marked range rows of `free` (trap T1) and
the range row of sequencing (trap T2) stand behind the liveness rows, so in every C program tried they are the second
row to fail, not the first, and the self-test's text checks pin their shape; the elements of a block from `malloc`
have no value, so they are written before they are lent to a callee that takes a range (record 0042's
`ref_to_uninit` read rule refuses a contract that reads through a marked range). **Proofs:** every existing program's
Viper and map byte for byte (8,188 files against session 4's final regeneration); no rejection lost or changed
(`scripts/rejections.py`); the five size pins keep their category and line, with texts naming M8. Spike S53's
programs, the design notes, the S53 report and audit round H1 (no blocking finding; four should-fix items, taken in the
next commit) are in `internal/pending/m4.5e2/s5/`.

**As built (session 5, the audit's fix batch; audit round H1).** (1) The loop place's disjointness from another root's
places reads `root != null ==> block_of(B) != block_of(root)` (only where the range place exists): a null root holds no
place (each of its places is guarded by `root != null`), so a correct loop beside a pointer that may be null at entry
verifies (`tests/memory/heap_array_loop_earlier_null.c` and the owning-global pair). (2) **A limit, pinned with M8 as
its home (fail closed):** a pointer local of an array-allocated element type whose block's token the function does not
hold at the loop's entry, and that no other place covers (a pointer into a heap structure's `int` member while the
loop does not name the structure pointer, in a unit that allocates `int` arrays), gets no place in the loop, so its
access is reported (`tests/memory/negative/heap_array_loop_struct_member_ptr_unit.c`); the same function verifies in a
unit without an `int` array, and naming the structure pointer in the loop is the workaround (lifted by "Amended by S11"
below). (3) An effect inside a compound literal in the count is refused by the encoder with the effectful-count text.
(4) The whole-block deallocation view carries its own reason text ("the whole block of `T` elements, every element
owned"), set by the lowering, which knows the unit is array-allocated; the lint requires it.

**Amended by S11 (2026-12-21, before code; as built: the paragraphs after 19c; the row "The loop place of a pointer into a heap structure's member"; the
owner's answers to Q1 of M4.5e2 session 5, "Fix this before M4.8", and to question 751).** The limit of the paragraph
above, point (2), is lifted, and two residuals of the token places' guards are closed.

**19a. The cell place.** A pointer local that this item gives a range place (not owning, its address not taken, used by
the loop, no holder, its pointee type T array-allocated in the unit) **also takes the cell place that decision 0047 item
10 gives a pointer local where T is not array-allocated**: the one cell `*B` (`B` the variable, or its entry ghost `hb_`
when the loop assigns it), at the amounts held at the entry (`kv_<tag> := perm(B.v_T)`, `kd_<tag> := perm(B.d_T)`), with
that place's value and flag snapshots, its four invariant conjunct kinds and its back-edge rows, unchanged in form. Its
guard is the conjunction of:
1. `B != null`;
2. **`!tk_<tag>`**: the function does not hold the token of B's block at the loop's entry (this item's ghost);
3. every conjunct the cell place has in a unit where T is not array-allocated: apart by receiver from every other value
   place of the field and from every cell; outside every range place of the field (record 0060 item 11); the owners'
   entry terms (records 0052 item 3 and 0054 item 3); apart by block from each array part of another structure (record
   0064 item 15);
4. for each range place H of this item that belongs to **another** root and the same field: `G_H ==> block_of(B) !=
   block_of(B_H)`.

Every reader of a value place treats it as it does in a unit without the array (the holders' case splits, a user
invariant's read chain and `uninitialized` clause, the written sites' rows, the owners' flag clause): the site table
below. The variable's token and liveness place is unchanged (it carries `kt` and `kl` whichever place is on); so are
holders, owners, the range place and every unit in which T is not array-allocated.

*No slot is held twice.* Against its own range place: conjunct 2 is the negation of that place's `tk`. Against another
root's: conjunct 4, which conjunct 2 also implies (a slot of H's block has that block's token, held where H is on; every
`tk_` ghost is read in one permission state), stated on its own so that a reader of the Viper sees it (question 754).
Against every other place: conjunct 3, the argument of a unit without the array. A cell place that is on where the
function holds nothing has the amounts `none`. The place adds no permission: each amount is what the function holds at
the entry; the guards read the entry ghosts and, for an owner the loop writes, record 0054 item 3's current-value term;
and Silicon proves the invariant at the entry and at the back edge, so two places on one slot fail the entry check.
Where the token is held and the token place's guard is false, both places of B are off, as before this amendment: the
block is the carrier's whose guard turned it off (an owner, an earlier root); if no carrier holds the cell the loop loses
it (fail closed).

*The claim (tested by the unit-switch sweep, question 755).* Giving a heap unit an unrelated counted allocation changes
no outcome of a function with a loop, except through item 17's rows outside the loop's places and clauses (the per-type
`free` rows, the `len == 1` user rows).

*The sites (table T-A of S11's plan; `internal/pending/s11/s1/il-analyst-report-1.md`):* the place's own guard and
value list in `loop_places`; the pairwise guards against another root's range place (conjunct 4, where a pointer local's
place and a whole-block place of its own type were skipped together); a user invariant's read chains. Every other reader
(the splits against holders, cells, arrays and ranges, the snapshots, the invariants and the back-edge rows, the
resolution of written atoms) already tests whether the place has a value and follows without a change. Four points go
beyond "as in a unit without the array":
- **A user invariant's read chains (value, flag, framing) take conjunct 2 as well**: the arm of the cell place reads
  `!tk_<tag> && q == B && kv_<tag> > none`. Without it the arm would claim a read the range place frames, since `kv` is
  the entry permission whichever place is on. So where the token is held, the cell place and its arms are off; what is
  left there is the apart conjunct on later places (kind 2 below) and the next point.
- **`flag_follows` loses its early return for an array-allocated pointee** (trap T7, "Decided before the code (session
  5)", item 18's bullet, amended). The clause it adds is the one a unit without the array has (record 0054 item 3 (e):
  the owner's flag follows the block a place held at the entry). No n-slot block reaches it: it is stated for full owners
  only, whose carrier states `offset_of == 0` and `len == 1`, with the `len == 1` user row at the loop's entry and its
  back edge. It is an invariant and an ending row, proved and never assumed. It is not under `!tk_<tag>`: it reads the
  entry snapshots, and is needed where the token is held (`tests/memory/owning_loop_handoff_read.c` fails with
  `uninitialized` beside an unrelated `int` array without it; its pair in a unit with the array:
  `heap_array_loop_owner_handoff_read.c` and `negative/heap_array_loop_owner_handoff_read_uninit.c`).
- **The split `B == R` between two pointer locals' places** stays wherever it stood: it was written for two places without
  a cell of any two types, so its condition keeps that case beside the new one (an `int *` and a `char *` in one loop).
- **The new case splits against an array part of a structure** stand after the splits of the parts and the holders, so
  that no line of the older text moves.

*The Viper it may change (what the build is held to; "As built (S11)" says what the proofs showed).* Only programs that
assign a `tk_h<k>` ghost change (38 of the suite's); no line of such a program is removed or moved; and each added or
changed line is one of:
1. the cell place's own lines: the declarations, snapshots, invariants and back-edge rows that name its `kv_`, `kd_`,
   `vs_` or `ds_` (a written site's hold rows and the owner's flag clause included);
2. the guard of another pointer local's place that gains the apart conjunct against `B`;
3. an empty case split `if (C) { }` with `B` or its block as an operand;
4. a user invariant's read chain, its `uninitialized` clause, its framing assert, or a written atom's row, that gains one
   arm, disjunct or conjunct for the place;
5. the separation invariant of a written `owns_block` site or a written array part against the cell place, and its entry
   and back-edge rows (records 0054 and 0064), as a unit without the array has them. No program with a `tk_h` ghost has a
   written site today, so none of the 38 is expected to show this kind; a self-test case and a pair of tests are to pin
   it.

**19b. A null test on the other root (questions 751 and 756; built in this row's Part B).** Wherever the guard of a
token place, the pairwise guard of two heap array places, or the guard of a value place against a heap array part says
that this root's block is not the block of another root O, it reads `O != null ==> block_of(A) != block_of(O)` (for a
part, `O` is the pointer the part's first slot is taken from, and the block that slot's): the form audit H1's issue 1
gave places over an array-allocated block. *The sites (table T-B of the plan;
`internal/pending/s11/s1/il-analyst-b-report-1.md`):* `add_token`'s conjunct; the heap place's `gt`; the pairwise guard
of two heap array places; and **a value place (a parameter's, a loaded root's, a pointer local's, 19a's cell place)
against a heap array part of another structure**, which `m8.md` did not name: the probes found two correct programs that
fail for it (`int *x` written in a loop beside `struct buf { int a[4]; } *s` that is null at the entry; a false alarm of
units without a counted allocation too). Unchanged: a disjointness against an array or a global's own address (never
null), against a whole-block place (it stands under that place's guard), and the written sites' rows (under the other
place's guard).
*Sound because* the conjunct says only "the other place is not on this block": where `O == null` every place of O is off
(each of its guards begins with `O != null`: a parameter's or a loaded root's value, liveness and token guards, a
pointer local's, its range place's, an array part's; read site by site, table T-B), so no token and no cell is held
twice, and where `O != null` the conjunct is the old one. The token term of the back-edge leak row
(`loop_token_exemption`) reads the same guard as the token invariant and its back-edge row: it widens by exactly the
states in which the place is on and holds the token. *What it gives back:* a call in a loop that needs a block's token,
or an access of a cell in a loop beside a structure with an array member, while another pointer root of the loop is null
at its entry. *What it does not:* the disjointness by RECEIVER of a value place and a member of a structure whose
pointer is null (`x != loc(member(p, k), 0)`), a false alarm of its own (fail closed), pinned by
`tests/memory/negative/heap_loop_null_root_receiver_false_alarm.c`, home M8.

**19c. A range parameter whose base may be null** ("leaves the range test of a whole-block place undecided", the third
residual; question 756). Closed by an argument why no program reaches it with the shapes tried, and a pair of tests, if
the session's probes find no correct program that fails (table T-C of the plan). If one fails because the base may be
null, the range test of a whole-block place gains the null test on the range's base (`base != null ==> ...`), only if a
range place whose base is null holds no slot of a held block. "As built (S11)" says which.

**As built (S11, session 1, 2026-12-21/22).** *19a* (Commit 1) stands in `loop_places` (`Place::whole`, conjuncts 1 and
2 and the read arms' `!tk_<tag>`), in the loop's pairwise pass (conjunct 4) and in the splits before the loop;
`flag_follows` lost its early return. No statement kind is new: the lowering of the place emits no `inhale` and no
axiom. **V-A held exactly:** the 38 programs and 30 self-test cases, each line of kinds 1 to 4, none of kind 5, no older
line removed or moved (`classify_va.py`); every other program's Viper and map and every rejection byte for byte. Kind 5
(a written `owns_block` site beside the cell place) is seen by a self-test case and by the test pair
`heap_array_loop_cell_written_site.c`; no program fails on that row alone (Audit A, N4). The self-test pin of
`h1c_free_in_the_loop` counts one more mapped row. **Cost:** over the changed programs at most 1.49 times the base; a
loop over several member pointers about twice the same unit without the array (Audit A, N9: 21 s against 10 s for three
pointers). Audit A passed (145 runs; 39 wrong programs, none verified).

*19b* (Commit 2) is one helper, `apart_unless_null`, at the four sites. **V-B held exactly** against the list cut before
the code: 52 programs and 15 self-test cases, each line its old line with the null test set in front of one or more
conjuncts, no map changed; all 52 keep their `expect:` lines through Silicon, the six pinned false alarms their exact
error lists, and all 111 timed pairs stay within 1.5 times and 10 s. A value place beside an array part of **its own**
root keeps the bare conjunct (the place's guard already says that root is not null). **The site part-against-part is
pinned by text only:** no program found observes its null test, since the parts' blocks are told apart by their
structures. Audit B passed (88 runs; 54 wrong functions, none verified) and checked that each token term of a leak row's
exemption stands under the very guard of its token invariant; the lint now requires that of the token places' terms (the
`offset_of == 0` terms stay unbound, an older gap: `internal/notes/m4.8.md`).

*19c* is closed by an argument for the shapes tried (`internal/pending/s11/s1/tc-report.md`): under a range atom's guard
the base is not null and the range holds a share of its block's liveness cell, and a whole-block place is on only where
the function holds the token, so the blocks differ; with the guard false the range test is false. Its pair of tests:
`heap_array_loop_range_maybe_null.c` and its twin. Not tried: a range over an array part of a global structure (the base
crashes on it: `internal/notes/m4.8.md`).

*The lint* (record 0067's gate family): `lint_cell_place_chains` holds the arms that name a token ghost, on every
occurrence of a user clause's read chain, to the framing of the same loop and read (an arm lost or swapped makes the
chain yield its dummy 0, and a false clause about 0 proves; found by the battery, then twice by the lint's audits); it
does not judge range arms, nor a clause whose chain is gone (an older gap: `internal/notes/m4.8.md`).
`loop_place_guard_problem` admits a guarded range atom's test in the exact form of the `requires`.

*The claim after the sweep* (`internal/pending/s11/unit-switch.md`: an unrelated function that allocates arrays of the
eleven types appended to 680 heap programs with a loop, 1,339 runs on Commit 1's lowering, before 19b): **no verdict
changed** (276 positives verify, 404 must-fail programs fail). **The claim does not hold for the list of errors, as
worded above:** 15 must-fail programs report another set, 14 of them at a row inside a loop. Fourteen lose one to three
errors, every one at a row where the C program has no defect; the rows are still emitted. Eight of them are one shape,
the read of an owner right after a `free` that failed its rows, item 17's per-type rows once the type is
array-allocated; that the lost error follows from the failed `free` is shown for one of the eight and inferred for the
rest. One program gains a false alarm (`ptr_step_global_alias_loop_wrong.c`: a read through a local that aliases the
block an owning global holds by an interior pointer). Fourteen of the fifteen change the same way on the tree before S11
(compared in C23). None is a site of table T-A and none was fixed: `internal/notes/m4.8.md` and `m8.md`, "From S11".

**Amended by S16 (2026-12-22, before code; question 763, the owner's answer (a)): 19b's last sentence, "What it does not",
is lifted; its pin becomes the positive `tests/memory/heap_loop_null_root_receiver.c` (S16's plan, flip F1).**

**19d. A null test on the other root in the receiver disjointness.** Wherever the value guard of a loop's place says that
its receiver is not the receiver of a value place of **another** root O with the same field suffix, it reads `O != null ==>
recv != recv_O`, O being that place's root. *The sites (table T-B of S16's plan;
`internal/pending/s16/s1/il-analyst-b-report-1.md`):* `add_place`'s conjunct (a parameter's, a global's or a loaded root's
place against an earlier one of another root) and the heap place's (a pointer local's place, 19a's cell place included,
against every earlier value place that is not a local's cell). Unchanged: O a global's own address, an array or a local cell
(never null); two places of one root; a conjunct that stands under the other place's own guard (the written sites' rows,
which gain the test through the place's guard).
*Sound because* the conjunct says only "the other place is not on this cell": where `O == null` every value place of O is
off (its guard begins with `O != null` on the very expression the conjunct tests, a pointer local's entry ghost included,
and is only ever conjoined: read site by site, table T-B), so no cell is held twice, and where `O != null` the conjunct is
the old one; the place adds no permission (its amounts are what the function holds at the entry, and Silicon proves the
invariant at the entry and at the back edge). *What it gives back:* an access of a cell in a loop while a structure pointer
that comes before it (earlier in the order of the places: a parameter, a loaded root, a pointer local declared earlier;
probes `g1`, `l3`) is null at the loop's entry.

*The Viper it may change (V-B, what the build is held to).* New and base files have the same number of lines, and each
changed line is its base line with `(O != null) ==> ` set in front of one or more conjuncts `(X != Y)` of two receivers, O
the root of the other place; a conjunct null-tested in the base is unchanged. The conjunct may be the whole guard of a
global's place, and a changed line may be any row that repeats the guard (an invariant, a back-edge row, a written site's
row). The list is cut by rule from the base before the code (on this base 125 programs: 120 tests, 2 doc examples, 3 long
tests; and 57 self-test cases; 9 programs and 2 cases in the form where an outcome could change; the other 116 text only by
the axioms `member_inv` and `loc_nonnull`, which is inferred, not run).

**As built (S16, session 1, 2026-12-22).** One helper, `apart_receivers`, at the two sites. **V-B held:** 106 programs (204
files with both modes, 2,380 lines, 3,714 conjuncts) and 51 self-test cases, none outside the list cut before the code, no
map changed, every line its base line with the test set in front of a conjunct (`recvtest_pairs.py`); every other program's
Viper and every rejection byte for byte. The list was too wide by 19 programs and 6 cases: conjuncts against a local's cell,
which stay bare (and one comparison a user wrote). Of the 106, 9 are in the form where an outcome could change; the other 97
are text only. Every one keeps its `expect:` lines on both binaries, back to back, within 1.5 times and 10 s (S16's plan,
§4). F1 (`heap_loop_null_root_receiver.c`) and six more programs of the shape verify, each a `permission` before: a cell, a
`char`, a global and a loaded root beside a structure parameter that may be null, two such parameters, a pointer local under
a user invariant (exit 3 before). Audit B passed (44 programs on the build, 33 of them wrong, none verified; for all 534 tested
conjuncts of the 204 files the other place's guard begins with the tested root's null test). *Cost:* a maybe-null root beside
an `int` array's range place in one loop can be slow (a program of the audit: 261 s, 27 s without the array; a false alarm
before): `internal/notes/m8.md`.

**20. Heap arrays of structures.** `malloc(n * sizeof(struct S))` and `calloc(n, sizeof(struct S))` for a
structure whose leaves are scalars and pointers: the block part quantifies each leaf over the slots, with
the member-length facts per slot (the shape of `alloc_arr_<struct>`, with the token, `0 <= n` and the flags
of the routine). A structure with an array member, an `owning` member or a marked member is rejected (M4.8).

**21. `owns_block(p, n)`** (a counted block site). In user code the two-argument form names a whole
allocation of `n` objects of `p`'s pointee type (in vlibc's own contracts, on `void *`, the second argument
stays a size in bytes). Positions and rules are 0047 item 4's; its block part is item 16's with `len ==
n`; `n` reads no memory. An uncounted and a counted site never partner.

**22. `owning(n)` beyond parameters** *(P86 (i), the expected branch: the count is on the entity's attribute list for
a member, a global, a `static` local, a function and a local; a member's count that names a sibling is the front
end's error #20 in both modes; a function's count names a parameter only in the trailing attribute position,
`enk_param_ref` with `levels_up` 0, which today's back end reports as "a parameter reference that is not
understood"; a local's count is visible to the walker only.)* (amends 0060 item 13, 0052 item 3). On a function: `ensures(result ==
NULL || owns_block(result, n))`, `n` over the parameters' entry values. On a local, a `static` local, a
global and a member: the owner holds `owns_block(v, n)`; `n` is a constant, or for a local a parameter the
function never assigns. The owner's value row gains `len(block_of(nv)) == n` (`permission`). P86 (i) names
where the front end keeps the argument for each target; a target for which it keeps none stays rejected.

**23. `realloc`** (amends 0047 items 1 and 2; question 120). A third shape, **(R)**: a `void *` result, a
`void *` parameter and an integer parameter, `requires(S != 0 && (P == NULL || owns_block(P)))`, and one
`ensures` that is either the old block untouched with a null result, or `owns_block(B, S) && resized(B,
P)`. `cerastes_resized` is a spec function for library contracts only, as `cerastes_zeroed` is. The typed
view takes the pointer and the count; a null result leaves the old block as it was; otherwise the old block
is consumed (any later use of the old pointer is `lifetime`), the new block has `len == n`, the cells below
the lesser of the two lengths keep their values and flags, and the rest are as `malloc` leaves them. The
result's type is its argument's (0028 item 1). `realloc(p, 0)` is `precondition` (C23 makes it undefined);
`vlibc_realloc` carries the contract token for token, so it is `precondition` there too although vlibc
defines it (listed). S54 (a) is its row.

**24. The sized and aligned forms** (the owner, 449; amends 0050 item 6).
- **The alignment fact.** In a unit that uses `aligned_alloc`, `free_sized` or `free_aligned_sized` (or
  their `vlibc_` twins), called or not, every block part carries a ghost cell beside the token holding the
  alignment the block was requested with: 0 from `malloc`, `calloc` and `realloc`, the argument from
  `aligned_alloc`. No other program's Viper changes.
- **`aligned_alloc(a, S)`**: shape (A) with `aligned(B, A)` (a library-only spec function). The alignment
  argument is a constant power of two not below `_Alignof(T)`, or the call is rejected.
- **`free_sized(p, S)`**: a deallocation with a size: `requires(P == NULL || owns_block(P, S))`; its rows
  add `invalid-free`, "frees `p` with a size that may not be the size it was allocated with" (the size
  against `len * sizeof(T)`), and "… which may have been allocated by `aligned_alloc`" (the alignment fact
  is 0). **`free_aligned_sized(p, a, S)`** the same with the alignment equal to the block's.
- The `vlibc_` twins carry the contracts token for token (0048 item 2). S54 (b) is their row.
- **Listed limit, fail closed:** a block that reaches a function through a user's `owns_block` has no known
  alignment fact (no annotation states one), so `free_sized` and `free_aligned_sized` of it are reported
  (`invalid-free`); plain `free` takes it. An annotation for the fact is an M8 entry.
- **The push order** (for the owner; handoff §2 of the session that lands H4): vlibc's header then uses
  `cerastes_resized` and `cerastes_aligned`, which exist only in the cerastes commit that declares them in
  `<cerastes.h>`. cerastes is pushed first; then vlibc's CI moves its `CERASTES_COMMIT` to that commit and
  vlibc is pushed; until then the pin is reported `NOT YET PUSHED` through the `local` remote.

**Self-test expectations changed by the wording fix** (question 486): six cases committed in Commit 2
(`e2a_a3_add_named_past_fail`, `e2a_a3_sub_named_before_fail`, `e2a_a3_add_param_beyond_fail`,
`e2a_a3_sub_param_before_fail`, `e2a_a2c_return_sum_beyond_fail`, `e2a_a2c_return_difference_before_fail`) assert the
bound row's message; with item 2's wording fix their expected text gains "before the start or", and nothing else
changes (category, line and count; checked by the inverse rewrite). A re-point by name, not an `expect:` change.

**25. The lint.** New admitted shapes, each pinned exactly with twins and its mutation classes: the rows of
items 4, 5 and 11; an offset in a range atom's bounds; `program_start`'s pointer facts with a slot; the
counted view and its quantified lines; the length-generic free rows; the counted block site; `realloc`'s
view; the alignment cell. The offset-zero rules and the loop-carry exemption are not loosened.
**Superseded for what follows Part C by decision 0067** (2026-12-04): no new lint rule is written for Part D or H1
if spike S55 says adopt; question 532's three patch pairs are applied with Part C.
*As built (session 4, Commit 1; audit A1L, no blocking finding):* question 532's three pairs (the amount, the two
kept-fact interval rules, the application guard) are in, with their twins; the session's lint audit found no G rule
loosened. Two admissions are on record for the owner's review: (a) the application guard's call-site gate takes the
next method call ANYWHERE later in the body, so an earlier `assert` that holds a quantifier and a `pf_` application
gets that callee's atoms (an R backstop gap: a guarded application whose guard is made stronger can pass vacuously
in a body row; never an assumed fact; Silicon checks the callee's `requires` at the call itself); (b) a G admission
of an old class, from session 3's own Part C lint and not one of the 532 pairs: the scalar tie of an `f__wf` method
may be `hvq_p_st(offset_of(p) - e) == hv_k_st` (item 7's `*(p - i)`); the lint reads neither the sign nor `e`
against the C read, as it never read `+ e`; the slot's correctness rests on the encoder and the must-fail test
`tests/memory/negative/ptr_spec_wf_ties_wrong.c`.

**26. Categories:** none new. `pointer-comparison` gains the ordering and difference messages,
`out-of-bounds` the arithmetic messages, `invalid-free` the array, size and alignment messages,
`permission` the rows of items 11, 17 and 22. **Tags:** none new unless a compiler cell needs one.
**Facts:** P86, S51 to S54.

## Facts and the branches taken

Each row is filled when its probe or spike runs, with the branch its table took and the file that shows it
(`internal/il-inventory.md`, chapter "M4.5e2"). Until a row is filled, the item it governs is not briefed.

The probe and the spikes (il-analyst; every claim cites the file and an excerpt it produced; anything outside a
table goes to the orchestrator and is not built on). The column "Taken" is filled as each row lands.

| P86 (front end only, both modes) | Expected | Otherwise |
|---|---|---|
| (a) `p += i`, `p -= i`, `p++`, `++p`, `p--`, `--p` on a local, a parameter, `*pp`, `s->p`, a global pointer, an element of a pointer array: node kinds, operand order, result type | `eok_padd_assign`/`eok_psubtract_assign` and the four increment kinds, the target first | the form whose IL differs is rejected with a pin and its own text; the advisor |
| (b) `i + p`, `p - i` with `unsigned`, `long`, `char` and enumeration `i`: conversions on `i` | none inserted | the encoder strips exactly the conversions the probe shows, each named in the record |
| (c) `*(p + i)`, `*(i + p)`, `(p + i)[j]`, `&*(p + i)`, `&p[i] + j`, `a + i` on a named array, a member array, a row | no folding; a decay under the `padd` | a folded form is encoded from its original expression, or rejected |
| (d) `p + i` on a row pointer and on a pointer to structures | the base reaches `subscript_address`'s row and pointer branches unchanged | row pointers are rejected (item 1) |
| (e) `p < q` with a decay, `&a[n]`, a cast, a null constant | `eok_lt` and its kin over two pointer operands | the operand shape is rejected |
| (f) `p - q`: result type, its conversion to `int` | `eok_pdiff` of type `long` | the record names the type the probe shows |
| (g) `malloc(n * sizeof(T))`, `sizeof(T) * n`, `(size_t)n * sizeof *p`, `2 * sizeof(int)`, `calloc(n, sizeof(T))` and transposed, `realloc`, `aligned_alloc`, `free_sized`, `free_aligned_sized`: the argument trees; a negative `int` count | `multiply(cast(n), const)` keeping `constant.expr`; the cast draws record 0022's row | item 16's table lists exactly the spellings the probe shows a tree for; a count with no existing row gets an explicit `0 <= n` row (`overflow`) |
| (h) global initializers `&g[k]`, `g + k`, `&s.a[k]`, `&g[N]`, in C and C++ | a `ck_address` with a byte offset and a non-null subobject path | a form with no recoverable target stays rejected |
| (i) `owning(n)` on a function, a local, a global, a member: where the argument is kept, which names resolve | on the entity's attribute list, as for a parameter (P52) | a target with no argument kept stays rejected (M8) |
| (j) `p + 1` and `p < q` in each annotation position | the code's kinds, parameters as `enk_param_ref` in contracts and `enk_variable` in loop clauses | the position is rejected with a pin |

| S51 (Silicon; on the kept Viper of `array_sum_two.c`, `range_loop_search.c` and their kin) | Expected | Otherwise |
|---|---|---|
| (a) item 4's and item 5's rows: positives verify, each twin fails at its one row | as written | the row order that gives one error per twin is taken; the advisor if none does |
| (b) C++'s conditional value for `null + 0` | verifies, no time difference above 10% on three programs | non-null in both modes, listed (question 458) |
| (c) a walking-pointer loop over a parameter's range with `a <= q && q <= a + n` in item 7's meaning: what `*q` needs | the `WF(q)` conjunct of item 13; under 30 s alone | if the comparison's own meaning must carry it, item 7's meaning gains `q == loc(block_of(q), offset_of(q))` for both operands; if neither verifies: the advisor, and Part D's walking loops are specified by an index (`q == a + i`) |
| (d) the same loop over a stepped parameter with its range place present and `old(p)` in the invariant | verifies; a twin whose pointer leaves the range fails at the access | item 12 is built with the exclusion kept for cell places; the advisor |

| S52 (Silicon; on the kept Viper of `range_call_*.c` and `forall_*.c` tests) | Expected | Otherwise |
|---|---|---|
| (a) a range atom with the bounds `offset_of(p) + k`: callee, caller, return, `f__wf`, a loop place | verify; each twin one error | the advisor; the default is to bind the offset base to a ghost formal |
| (b) an element atom as a range of one: call rows, a read `p[i]` in the same clause, time against a cell atom | within twice the cell atom's time | if slower, the element atom is still the range of one and the time is listed |
| (c) a written range atom in an invariant (the `WArr` shape): entry, back edge, an empty range, a stepped base | verifies; twins fail at marked rows, never at Silicon's own invariant check | it stays rejected (item 14's fallback); the advisor |
| (d) `old(…)` under a quantifier in an invariant, on as-built text (the tutorial's `inc_all`) | verifies; the off-by-one twin fails at `invariant-entry` | the advisor |
| (e) a quantifier whose base has an offset | verifies with the trigger over the root | the base is bound to a ghost formal; the advisor |

| S53 (before H1; on the kept Viper of `heap_*.c` tests) | Expected | Otherwise |
|---|---|---|
| (a) a counted view and the length-generic free rows; a one-object block of the same type freed in the same unit | verify; double free, `free(p + 1)`, a partly owned block and use after free each fail at one row | the advisor; nothing of H1's gate opens |
| (b) vacuity: `assert false` after each trusted call and at each method's start and end | each is reported | the trusted text is wrong: stop, the owner |
| (c) `calloc`'s quantified zero line at a symbolic `n`, and for an array member above 24 values; the `__wf` stack overflow that set the cap | verifies; no overflow at `n` symbolic and at 1,000 | the line is restated until it does; if none does, the cap stays for array members and the owner is asked |
| (d) sequencing beside `free` in the range form | the `unsequenced` twin fails at its row | the advisor |
| (e) a loop over an array block held through a local and through an owner | verifies under 30 s; the leak twin and the kept-element twin fail at marked rows | the loop place is listed as a false alarm with a pin (M4.8) only by the advisor's word |
| (f) heap arrays of two-leaf structures (for H2) | verify under 60 s | H2 is specified by the cost-shaped subset the spike shows; the advisor |

| S54 (before H4) | Expected | Otherwise |
|---|---|---|
| (a) `realloc`'s view: grow, shrink, a null result, `p = realloc(p, …)` into a local and into an owner, a use of the old pointer | verify; the use of the old pointer is `lifetime`; vacuity runs reported | the advisor; a contract the auditor does not accept is the owner's |
| (b) the alignment cell: `aligned_alloc` then `free`, `free_aligned_sized`, `free_sized` (must fail), a `malloc` block to `free_aligned_sized` (must fail) | as written, one row each | the advisor |


### Taken

| Row | Branch | Evidence |
|---|---|---|
| P86 (a) | Expected (with R-a1: C23 accepts `void *` and function-pointer arithmetic with a warning, so the encoder rejects it; R-a2: C++'s `bool += p`) | `build/m4.5e2/p86/out/a1.c.*.il`, il-inventory "M4.5e2", R1 |
| P86 (b) | Expected: no conversion on the integer operand | `b1.c.*.il` |
| P86 (c) | Expected, with two folds: C's `&*(p + i)`; a global array plus a constant as `ck_address` | `c1.c.*.il` |
| P86 (d) | Expected: row and structure pointers as bare variables | `d1.c.*.il` |
| P86 (e) | Expected: `eok_lt` and kin over two pointer operands; a null constant `const[integer 0]{int *}` | `e1.c.*.il` |
| P86 (f) | Expected: `eok_pdiff` of type `long`; R-f1: same-object differences and comparisons of globals folded | `f1.c.*.il` |
| P86 (g) | Expected: every spelling has a tree; a negative count draws the `conversion` row | `g1.c.*.il`; one `cerastes verify` |
| P86 (h) | Expected: `ck_address` with a byte offset and a non-null path | `h1.c.*.il` |
| P86 (i) | Expected: the count on the attribute list of every target (with the limits in item 22) | `i1.c.*.il`; the walker |
| P86 (j) | Expected: the code's kinds; `enk_param_ref` in contracts, `enk_variable` in loop clauses | `j1.c.*.il`; the walker |
| S51 (a) | Expected: positives verify, each twin one error, in the order of items 2, 4 and 5 | `tests/viper-smoke/memory/s51_a_*.vpr` |
| S51 (b) | Verifies; **the cost is not decided under load**: re-timed alone in the window | `s51_b_*.vpr`; `build/m4.5e2/s51/timeb.out` |
| S51 (c) | Expected: the `WF(q)` conjunct carries `*q` (about 8 s); the meaning of the ordering alone does not | `s51_c_*.vpr` |
| S51 (d) | Expected: the stepped parameter's loop verifies over the formal's range place; the leaving twin fails once | `s51_d_*.vpr` |
| S52 (a) | Expected: the offset range verifies in the callee, the caller, the return, `f__wf` and a loop place; each twin one error; Silicon is no backstop for a pair of partners at different offsets | `tests/viper-smoke/memory/s52_a_*.vpr`; il-inventory "M4.5e2", "S52 rows (a), (b) and (e)" |
| S52 (b) | Expected: the element atom as the range of one, 1.29 to 1.35 times the cell atom's time (not measured alone) | `s52_b_*.vpr`; `build/m4.5e2/s52/time-b.txt`, `time-b2.txt` |
| S52 (e) | Expected: the trigger over the root; two arguments over one root need the tie with both offsets (two mutants verify false claims without it; they are kept outside the tree, `internal/pending/m4.5e2/s2/s52/mutants/`) | `s52_e_*.vpr`; `internal/pending/m4.5e2/s2/s52/cx/` |
| S52 (c) | Expected: a written range atom in an invariant verifies at entry, at the back edge, for an empty range and for a stepped base; five twins fail at marked rows, never at Silicon's own invariant check (with the two rules item 14 now states) | `s52_c_*.vpr`; il-inventory "M4.5e2", "S52 rows (c) and (d)" |
| S52 (d) | Expected: `inc_all` with `old(…)` under the quantifier in its invariants verifies; the off-by-one twin fails once at `invariant-entry` when the function requires `n >= 1` (two errors without it: the frame row before the loop, then `invariant-entry`) | `s52_d_*.vpr` |
| S53 (a), (b), (d), (e) and question 454 | Expected (session 5): per type is the faster (212.9 CPU-s against 237.1 to 255.6 on 22 existing programs; the uniform place as item 19 words it gives three false alarms); the counted view and the length-generic free verify, each twin fails at one row (double free and `free(p + 1)` at the token and offset rows, a partly owned block at the marked range row, use after free at the permission row); vacuity: 24 of 24 `assert false` reported; sequencing keeps its `unsequenced` row only with the range registration (T2 shown: the first-slot registration verifies a wrong program); a loop through a local and through an owner verifies in about 5 s, the leak and kept twins fail at marked rows. (c) and (f) not run (M8) | `internal/pending/m4.5e2/s5/s53-report.md`; the programs in `internal/pending/m4.5e2/s5/s53-hand/` (`d_seq_t2_first_slot_only.vpr` is the unsound variant, evidence only) |
| S54 (a), (b) | before H4 | |

## Consequences

- Pointer arithmetic, differences, ordering and updates are verified in code with the rows of 0028 items 2 and 3;
  in annotations an ordering is a statement (item 7), and its negation is not the opposite ordering.
- Three changes to existing programs' Viper or maps are pre-approved, each its own commit: Flips P (the `*p`
  row's message, maps only), Flips X (question 343's row) and Flips D1 (question 237's range place). Any other
  change to an existing program's Viper or map is the owner's.
- What this record leaves rejected has a home in item 1's table; `plan.md`'s M8 entry "From M4.5e2's plan" and
  M4.5f1's row (question 451) list them.

*2026-12-25, amended by 0078 item 3 (S15, Part C): item 7, "Across qualifiers" (question 531) — an ordering and a difference of two pointers whose pointees differ by `const` at the top level are accepted in a contract; the rules on what orders them stand.*

*2026-12-27, amended by 0082 (M4.5e3), each from the commit of its part: item 10 — an argument that is a member array is passed collapsed and is no argument at an offset (0082 item 6).*

*2026-12-30, amended by 0088 item 1 (M4.8, question 2201): items 5 and 7 — an ordering in code, in a `check`, and under a negation or in a condition of a contract has C's order (0088 items 1a and 1b); stated in a contract or a loop invariant it keeps the meaning of item 7, one block (0088 item 1c).*
