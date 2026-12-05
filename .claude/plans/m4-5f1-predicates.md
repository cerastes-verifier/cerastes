# M4.5f1 Predicates (sessions 1 and 2): plan

Planned 2026-12-05 for the orchestrator's ensemble, approved by the owner the same day.

## Context

M4.5e2 is closed. The next row of M4 (`plan.md`, "The order of what is left", row 1) is M4.5f1: give
`[[cerastes::predicate]]` functions, `fold` and `unfold` a meaning (today a predicate's body is never read and every
use is rejected: record 0011 item 4), with `pure` functions over predicates, and port VeriFast's `cell.c`. The
handoff also makes this session owe the lint's token-level check (the owner's Q4 of M4.5e2 session 4) and the
owner's two answers in the handoff (Q1: fix the heap-member loop false alarm before M4.8, a row of `plan.md`, not
this plan's; Q2: move the merge sort's three twins to the long tier).

**Settled with the owner at this planning** (questions 545 to 548, `internal/questions.md`):
- 545 "Both forms": the value inside a predicate is read by a getter (`pure`) function, the documented idiom, and
  the direct form `cerastes_unfolding(P, e)` is also accepted in contracts. **One spelling differs from the preview
  the owner saw:** this plan prefers the macro shape U2 (P87 (b)), one `cerastes_unfolding` that also takes values,
  which M4.5f2's list getters need (`n == NULL ? 0 : 1 + length(n->next)`); a C comma is not a place, so the
  direct form's entry value is then `cerastes_old_value(cerastes_unfolding(P, e))`, not the previewed
  `cerastes_old(cerastes_unfolding(P, e))`. The alternative U1 keeps the previewed spelling but takes places
  only, and M4.5f2 would add a third name for values.
- 546: the token-level check runs as lane L of session 1; the freeze lands only if one re-read is clean.
- 547 "None of them": no optional part is built. This settles question 451 (pointer arithmetic in a `pure` body or
  its own contract): rejected, home M8.
- 548 "Cut them": no value clause and no value parameter in a predicate; a read predicate is exactly
  `cerastes_owns_block(p)` over its one pointer parameter. So no new error category.
- **Narrowings made after those answers** (a cold read of the plan found each; all fail closed, none needed by
  `cell.c`; the owner approves them with this plan): an instance stands only in the contract of a function with a
  body, and with no atom beside it (both close a way to verify a wrong program vacuously: item 4); a getter is
  not applied in a `check`; a call of a function whose contract holds an instance is a statement of its own.
- **M4.5f2 inherits about a dozen forms** (§1); its estimate of 1 (2) is re-sized at its planning.

**Sessions:** planned 2, likely 3, against the row's 1 (2) (`plan.md`, "Against depth", rule 3; the owner was told
at planning). Sized on M4.5e1d, which landed +3,224 lines in `encode.cpp`, `check.cpp` and `lower.cpp`, +1,009 in the
lint and 236 test files.

Record 0069 (Predicates) is filed by session 1 from §2 before code (invariant 6); from then on the record wins over
this plan. Surveys behind this plan, verbatim: `internal/pending/m4.5f1/planning/` (`code-paths.md`, `traps.md`,
`parser.md`, `port.md`, `cold-read.md`); "the traps" below are `traps.md`'s sections.

## 0. Start (session 1)

