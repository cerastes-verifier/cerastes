Cold read of the first draft of MA A2's plan (2026-12-26; `counsel`, Opus; the plan was then
`/home/matt/.claude/plans/plan-a2-of-ma-compiled-sphinx-of-337a4b08-956a-45d4-8489-492119dbd268.md`, 36 KB) against S15's
tree `9604346b7e`. The report as it was returned; the plan's Context says what was done with each finding, and
`cold-read-2.md` is the read of the repairs.

**Proceed after the changes.** One rule text lets a wrong program verify. Part of acceptance item 4 cannot be met as designed. Two "no edit" claims in §1 are false. This was reading and grep only: I ran no verifier, build or test. Paths are relative to `.claude/worktrees/s15`.

## Findings

**1. UNSOUND: an input that no clause names never reaches the view (item 4 (a), (c)).**
- The view's parameters are the names in the clauses. An input expression is only "read once as code".
- `AddressFlow` (`src/vir/vir.cpp`, ~5245-5600) decides whether a `static` local's address leaves the function. `ExprStmt` is "a discarded value goes nowhere", and a `Decl` only flows into its variable. Only a call argument reaches `leave`.
- Record 0076 item 19 (line 577) exists because a kept address without a permission "verified a false `check`".
- Example:
  - `static int s;` with `asm("movq %0, stash(%%rip)" : : "r"(&s) : "memory")`, under a contract that owns only the global `stash`. The block keeps its contract.
  - A bodiless `int *get(void) ensures(r, cerastes_owns(*r))` can then hand `s` back.
  - The refusal of `s` at its declaration no longer fires.
- **Change:** make every input value an argument of the view, named or not. Say that the view is not `vlibc_routine`. Pin the example. Audit V reads this.

**2. GAP: plain pointer outputs cannot work as item 4 (b) and (c) read them.** Two causes:
- Step (c) passes the new pointer by value, and passing a pointer is a use with a `lifetime` row (`lower.cpp`, ~7970). An arbitrary pointer fails it before the `ensures` is assumed. `m4b.c` shows this row for pointers without an atom.
- `d == cerastes_old(d) + n` compares two *parameters* of a bodiless function. Record 0037 item 12 refuses that ("a STRONG one between two inputs").
- So acceptance 4's "pointer-typed in-out (`rep movsb`'s operands)" is unreachable, and no spike tried it.
- **Options:**
  - Drop pointer outputs. 1857 itself says they have no OpenSSL use, and the consumer rule then says pin them.
  - Return them through an owned hidden cell, which item 12 (iii) may admit as a designation. That needs a spike.

**3. GAP: `encode_contract` cannot be "called, not edited" for this.**
- It takes a routine or a routine type (`encode.cpp`, ~11927). It reads `contracts_of` or `type_contracts_of`, which keep only `al_post_func` attributes (`annotation_il.h`, `contracts_in`).
- The type route also queues the contract in `private_name_contracts_`, so a clause naming a `static` global could be refused by a rule meant for contracts that other files read.
- T-B tests only the clone. It must also name the route: a synthesized routine type, a refactoring (one more place), or clauses built as A1 builds them.

