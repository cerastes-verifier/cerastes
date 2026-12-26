# MA A2 Opaque inline asm: an `asm` statement under a contract is read as a trusted call, not refused (four sessions, likely five): plan

Planned 2026-12-26 on `main` = `437e6667b9`, against the pin move's Commit 1 (`9e83b3fe0d`; line numbers are of S15's tree
`9604346b7e`), beside two live sessions (the pin move on `m5b`, S15's session 2). **It executes after A1's close** (the
lane's order, one session of the lane at a time). Nothing in it needs A1's code; table T-A1 says what changes if the owner
starts it earlier. Approved by the owner the same day; the approved text also held the planning's own steps, which the
planning commit carried out.

## Context

**Why.** MA is the lane for C that uses intrinsics or assembly, with OpenSSL as the example (`plan.md`, "MA";
`internal/notes/ma.md`). A2 is its second row. Today every `asm` statement is refused (`unsupported_statement`, record 0012
item 12). **A user gets:** an `asm` statement that carries a contract is accepted, and its template is not read:

```c
uint64_t r;
CERASTES_ASM_ENSURES(r == a)
__asm__("" : "=r"(r) : "0"(a));          /* OpenSSL's value_barrier_64 */
```

The contract says what the outputs hold afterwards and which memory the block reads and writes. The block is trusted whole;
the success line counts such statements; under `-DCERASTES_RUN_CONTRACTS` the contract is also checked while the program
runs. A3 later verifies templates; A2 stays the escape for what A3 does not read.

**The owner's answers at this planning (2026-12-26, one dialog):**
- **1850** Spikes in plan mode: front-end probes, verifier runs on stand-in files one at a time, one build of the front end
  from a copy of the sources in the scratchpad.
- **1851** The contract of an asm statement **also runs** under the run-time opt-in, in A2 (against the recommendation):
  `requires` before the statement, `ensures` after it, C++ only. The dialog said 3 sessions, likely 4, for it; the cold
  reads sized the first parts again, and this plan is **4, likely 5** (`plan.md` says 2 (3)).
- **1852** GNU statement expressions in code (`({ ... })`: OpenSSL's `BSWAP8`, `ROTR`, `PULL64`) are not A2's: A3's
  planning sizes them and asks.

**Settled by the planner, for the owner's review** (each fails closed, or has no soundness content):
- **1853** The syntax: `cerastes::requires` and `cerastes::ensures` written before the statement (their registration gains
  the asm target; no fork commit). The macros are new, `CERASTES_ASM_REQUIRES` and `CERASTES_ASM_ENSURES`: under the
  run-time opt-in `CERASTES_REQUIRES` is C++26's `pre`, which cannot stand before a statement.
- **1854** The reading is a call of a function without a body (a *view*), not a new VIR statement: VIR has no havoc and no
  assume, and invariant 4 stays untouched. An output that is a plain variable takes any value of its type, then one call
  states the contract over the new values (measured: 6 s). Memory goes by address under atoms.
- **1855** No `expect:` line changes. `tests/scalar/negative/reject_asm.c` keeps its tag and line; its message gains the
  two macro names (the comparison of raw texts lists that one text).
- **1856** The memory rule holds both ways. The row's half, read per pointer: a `memory` clobber needs an atom in the
  contract, and each pointer among the inputs needs an atom on memory reached through it. Added, fail closed: an atom
  needs the `memory` clobber, because the compiler must be told too (the commonest fault of real inline asm, RUSTInA).
  Correct programs without the clobber are refused and told why.
- **1857** Operands: integer types of at most 64 bits; pointers as inputs. Built without a use in OpenSSL's C, at a test
  each: `rdtsc` and `cpuid` (the row names them), `pause` (a block without operands; basic asm under a contract).
  **Not built, found by the planning** (§9; each meets an older limit of the tool or the row's own rule): pointer-typed
  outputs (`rep movsb`'s `+D` and `+S`); two element outputs through one pointer (`cpuid` into `regs[0]` to `regs[3]`;
  variables work); a fence or a compiler barrier, which has a `memory` clobber and no operand to state a footprint with;
  a pointer input that is only compared. Also refused: `bool`, enumeration and flag outputs, x87 and vector constraints.
- **1858** The success line gains "; trusts the contracts of N asm statements" inside its parentheses when N is 1 or more.
- **1859** Linux on x86-64 only. Elsewhere every asm statement stays refused as today: the front end's operand layout and
  its x86 constraints depend on the host, and AArch64 is M8 (1801).
- **1860** The front end drops a `"cc"` clobber with its warning #1205; cerastes leaves the warning. Say so if it should be
  silenced: one line in the driver's command.
- **1861** Run time: prefix forms that keep the asm statement as their substatement (an unbraced `if` keeps its meaning;
  measured under g++ 16 at both levels, `-O0` and `-O2`: a wrong `ensures` stops the program with kind `assert` at the
  macro's line); `requires` at levels 1 and 2, `ensures` at level 2; a clause with `cerastes_old` is not checked.
- **1862** Fable by 1401: the advisor's read of record 0080 (session 1), Audits V, M and Z (sessions 2, 3 and 4). Full
  checks by lane rule 3: sessions 2 and 4. **1863** The planning's commit is on `main` (documents only); record **0080**
  and questions 1850 to 1899 are A2's (1864 to 1899 its sessions').

**The spikes** (`internal/pending/ma/a2/planning/spikes.md` and `spikes/`; S15's frozen build of `9e83b3fe0d`; load 30 to 50,
so compare times with each other only):
- **Front end.** An asm statement is `stmk_asm` with an `asm_entry`, in C and C++; each operand shows its direction, its
  parsed constraint and its expression (an `"m"` input is an rvalue of the place). `"cc"` never reaches the IL; `memory`
  does. The front end refuses a clobber of the stack or frame pointer and only warns on a `const` output.
- **Syntax (the scratch build: the targets of `requires` and `ensures` changed from `"r"` to `"r|a"`).** The attributes
  land on the asm entry (`source_corresp.attributes`) in C23 and C++20, the argument parsed in the function's scope;
  `ensures(name, e)` is the front end's error; a side effect in a clause passes it (the annotation checks need a route);
  `cerastes_old` of a `register` variable is accepted.
- **Models** (the call each statement would be read as, written by hand): `value_barrier` 4 to 5 s; a 128-bit product with
  two outputs and an in-out in a loop 6.6 s (`m7.c`: outputs by value); the converse fails; an output place read under
  another name is `permission`; OpenSSL's `mul_add` as three calls with the whole two-limb equation 31 s (148 s for a
  weaker text: the variance is large); three ranges in one call 28 s. The base's lint is clean on the six files tried.
- **Older limits of today's tool that the models met:** `owns_range`, or a pointer cell, beside the address of a local in
  one call ends in an internal check (exit 3; `m4e.c`, `m4f.c`, `m9.c`): this is why outputs go by value. An equality of
  two pointer arguments in the `ensures` of a function without a body is refused (`m9b.c`, record 0037 item 12); two
  element atoms on one parameter too (`m8.c`, record 0060 item 3). OpenSSL's `constant_time_select_64` does not finish in
  150 s with or without the barrier (masks that are not constants).

**The cold reads** (Opus, two; `cold-read-1.md` and `-2.md` there). The first found one unsound sentence (an input that no
clause names did not reach the call, so a `static` local's address could leave unseen) and fifteen other faults; the
second, on the repairs, nothing unsound and twelve faults (a variable with two parameters loses an atom its partner; an
atom's operand is a place; `mul_add` could not name its `"m"` operand). All are repaired here.

## 1. Base, worktree, the lane's rules, the places

- **When and where.** After A1's close. The base is `main` if A1 is in it, otherwise the tip of `ma-a1`. The owner's
  command: `git -C /home/matt/Documents/cerastes/cerastes worktree add .claude/worktrees/ma-a2 -b ma-a2 <base>`, then in
  that worktree `claude --agent orchestrator --model opus --effort xhigh`, first message
  `MA A2, session 1, from Step 0 (.claude/plans/ma-a2-opaque-inline-asm.md)`.
- **Worktree** `W` = `.claude/worktrees/ma-a2`, branch `ma-a2`; submodules and build as A1's plan §1 says. Session directory
  `S` = `W/build/ma-a2/s<k>`; builds under `flock W/build/ma-a2/build.lock`; kept reports in
  `internal/pending/ma/a2/s<k>/`. **Never `cd` into a worktree.** Tools: copies of A1's session tools re-pointed to `W` and
  the slice `cerastes-ma-a2.slice`, never the originals.
- **Read at start (the orchestrator):** this plan; `internal/handoff.md`; `internal/notes/ma.md` section 2;
  `.claude/agents/orchestrator.md`; record 0012 item 12, 0006 item 2, 0011 item 9 and 0060 item 3: about 135 KB with the
  handoff of the planning day (61.5 KB). Records 0037 item 12 (16 KB), 0047 item 2 (7 KB), 0042 (the markers) and 0008's
  "Amended by S17" go to briefings.
- **The lane's rules** (`ma.md` section 2) hold: code in new files behind named places; every commit shows the Viper of
  every existing test byte for byte and the rejection corpus unchanged (A2 has no flip); no fork commit, no pin move.
- **The places in shared files** (this replaces A2's line of `ma.md`'s table; Step 0 reads every live branch's diff
  against it):

  | File | A2's place, and nothing else |
  |---|---|
  | `src/backend/register_attributes.cpp` | `kAttributes[]`: the targets of `requires` and `ensures`, `"r"` to `"r\|a"` |
  | `src/backend/annotation_checks.cpp` | `collect` (112), `body_on_statement` (3572) and the second loop of `check_annotations` (6435): each also reads the attributes of an asm statement's entry and gives them to `check_attribute` |
  | `src/backend/encode.cpp` | `statement_by_kind`, the `stmk_asm` case (48868): one call; one `#include "encode_asm.inc"` in the class body; where `VerifyOutput::functions` is set (53501): the count; `encode_contract`: by T-B its step for one clause may become a member that both call, with no output changed. `mention_statement`, `lemma_kind_text`, the file-scope walk, `variable`, `address_of` and `call_arguments` are read or called, **not** edited |
  | `src/backend/verify_config.h` | `VerifyOutput`: one field, the number of asm statements read |
  | `src/backend/diagnostics.def` | two tags, `asm_operand` and `asm_memory`, each with its first test |
  | `src/driver/pipeline.h`, `pipeline.cpp`, `verify_main.cpp`, `selftest.cpp` | `PipelineOptions`: one field; the success line (`pipeline.cpp` 100 to 103): the suffix; beside `po.functions = ...` (`verify_main.cpp` 931): one line; one self-test case beside line 1351 |
  | the CMake list of `src/backend` | one source line |
  | `include/cerastes.h`, `include/cerastes_run.h` | the two macros: the attribute forms, the empty forms, the run forms |
  | `scripts/run_tests.py`, `scripts/rejections.py`, `tests/README.md` | the five area lists for `tests/asm/` and, where a doc directory is listed, for `examples/assembly`; `REJECTED_DIRS` |
  | `scripts/test_run_tests.py`, the other self-tests | the pins of those lists; `TwoReadingsHeaderTests.MACROS`; `TwoReadingsDriverTests.PROGRAM`, which uses every macro, must verify and runs on macOS: the two are exempted by name, on every host in Part A and on macOS only from Part B |
  | `scripts/mutate.py`, `scripts/test_mutate.py` | `macro_argument_ranges` (465): the arguments of the two macros are not mutated (§6) |
  | `scripts/run_contracts.py`, its self-test | nothing if A1's x86-64 filter is in the base (T-A1) |
  | `doc/modules/ROOT/pages/` | `verifying.adoc` (the statements list, line 1890; the success line, 1728), `annotations.adoc` (the macro table and its count), `ordinary-compilers.adoc` (the opt-in), `error-messages.adoc`, `dev/soundness.adoc` (what is trusted), `nav.adoc` |
  | `src/vir/*`, `src/viper/*`, `scripts/lint_viper.py`, `src/driver/edg_args.cpp`, `pp_events.cpp` | **nothing.** A need for a change there is a stop and a question |
- **New files:** `src/backend/asm_block.{h,cpp}` (reads an asm entry into a description and refuses every form of items 1
  to 3; guarded by the two front-end macros of item 1), `src/backend/encode_asm.inc` (the clone of a clause, the views,
  the call), `tests/asm/` with `negative/`, `tests/run_contracts/asm_*`, `doc/modules/ROOT/pages/assembly.adoc` with
  `examples/assembly/`. Every test and example with an asm statement carries `platform: linux`. Every new source file gets
  `git add -N` at once.

## 2. Record 0080: the rule text (the orchestrator files it in Commit R, after the advisor's read; then the record wins)

**1. Which statements.** An `asm` statement in the body of a function whose body is verified, in C and in C++, whose entry
carries at least one `cerastes::requires` or `cerastes::ensures`: a *block under a contract*. Only in a front end built
with `GNU_X86_ASM_EXTENSIONS_ALLOWED` and `RECORD_RAW_ASM_OPERAND_DESCRIPTIONS == 0` (Linux on x86-64). **As today, with
today's tag and line:** an asm statement without a contract and every asm statement on another host
(`unsupported_statement`); file-scope asm, with or without attributes (`unsupported_declaration`); an `asm` function body;
asm in a `pure` function, a predicate, a lemma or ghost code. **New refusal:** `asm goto` (`unsupported_statement`). The
qualifiers `volatile` and `inline` mean nothing here. Basic asm under a contract is a block without operands.

**2. The contract.** Any number of `[[cerastes::requires(e)]]` and `[[cerastes::ensures(e)]]` before the statement; the
macros `CERASTES_ASM_REQUIRES(e)` and `CERASTES_ASM_ENSURES(e)`. Each clause is checked as every annotation is (no side
effect, no statement expression); `cerastes_old` and `cerastes::old` only in an `ensures`. `ensures(name, e)` and every
other cerastes attribute on an asm statement are the front end's errors. **A clause holds** constants, integer and pointer
arithmetic, comparisons, `&&`, `||`, `!`, `?:`, casts, the names of item 4, `cerastes_old`, and the atoms `cerastes_owns`,
`cerastes_reads`, `cerastes_owns_range` and `cerastes_reads_range`. Everything else that a function's contract may hold is
refused by name (`unsupported_annotation`): the block, string, `live` and `zeroed` atoms, a predicate, `cerastes_unfolding`,
an application of a `pure` function, `cerastes_forall`, sequences; also a `static` local and a ghost variable.

**3. Operands** (`asm_operand` unless named).
- *Types.* An input: an integer type of at most 64 bits, or a pointer to an object (an array decays; no pointer to a
  function). An output: an integer type of at most 64 bits that is not `bool` and not an enumeration.
- *Expressions.* No side effect and no call. An output is a modifiable lvalue: not `const`-qualified, no bit-field, no
  `static` local, no ghost variable. Two outputs do not name one plain variable, and not two elements through one pointer
  or of one array, nor an element beside a range atom on the same pointer (record 0060 item 3; two members `q->a` and
  `q->b` are fine). The place of an output names no variable that is itself an output (`p[i]` beside an output `i`).
- *Constraints.* Accepted: the kinds of table T-K for general registers, memory, immediates, the general `g`, matching
  digits and names, `&`, `%` and alternatives. Everything else is refused by name: x87, MMX, SSE and mask registers, flag
  outputs.
- *Clobbers.* What the front end takes: any register it knows (a callee-saved one too: the compiler saves it). It refuses
  the stack and frame pointers and unknown names, and drops `"cc"` with its warning. `memory` is read by item 5.

**4. The reading.** An automatic variable or a parameter is *plain* if the encoder holds its value (not address-taken, no
array, no structure) and a *cell* otherwise; a global is read as a function's contract reads it. The statement is read as
three steps at its line:
- (a) *Before.* Read once as code, with the ordinary checks, and **saved** in temporaries of the statement: each input's
  value; the value of each `+` output; the address of each output that is a memory place; each scalar variable that a
  `requires` names, or an `ensures` under `cerastes_old`, outside the operand of an atom.
- (b) Each output that is a plain variable is assigned, the way the encoder assigns any `x = f()`, the result of a view
  without clauses: any value of its type.
- (c) One call of the block's view, a function without a body named `asm`. **Every saved value of (a) is an argument,
  whether a clause names it or not** (so a pointer that the block is given is a pointer passed to a function declared and
  not defined, for every analysis: lifetime, the `static` locals, kept addresses); so are the new values of (b), the
  plain variables that are no outputs, and the addresses of the cells. Its `requires` are the clauses written, checked at
  the call; its `ensures` are the clauses written, assumed after it. The member builds the call itself, as `heap_call`
  does, and repeats what `call_arguments` does for such a call (the count, the `--strict-init` and `--strict-owner` rules
  for arguments, through the existing members); Audit V reads that list against `call_arguments`. The view is no
  `vlibc_routine`; it enters neither `fns_` nor `atom_edges_`.
- *What a name means in a clause.*
  - A plain variable that is no output has **one** parameter, the same in both clauses (so an atom of the `ensures` finds
    its partner); an input that is just that variable shares it.
  - In a `requires`, and under `cerastes_old`, outside the operand of an atom: a scalar variable, and the own expression of
    an input or of a `+` output (`a` in a macro whose operand is `"m"(a)`), is its saved value. The clone puts the
    parameter itself there, so `cerastes_old(n)` may stand where a contract wants a parameter, as a range's count.
  - In an `ensures` outside `cerastes_old`, a plain output is its new value.
  - Everything else is read as in a function's contract, a cell by its address, under an atom of the contract: a cell or
    a memory place in an `ensures`, the operand of an atom, any other read of memory. A pointer variable that is itself a
    cell is named in an `ensures` as `cerastes_old(p)`.
- *Built by* the asm member's own loop over the entry's attributes: each clause's IL is cloned with every name as a
  parameter reference of the view (the precedents `clone_pure_expr` and `clone_renumbered`) and encoded as one clause of a
  function's contract; then `finish_atoms`. One view per statement, positioned at the statement; `trusted_reason` "asm
  statement: its contract is the program's, record 0080".

**5. Memory.**
- *An output that is a cell or a memory place* (an address-taken variable, a global, `*q`, `q[i]`, `q->f`, an element of a
  local array): the view owns the place. The encoder adds `owns` of it to the `requires` and to the `ensures`, so the call
  takes it and hands it back with an unknown value that the `ensures` constrains. A `=` output that is a variable or `*q`
  needs no value before (`MustInit`); any other place holds a value before.
- *An input that is a memory place* (`"m"(a)`) is a value: the block is trusted not to write through it, and a clause
  names it under `cerastes_old` or in a `requires`.
- *Everything else the block reads or writes* is the footprint the contract states with its atoms, in `requires` and
  again in `ensures`. A place under `owns` holds an unknown value afterwards unless the `ensures` says more. **Every atom
  of an `ensures` has its partner in the `requires`** (the view has no result): a block hands out no permission of its
  own. A range whose count is an in-out is written with the count before in both clauses (`cerastes_owns_range(rp,
  cerastes_old(n))` in the `ensures`); the other spelling is the contract's own refusal, with a text that says this.
- *The refusals* (`asm_memory`): a `memory` clobber and no atom written in the `requires`; an atom written in the
  `requires` and no `memory` clobber; a pointer-typed input that does not name exactly one pointer variable, array or
  address-taken variable (`p`, `p + i`, `&p[i]`, `&x`; not a loaded pointer `node->link`, not a null constant), or for
  which the `requires` holds no written atom whose place is reached through that variable. The encoder's own atoms for
  output places count for none of these.
- *The place of an output is owned once.* A clause that owns or reads it again, under the same or another name, fails: by
  the contract's refusal of a duplicate atom where the spelling shows it, otherwise at the call (`permission`).

**6. Errors**, all at the statement's line: a `requires` that may not hold is `precondition`, its note at the clause; a
missing permission for an output's place or for the footprint is `permission`; an input or a `+` output without a value is
`uninitialized`; a dangling pointer input is `lifetime`. No new category.

**7. The count.** The success line ends "...declared here; trusts the contracts of 2 asm statements)" ("1 asm statement");
it counts the blocks read in the bodies that were verified. Without one the line is as before.

**8. Run time** (record 0008, "Amended by S17"). Under `CERASTES_RUN_CONTRACTS` in C++ the two macros are prefix forms that
keep the statement as their substatement: `requires` is checked before it at levels 1 and 2, `ensures` after it at level 2,
each as a `contract_assert` at the macro's line. A clause that uses `cerastes_old` is not checked. In C, and with any other
compiler, the macros are empty.

**9. What is trusted, and the page says it.** The whole block: that the template does what the contract says; that it
writes nothing but its outputs and the memory the contract owns, and reads no other memory; that its operand and clobber
lists are right; that each output holds a value of its type; that it calls no function and keeps or hands out no address
of an operand; that it falls through to the next statement; that it leaves the stack, the direction flag and the
floating-point state as the ABI wants. A contract that no execution can meet makes everything after the block verify, as
for any function without a body. A run under the opt-in checks only the clauses without `cerastes_old`, in C++, on the
inputs that ran.

**10. Amends** 0012 item 12 (`asm` in its list of refused statements), 0006 item 2 (where `requires` and `ensures` may
stand), 0008 "Amended by S17" (two macros), 0011 item 9 (the success line). **Not built:** §9.

## 3. Step 0 and the tables (session 1; each: outcome, then what is built; anything else is a stop and a question)

**Step 0.** *edg-backend:* worktree, submodules, build, tools, a frozen base with its regeneration and rejection record
(README last). *il-analyst:* run `internal/pending/ma/a2/planning/spikes/` again on the base (`spikes.md` lists each file
with its expected result; the syntax probes after the one-line change of T-S); a difference is reported before any code.
*The orchestrator:* the places table against every live branch (`git -C <worktree> diff HEAD`); the handoff's §8; the
record's number (0080, or the next free one).

- **Flips:** none. One text changes: the message of `reject_asm.c` (same tag, same line).
- **T-A1, what the base holds of A1.** The area lists for `tests/intrinsics/` and the x86-64 filter of `run_contracts.py`
  are there → A2 adds its lines beside them. Not there (A2 started first) → A2 builds the filter as A1's plan §1 words it,
  and A1's Step 0 finds it done.
- **T-S, the syntax.** With `"r|a"` the planning's probes (`q1.c`, `q1.cpp`, `q2.c`, `q3.c`) give the results of
  `spikes.md`, and a block under a contract raises no attribute event (read: the events hold only unregistered
  attributes) → item 2. Otherwise a stop.
- **T-B, the clone and its route.** A clause's IL, cloned with each name as a `param_ref`, encodes under a fresh `Ctx` whose
  `fn` is the view, with the `levels_up` that `interpret_param_ref` wants for an `ensures`; the loop is the asm member's
  own (`encode_contract` reads only a routine's or a type's contracts and queues a type's for the rule on private names,
  which must not see these). The step for one clause is reached without `encode_contract` → item 4. It is not → that step
  becomes a member that `encode_contract` and the asm member both call (the one edit of §1's table; proof: every existing
  Viper file unchanged). Neither → a stop: the other way edits `variable` and the eight sites that test `enk_param_ref`.
- **T-I, an operand's own expression.** A comparison of two IL expressions (the same variables, operations and constants,
  nothing else) finds the expression of an input or of a `+` output under `cerastes_old` and in a `requires` → item 4.
  Otherwise → only variables are saved values; the page and the tests of `mul_add`, `mul` and `sqr` load the operand into
  a local first (`BN_ULONG a0 = ap[0];`), and acceptance 3 says so.
- **T-O, plain outputs.** The assignment of a view's result by the encoder's assignment path and a postcondition over
  by-value parameters pass `check_program`, lower, and the lint takes the Viper (`m7.c`'s shape) → item 4 (b). Otherwise →
  a hidden cell per output (the compound literal's `new_local` with `mark_address_taken`, `CellTempScope`): copy in for
  `+`, the view owns `*o` with `MustInit`, copy out (`m1a.c`, `m3.c`); a block with an `owns_range` is then refused until
  T-M's check is gone.
- **T-D, cells** (Part C). A cell variable is `*param_ref` in the clone (a synthesized indirection; an array by its decay)
  and the contract reader takes it; one element output `q[i]` gets the encoder's atom → item 5 as written. Otherwise → an
  address-taken variable or a local array or structure, as an output or in a clause, is refused in A2 (`asm_operand`;
  home: A3's section of `ma.md`); memory places through plain pointers stay built.
- **T-K, the constraint kinds** (il-analyst; read by Audit V): every `aoc_` enumerator of `il_def.h` in one of two
  columns, accepted or refused, with the letter and GCC's meaning on x86-64 (`A` there is one register, not a pair).
- **T-M, the older internal check** (`m4e.c`, `m4f.c`, `m9.c`). Still there → with item 4 (b) it can only meet a block that
  has an `owns_range` and an address-taken local as an output; noted on the page with its home (`m4.8.md`). Gone → nothing.
- **T-P, macOS.** `asm_block.cpp` compiles with `-fsyntax-only` against a copy of the generated includes in which the two
  macros are set as macOS sets them → the guard holds. The macOS pin is pre-registered (question 160).
- **T-R, the run forms.** The planning's `run/` files give their results under g++ 16; two `ensures` on one statement
  compile → item 8.

## 4. The parts (each a commit and a split point; the proof of each is lane rule 2's pair on the frozen base)

| Part | What | Who | Audit |
|---|---|---|---|
| **R** | Record 0080 (§2) and the four amendments | orchestrator; the `advisor`'s read first (Fable) | |
| **A** | The front, with nothing accepted yet: the registration; `asm_block.{h,cpp}` with every refusal of items 1 to 3 (a block that passes them is still `unsupported_statement`); the three routes in `annotation_checks.cpp`; the macros' attribute and empty forms in both headers, with their pins; the area `tests/asm/` in the harness; the pins of the lasting refusals | edg-backend, il-analyst (T-K; the IL of each form in C and C++), test-mutator (harness, headers, pins) | H (Opus): every refusal against the IL; nothing reaches the encoder unchecked |
| **B** | Items 4, 6 and 7 for blocks without memory: `encode_asm.inc` (the clone, the views, the saved values, the call), plain outputs, in-outs, tied operands, blocks without operands; a cell output, a pointer input, a `memory` clobber and an atom are `asm_memory` until Part C; the count; `value_barrier` in its four widths, `rdtsc`, `cpuid` into four variables, `mulq`, an in-out in a loop; twins, converses, frames | edg-backend (encoder, driver), test-mutator | **V (Fable, session 2):** which state each name is read in; every output assigned and every value saved before the call; every input an argument; the clone against the IL; the duties of `call_arguments`; what the view is to the other analyses |
| **C** | Item 5: cell and memory-place outputs with the encoder's atoms, `MustInit`, cells in clauses, pointer inputs, the `memory` clobber, the refusals; OpenSSL's `mul_add`, `mul` and `sqr` statements (`"+m"(r)`, `"m"(a)`), `bn_div_words`, `bn_add_words` and `bn_sub_words` under contracts | the same three | **M (Fable, session 3):** what a block may write that the call does not make unknown; the encoder's atoms; aliasing; the `static` locals |
| **D** | `assembly.adoc`; the edits of `verifying.adoc`, `annotations.adoc`, `error-messages.adoc`, `dev/soundness.adoc`, `nav.adoc`; the examples; what is trusted, said as item 9 says it | orchestrator (pages), test-mutator (examples) | a page audit (Opus) |
| **E** | Item 8: the run forms in `cerastes_run.h`; `tests/run_contracts/asm_*` (each `expect: verified`, with `run-contracts: ok` or `2 stops assert @ L<n>` for a wrong contract that verifies); `ordinary-compilers.adoc` | test-mutator (header, tests), orchestrator (page) | N (Opus): control flow and evaluation with and without the opt-in |
| **M** | The seeded faults and `mutate.py` (§6); `internal/encoding.md`, `il-inventory.md` (the asm entry); what the audits left; `ma.md` for A3's planning; the row's close | test-mutator in a background lane; edg-backend | **Z (Fable, session 4):** the row's whole diff of `src/` against record 0080 |

**A refusal that a later part lifts gets no pin** (Part A's `unsupported_statement` for a form Part B accepts; Part B's
`asm_memory` for a form Part C accepts): the status entry lists it instead. The first test of `asm_memory` is a lasting
refusal (a `memory` clobber without an atom). A fix gets a re-read scoped to its diff (Opus, time-boxed 30 minutes); a
wrong program that verifies always blocks; a fail-closed finding open after three rounds is pinned with a home.

## 5. The ensemble

- **Orchestrator** (Opus `xhigh`): the record, every page of the table's doc row but the examples, the status entry and
  handoff, every commit by snapshot (`internal/notes/process.md`). It writes each briefing at spawn and, before Part A, the
  interface note of `asm_block.h` (the description of a block: operands with direction, constraint class, type and
  expression; clobbers; qualifiers; the refusal it returns).
- **edg-backend** (Sonnet): `src/backend/asm_block.*`, `encode_asm.inc`, the lines in `encode.cpp`,
  `register_attributes.cpp`, `annotation_checks.cpp`, `verify_config.h`, `diagnostics.def`, `src/driver`, the CMake list,
  `internal/encoding.md`, `internal/il-inventory.md`. One holder of `encode.cpp`.
- **il-analyst** (Sonnet): no source file. The probes of Step 0, table T-K, T-P's rehearsal, and for every form of Parts A
  to C an independent reading of `--il_display` in C and C++ against what `asm_block` returns (direction, type, the
  expression's node).
- **test-mutator** (Sonnet): `tests/`, the doc examples, the harness scripts and their self-tests, `tests/README.md`,
  `include/cerastes.h` and `include/cerastes_run.h` with `scripts/test_run_contracts.py`, `scripts/mutate.py`'s place, the
  seeded faults. One `run_tests.py` runner.
- **soundness-auditor:** a fresh instance per round, read-only, its report to a scratch file. **Fable:** the advisor's read
  of the record (session 1), Audits V, M and Z (sessions 2, 3, 4), one call a session; Audits H and N, the page audit and
  every re-read are Opus (`model: opus`). A Fable call refused for the limit is Opus's and the same read is owed (lane
  rule 8).
- **counsel** (Opus): the orchestrator's checkpoints (before each commit, each split point, the close); each Sonnet may
  call it three times a part. No lint-owner: the lint does not change. Agents write reports to
  `S/<role>-report-<n>.md`; an agent is replaced at about 350k tokens.

## 6. Tests, runs, machines

- **Per commit:** `regen_vpr.py` over every test against the frozen base with `vprdiff.py` (byte for byte; new files
  counted), `rejections.py --base` and the raw texts (`rejtexts.py`: one text differs); `run_tests.py tests/asm` and the
  touched examples; from Part E `run_contracts.py`; the suite of each changed script, run alone; the driver's self-test
  for the success line; `format.sh --check`.
- **Per session close:** `check.sh` in the pull-request tier (`CERASTES_CHECK_BASE=<the session's base>`), green.
- **Invariant 2**, per form of items 3 to 5: a must-verify use; a must-fail twin whose claim the contract does not give
  (the *converse*: after a block whose `ensures` says nothing of an output, `CERASTES_CHECK(r == r0)` fails; a place under
  `owns` is unknown afterwards); a frame test (a variable and a cell that the block does not name keep their values); one
  twin per broken `requires`. Every positive is `native-ok`: its template assembles under gcc and clang. A form with a
  `register` variable is C only.
- **Seeded faults** (Part M, own build directory), each to turn a named test red: an output not assigned before the call;
  a value before read after step (b); an output read as its value before in an `ensures`; an operand's own expression
  matched to another operand; the encoder's atom of a memory output dropped; each refusal of items 2, 3 and 5 removed; the
  count off by one; a run form that does not check. A survivor is a missing test, written before the close. (An input
  left out of the arguments has no test that can turn: item 5 makes every pointer input a named variable. Item 4 (c)'s
  sentence is a second net; the cold read's program is an `asm_memory` pin.)
- **`mutate.py tests/asm`** after its one change: the arguments of `CERASTES_ASM_REQUIRES` and `CERASTES_ASM_ENSURES` are
  not mutated. An `ensures` there is assumed, so a stronger one survives by design; the converses and the run-time tests
  are the nets for the clauses.
- **Machines.** Builds on this workstation; targeted runs on the old computer by lane rule 5 (lane
  `~/cerastes-lanes/ma-a2`, `memrun` at 24 GB); full checks on clang4 by the handoff's §4 recipe, a lane of the session's
  own, cleaned up after. **macOS** runs only in CI: one pin there (pre-registered).
- **Budget:** about 45 tests in `tests/asm/` (uses, twins, converses, frames), 45 pins in `tests/asm/negative/`, 10
  examples, 12 run-time tests; no test in `tests/long/`. OpenSSL's forms carry its Apache-2.0 notice and name their
  source file. A test with a `"cc"` clobber carries its `frontend-warning` line. The bignum statements are tested with
  contracts that state what their caller uses; the algebra of whole functions is A3's (its spike 3).

## 7. Sessions, split points, full checks

| Session | Parts | Ends with |
|---|---|---|
| 1 | Step 0, R, A | PR tier |
| 2 | B | **a full check** (rule 3: two closed sessions would wait) |
| 3 | C, D | PR tier |
| 4 | E, M, the close | **a full check** |

Likely 5: a session that reaches about 10 hours or a compaction stops at its next commit, and the parts not begun run as
the next session of this plan. A full check is first proposed as a joint one with a critical-path session closing the same
day; otherwise the lane runs it on its tree joined with `main` (lane rule 3). **The tripwire:** `plan.md` said 2 (3)
before 1851 and the cold reads; this plan is 4 (5); each status entry states sessions used of 4, and at 8 the next step
is a question.

**Questions** go to `counsel` first; one that blocks goes to the owner at once by the handoff's §4; an `expect:` line
never changes without his word. Numbers 1864 to 1899.

## 8. Acceptance (the row)

1. Record 0080 filed after the advisor's read; the four amendments.
2. OpenSSL's `value_barrier`, `value_barrier_32`, `value_barrier_64` and `value_barrier_s` verify as written in
   `include/internal/constant_time.h` with one `CERASTES_ASM_ENSURES` each, and a caller uses the equality.
3. Every asm statement form of `crypto/bn/asm/x86_64-gcc.c` verifies under a contract with a caller that uses it:
   `mul_add`, `mul`, `sqr` (in C, with their `register` variables; the `"m"` operand named under `cerastes_old`, or loaded
   into a local first where T-I says so), `bn_div_words`, `bn_add_words` and `bn_sub_words` (with `ret` initialized: as
   OpenSSL writes it the `+` operand has no value, and a test pins `uninitialized`).
4. `rdtsc`, `cpuid` into four variables (also with `rbx` as a clobber in place of an output) and `pause` verify, each with
   its converse.
5. Every lasting refusal of items 1, 2, 3 and 5 and every entry of §9 that A2's code refuses has its pin; every form its
   twin, converse and frame test, in C and, where the form exists there, in C++.
6. At every commit the Viper of every existing test is unchanged byte for byte and the rejection corpus is unchanged.
7. The success line counts the blocks; a program without asm prints the line of today.
8. Under the opt-in a true contract runs silently at both levels and both optimization levels, a wrong `ensures` that
   verifies stops the program at level 2, and an unbraced `if` around a block keeps its meaning.
9. `assembly.adoc` with every example a test; what is trusted, said as item 9 says it; the five other pages.
10. Every seeded fault turns its test red; every audit round closed or pinned by the three-round rule.
11. The checks of §7; the cleanup on every machine; `ma.md` and `plan.md`'s row brought up to date for A3's planning.

## 9. Not built (each refused with a diagnostic, with its home)

- **Found by the planning, for A3's planning** (`ma.md`, A3's section: its templates move pointers and set flags):
  pointer-typed outputs (`rep movsb`, `rep stosb`; they need record 0037 item 12 widened or T-M's check gone); a fence or
  a compiler barrier with a `memory` clobber and no operand (A3's table can hold `mfence` and the empty template as
  instructions that write nothing); `asm goto`; flag outputs (`"=@ccc"`) and `bool` outputs; GNU statement expressions
  around a block (1852); an option that refuses trusted blocks.
- **Found by the planning, for M8:** two element outputs through one pointer or of one array, and an element beside a
  range on the same pointer (record 0060 item 3; M8's array shapes); a `=` output `q[i]` or `q->f` whose place holds no
  value; a pointer input that is only compared, a loaded pointer or a null constant as an input; a `static` local as an
  output or in a clause, a ghost variable, a pointer to a function; a predicate, a string atom, a `pure` function or a
  quantifier in a clause.
- Enumeration outputs, floating-point, 128-bit and aggregate operands, a side effect in an operand (M8); x87, MMX, SSE and
  mask operands and vector types (A5, A7); file-scope asm and `asm` function bodies (A4's planning); asm in a `pure`
  function, a predicate, a lemma or ghost code (M8, records 0074 and 0076); asm in a template body or a member function
  (lane rule 9: M5e, M7); a contract checked for satisfiability, and `cerastes_old` at run time (M8); every host but Linux
  on x86-64, Intel syntax (M8, 1801); a silenced `"cc"` warning (1860, on request).

## Verification

- **The execution, end to end:** `build/cerastes verify` on the `value_barrier` test prints `verified (... ; trusts the
  contracts of 1 asm statement)`; with the `ensures` removed it is `rejected cerastes-unsupported_statement` at the
  statement's line; with the caller's claim strengthened it is `error postcondition`; a block with a pointer input and no
  atom is `rejected cerastes-asm_memory`. `scripts/regen_vpr.py` against the base shows no existing file changed and
  `scripts/rejections.py --base` no changed row. `python3 scripts/run_contracts.py tests/run_contracts` gives `ok`, and
  `stops assert` for the wrong contract. `scripts/check.sh` in the pull-request tier at each close; the full checks of §7.