- **Command:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f1 && claude --agent orchestrator --model opus --effort xhigh`,
  first message `M4.5f1, session 1, from Step 0 (.claude/plans/m4-5f1-predicates.md)`.
- **Worktree and branch:** `.claude/worktrees/m4.5f1`, branch `m4.5f1`, made at the planning's close from `main`
  (the planning commit); it has no submodules and no build yet (Step 0).
- **Read at start (about 100 KB):** this plan; `internal/handoff.md`; `internal/pending/m4.5f1/planning/traps.md`;
  record 0062 items 3, 6, 7 (to "A loop invariant"), 8 and 11; record 0028 item 3a and item 6's "Leaks" sentences;
  record 0047 item 4; record 0067 items 12, 14 and 15. Nothing else; the rest on demand where a step cites it.
- **Session directory:** `build/m4.5f1/s1` (state log `orchestrator-state.md`, agents' `<role>-state.md` and
  `<role>-report-<n>.md`); session 2 uses `build/m4.5f1/s2`.
- **Tests run** on this workstation (16 threads). The full check: the fastest way (memory note `fastest-full-check`);
  the box lane `~/cerastes-e1e2/base` stands at `cd1f5221`, session 5's tip BEFORE the owner's rebase, so the bundle
  is `git bundle create <b> 13720dfe..m4.5f1` (`13720dfe` is the newest commit both have).
- **Builds:** `flock build/m4.5f1/build.lock cmake --build build/cmake`. One build directory.
- **Advisor checkpoints:** after P87 and S56 (before record 0069 is filed); before Commit 1; before Commit L2;
  before each close.

## 1. Scope, with each form's consumer

| Form built | Consumer |
|---|---|
| A read predicate: one pointer parameter, body `return cerastes_owns_block(p);` | `cell.c` |
| An instance `P(a)` as a conjunct of the `requires` and `ensures` of a function with a body; its rows at calls and returns | `cell.c` |
| `CERASTES_FOLD` and `CERASTES_UNFOLD` in a function without a loop | `cell.c` |
| The leak check through an instance | `cell.c`'s `cell_dispose`; a missed leak otherwise |
| A getter: a `pure` function whose `requires` holds instances and whose body is `cerastes_unfolding(P(p), E)`; its applications in `requires` and `ensures`, at calls and returns | `cell.c` (every value it states); the list ports of M4.5f2 and M4.5f3 |
| The direct form: `cerastes_unfolding(P(a), E)` as a value in `requires` and `ensures` | the owner, question 545 |
| `cerastes_old_value(e)` in an `ensures`, `e` a getter application or a direct form | `cell.c` (`cell_get`, `cell_inc`, `cell_swap`); M4.5f2's `popn.c` reuses it |

**Not built: each rejected at its C line, pinned, with this home** (the notes files get them at the planning's close):
- **M4.5f2:** a predicate body that is more than one block atom (a value clause, a value parameter, several
  parameters, a condition, a nested or recursive instance, a read of memory; question 548); a block atom on a
  structure with a pointer member (a list node); an atom beside an instance in one contract; an instance, a getter
  application or `cerastes_old_value` in a loop invariant; a loop in a function that folds or unfolds; a getter
  application in a `check` or in a `pure` function's body or contract (a getter that applies a getter, or
  itself); a call of an instance-holding function that is not a statement of its own (item 4); a read through a
  loaded pointer in a `pure` body; an application in a `decreases`.
- **M8:** `owns`, `reads`, `live` and ranges in a predicate body (an instance would need a liveness amount as a
  parameter; the unused predicates left out of the `carrays.c` and `struct_assignment.c` ports stay left out;
  M4.5f3's record may take a range in a body if M4.6's strings need it: `internal/notes/m4.6.md`'s open point); a
  block atom on a structure with an array, structure, `owning` or marked member, and `cerastes_owns_vlibc_block`
  in a body; an instance in the contract of a function with no body in the unit (M6's manifest); a fraction of an
  instance; an instance under `!`, `||`, `?:` or a guard, or in a `check`; a pointer marked `owning`,
  `ref_to_uninit`, `must_init`, `not_invalidating` or `restrict` as an instance's argument; `cerastes_unfolding`
  anywhere else (a `check`, code, nested); the forms record 0062 item 1 left "for M4.5f1" and no consumer needs
  (a `cerastes_forall` in a `pure` body, pointer and structure results, a structure by value, statements and
  locals in a `pure` body, `owns`, `owns_range`, `owns_block`, `live` and guarded atoms and a memory-reading value
  clause in a `pure` function's `requires`, an atom in its `ensures`, a measure that reads memory, markers on
  specification functions, a predicate under `cerastes_forall`); question 451's forms. The C++ spellings
  (`cerastes::…`) of the two new functions: M7.

**Flips (pre-approved; no other `expect:` line changes, else stop and ask):**
- F1. Goldens that list `<cerastes.h>`'s entities (`tests/annotations/header/` and any other golden the two new
  declarations reach): `--update-golden`, the diff exactly the added declarations.
- F2. Message-only re-homing (handoff §4's pre-approval): the 24 test files that name M4.5f1 and the self-test `rc`
  cases behind `check.cpp:6080` and `:6713` to `:6743`; every `expect:` line unchanged, messages and `Pins:` name
  the homes above. `tests/memory/negative/reject_pure_struct_pointer_parameter.c` stays rejected at the same line
  and tag (item 8's rule); `tests/scalar/negative/reject_pure_predicate_call.c` too (an instance in a `check` keeps
  `call_in_annotation` at the call).
- F3. The owner's Q2: `tests/memory/negative/merge_sort_array_{wrong,flip,leak}.c` move to
  `tests/long/memory/negative/` with their `twin:` paths corrected and a `// timeout:` of at least twice the
  measured time (record 0057 item 5; the leak twin once took 431 s). No twin is kept in the default tier: their
  positive is itself a long test, for which record 0057 item 4 asks none.

## 2. Record 0069: Predicates (rule text; revised only by P87's and S56's tables and by the audits)

Amends 0006 item 8, 0011 items 4 and 7, 0028 items 6 and 13, 0047 items 4 and 7, 0062 items 1 and 3 to 8, 11 and
12, 0067 item 15 (a). No new category; new tag **`predicate`**; facts P87, S56.

