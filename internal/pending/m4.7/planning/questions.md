## The planning of M4.7 (2026-12-21): questions 700 to 716

*(Prepared by the planning session for `internal/questions.md`; M4.7 session 1's close-out commit appends it there.
Numbered from 700 because M4.6 session 10 was taking numbers from 673 at the same time.)*

The plan: `.claude/plans/m4-7-function-pointers.md`. Every option of 700 to 703, 715 and 716 was fail closed (a form
that is not built stays refused at its C line); 714 says where it is not. The planning ran no spike or probe: the
facts told with each question were read, not run.

**Answered by the owner in the planning (the question dialog; two rounds):**
- **700. Where may a function pointer stand?** Told: the two owed ports need one only as a parameter, an argument
  and the callee of a call; the base plan was 4 sessions (likely 5) against the row's 1. *Options:* parameters,
  arguments, locals, comparisons and calls (recommended, by the consumer rule); also structure members and globals
  (the hole a user meets first; +1 session); also arrays of function pointers and function results (+2 sessions).
  **The owner: arrays and results too.** *Where it applies:* the plan's §1, record 0076 items 9 to 11, Parts C and
  R.
- **701. What does M4.7 owe for `byref.c`?** Told: `nodes_filter(struct node **n, int_predicate *p)` requires
  `*n |-> ?node &*& nodes(node, _)` and recurses on `&(*n)->next`; cerastes refuses a predicate instance over a
  loaded place (record 0070 item 2), which concerns predicates, not function pointers; VeriFast's `filter.c` is
  the same program one tutorial step earlier, with `nodes_filter` returning the new head. *Options:* `filter.c`'s
  shape with the by-reference form pinned for M8 (recommended; no extra session); build the by-reference form
  here (+1 session, likely 2); `filter.c`'s shape now and a flat row before M4.8. **The owner: build the
  by-reference form.** *Where it applies:* items 13 to 16, Part N1; the port is `byref.c` whole.
- **702. How does a contract say that a function pointer may be called?** Told: a function type is a typedef with
  `requires` and `ensures`; the conversion of a function to that pointer type is where cerastes proves the
  function meets the type's contract; the text also said that nothing is assumed, which 714 corrects. *Options:*
  by type, nothing to write but `p != NULL` (recommended); a written atom `cerastes_callable(p)`, as VeriFast's
  `is_int_predicate(p) == true`. **The owner: by type.** *Where it applies:* items 2 and 3.
- **703. Where do the planning's documents go, and when does M4.7 start,** M4.6 session 10 running in
  `.claude/worktrees/m4.6` and about to rewrite the handoff, `plan.md`, the status log and this file? *Options:* a
  branch `m4.7` holding only new files, M4.7 starting after session 10 (recommended); the same branch, M4.7
  session 1 starting beside session 10; the cleanup on `main` now. **The owner: the branch `m4.7`, session 1
  beside session 10.** *Where it applies:* the plan's §0 (the shared machine limit, Merge M, the planning's
  texts in `internal/pending/m4.7/planning/`).