**4. GAP: the values before the block are never saved.**
- Step (a) reads inputs and `+` places. Step (b) then overwrites the plain outputs, and (c) needs their old values for `requires` and `cerastes_old`.
- `m7.c` writes `k_pre = k` by hand. As written, an encoder that reads `k` at (c) gives `requires` the new value.
- **Change:** add to (a): "the value of each output that a clause names in a `requires` or under `cerastes_old` is saved", in a block scope (`CellTempScope`'s reason: `goto` and `case`). Add a seeded fault for it.

**5. PLACE: the assignment in (b) must do what `assignment_parts` and its callers do.**
- `note_local_write` (`encode.cpp`, ~25783) feeds `settle_string_params`. A pointer output that skips it stays "tied" to its string buffer. I did not determine whether the lowering's rows would catch that.
- Outputs marked `owning`, `ref_to_uninit` or `uninit`, and ghost locals, are not mentioned. Refuse them by name.
- `scan_address_arguments` (~15128) walks `s->attributes` only, so it misses `&x` inside an asm clause.

**6. GAP: a fence contradicts item 5.** 1857 and acceptance 4 promise a block without operands, "a fence" included. `asm volatile("mfence" ::: "memory")` has a `memory` clobber and no atom, so item 5 refuses it. The same goes for the usual compiler barrier. Say so, and put it in §9 or give it a rule.

**7. GAP: `register` locals and `cerastes_old`.**
- In C, `cerastes_old(e)` expands to `&(e)`, which C forbids for a `register` variable. As I remember it, OpenSSL's `mul_add` declares `register BN_ULONG high, low`, and `"+d"(high)` needs the old value.
- `p1.c` has `register` but no clause. One front-end probe settles it. Acceptance 3 depends on it.

**8. GAP: element outputs.**
- `cpuid` into `unsigned regs[4]` without an initializer is refused, because item 5 says any place but `*q` or a variable "holds a value before". That is the usual idiom and is not in §9.
- No model has an output `p[i]`, or four such outputs on one pointer. Add this to T-D.

**9. GAP: range atoms over an output.**
- With `"+c"(n)`, `ensures(cerastes_owns_range(rp, n))` names the *new* `n`. The checker refuses the pair, so it fails closed (`check.cpp`, ~6964, "of its kind, parameter and count").
- The user must write `cerastes_owns_range(rp, cerastes_old(n))`. The clone must turn that into the bare saved parameter, because a base must be `enk_param_ref`.
- State this in item 5, with its own message and a page example. `bn_add_words` needs it.

**10. GAP: smaller holes in items 3, 5 and 9.**
- A `+` pointer is read by the block, but "a pointer-typed input" does not clearly cover it.
- Function-pointer operands are not excluded. Refuse them, and add "calls no function and keeps no address of an operand" to item 9.
- A `static` local in a clause: the lint assumes "no contract can name a `static` local" (`lint_viper.py`, ~29762), and the plan forbids a lint change. Refuse it, or pass it by address.
- `"A"` is one register on x86-64, not `edx:eax`. T-K should say so.

**11. FACT/PLACE: `verify_main.cpp` is not "nothing".** `po.functions = cfg.out.functions` is at `src/driver/verify_main.cpp:931`, and `PipelineOptions` is in `pipeline.h`. The count needs both.

**12. PLACE: `annotation_checks.cpp` needs more than `body_on_statement`.** `collect` (112) and the second loop of `check_annotations` (~6435, statements that no body walk reached) also read only `s->attributes`.

**13. PLACE: missing files and pins.**
- `scripts/test_run_tests.py`:
  - `TwoReadingsHeaderTests.MACROS` lists every macro of `cerastes.h` and fails on a new one.
  - By its docstring, `TwoReadingsDriverTests.PROGRAM` uses every macro. An asm block there would be refused on macOS.
  - `test_the_policy_directories_are_pinned` pins the list.
- `NATIVE_POLICY_DIRS` and `DUAL_MODE_DIRS` need `doc/.../examples/assembly` too, not only `tests/asm`.
- `annotations.adoc` holds the macro table ("There are eleven annotations"). `ordinary-compilers.adoc` is the opt-in's page. `dev/soundness.adoc` lists what is trusted.
- `platform: linux` is promised for `tests/asm/` only. The doc examples and `tests/run_contracts/asm_*` need it as well.

**14. FACT: the `mutate.py` edit does nothing useful.**
- After the prefix, `simple` raises `_Unreadable` for a statement that starts with `asm` (2036), so the function stays unreadable.
- `ASM_REQUIRES` and `ASM_ENSURES` are not in the tuple at line 1119, so no mutant is bucketed.
- The polarity is also reversed: an asm `ensures` is assumed. A stronger one, or a weaker `requires`, survives by design. Acceptance 10 needs a rule for these.

**15. FACT: spike claims without a log.**
- I found no log for `m1`, `m1a`, `m1b` or `m1w`. That covers `value_barrier`'s lower time and both `constant_time_select_64` timeouts. There is also no `q2.err`.
- "The lint is clean on all of them": six `.lint` files exist (`m1a`, `m2a`, `m3`, `m4d`, `m6`, `m7`).
- Rerun these or soften the text before `spikes.md` cites them.

**16. NIT:** T-E looks answered. The events hold only `ppek_unregistered_attribute`, so a registered attribute raises none.

## Checked, nothing found

- **Double ownership (your question 2).** The refusal by spelling is not decidable (`*q`, `q[0]`, a range). Soundness does not rest on it: a bodiless `ensures` atom without a `requires` partner is refused (`check.cpp`, ~6992), two atoms cannot share a partner, and an alias fails at the call (`m6`). Keep the spelling test as a better message only.
- **What a block may write.** An `"m"` input that the block writes through, or an atom that covers something else, is trusted, not checkable. An optional tightening that fails closed: each pointer input needs an atom rooted at it.
- **"A plain variable has no alias" holds.** The encoder makes a cell of every variable whose address the code takes, and of every array and structure (43158, 48962).
- **An enclosing parameter as an output.** The contract reads the entry value (`Formal`), and `assigned_params` sees the VIR `Assign`. Loops see it too.
- **`contracts_in` and `contracts_of`** read routines and types only, so no function-level reader picks up an asm clause.
- **Run forms.** I found no change of meaning. `r_wrong` stops with `assert` at line 9 at level 2 and is silent at level 1. Untested: two `ENSURES` on one statement (nested loops with one name), and `-Wshadow`, which `run_contracts.py` does not pass.
- **Other line claims** I looked up (3572, 48868, 53501, `pipeline.cpp` 100-103, `verifying.adoc` 1728 and 1891) hold.

## The plan as a plan

- It meets the protocol on base, branch, split points, budget, Fable calls and questions. The one text change against lane rule 2 is declared, and `rejections.py` records only tag and line.
- **Ownership:** Part E's page edit has no clear owner. The orchestrator holds "the pages", but E names only test-mutator. `annotations.adoc` has nobody.
- **Size:** Part A is the most under-sized. It holds the clone, the contract route (finding 3), every refusal, the harness and Audit V in one session with the record. Part C follows with cells and all of OpenSSL's forms. I would call 4 sessions the plan and 5 likely, or drop pointer outputs.
- **Narrowings to declare:** findings 6 and 8. Also pin `ma.md`'s accepted callee-saved clobber (`cpuid` with `rbx`), which no test names.

## Needs

- A front-end probe of `cerastes_old` on a `register` local.
- A stand-in for a pointer output through an owned cell, if you keep that form.
- A model with `regs[0]` to `regs[3]` as outputs.