1. **A read predicate.** A `predicate` is read when a contract, a `fold`, an `unfold` or a `cerastes_unfolding`
   names it. It is defined in a verified file of the unit; not a member, template, instance, lambda, variadic,
   `constexpr` or `consteval`; it has exactly one parameter `p`, a pointer to `bool`, an integer, an enumeration,
   or a structure whose every member is one of those (`cell.c`'s). Its body is exactly `return
   cerastes_owns_block(p);`. Any other predicate that is named: tag `predicate` (the message says which rule and
   §1's home), at the predicate, once. The body holds no operation, so it has no obligation and no definition
   check; the row's input "R1–R13 and the static-assertion cross-check reach predicate bodies"
   (`internal/notes/m4.5f.md`) moves to M4.5f2 with value clauses, and a `static_assert` in a body is one of the
   rejected forms. An unread predicate is as before (its region exempt).
2. **VIR.** `Function::predicate`: the block atom is its `requires_` (a predicate has no contract: 0006 item 8);
   no statement body; neither verified, trusted nor `pure`: every site of the traps' section 6 learns the third
   kind. An instance is **`Expr::Kind::Instance`** (callee, argument, `c_text`), NOT an `AtomKind`
   (`site_takes_cell` would make any new kind a cell site that frames reads: traps, section 2); `AtomCollector` and
   every enumeration of atoms get an explicit branch for it that is an internal error outside the positions
   below. `Stmt::Kind::Fold` and `Unfold` carry the instance in `expr` (so `stmt_touches` and `writes_in` see it).
   `Expr::Kind::Unfolding` (instance, value). `check.cpp` backstops every position rule of items 1 to 10.
3. **The Viper predicate** `P_<name>__<id>(p: Ref)`: the block atom's lines as a method's `requires` writes them
   (`CMode::Method`, amount `write`, the flags set), **without `acc(lvloc(block_of(p)).lv)`** (item 5).
4. **An instance in a contract.** `P(a)` is a top-level `&&` conjunct of the `requires` or `ensures` of an ordinary
   function that has a body in the unit. `a` is a bare pointer parameter (its entry value in an `ensures`) or the
   result name. **In a contract that holds an instance, every atom is an instance, a pointer is the argument of at
   most one instance per clause list, and neither the parameters, the result nor the function carry a marker or
   `owning`** (`check.cpp` backstops this beside 0047 item 4's same-pointer rules, which see `owns_block` sites
   only). Why: beside an atom on the same block, or twice, or in a bodiless `ensures`, the liveness line below
   gives more than `write` on one cell, an infeasible state in which everything verifies (the cold read's B1; the
   traps' surprise on `owning`).
   - **Viper:** `a != null && acc(P(a), write) && acc(lvloc(block_of(a)).lv, write)`.
   - **At a call**, before it, after the arguments' own obligations, in clause order, each `permission`: the
     instance is held (`perm(P(a)) >= write`: "the call needs `cell(c1)`, which this function does not hold");
     `a != null`; the whole liveness cell is held; per pair of instances of the clause list, `a != b`. **At a
     return** the same rows for the `ensures` (at the `return` or the closing brace, a note at the clause).
     Viper's own exhale is the `internal` backstop. An instance has no ghost amount and no partner.
   - **`f__wf`:** an instance adds no row; it is the site that frames getter applications (item 8).
   - **Its calls stand alone** (0028 item 13 names a refusal for predicates that was never built: traps, section
     3). A call of a function whose contract holds an instance is the whole of an expression statement, of the
     initializer of a local whose address is not taken, of the right side of an assignment to such a local, or of a
     `return`'s operand; each argument is a constant or an unmarked variable whose address is not taken. Anything
     else: `unsupported_expression` at the call.
5. **Liveness stays beside the instance.** 0028 item 3a asserts `p != null ==> perm(lvloc(block_of(p)).lv) > none`
   before every use of a pointer value, an argument included; with the liveness cell folded away, `cell_set(c1, 5)`
   in `main` would fail. So the predicate holds the token, the head's pure lines, the lengths, the leaves and their
   flags, and whoever holds the instance at top level holds the block's full liveness cell beside it: from the
   allocation (a `fold` takes none of it) or from the contract (item 4). No liveness row changes; `free` after
   `unfold` finds the full cell as today; two instances are distinct by their two full cells. S56 (a) decides.
6. **`fold` and `unfold`** are statements of an ordinary function that holds no loop (otherwise
   `unsupported_statement` at the first of them: the loop's places would have to learn the cells an `unfold`
   gives). A loop beside an instance that stays folded is a test with two allowed outcomes: it verifies (the
   instance framed around the loop), or it is pinned as a false alarm for M4.5f2 (the loop's heap places
   snapshot liveness for pointer locals: session 5's pinned class). The argument is a pointer variable whose
   address is not taken and that is not marked.
   - **`unfold`:** `permission` "unfolds `cell(c)`, which this function does not hold" (`perm(P(a)) >= write`),
     then `unfold acc(P(a), write)`.
   - **`fold`:** the rows a call gives for a callee whose `requires` is `cerastes_owns_block(a)`, in their
     categories, without the liveness row: null, shape, offset 0, the token and each leaf's permission
     (`permission`: "folds `cell(c)` without owning …"), the flags (`uninitialized`: "folds `cell(c)` while `c->x`
     has no value"); then `fold acc(P(a), write)`.
   - Viper's `fold.failed` and `unfold.failed` are `internal`. The owner ghosts (`held_v`) are not touched, which
     is why a marked pointer is refused (traps, section 7).
7. **Leaks through a predicate** (the trap: `forperm t: Ref [t.tok]` sees only top-level tokens). For each read
   predicate, wherever a token leak row stands (the function's end; a loop's back edge) a second row: `assert
   forperm x: Ref [P(x)] :: <exemption>`, category `leak` ("`f` may return while it still holds a `cell`, which
   owns an allocation that its `ensures` does not hand back"). The exemption is the disjunction of `x == a` over
   the `ensures` instances of `P`, or `false`. At a back edge it is `false`, and the row stands when the body
   calls a function whose `ensures` holds an instance (`loop_may_allocate` learns this). `is_heap_program` counts
   a read predicate (else the unit has no `tok` field and no leak row at all). S56 (b) decides.
8. **Getters** (amends 0062 items 1, 3, 6, 7, 8, 11). A read `pure` function whose `requires` holds an instance is
   a getter. Every atom of its `requires` is an instance over a distinct bare parameter; a pointer-to-structure
   parameter is admitted only as an instance's argument (otherwise `pure_function`, as today). Its body is `return
   cerastes_unfolding(P(p), E);`, `P(p)` one of those instances; `E` reads scalar leaves (`p->m`, `*p`) of that
   object, holds what 0062 item 3 admits otherwise, and applies no getter (so none is recursive).
   - **Viper:** a function **`pg_<name>__<id>`**, `requires acc(P(p), wildcard)` per instance, body `unfolding
     acc(P(p), wildcard) in E`; a read is framed by the unfolded body (no `ite` chain). **The name is a family of
     its own on purpose:** both readers of 0062 item 11's accepted warning (`src/driver/silicon_output.cpp`,
     `scripts/run_tests.py`) accept it for `pf_` names only, and that item's argument excludes `unfolding`; so the
     warning on a getter is exit 3 unless audit round B traces the argument in the pinned Silicon and the record
     then widens the readers. S56 (c) records whether it appears. Every other site keyed on the `pf_` name takes
     `pg_` too (0062 item 6's empty `decreases` line on the prelude functions, the lint's heap-read test of 0062
     item 12, the emitter, the map's rows).
   - **Its definition check** `pg_<name>__<id>__wf` (0062 item 9): a read under the unfolding is a ghost value;
     the method assumes the block atom's pure lines at the argument (non-null, shape, offset 0, lengths) and each
     leaf's type range (the atom is unmarked: every flag set, every value in range).
   - **Applications** stand in the `requires` and `ensures` of an ordinary function with a body, and are lowered
     again at its calls and returns (0062 item 7). Rows: one framing row per instance, first: `permission` "calls
     `cell_value(c)` without holding `cell(c)`" (`perm(P(a)) > none`); then the callee's value clauses as 0062. In
     the method's contract the guard `G` is, per instance of the getter's `requires`, the disjunction over the
     contract's instances of that predicate in the application's state of the equality of the arguments (the
     `requires` instances for a `requires` clause and under `cerastes_old_value`, the `ensures` instances
     otherwise).
   - **`f__wf`:** `hva_` ghosts and fact (i) as 0062 item 8. **Fact (ii) is not written for a getter** (its guard
     `V` does not show that the instance can be held, which that item's argument needs: the cold read's S1; a
     false alarm only, and `cell_value` has no `ensures`). No keep fact: an instance is held in full, so a
     contract that needs the value unchanged says so with `cerastes_old_value`.
9. **The direct form** (question 545). `cerastes_unfolding(P(a), E)` as a value in the `requires` or `ensures` of
   an ordinary function with a body is the application of a getter the encoder synthesizes (`pg_unf__<id>`: its
   parameters the parameters that the instance and `E` name, its `requires` the instance, its body the
   unfolding), so items 8 and 10 are its rules. `P(a)` must be an instance of the same contract.
10. **`cerastes_old_value(e)`** stands in an ordinary function's `ensures`; `e` is a getter application or a direct
    form over bare parameters, and names no result. It is the application's value in the entry state
    (`old(pg(args))`; in `f__wf` the `_pre` ghost); its guard and framing read the `requires` instances. Anything
    else under it is rejected. In VIR it is a node of its own (`Expr::Kind::OldValue` over an `Apply` of a getter),
    so 0062 items 4 and 5's refusal of an application under `Old`, with its `check.cpp` backstop, stays as it is.
11. **`<cerastes.h>`** gains `cerastes_unfolding(P, e)` and `cerastes_old_value(e)` in the shapes P87 picks; with
    another compiler `cerastes_unfolding(P, e)` is `(e)` (a getter's body compiles), and `cerastes_old_value` is
    only ever inside a contract macro. Both are specification functions for `il_query` and `annotation_checks`,
    and the four names (the macros and their `_` functions) join both lists of protected names (`is_cerastes_name`
    in `src/driver/edg_args.cpp`; `annotation_macro_changed`'s in `src/backend/annotation_checks.cpp`: 0008 item 2,
    0011 item 2), each with a must-reject test.
12. **The lint, G rules only** (record 0067): a top-level `predicate` is `P_<name>__<id>` with a body, the body a
    block atom's lines without the liveness `acc` and nothing else; `fold` and `unfold` only as statements of a
    bodied method that is not `__wf`, with `write`; `acc(P_…)` with `write` in a method's `requires` and `ensures`
    beside its non-null and liveness lines, and with `wildcard` in a `pg_` function's `requires`, nowhere else;
    `perm(P_…(…))` only in an `assert` row; a `pg_` function: bodied, an empty `decreases`, its `requires` those
    of a `pf_` function plus the predicate permissions, its body one `unfolding … in` over a heap-free-of-`acc`
    expression, its `__wf` method present, applied where a `pf_` function may be and never in an `invariant`;
    **0067 item 15 (a)'s bracket gate is amended** to admit `forperm x: Ref [P_<name>__<id>(x)]` in item 7's row
    and nowhere else, **and §3's allow-list (e) gains `predicate`, `fold`, `unfold` and `unfolding`**, each stated
    in the record (a G rule is never widened silently); the map's entries for `fold.failed` and `unfold.failed`.
    Row rules only on the "freeze parked" branch of §3. **Question 430** (the type witness when `pure` functions
    over structures are lifted): a getter's function holds no structure group, so no `function` head gets a
    witness on either branch; the group is in the predicate's body: with the freeze in effect no rule reads it,
    and on the parked branch the predicate's head line carries `// cerastes:struct-types` (record 0064 item 17's
    form) for the lint-owner's exact rule.

