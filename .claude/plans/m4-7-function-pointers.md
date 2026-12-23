# M4.7 Function pointers (nine sessions, likely eleven): plan

Planned 2026-12-21, approved by the owner the same day.

## Context

M4.6 is closed (record 0075); its session 10 (question 667) runs beside this row's session 1. This row (`plan.md`,
"The order of what is left", row 2) makes C function pointers verifiable: **a function type carries a contract**,
written on its typedef; **a call through a pointer** is checked against that contract; **the place where a function
becomes a pointer** is where cerastes proves that the function meets it ("the pointer satisfies the type"); a
function pointer may stand in every position an integer may; VeriFast's `byref.c` and `functions.c` are ported, the
first with its by-reference list link (a predicate instance over `*n`); the pages and the tutorial chapter
"Function pointers".

**What the planning found** (six read-only surveys of the tree at `6e27aaf7` and of the fork at `f60b5cabed`, and
one advisor read of the draft; the reports in `internal/pending/m4.7/planning/`, the short form in
`internal/notes/m4.7.md`; **no spike or probe was run** (plan mode): every unspiked piece is a Step 0 table of §2
with a branch or a stop):
- Today a function pointer is refused by its type, a call that does not name a function is refused in `call()`,
  and a designator as a value has no reader. `Expr::Call` holds a `const Function*` and lowering reads only the
  callee's contract data; `heap_view` is the precedent for a `vir::Function` the encoder writes.