- **714. What is trusted about a pointer this file did not make?** (A correction of 702's text, after the
  advisor's read.) Told: every function this file converts to a pointer type is proved by a dispatcher Silicon
  verifies; a pointer can also come from another file; a closed list with no trust verifies a function that
  takes a callback vacuously in a file that converts nothing to its type (unsound); another file can hand back a
  pointer to one of this file's own exported functions, whose `static` locals the call would then miss (unsound
  as first drafted). *Options:* one trusted method per function type, the exported functions with the type's
  signature as possible targets whose `static` locals pass through the call, and a recursion through a possible
  target refused (recommended; sound and fail closed); the same, but that recursion a stated limit (unsound in
  principle for termination only, as record 0013 item 5's limit is; fewer refusals); a closed world with no
  trusted method (unsound in principle for any file linked with others; a library file cannot be verified).
  **The owner: the trusted method, the cycle a stated limit.** *Where it applies:* items 5 and 8; record 0013
  item 5 widened; the Verifying page.
- **715. A function that is only declared and takes or returns a function pointer** (the user's own callback API
  split over files). Told: the draft refused it without having asked; it can be accepted by treating it as a
  function that calls through the pointer type; `atexit`, `signal`, `qsort` and `bsearch` stay refused either way.
  *Options:* refuse, home M6 (recommended); accept it here (+0.5 session). **The owner: accept it in M4.7.**
  *Where it applies:* item 8, Part X.
- **716. `&x` of a pointer local as the by-reference argument** (`push(&head, 1)`). Told: `byref.c` passes only
  the address of a member; a list variable whose address is taken gets none of the predicate machinery today.
  *Options:* build it as a second commit after the port (recommended; +0.5 to 1 session); pin it, home M8.
  **The owner: build it, after the port.** *Where it applies:* item 17, Part N2.

**Settled by the planner (704 to 713; one advisor read of the draft), for the owner's review.** Each is fail
closed.
- **704. The contract is written on a typedef of a function type**
  (`typedef bool int_predicate(int x) CERASTES_REQUIRES(…) CERASTES_ENSURES(r, …);`), VeriFast's own form in
  cerastes's grammar, by a fork series on today's pin merged into the fork's `cerastes` (as question 579 chose for
  the ghost series; the upstream merge stays M5b's). The fork refuses it today (#1835). No form without a fork
  change exists: a macro cannot make one declaration a typedef to an ordinary compiler and a contract carrier to
  cerastes. *The owner's step:* one push of the fork, asked for in session 3.
- **705. A function type without a contract** (a plain typedef, `bool (*)(int)`) has the empty contract and is
  identified by its parameter and result types; a typedef with a contract is its own type. A function converted
  to a plain type must need nothing. Follows record 0011 item 5 (a function with a body and no contract is
  callable).
- **706. The encoding.** A value is a number (0 null, a positive number per function the unit converts); the
  proofs are the branches of a dispatcher the encoder writes and Silicon verifies; no Viper domain, axiom or
  `inhale`. The dispatcher, not a bodiless method, because it is a function among the others: the implicit atoms
  of `static` locals, the read-only groups and the cycle check see through it.
- **707. A recursion through a pointer that this unit can see is refused** (a cycle through a dispatcher and an
  implementer, or through a declared-only function and an implementer): the dispatcher has no measure and a
  function type takes none. Home M8 (a measure on a function type).
- **708. Categories.** A call through a pointer that may be null is `null-dereference`; a function that does not
  satisfy the type it is converted to is the one new category, `function-type`, reported at the conversion with
  the underlying row's text.
- **709. `functions.c` without its predicate families** (the row's scope sentence): `fmap` has the empty contract,
  `map` and `maprec` keep the length, the two value checks of `main` are in the port's "Left out"; a test written
  for cerastes (`fnptr_map_plus_one.c`) keeps them with a contract type. **Not asked:** a pure application of the
  pointer in a contract, which would replace the families, is M8.
- **710. What is not built** (the plan's §1). Narrowings the owner was told of at the approval and may reopen: a
  function type whose parameter or result is a function pointer; a predicate instance in a contract type's
  contract (713); a `const` structure of function pointers (S15); a contract on a typedef of a pointer to a
  function; markers and `owning` in a function type's parameter list.
- **711. A `const` array of function pointers** is built on record 0075 item 11's read-only storage (answer 700's
  dispatch tables are usually `const`); every other `const` function-pointer object is S15's.
- **712. The port counts by `cerastes_seq_len`** of the value sequence, as `reverse.c`'s port does, so `nodes`
  carries no bound clause and `nodes_filter` states no count.
- **713. A contract type's contract follows the rules of a contract on a function without a body** (no predicate
  instance: record 0069 item 4; rule P: record 0037 item 12; record 0052 item 2a), because the trusted method
  assumes it (the advisor's read).

**The advisor's read of the draft** (`internal/pending/m4.7/planning/advisor-read.md`): twelve findings; the two
unsound ones (a function of this unit handed back by another; the rule set of a type's contract) are 714 and 713;
the others changed the plan's P94 and S62 tables, its session 1, its §0 and its audits.