**P87** (edg-backend, 60 minutes; verify mode's EDG options as P86's `il.sh`; results to `internal/il-inventory.md`):

| Probe | Expected, then build | Otherwise |
|---|---|---|
| (a) `return cerastes_owns_block(c);` as a predicate's body; an instance in `requires`, `ensures`, `fold`, `unfold`; C23 and C++20 | the shapes of an annotation expression and of P81's calls | stop and ask |
| (b) `cerastes_unfolding`: U2 `(cerastes_unfolding_(P), (e))` over `bool cerastes_unfolding_(bool)`, in a `pure` body's `return` and in a contract | a comma node with the call on its left in both modes, no warning: adopt U2 | U1 `(*(cerastes_unfolding_(P), &(e)))` (places only); else stop and ask |
| (c) `cerastes_old_value`: V1 `(*(__typeof__(e)*)cerastes_old_value_((e)))` over `const void* cerastes_old_value_(...)`; `e` of type `int`, `bool`, an enumeration, `long long`, `unsigned` | `cerastes_old`'s shape with the value as the argument under its promotion: adopt V1 | V2 `((__typeof__(e))cerastes_old_value_((e)))`; else stop and ask |
| (d) both macros under clang and gcc, both languages, `-Wall -Wextra -Werror` | clean | change the native expansion; else stop and ask |
| (e) a getter with a `struct cell *` parameter reading `c->x` (the trap: `loaded_read` takes `Deref` over `MemberAddr` for a loaded read) | the reader's rule is written from the IL | stop and ask |