- **A contract on a typedef is refused by the fork** (#1835; record 0007 item 4); a registration flag is about 150
  to 250 lines of EDG.
- **Termination and the implicit atoms rest on "there are no function pointers"** (records 0013 item 5 and 0041
  item 12): `edges_` is keyed by routine and holds only callees with a verified body.
- **An enumeration is the model for the value** (`Type::Int` with an `IntType` of its own); arrays of object
  pointers are accepted in every storage but a counted `malloc` and a `const` array; the lint refuses a new Viper
  domain; lowering emits no `inhale`.
- `cerastes_seq(T)` **is itself a pointer to a function** (`seq_shape`): every new reader tests it first. `vtype`
  strips typedefs before it looks: a typedef's contract is read from the unstripped type.
- `nodes_filter(struct node **n, …)` of `byref.c` is refused today for **four** reasons: the instance over `*n`
  (0070 item 2), an atom beside an instance (0069 item 4), `&node->next` as the argument of a callee that holds
  an instance, and no measure a recursion over `*n` could state.

**Settled with the owner** (2026-12-21; `internal/questions.md`, "The planning of M4.7", numbered from 700 to stay
clear of session 10's):
- **700** a function pointer in **every position**: parameters, locals, results, structure members, globals, arrays
  (the widest of three options: +2 sessions).
- **701** `byref.c` is ported whole: **the by-reference form is built here** (+1 session, likely 2).
- **702** **satisfaction is by type:** the user writes nothing but `p != NULL`.
- **703** the planning is committed on the branch `m4.7`; **session 1 starts beside M4.6's session 10** (§0).
- **714** (a correction of 702's text, which said nothing is trusted): the functions of this unit are proved;
  **one trusted method per function type stands for a function this unit did not convert**; an exported function
  of this unit with the type's signature is a possible target (its `static` locals pass through the call), and
  **a recursion that only another unit could close through a pointer is a stated limit**, not a refusal (unsound
  in principle for termination only, as record 0013 item 5's limit is).
- **715** **a function that is only declared may take and return function pointers** (about +0.5 session).
- **716** **`&x` of a pointer local is a by-reference argument too**, built after the port (+0.5 to 1 session).

**Settled by the planner, for the owner's review** (704 to 713, each fail closed, logged the same place): the
contract on a typedef, by a fork series on today's pin as question 579 chose (704); a function type without a
contract is identified by its signature and has the empty contract (705); a value is a number, and a dispatcher
Silicon verifies holds the proofs (706); a recursion through a pointer that this unit can see is refused (707);
`null-dereference` for a null call, one new category `function-type` (708); `functions.c` with `fmap`'s contract
empty and its two value checks left out, a cerastes test keeps them (709); §1's "Not built" (710); a `const`
table on M4.6's read-only storage, other `const` function-pointer objects S15's (711); the port counts by
`cerastes_seq_len`, as `reverse.c`'s (712); a contract type follows the rules of a contract without a body (713).

Record **0076 (Function pointers)**, or the next free number, is filed by session 1 from §2 before code (invariant
6); from then on the record wins over this plan.

**Size:** 9 sessions, likely 11, against the row's 1: the core 5 (6) with a first session that only prepares
(the advisor's read: M4.6's first session ended at Commit R), 2 from answer 700, 1 (2) from 701, 1 from 715 and
716 ("Against depth", rule 3: told with each question). **If an overrun is foreseen, the cuts are the owner's,
offered in this order:** range atoms and quantifiers over a mutable table; `const` tables; results; Part N2.

## 0. Start (session 1)

- **The owner's command:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7 && claude --agent
  orchestrator --model opus --effort xhigh`, first message `M4.7, session 1, from Step 0
  (.claude/plans/m4-7-function-pointers.md)`. The worktree and its branch `m4.7` exist: the planning made them from
  `main` `6e27aaf7` and its commit is the only one. Later sessions: the same worktree, `M4.7, session <n>, from Part
  <X>` as the handoff says.
- **Beside M4.6's session 10** (answer 703), until the branch `m4.6` holds that session's close commit:
  - nothing of it is touched: its worktree `.claude/worktrees/m4.6`, its branch, its `build/`, its processes, its
    container and its lane `~/cerastes-e1e2/base` on the box; the main checkout's uncommitted
    `internal/handoff.md` is the owner's;
  - **the machine limit is the machine's** (12 runs, handoff §4), and session 10 may use all of it: this
    session's agents together use at most **5** verifier runs and never more than 12 minus the runs `pgrep -c
    java` shows, each batch after `free -g` (6 GB available at least); no local `check.sh`;
  - **no watchdog of ours** while session 10's runs (it is one per machine: its emergency rule kills the largest
    Silicon of any session); one is started when session 10 has closed;
  - on the box nothing of ours runs beside its full check (`docker ps`: `m4.6-s10-check`), and our lane is
    `~/cerastes-m4.7/base`;
  - the handoff in this worktree is session 9's: its §4 binds; its §1 to §3, §7 and §8 are session 10's.
- **Merge M** (once: when `main` holds session 10's close, at this row's next split point, else as the next
  session's first step): `git merge main` here, never a rebase. Conflicts are expected in the documents
  (`internal/handoff.md`: this branch's text, with main's §2, §5 and §8 folded in at once; `internal/status.md`
  and `internal/questions.md`: both sides, by date; `plan.md`: main's rows with `plan-md-rows.md` applied) and
  possible where session 10 works (record 0011, `diagnostics.def`, `tests/README.md`, `scripts/run_tests.py`,
  `scripts/test_run_tests.py`, `src/driver/selftest.cpp`, `encode.cpp`, `internal/encoding.md`, the pages "Error
  messages" and "Verifying a program"): each file's owner resolves it, and the auditor reads a function body both
  sides changed. Then the build, the baseline cut again at the merged tip, this row's tests, and a regeneration
  that differs from the last baseline only by what session 10's handoff lists. The merge commit holds nothing else.
- **The planning's texts** (`internal/pending/m4.7/planning/`: `status-entry.md`, `questions.md`,
  `plan-md-rows.md`) are folded into `internal/status.md`, `internal/questions.md` and `plan.md` by session 1's
  close-out commit.
- **Worktree** `.claude/worktrees/m4.7`, branch `m4.7`; no submodules and no build yet (Step 0). Session directory
  `build/m4.7/s<n>`.
- **The fork.** The clone `~/Documents/compiler` is the owner's checkout (branch `cerastes`, tip `f60b5cabed`,
  which contains the pin `f6ef17b29e`): untouched. The series lives on a new branch `cerastes-fntype` from the pin,
  in a worktree of the clone at `.claude/worktrees/m4.7-fork`; cerastes is built against it only in a second
  cerastes worktree `.claude/worktrees/m4.7-edg` with its own `build/` (`CERASTES_EDG_SRC`). The suites run on the
  box (`internal/notes/side-sessions.md` lines 59 to 125; the scripts `internal/pending/m4.5f3/s2/tools/fork/`;
  11 minutes for both configurations). Never rebase or force-push; the owner pushes; the upstream merge stays M5b's
  (question 579). Both extra worktrees go at the row's close.
- **Read at start (about 105 KB):** this plan; `internal/handoff.md`; `internal/notes/m4.7.md`; record 0013 items
  4 and 5; record 0011 items 5, 6 and 9; record 0021 item 4; record 0041 items 3 and 12; record 0007 items 4 and
  6; record 0018 items 1 to 3. Later sessions read record 0076 in their place; Part N's adds record 0070 items 2
  and 3 and record 0069 item 4. The reports go to the briefings: `survey-calls.md` and `survey-values.md` to both
  implementers, `survey-edg-docs.md` to the fork lane, `survey-cells-results-lint.md` and `survey-arrays-enums.md`
  to Parts C and R and the lint-owner, `survey-instances.md` to Part N and its auditor, `advisor-read.md` to the
  auditor of Parts A and X.
- **Tests** on this workstation; the full check on the box when no check of session 10's runs there, else here
  after its close; **if neither machine may run it, the close waits** (handoff §4). **Builds:** `flock
  build/m4.7/build.lock cmake --build build/cmake`.
- **Shares** of the 5 runs: test-mutator 2, il-analyst 1, the second il-analyst 1, edg-backend 1; the lint-owner's
  and the auditor's runs come out of the test-mutator's while they run. After session 10's close, of 12:
  test-mutator 5, il-analyst 3, the second il-analyst 1, edg-backend 1, lint-owner 1, edg-fork 1; the auditor 4,
  only while no `run_tests.py` or `viper_mutate.py` run is active.
- **Advisor checkpoints:** before record 0076 is filed; before Commits 1, 2, 4, 5, 6, 7 and 9; before each close.
  **Audits early. A part not started by hour 10 opens the next session.**

## 1. Scope, with each form's consumer

**The consumers:** **(P)** the owed ports `tutorial_solutions/byref.c` (142 lines) and
`examples/functions/functions.c` (201) at VeriFast `0fb63506` (`~/Documents/verifast`); **(O)** the owner's answers
700 to 703 and 714 to 716; **(T)** the tutorial chapter (record 0049 item 4); **(R)** the row's scope sentence.

| Form built | Consumer |
|---|---|
| A function type: a plain one (by signature, the empty contract), and a typedef with `requires` and `ensures` (the fork series and the pin) | R, P (`int_predicate`, `fmap`), T |
| A function-pointer value as a parameter, an argument and a local; `==`, `!=`, the truth tests, the null constant | P, O (700) |
| The conversion of a designator and its proof (the dispatcher); the call through a pointer; the refusal of a recursion through one | P (`stack_filter(s, neq_20)`, `p(…)`, `map(l, plusOne)`), R |
| What this unit did not convert: the trusted method, the possible targets; a declared-only function that takes or returns a function pointer | O (714, 715) |
| A structure member, a global, a `static` local, an address-taken local, a member of a heap structure; static initializers | O (700), T |
| An array of function pointers in each storage, a `const` table, range atoms and quantifiers over one; a function-pointer result | O (700), T |
| A predicate instance and a getter over the place `*n`, with `owns(*n)` beside it; `&v->m` and `&x` as its argument | O (701, 716), P (`byref.c` lines 67 to 104), T |
| The two ports; the pages; the chapter "Function pointers" | P; invariant 8; T |

**Not built: each refused at its C line and pinned, with M8 as its home unless said.**
- **Function types:** one whose parameter or result is a function pointer; a marker or `owning` in a function
  type's parameter list, once the type is used; a predicate instance in a contract type's contract (713);
  `decreases` on a function type (so no measured recursion through a pointer); a contract on a typedef of a
  pointer to a function, on an alias-declaration, at block scope or in a template (the fork's refusals; M5, M7);
  a function declared through a contract type (`int_predicate f;`); a variadic function type; `functions.c`'s
  predicate families and predicate constructors.
- **Values:** a conversion between function types, to or from `void *` or an integer, a cast, `*f`; ordering and
  arithmetic; a designator of `main` (record 0041: `program_start` is reached once), of a `pure` function, a
  predicate, a lemma, a spec function, a library routine, a variadic or `noreturn` function, or of a function no
  direct call could name; a function-pointer parameter, result, local or call in a `pure` function (item 10's
  element comparison apart), a predicate, a lemma or ghost code; one in a sequence or a measure; `owning` and the
  initialization markers on one; a counted heap block of function pointers; the library's own callback routines
  (`qsort`, `bsearch`, `atexit`, `signal`: no contract, `void *`); C++'s own forms (references to functions,
  member pointers, lambdas, overload sets: M7).
- **By reference:** an instance over any other loaded place (`nodes(s->head)` in a contract, `**pp`, an element),
  in a loop invariant or a `check`, or beside `reads(*n)`; the list predicates of `owning` fields over a place; a
  predicate loop in a function that holds `owns(*n)` (0070 item 11); `fold` and `unfold` of `*n` directly; any
  use of `&x` but item 17's.
- **S15:** a `const` function-pointer object that is not an array (a `const` structure of them included).
- **Inside the row:** a form a later part builds is refused until its part lands, with a message naming it.

**Flips (pre-approved; any other `expect:` line that would change is a stop).** The test-mutator lists each
group's files by rule in Step 0; a pin the rule misses is a stop.
- **F1 (Commit R, string-only):** every message, comment and page sentence that names M4.7 for a form this row
  does not build names its home (`grep -n 'M4\.7' src/ tests/ doc/`: the `void *` sites `encode.cpp:32261` and
  `:32440` and their pins' comments, `:44312`, the marker and `owning` texts `:7638`, `:26165`, `:43609`,
  `:43659`). Proof: `rejections.py --base` and `internal/pending/m4.5f5/s4/tools/rejtexts.py`.
- **F2 (Part A):** `tests/scalar/negative/reject_function_pointer.c` is retired for positives. The marker,
  `owning`, lemma and arithmetic pins keep their lines (`reject_marker_function_pointer.c`,
  `reject_owning_function_pointer.c`, `reject_not_invalidating_function_pointer.c`,
  `lemma_reject_function_pointer_parameter.c`, `ptr_arith_reject_pointee*.c`, `ptr_step_reject_pointee.c`);
  `reject_not_invalidating_typedef_used.c` keeps its line with a new text.
- **F3 (Part B):** `tests/annotations/negative/requires_on_typedef.cpp` becomes a positive; its siblings
  `requires_on_alias.cpp` and `requires_on_function_pointer.cpp` keep their lines.
- **F4 (Part C):** `reject_struct_function_pointer_member.c`; the `owning` and marker pins on a member and a global
  keep their lines.
- **F5 (Part R):** `range_reject_function_pointer.c`.
- **F6 (Part N1):** the pins that refuse exactly item 13's form, if Step 0 finds any;
  `pred_rec_reject_instance_forms.c`, `pred_get_reject_apply_argument_forms.c`,
  `pred_reject_atom_beside_instance.c` and `pred_rec_reject_atom_beside_nodes.c` keep their lines.
- **F7 (Part N2):** the pins that refuse exactly item 17's form (`pred_reject_call_address_taken_argument.c` if
  its program is that form: listed by rule at the part's start); `own_list_unfold_addr_taken.c` and
  `own_list_store_through_alias.c` keep their lines.
- **No other existing program's Viper changes:** a new row is printed only for a program that has a function
  pointer or, from Part N1, an instance over a place.

## 2. Record 0076: rule text (revised only by the tables below and the audits)

**Function types and values (Parts A, X and B)**

1. **A function type and its contract.** A function type is either **a contract type**: a typedef of a function
   type whose declarator carries at least one `requires` or `ensures` after its parameter list (`typedef bool
   int_predicate(int x) CERASTES_REQUIRES(…) CERASTES_ENSURES(r, …);`), one type per typedef, found by following
   the typedefs of the unstripped type to the routine type that holds the attributes; or **a plain type**: any
   other function type, identified by its parameter and result types (so `bool (*)(int)` and a typedef without a
   contract are one type), with the empty contract. A contract type's contract is read as a function's is (record
   0006 item 2, amended: a typedef of a function type may carry one; the parameters by position, the result by its
   name), **under the rules of a contract on a function without a body** (no predicate instance: 0069 item 4;
   rule P: 0037 item 12; 0052 item 2a; no marker), and a function with a body's where those are narrower: item
   5's trusted method assumes it. Its parameter and result types are what a function's signature takes, without a
   function pointer. Every declaration of a function gives one parameter the same function type, else
   `annotation_mismatch`. `seq_shape` is tested before any of this.
2. **The value.** A pointer to a function type K is, in VIR, `Type::Int` with an `IntType` of K (`is_fn`: no
   bounds, and reading one is an internal error), and in Viper `Int`. 0 is the null pointer; **each function the
   unit converts to a pointer gets a positive number** when its first conversion is read; any other value is a
   function this unit did not convert. It is refused wherever an enumeration is (arithmetic, unary and bitwise
   operators, compound assignment, `++`, a subscript, a count, a bound variable, a `switch`), and also in an
   ordering and in every conversion to or from another type. Accepted: `==` and `!=` between two values of one K
   and against a null constant, `!p`, `p` as a condition, `?:` with arms of one K, assignment, passing,
   returning, and the call (item 6). No fact is stated about a value (no `requires`, `ensures`, invariant or
   atom conjunct) and none is needed. No Viper domain, function, axiom or `inhale` is added; the lint learns the
   field prefix `fn_` and the two method stems of item 5.
3. **By type** (answer 702). The typing rule the encoder enforces, with `check.cpp` behind it: a value of type
   pointer to K comes only from a null constant, a conversion to K (item 4), another value of that same type, or
   from outside the unit (a parameter of a function another unit may call, an unknown global, what a declared-only
   function returns or writes). K of an expression is its VIR value's `IntType`, never the IL expression's type.
   So at run time a value is null, a function this unit converted to K (proved: item 5), or a function some other
   unit converted to K (trusted: items 5 and 8). The user writes `p != NULL` where a call needs it and nothing
   else.
4. **A conversion site** is a function designator `f` or `&f` (parenthesized or not; in C++ also the folded
   address constant) where a value of type pointer to K is expected: an argument, an initializer (static ones
   included), the right side of an assignment, a `return`, an arm of `?:`, an operand of `==` or `!=` whose other
   operand has that type. K is always the destination's (the callee's `vir::Param`, the variable, member, element
   or result). It makes `f` **an implementer of K** and yields `f`'s number. `f` is a function a direct call
   could name there (record 0011 item 5) whose parameter and result types are K's exactly, and none of §1's
   refused designators. A designator anywhere else is refused.
5. **The dispatcher** ("the pointer satisfies the type"). For each K with an implementer or a call, the encoder
   writes two `vir::Function`s under stems no C name can have. **`fnptr_ext_<k>`** has no body: K's parameters,
   then the pointer; K's contract; trusted, with the reason "a function this unit did not convert to `<name>`:
   another unit's proof" (answer 714; the trust a declared function without a body has, record 0011 item 6, with
   0041's assumption (b) and the limit of item 8). **`fnptr_call_<k>`** has the same signature, K's contract and
   one more `requires`, `fp != NULL`; its body is `if (fp == f1) return f1(args); … if (fp == fN) return
   fN(args); return fnptr_ext_<k>(args, fp);` over K's implementers. It is checked, lowered and verified as any
   function is, so for every implementer K's `requires` gives its `requires`, and what it returns gives K's
   `ensures`, under every row of a direct call, the leak rows included; K's contract is checked for
   well-formedness once, at the typedef's lines. While a branch is lowered, every map entry but an `internal` one
   gets the category **`function-type`**, the position of that implementer's first conversion to K, and a message
   that names the function, the type and the row's own text, with notes at the type and at the function. Nothing
   else is trusted. The success line is unchanged (record 0011 item 9: its sentence about functions defined
   elsewhere covers the method), and the Verifying page says what it stands for.
6. **A call through a pointer** `e(args)` or `(*e)(args)`, with `e` any expression of type pointer to K the
   value readers take (a parameter, a local, `s->cb`, `tab[i]`, a global, a call's result), is a call of
   `fnptr_call_<k>` with `e` as its last argument. So `e` is sequenced as an argument is (records 0020 item 4 and
   0021), K's `requires` are `precondition` rows at the call with notes at the typedef, K's `ensures` are what the
   caller learns, and `fp != NULL` is a row of category **`null-dereference`**. It stands where a call of a
   function with K's contract may: not in a contract, a `pure` function, a predicate or a lemma.
7. **The call graph and termination.** `edges_` is keyed by routine and the dispatcher has none, so **at the
   completion point** (after the last body is read; before any reader of the graph and before `check_program`:
   P94 (e)) each function that calls through a pointer to K gets a marked `edges_` entry to every implementer of K
   with a verified body, and the dispatcher's body is written. From then on the implicit atoms of `static` locals,
   the held and read-only groups and the loop analyses see through a pointer as through a direct call, and the
   dispatcher carries the union of its implementers' implicit atoms. **A cycle that holds a marked edge is
   refused** (a new tag, at a conversion site on it: "recursion through a function pointer"): the dispatcher has
   no measure and a function type takes none.
8. **What this unit did not convert** (answers 714 and 715). **A possible target of K** is a function of the unit
   with external linkage, a verified body and K's signature that is not an implementer of K: another unit may
   convert it and hand the pointer back. `fnptr_ext_<k>`, and so the dispatcher and every caller through K, carries
   the implicit atoms of the `static` locals of K's possible targets (marked edges that count for atoms only),
   so a call through a pointer never leaves such a local's value known. **A recursion that closes only through a
   possible target is not detected**: record 0013 item 5's limit is widened to it ("or when another unit hands
   this unit a pointer to one of its own functions") and the Verifying page says so; it concerns termination
   only. **A function without a body whose signature mentions a pointer to K** is called as any declared function
   is, by its trusted contract, which may compare the pointer (`!= NULL`). It counts as calling through K: its
   callers get item 7's marked edges (a cycle through it and an implementer is refused), and its method carries
   the atoms `fnptr_call_<k>` carries. Library routines are as they were.

**Cells, arrays and results (Parts C and R)**

9. **Cells.** A function pointer may be a structure member, a global, a `static` local, a local whose address is
   taken and a member of a heap structure, and the pointee of `owns`, `reads` and of a pointer to pointer. Its
   cell is `v_fn_<n>_<name>: Int` with its flag `d_fn_…`, numbered as an enumeration's; an atom over it has no
   range conjunct; zero is null in every zero fill (`calloc`'s view: record 0047 item 2's platform assumption,
   stated for function pointers too). A static initializer `= f` is a conversion site at the declaration and a
   known value leaf; `program_start` states it as it states an integer's. An unknown global (record 0041 item 3)
   holds an unknown value, which item 3 covers.
10. **Arrays.** An array of function pointers is accepted where an array of object pointers is (automatic,
    global, `static`, member), with initializer lists (each element a conversion site), range atoms over `K **`,
    and quantifiers whose `pure` function takes the array as a pointer to its elements and reads an element only
    to compare it (`t[k] != NULL`; in a contract, as record 0061 has pointer elements). **A `const` array of
    function pointers** is read-only storage as record 0075 item 11's integers are: its holders know each
    element's value by per-index rows, so `table[i](x)` needs only the index in range and non-null elements. A
    mutable table gives its reader nothing but the type: non-null is stated by a quantifier.
11. **Results.** A function may return a function pointer; `return f;` is a conversion site; its contract may
    compare the result (`ensures(r, r != NULL)`). `pick(k)(x)` is item 6.

**The fork series and the pin (Part B)**

12. **The series** (branch `cerastes-fntype` from `f6ef17b29e`; small commits, each failing on its parent and
    passing on itself, tests in C23 and C++20 under a test attribute, no `cerastes` string in EDG, a feature macro;
    merged into the fork's `cerastes` when done; `internal/upstream/attribute-registration.md` gains its section).
    A new registration flag: an entity-attached attribute that has it may also stand after the parameter list of
    **the function declarator of a typedef declaration at file or namespace scope** whose declared type is that
    function type. It stays on the routine type, its arguments are parsed with the parameters in scope, and the
    result name is allowed with the scopes a function's `ensures` has. A second declaration of the typedef whose
    list is not equivalent is an error. Everything else stays #1835: a typedef of a pointer to a function, an
    alias-declaration, a block-scope typedef, a template. cerastes sets the flag on `requires` and `ensures` only,
    **in the commit that lands the reader** (the pin moves first and changes nothing). A function declared through
    a contract type is refused by cerastes.

**An instance over a place (Parts N1 and N2; amends records 0069 and 0070)**

13. **The form** (answer 701; amends 0070 item 2). In a function's `requires` and `ensures`, the argument of an
    instance of a user predicate may be `*n`, with `n` a parameter of type pointer to pointer to the predicate's
    structure, **when an unguarded `cerastes_owns(*n)` stands earlier in the same clause list**. It is the instance
    of the value the cell holds in the state the clause is read in: at entry for a `requires`, at the return for
    an `ensures` (after `*n = next` the function owes the instance of `next`). Under the same condition and with
    that instance held, a getter may be applied to `*n` (`g(*n)`, `cerastes_seq_len(g(*n))`,
    `cerastes_old_value` of them in an `ensures`), in the contract (T: the chapter's filter says the list did not
    grow) and as the measure (P). Anything else of §1's by-reference list is refused.
14. **The atom beside it.** The rule that no atom stands beside an instance (0069 item 4: two liveness lines on
    one cell would make the `requires` infeasible and the body verify vacuously) admits exactly item 13's
    `owns(*n)`: its liveness line is the cell's block's, the instance's is the pointee's, and item 16's row
    refuses the one case where they meet.
15. **The address of a link as an argument.** For a callee that holds an instance over the place of its
    parameter, the argument may be `&v->m` (`v` an unmarked pointer variable whose address is not taken, or a
    parameter; `m` a pointer member). The cell is matched by `call_atoms` first, then the instance of its value.
16. **Rows.** The unit is 0070 item 3's with the cell's value as `a` (the nullable guard included; never an
    unguarded liveness `acc`). **A separation row compares liveness cells** (`lvloc(block_of(n))` against
    `lvloc(block_of(*n))`) at each call and return, category `permission`; an infeasible `requires` can be
    established by no caller, and the row gives the failure a category. The strict pair row includes loaded
    pointers. The leak exemption of a returned instance reads the cell at the return. No row is keyed by a
    parameter index for a loaded argument. A recursion that leaves the list at `*n` as long as it was fails
    `termination`.
17. **The address of a local** (Part N2; answer 716). The argument of item 15 may also be `&x`, `x` a pointer
    local of the caller. `x` is then a memory cell (record 0032), and the instance, `fold`, `unfold` and the
    caller's reads take `x` as the value its cell holds at that point; its address is taken only as such an
    argument. A loop that carries the instance of such a local, an `owning` list variable and every other use of
    `&x` keep their pins.

**Diagnostics and pages**

18. One new error category, `function-type` (record 0011 item 10's tables, the lint's `MAP_CATEGORIES`,
    `tests/README.md`, a section of "Error messages" with its must-fail example); one new rejection tag (item 7);
    every other refusal uses the existing carriers with a text that names the form and its home. Pages:
    "Annotations" (a contract on a function type; the sentence that forbids it), "Memory and ownership" (function
    pointers, their cells, `const` tables; an instance over a place), "Verifying a program" (what is trusted about
    a pointer this file did not make, the possible targets, the widened limit; the not-supported list), the
    tutorial chapter (Part D).

**Step 0 tables**

**P94 (edg-backend; `scripts/cerastes-fe.sh --il_display`, both modes; probes and readers under
`build/m4.7/s1/p94/`, the table into `internal/il-inventory.md`).**

| Probe | Outcome → what is built |
|---|---|
| (a) the type of a parameter, a local, a member, a global, an element and a result declared `T *` (T a typedef of a function type), `R (*)(…)`, and through a pointer typedef; on each declaration of a function | the typedef survives from the pointer to the routine type everywhere → item 1; lost in a position → a function type there whose signature equals a contract type's of the unit is refused (a written `requires` is never dropped); if that cannot be told → stop; `seq_shape` takes any of them → stop |
| (b) `p(v)`, `(*p)(v)`, `s->cb(v)`, `tab[i](v)`, `pick(k)(v)`: operand 0 of `eok_call` | a value expression the readers take, `(*p)` one indirection over it → item 6; one more conversion node → its reader; anything else → that callee form is pinned |
| (c) the designator as a prototyped argument, an automatic and a static initializer, an assignment, a `return`, a `?:` arm, an operand of `==`, `&f`, in parentheses; C and C++ | `enk_routine`, `eok_address_of` over it, or the `abk_routine` constant, and no other node → item 4; another node → read only if it is positively that conversion, else pinned |
| (d) under the series, in `m4.7-edg` with the flag set there (Part B's first step): where the attributes sit, the parameter levels and the result name in `requires` and `ensures`, a typedef written twice, once without its contract, a function declared through it | record 0007 item 6's table holds and the contract is read from every spelling of the typedef → item 1's reader; else the reader follows the probe where positions are unambiguous; a spelling that loses the contract → refused; ambiguous → stop |
| (e) every reader of `edges_` and of the VIR call graph, and when it runs (`add_static_local_atoms`, `calls_reach`, `require_measures_in_cycles`, `settle_instance_measures`, `check_program`); how an entry for a callee without a routine, and one that counts for atoms only, can be held | all run after the last body is read (the advisor read `encode.cpp:44671-44679` so) and marked entries fit → item 7's completion point; one runs earlier → it moves, or a pre-pass collects the conversion sites; neither in 2 hours → stop |

**S62 (the second il-analyst; Silicon in emitted form; fixtures for `tests/viper-smoke/memory/s62_*.vpr` with
twins, committed by the test-mutator).**

| Spike | Outcome → what is built |
|---|---|
| (a) Step 0: a dispatcher over two functions and the trusted method, a caller with `p != 0`; twins: an implementer with a weaker `ensures`, one with a stronger `requires`, a caller without `p != 0`, `assert false` after the call; a possible target with a `static` local that calls through the pointer and then checks the local (must fail), and the same through a declared-only function | all verify and each twin fails at its row only → items 2 and 5 to 8; else stop |
| (c) Step 0: item 13 on `nodes_filter`'s shape: both units over the cell, the liveness amounts, the calls on `&node->next` and on `n` after `*n = next`, the measure; twins: `assert false` after the `requires`, under `*n == null` and after each call, the old value's instance returned, a recursion that does not shorten the list, a read of `*n` kept across the call, the cell inside its own node | the shape verifies and every twin fails at a mapped row → items 13 to 16; a `requires` Silicon finds infeasible, or a twin that verifies → stop and ask (answer 701 is then the owner's again) |
| (b) before Part C: a member and a global cell of the kind with `program_start`'s row; a `const` table read at a symbolic index, then called | within 10 s → items 9 and 10; the index does not split → the page says to test the index, pinned |
| (d) before Part P: `byref.c` and `functions.c` whole in emitted form | verify → §6's ports; a clause no form supports → the port's "Left out" line with a pin, unless it is `nodes_filter`'s or a call through a pointer: those → stop |
| (e) before Part N2: item 17 in emitted form: the caller's cell for `x`, `fold` and `unfold` over its value, the call on `&x`; twins as (c)'s | verifies with every twin failing → item 17; else it is pinned and the owner told |

**FP (edg-fork, session 1, 4 hours): where the fork accepts the attribute.**

| Approach | Outcome → what is built |
|---|---|
| the typedef's own function declarator counts as a top-level declarator for a flagged attribute; the attribute stays on the routine type; the result name's scope as on a function | item 12's tests pass in both modes, and `GH-postfunc-err*`, `GH-result-name-err*` keep their recordings → item 12 that way |
| the attribute is moved to the typedef's entity | the same → so, and P94 (d) follows it |
| neither in the time box | stop and ask (on offer: plain types only in this row, contract types a row of their own) |

## 3. Session 1: Step 0, record 0076, Commit R; the fork lane starts

Hours: Step 0 with P94 (a) to (c) and (e) and S62 (a) and (c) to 5; record 0076 filed by 6; Commit R by 7; the
fork series' commits by 9. **Part A is session 2's**: only its tests are pre-registered here.

**Step 0.** edg-backend: the submodules with `--reference`, `scripts/bootstrap.sh`; the baseline into
`build/m4.7/s1/base` (`scripts/regen_vpr.py`, the VIR self-test, `scripts/rejections.py`:
`internal/pending/m4.6/s9/briefings/edg-backend-base.md`); P94. The second il-analyst: S62 (a), then (c).
test-mutator: the Flips' lists by rule; Part A's tests pre-registered. lint-owner: every lint rule and test that
names a method stem, a field prefix or `enum_` (`survey-cells-results-lint.md` section 6). The orchestrator files
record 0076 when P94 and S62 are in (advisor first).

**The fork lane (edg-fork: an edg-backend instance that owns the fork worktree, its tests, the box and the
worktree `m4.7-edg`; no file of this worktree's `src/`).** Session 1: FP, then item 12's commits with their tests.
Session 3: the two 64-bit suites on the box (no difference beyond the pin's known ones), cerastes's regeneration,
rejections and walker goldens against the series in `m4.7-edg` (no difference: the flag is not set yet), **Audit
F** (60 minutes: item 12's refusals, each attacked with a program; nothing but a flagged attribute is accepted on
a typedef; a redeclared typedef; a template), then the merge of `cerastes-fntype` into the fork's `cerastes` (the
pin guard `scripts/edg_tree.py` wants the pin contained in it) and the suites once more.

**Commit R (F1).** Each owner rewords its own files; proof as F1 says; a 20-minute read of its diff by the
auditor before it is cut.

**The full check and the close** (every session): `CERASTES_LONG=1 scripts/check.sh` once, after the last code
change; red: one targeted fix (a 30-minute re-read if it touches `src/`) and one more run; still red: the owner at
once. Cleanup on every machine and the documents: `.claude/agents/orchestrator.md`, "Closing the session".

## 4. Session 2: Part A. Session 3: Part X, the fork lane's end, Part E

**Part A: plain function types, values, conversions, the dispatcher, calls (items 1 to 7 without contract
types; parameters, arguments, locals whose address is not taken; Commit 1).** edg-backend: the type reader
(`vtype`, `signature_vtype`, the per-declaration comparison), the designator readers at item 4's sites, `call()`'s
indirect branch, the two synthesized functions and the completion point, the marked edges, item 7's refusal, the
diagnostics. il-analyst: `IntType::is_fn` and every site that distinguishes an enumeration
(`survey-arrays-enums.md` section 6 is the list: each revisited, with ordering and conversions refused in
`check.cpp` too), the number of a designator, the category override of item 5 (`meta`), the self-test cases.
lint-owner: the prefix, the two stems, `function-type` in `MAP_CATEGORIES`, the trusted method's tag.
test-mutator: about 70 files (`tests/memory/fnptr_*.c`): each accepted operation with a twin at its row; a call
with and without `p != NULL`, and inside a loop; one, two and no implementers; an implementer that needs more
than the type gives, promises less, leaks, or touches memory the type does not grant (each `function-type` at the
conversion); a function that uses a string literal, a `const` global and a `static` local as an implementer (the
implicit atoms reach the caller); recursion through a pointer (direct, mutual, through a parameter passed on);
one pin per form of §1 this part owns, in both modes.
- **Proofs** (each part's, before its commit): `vprdiff` against the base (only the Flips' files change);
  `rejections.py --base` with `rejtexts.py`; the VIR self-test; both lint commands 0 refused; `run_tests.py
  --check-headers`; `scripts/format.sh --check`; `check_doc_examples.py` when a page or example changed;
  `viper_mutate.py` on the new must-fail tests.
- **Audit A** (90 minutes): a conversion the readers do not see or read with the wrong K (every site of item 4,
  both modes, in parentheses, under a cast); a value that reaches another function type; `seq_shape` first; the
  dispatcher complete before each graph reader of P94 (e); recursion through a pointer in every shape; the
  enumeration sites; the trusted method's contract is exactly the type's. **Commit 1. Split point.**

**Part X: what this unit did not convert (item 8; Commit 2).** edg-backend: the possible targets and their
atoms-only edges, the declared-only function's edges and refusals. il-analyst: the atoms on `fnptr_ext_<k>`, the
dispatcher and a declared-only function's method. lint-owner: the trusted methods' rows. test-mutator: about 30
files: the advisor's program (an exported function with a `static` local that calls through a pointer and then
checks the local: `check` fails; the same function `static`: verifies), the same through a declared-only
function, a declared-only function that returns a pointer which is then called, a cycle through a declared-only
function and an implementer (refused), `p(x) + g(y)` with `g` a possible target (`unsequenced`), with twins.
**Audit X** (60 minutes, with `advisor-read.md`): a possible target the rule misses (linkage, a signature that
differs only by a typedef, C++ linkage); a declared-only function whose method lacks an atom; what the page says
is trusted is all that is. **Split point.**

**Part E: the pin (Commit 3), after the fork lane's end.** edg-backend: `third_party/edg` to the series' tip
(contained in the fork's `cerastes`; unpushed until the owner pushes: the handoff asks, `fork-local` serves
meanwhile, a box lane gets a bundle), the feature-macro guard in `register_attributes.cpp` (a 15-minute read of
its diff). Proof: byte-identical regeneration, the rejection corpus and the walker goldens unchanged.

## 5. Session 4: Part B. Session 5: Part C. Session 6: Part R

**Part B: contract types (items 1 and 12's flag; F3; Commit 4).** edg-backend: P94 (d); the flag on `requires`
and `ensures`; `contracts_of` for a routine type and `encode_contract` freed of its routine (`survey-edg-docs.md`
section 9); the refusals (a function declared through the type, markers, a function-pointer parameter of a type,
a predicate instance). il-analyst: only if a pin fails. test-mutator: about 35 files: a type with value clauses,
with `owns` and `reads` of a pointer parameter, with `cerastes_old`, with a named result; a call that breaks the
type's `requires` (`precondition` at the call) and a caller that needs more than its `ensures`; implementers
against each clause (`function-type`); two contract types of one signature (a value of one is refused for the
other); the type written twice; ill-framed contracts; the pins of item 1's rules. **Audit B** (60 minutes): the
contract is read from the node the typedef names, in every declaration, spelling and mode; the parameter levels;
no form a contract without a body may not hold; nothing on a typedef is accepted without its reader.

**Part C: cells (item 9; F4; Commit 5).** S62 (b) first. edg-backend: `struct_info`, `global_vtype`, the four
initializer readers before `address_target`, the address-taken local, the zero-value sites of `encode.cpp`.
il-analyst: `cell_suffix`, `fkey`, the sites that fall through to `*t.int_type`
(`survey-cells-results-lint.md` section 5 (b)), `dummy_value`, `program_start`. lint-owner: `_leaf_kind` and the
views for `fn_`. test-mutator: about 60 files: a member (automatic, global, heap by `malloc` and `calloc`), a
global and a `static` local with and without an initializer, internal and external linkage, an address-taken
local and `K **` with `owns` and `reads`, structure copy and assignment, a callback kept in a structure and
called (the tutorial's shape), a member read before it is written (`uninitialized`), each with its twin; the
`owning` and marker pins. **Audit C** (90 minutes): every zero-value site; a static initializer's obligation
exists though no body holds the conversion; unknown globals; a member reached through a predicate; nothing treats
the cell as an object pointer (`ptr_use`, `WF`, the splits).

**Part R: arrays, `const` tables, results (items 10 and 11; F5; Commit 6).** edg-backend: `array_vtype` and its
global and member twins, `read_array_element`, `const_array_gate`, `folded_const_element`, the quantifier leaf
rule (`enc:23744`: the bound variable never of this kind), the result in `routine_vtype` and `return`. il-analyst:
`ro_k1`, `is_known_scalar_elems`, the range-atom arms. test-mutator: about 60 files: tables in each storage, a
`const` table called at a literal and at a symbolic index and inside a loop, a mutable table with and without
the quantifier, a table passed by `reads_range`, a hole (`NULL`) in a table, a function that returns one of two
functions, with twins; the counted-heap pin. **Audit R** (60 minutes): element values are known only for a
`const` table; the quantifier's leaf rules; a returned pointer is the callee's type.

## 6. Session 7: Part N1. Session 8: Parts P and N2. Session 9: Part D, the row's close

**Part N1: an instance over a place (items 13 to 16; F6; Commit 7).** S62 (c) ran in Step 0; record 0076's items
are read by the advisor before code. edg-backend: `predicate_use`, `encode_contract`'s atom rule,
`contract_instances_of`, `requires_hold_instance`, `application`, `instance_call_argument_ok`. il-analyst:
`check.cpp`'s `instance_argument`, `instance_rules`, `instance_call_rules`, the getter, measure and old-value
rules; `lower.cpp`'s `instance_arg_value`, `instance_call_rows`, `instance_returns`, `getter_frame_rows`, the leak
snapshot, the separation row (`survey-instances.md` sections 2 and 6 list the sites and the sizes: about 650
lines). lint-owner: `PRED_ACC_RE`, `PRED_PERM_ROW_RE`, the atom-beside rule, the liveness rule (150 to 250 lines;
the estimate's largest risk: a rule that cannot be written in the session is pinned to S9 with its test, and the
commit waits for the owner only if the lint would then pass a wrong file). test-mutator: about 60 files
(`tests/memory/pred_place_*.c`): the form in `requires`, `ensures` and both; the cell written and not written;
the getter and the measure; the calls on `&v->m`, `&s->head` and `n`; twins for each of the survey's ten hazards
(`survey-instances.md` section 6); the pins of §1's by-reference list. **Audit N** (120 minutes): the ten
hazards, each with a program; the framing order; the liveness cell; a stale leak snapshot; null; the key.
**Likely to run into a second session: its audit fixes then open session 8.**

**Part P: the ports (Commit 8).** S62 (d) first. test-mutator: `tests/memory/verifast/byref.c` (whole:
`nodes_filter` by reference with the measure `cerastes_seq_len(node_values(*n))`, its `fold` and `unfold` over a
local read from `*n`, `&(*n)->next` written `&node->next`; counts by sequence length (712); `int_predicate` a
plain type, its `requires true; ensures true;` absent as in every port) and `functions.c` (`lseg(n, 0, v)` as
`nodes(n)` and its getter; `fmap` with the empty contract; `map`'s `void *f` is `fmap *f`; a prototype for
`nodes_ith`, used before its definition; `map` and `maprec` keep the length; the two value checks of `main` in
"Left out", 709), each with its header (adaptation, left out, line map) and twins at its rows;
`tests/memory/fnptr_map_plus_one.c` with a contract type and the two checks. il-analyst and edg-backend: only if
a clause fails. **Audit P** (45 minutes): each adaptation against VeriFast's text; nothing left out that a built
form covers.

**Part N2: the address of a local (item 17; F7; Commit 9).** S62 (e) first. edg-backend: the argument reader and
the `fold`, `unfold` and instance arguments over a local that is a cell. il-analyst: the rows of items 15 and 16
for the caller's cell. lint-owner: the caller-side shapes. test-mutator: about 30 files: `push(&head, v)` and
`filter(&head, p)` from a local, with `fold` and `unfold` before and after, twins as S62 (e)'s; the pins.
**Audit N2** (60 minutes): the local's value read at each use, never a stale one; no other use of `&x` slips in.

**Part D: the pages and the chapter (Commit 10).** The orchestrator: item 18's pages; record 0076's "As built";
the notes (`m8.md`: §1's list and every pin's home; `s15.md`; `m4.8.md`; `process.md`). test-mutator: the
tutorial's examples (`doc/modules/ROOT/examples/tutorial/fnptr_*.c`, each with its `_error` twin): a callback
parameter with a contract type; a function that does not satisfy the type; a call that forgets `p != NULL`; a
callback kept in a structure; a `const` dispatch table; the by-reference filter called on `&head`. The chapter
`pages/tutorial/function-pointers.adoc` after "Strings", its `nav.adoc` line. **Audit D** (45 minutes): every
sentence of the pages against the record and a test; what is trusted is said. Record 0076 accepted; the row
closed in `plan.md`; both extra worktrees removed (the series' branch stays).

## 7. Ensemble

The orchestrator (Opus at `xhigh`: record 0076, the pages, every commit, each briefing at spawn, Merge M), the
soundness-auditor (Fable at `xhigh`, a fresh instance per round), and Sonnet agents with the files the handoff's
§4 gives each (edg-backend, with `include/cerastes.h`, P94, the baselines and `rejections.py`; il-analyst, one
holder of `lower.cpp`; test-mutator, with the `viper_mutate.py` runs; lint-owner, with `lint_mutate.py`), and:
- **a second il-analyst** with no file of `src/`: S62, under `build/`; its fixtures go to the test-mutator;
- **edg-fork** (an edg-backend instance; sessions 1 and 3): the fork worktree, its tests and suites, the box, the
  worktree `m4.7-edg`, `internal/upstream/attribute-registration.md`.
Agents never call the advisor, write each report to `build/m4.7/s<n>/<role>-report-<k>.md` too, keep to their
share of the verifier runs, are briefed fresh per part from their state file, and stop every process they start.
Every reader and lint rule is briefed as positive identification.

## 8. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline (`regen_vpr.py`, VIR self-test, `rejections.py`) | Step 0; each session's start; after Merge M | recorded |
| P94's probes; S62's fixtures; FP | as §2's tables say | §2's tables |
| the fork: each commit's test on its parent and on itself; the two 64-bit suites on the box | per commit; after the series, after each Audit F fix, after the merge into `cerastes` | fail then pass; no new difference |
| cerastes against the series in `m4.7-edg` (regeneration, rejections, walker goldens) | the fork lane's end; Part E | no difference |
| the proofs of §4 (Part A's list) | before each commit | as §4 says |
| the lint's tests (`test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py` with the token corpus) | before Commits 1, 2, 5, 6, 7 and 9 | pass |
| new and changed tests through `run_tests.py`, once each, timed; `test_run_tests.py` when the harness changes | at their part, on a build no queued fix replaces | as written (question 160) |
| `viper_mutate.py` on the new must-fail tests | each part's end, in a background lane with its own `--vpr-dir` | each new check row killed |
| an auditor's probes, on its audit worktree's build, in its time box and share | each audit | reported |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc` | each commit that changes a page | clean |
| `CERASTES_LONG=1 scripts/check.sh` | once per session, after its last code change | green |

No other run.

## 9. Questions and stop rules

Settled before the session: 700 to 716 (Context). A question goes to the advisor first; one that blocks a commit
or a part goes to the owner at once by the handoff's §4 (a push notification, the question in text, the 15-minute
timer; never the question dialog). **Stop and ask:** an outcome outside a table of §2; an `expect:` line outside
the Flips, or a golden file, that would change; an existing program's Viper or map that changes; a wrong program
that verifies and has no fix inside the item; a fork change beyond item 12, or a suite difference the series
causes; a trusted method beyond item 5's, an axiom, a domain, an `inhale`; a value of one function type that
reaches another and no refusal catches; a narrowing of an owner's answer (700, 701, 714 to 716), which is the
owner's again; anything that would touch session 10's worktree, branch or lanes; a difference between macOS and
Linux the driver cannot remove; a fixture or test over 120 s that no narrowing brings down. A form the work turns
up that is not in §1 is pinned at once with M8 as its home and listed as a deviation.

## 10. Acceptance

Session 1: record 0076 filed; Commit R; the fork series committed with its tests; the planning's texts folded
in; the full check green; the cleanup reported per machine; the status entry (60 lines at most, the start-up
reading measured, sessions used against 9, likely 11) and the handoff (250 lines at most). Session 2: Commit 1.
Session 3: Commit 2; the series merged and the fork's push asked for; Commit 3. Session 4: Commit 4. Session 5:
Commit 5. Session 6: Commit 6. Session 7: Commit 7. Session 8: Commits 8 and 9. Session 9: Commit 10; record 0076
accepted; the row closed in `plan.md`; the notes written. Merge M in the first session that can. Each session
the overflow rule adds is reported against "9, likely 11"; a twelfth is a question to the owner the moment it is
foreseen.