**S56** (il-analyst, 90 minutes; hand-written Viper in the emitted style under `build/m4.5f1/s1/s56/`, each
positive with failing twins, under 30 s each; test-mutator files them as `tests/viper-smoke/memory/s56_*.vpr`):

| Fixture | Expected, then build | Otherwise |
|---|---|---|
| (a) `cell.c` whole by items 3 to 6; twins: a use after dispose, a second dispose, `set` without the instance, a `fold` of a cell with no value, an `unfold` not held | verifies; each twin fails at its row | (a') the liveness cell goes back inside the body (the atom's full lines), no line beside the instance, and the row of a pointer use gains the disjunct `perm(P(p)) > none` per read predicate on `p`'s type; if that fails too, stop and ask |
| (b) item 7's row: `forperm x: Ref [P(x)] :: false` reports a held instance; the exempting form passes | as written | stop and ask |
| (c) a getter with `acc(P(c), wildcard)` and `unfolding`; `old(pg(c))` in an `ensures`; unfold, write, fold changes the value; framing across a call on another instance; the guard form `(G ? pg(c) : d)`; a dead-branch twin for the axiomatisation warning | verifies, twins fail; the warning's presence recorded for audit B | stop and ask |
| (d) `main`'s `cell_swap(c1, c2)`: the rows of item 4 pass from the two liveness cells; the twin `cell_swap(c1, c1)` fails at the `a != b` row | as written | stop and ask |

## 3. Lane L: the token-level check (record 0067, new item 17) and the freeze

The lint reads text and Silicon reads tokens (record 0067 item 14). The pinned silver's parse tree keeps every
reserved word, symbol, identifier and literal as a leaf (`PLeaf`) with its position, and `FastParser` is a class
the tool can drive (`parser.md`). Owner: lint-owner; build lines: edg-backend.
1. **The tool** (`scripts/viper_tokens/`, built into `build/tools/viper-tokens.jar` by `scripts/bootstrap.sh`; run
   with `$CERASTES_JAVA -Xss128m -cp $SILICON_JAR:<jar>`): it runs Silicon's own front end to the parsing phase
   with the default plugins (so `decreases` parses; the plugins' `beforeParse` once per JVM, before the first
   parse) and macros NOT expanded, on every file named, in one JVM, and prints per file each parse error and each
   leaf in source order (line, column, kind, text). A leaf without a position (an implied token) is skipped and a
   leaf printed twice at one position (a chained comparison's copy) once. It checks itself: every character
   outside whitespace and comments lies in exactly one leaf.
2. **The check** (a G rule in `lint_file`'s path, on by default in both lint commands of `check.sh`; a missing jar
   is a refusal). It validates the text the rules actually match on, `split_source`'s code view, not a second
   tokenizer: (a) the file parses without error; (b) on every line, the characters the leaves cover are exactly
   the non-blank characters of the code view (what the lint takes for code is what Silicon tokenizes; what it
   takes for a comment or a blank is what Silicon skips), and the code view holds no tab; (c) no two leaves made
   of word characters touch (so each run of word characters is exactly one of Silicon's tokens, and a rule's `\b`
   is a token boundary); (d) every identifier and keyword leaf matches `[A-Za-z_][A-Za-z0-9_]*` and every number
   `[0-9]+`; (e) every keyword and symbol leaf is in an allow-list of what the encoder writes (a table taken from
   the regeneration and the VIR self-test, with a test), and no leaf is a string or an annotation. Item 15's
   gates stay; (a) of item 15, the inhale-exhale pair, is syntax, not lexing, and stays that gate's.
3. **Tests** (`scripts/test_viper_tokens.py`, a `check.sh` line): each LEXICAL repro of audits A5r, A5r2 and A5r3
   (a string, an annotation, a block comment, a lone carriage return, a glued digit, `define`) is refused by the
   token check alone (item 15's gates switched off in the test); the regeneration and the VIR self-test pass
   both lint commands; the added time is measured (target: at most 10 minutes at 8 jobs).
4. **Table LT:** (1) a Java or Scala source builds against `silicon.jar` with what bootstrap pins (JDK 17's `javac`;
   or a Scala 2.13.18 compiler jar), HERE AND in the box's container (the full check runs there, and a missing jar
   is a refusal), and the self-check passes on the corpus: continue. Whatever the build newly needs (`javac`
   beside `java`, a compiler jar) is a pin: record 0001, `bootstrap.sh` and `scripts/ci.sh`'s asserts in Commit
   L1. (2) The tree does not cover every token: the check compares word tokens only, the freeze does not land,
   the owner is asked at the close. (3) No working tool after 2 hours: L stops, the lint stays a full gate, the
   owner is asked at the close.
5. **Audit AL1** (45 minutes): whether a file can satisfy (a) to (e) while Silicon reads something the code view
   does not show (symbol runs such as `<==>` against `==>` included); the tool's self-check; the tests. **Commit
   L1** (tool, check, tests, bootstrap and `check.sh` lines, record 0067 item 17).
6. **The freeze:** re-apply `git diff a62e9a36 refs/tmp/e2-s4-frz4` onto the lint as it stands (never check its
   files out); classify the functions added since (item 15's gates, session 5's admissions: G unless item 1 makes
   them R) in `scripts/testdata/freeze/`; the lint's tests. **Audit AL2** (60 minutes, one round): a finding is a
   file that passes while Silicon reads an unchecked assumption. Clean: **Commit L2** (`check.sh` gates on G;
   `refs/tmp/e2-s4-frz4` deleted at the close). Not clean, or not committed when the full check starts: the freeze
   stays parked (session 2 may try once more), and the lint-owner writes exact row rules for Part A's shapes
   (record 0067 item 5's "do not freeze" branch).

## 4. Session 1

Hours are from the session's start: Step 0 and the spikes to 2.5; record 0069 filed by 3; A1 by 4.5; A2 to A4 by
8; audit A by 9.5.

**Step 0 (about 1 hour).** edg-backend: the submodules with `--reference`, `silver` inside Silicon,
`scripts/bootstrap.sh` (handoff §4); the baseline into `build/m4.5f1/s1/base` (`scripts/regen_vpr.py`, the VIR
self-test, `scripts/rejections.py`); then P87. il-analyst: S56. lint-owner: lane L. test-mutator: F3 (**Commit 0**,
tests only: the three files run once with `--long`), then pre-registers Part A's tests from §2. The orchestrator
drafts record 0069 and files it when both tables are in (advisor first).

**Part R: Commit R, re-homing (beside the spikes).** F2: edg-backend the texts in `encode.cpp` (after P87);
il-analyst the texts in `check.cpp` and the self-test cases' fragments (after S56, before A1); test-mutator the
`Pins:` lines. Proof: `rejections.py --base` shows message changes only; the VIR self-test 0 problems;
regeneration identical. **Audit AR** (15 minutes): the `src/` diff changes texts only.

**Part A: predicates as resources (items 1 to 7, 12).** The lowering in proved steps (il-analyst, the one holder of
`lower.cpp`), each with hand-built self-test cases (`lc`, `rc`) and a byte-identical regeneration:
- **A1, loud plumbing, behaviour-neutral:** the VIR nodes, the checker's position rules, the lowered nodes
  (`LPredicate`, fold, unfold, a predicate `acc`, the predicate `forperm`) and the emitter; every site of the
  traps' sections 1 to 7 gets its explicit branch, an internal error until its step. **Audit A1** (30 minutes: the
  branches against the traps' list). **Commit 1a. Split point.**
- A2: the Viper predicate; instances in a method's contract, at calls and returns, in `f__wf`; item 5.
- A3: `fold` and `unfold` with their rows. A4: item 7's rows and `is_heap_program`.
- edg-backend, in `src/backend` beside it: the reader of item 1 (the tag), instances in contracts with item 4's
  refusals, the two statements (`annotation_statement`), `internal/encoding.md`.
- test-mutator: about 40 files (`tests/memory/pred_*.c`, twins and pins in `tests/memory/negative/`): each row of
  items 4, 6 and 7 with a twin that fails for that reason at that line; one pin per "not built" form of §1 that
  Part A's gates decide (item 4's contract rules each); a loop beside a held instance (item 6: it verifies, or it
  is pinned as a false alarm for M4.5f2).
- lint-owner: item 12's rules with twins once A2's Viper exists (after L1; row rules only if the freeze is parked).
- **Proofs:** `vprdiff` against the base: no existing file changes; `rejections.py --base`: only F2's; the VIR
  self-test (count into `VIR_CASES_MIN`); both lint commands 0 refused; `scripts/viper_mutate.py` on the new
  must-fail tests (each new check row killed, record 0067 item 16).
- **Audit A** (one full round, 90 minutes; a fix gets a 30-minute re-read): the traps one by one; item 5's argument
  (no liveness cell inside a predicate, so every liveness row means what it meant); item 4's contract rules
  against vacuity (an instance beside an atom, twice, in a bodiless contract, with a marker); item 7 against a
  dropped instance on each path (function end, back edge, a callee that takes and returns); item 4's stand-alone
  calls. **Commit 1. Split point.**

**The full check and the close.** Start `CERASTES_LONG=1 scripts/check.sh` when Commit 1 lands or at hour 9,
whichever is first; whatever of Part A or lane L is not committed then is kept as `refs/tmp/f1-s1-wt` (named in
the handoff) and finished in session 2. Red: one targeted fix (a 30-minute re-read if it touches `src/`) and one
more run; still red: the owner at once. Cleanup and documents: `.claude/agents/orchestrator.md`, "Closing the
session".

## 5. Session 2 (Part B, Part C, the row's close)

Started with `M4.5f1, session 2, from Part B (.claude/plans/m4-5f1-predicates.md)` (or "from Part A, step …" if
the handoff says so); read this plan, the handoff, record 0069 and 0062 items 6 to 8 and 11. A new baseline at
session 1's tip.

**Part B: Commit 2, getters, the direct form, `cerastes_old_value` (items 8 to 11).**
- il-analyst: B1 `Unfolding` and the `pg_` function with its definition check; B2 the framing row and the guard
  at contracts, calls and returns, the `f__wf` sites; B3 `cerastes_old_value`. Each with self-test cases and an
  identical regeneration.
- edg-backend: `<cerastes.h>` (P87's shapes), the spec-function and protected-name lists, the getter's reader
  (traps, section 8), the synthesized getter of item 9, `cerastes_old_value`'s reader; F1's goldens.
- test-mutator: about 35 files (`tests/memory/pred_get_*.c` and twins): a wrong value, a getter applied without
  the instance, in the wrong state, `cerastes_old_value` against the post state, the direct form's twins, the
  protected names, pins. lint-owner (or test-mutator if lane L has ended): item 12's `pg_` rules.
- **Audit B** (90 minutes): item 8's value argument (the Viper function's value is the C value under
  `unfolding`); 0062 item 11's warning with `unfolding` (the readers are widened to `pg_` only with a traced
  argument); the guard `G` never stronger than the rows; item 10's state. Proofs as Part A's. **Commit 2. Split
  point.**

**Part C: Commit 3, the port and the pages.**
- test-mutator: `tests/memory/verifast/cell.c` in the ports' format (`tests/memory/verifast/account.c`: header,
  Adaptation, Left out, Line map), all seven functions over `cell(c)` and the getter `cell_value(c)`:
  `create_cell` ensures `cell(r) && cell_value(r) == 0`; `cell_set` ensures `cell(c) && cell_value(c) == v`;
  `cell_inc` requires a bound (an Adaptation) and ensures `cell_value(c) == cerastes_old_value(cell_value(c)) + v`;
  `cell_get` ensures `r == cerastes_old_value(cell_value(c)) && cell_value(c) == r` (no keep fact: item 8) and
  reads into a local, folds, then returns (VeriFast's `close` after the `return` is dead code: an Adaptation);
  `cell_swap` ensures each value is the other's `cerastes_old_value`; `cell_dispose` requires `cell(c)`. Twins in
  `tests/memory/negative/cell_*.c`: a missing `fold`, a wrong `ensures` value, a leaked cell, a use after
  `cell_dispose`, a swap that swaps nothing, `main`'s `assert` with the wrong number.
- The orchestrator, pages (every example a test): `annotations.adoc` "Predicates, pure functions, fold and unfold"
  rewritten for what is checked (the `cell` example and failing variants; a predicate over values, `in_range`,
  stays a front-end example and the page says `cerastes verify` rejects it until M4.5f2); `error-messages.adoc`
  (the predicate texts of `permission`, `leak`, `uninitialized`); `memory.adoc` (a section on predicates over heap
  objects, the limits of §1); `verifying.adoc` (the "not verified" and "not supported" lists);
  `ordinary-compilers.adoc` (the two macros). The tutorial chapter is M4.5f2's (`plan.md`, "Docs").
  `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc`.
- **Audit C** (30 minutes): the port and its twins (each twin fails for its stated reason only). **Commit 3.**
- **The row's close:** record 0069 accepted; `plan.md`'s row to Done; `internal/notes/m4.5f.md` for M4.5f2; the
  full check; the close as session 1's. What slipped runs in session 3 from this plan.

## 6. Ensemble

The orchestrator (Opus at `xhigh`; record 0069, record 0067's item 17, the pages, every commit, each briefing at
spawn), the soundness-auditor (Fable at `xhigh`, a fresh instance per round), and Sonnet agents with disjoint files:
- **edg-backend:** `src/backend`, `src/driver`, `include/cerastes.h`, `scripts/bootstrap.sh`, `scripts/check.sh`,
  the build; P87; baselines, regenerations and `rejections.py`; `internal/encoding.md`, `internal/il-inventory.md`.
- **il-analyst:** `src/vir`, `src/viper` (one holder of `lower.cpp`); S56 (under `build/`); the self-test cases.
- **test-mutator:** `tests/`, the doc examples, the harness, pins, twins, the port; `viper_mutate.py` runs.
- **lint-owner** (a test-mutator instance): `scripts/lint_viper.py`, its tests and tools, `scripts/viper_tokens/`;
  it ends when lane L and Part A's lint rules are committed.
Agents never call the advisor, write each report to `build/m4.5f1/<s>/<role>-report-<n>.md` too, are replaced
from their state file when their context runs low, and stop every process they start before they hand back.

## 7. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline (`regen_vpr.py`, VIR self-test, `rejections.py`) | Step 0; session 2's start | recorded |
| F3's three files with `--long` | Commit 0 | as their `expect:` lines |
| S56's fixtures; P87's probes | Step 0 | the tables of §2 |
| `test_viper_tokens.py`, `test_lint_viper.py`, `test_lint_mutate.py`, `test_lintcmp.py`; the token check's timing over the corpus | L1; L2; after item 12's rules | pass (counts stated); at most 10 minutes added |
| `regen_vpr.py` + `vprdiff.py`; `rejections.py --base` | Parts R, A (each step), B (each step) | no existing file changes; only F2's messages |
| the VIR self-test | each lowering step | 0 problems |
| both lint commands of `check.sh` over the regeneration and the self-test | L1; before Commits 1, 2, L2 | 0 refused |
| new and changed tests through `run_tests.py`, once each, timed | at their part, on a build no queued fix replaces | as written (question 160) |
| `run_tests.py --update-golden` on F1's goldens | Part B | the added declarations only |
| `viper_mutate.py` on the new must-fail tests | Parts A, B | each new check row killed |
| an auditor's probes, on its audit worktree's build, inside its time box | each audit | reported |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc` | Part C | clean |
| `CERASTES_LONG=1 scripts/check.sh` | once per session, after its last code change | green |

No other run.

## 8. Questions and stop rules

Settled before the session: 545 to 548 above; the handoff's Q1 (the row S11 of `plan.md`) and Q2 (F3). A question
goes to the advisor first; one that blocks a commit or a part goes to the owner at once (the question dialog, a
push notification first). **Stop and ask:** an outcome outside P87's, S56's or LT's tables; an `expect:` line
outside §1's Flips that would change; an existing program's Viper or map that changes; a wrong program that
verifies and has no fix inside the item. A form the work turns up that is not in §1's table is pinned at once with
M8 as its home and listed as a deviation.

## 9. Acceptance

Session 1: Commits 0, R, L1 and 1a, and Commit 1 or its snapshot (L2 or "parked" with its reason); the full check
green; the cleanup reported per machine; the status entry (60 lines at most, the start-up reading measured,
sessions used against 2) and the handoff (250 lines at most). Session 2: Commits 2 and 3, record 0069 accepted,
`cell.c` and its twins in the suite, the pages built, the full check green, the row closed in `plan.md`.
