# Advisor report 2 (M4.7 session 7): the rule of Part S2 (824, 828), before its code

**Verdict: proceed after the changes.** Settled: 4 (Q1 to Q4). The owner's: only question 831, already asked. Four findings block the text: two are wrong programs that the draft accepts (F1, F2), two are sentences that say something else than what was measured (F3, F4). I ran nothing; "inferred" marks what a run must confirm.

## Findings (severity; the fix is in "Sentences")
- **F1 (blocking, unsound; inferred from row 30, which ran). An `owning` `static` local whose address leaves, beside a method with no output.** The draft refuses only beside an output atom or a result block. Row 30 is closed only because its program also has `get`. Take the output away and nothing refuses. Program P1:
  `int x; void tick(void) ENSURES(1 == 1); int **where(void) REQUIRES(owns(x)) ENSURES(r, r != NULL && owns(x)) { OWNING static int *t = NULL; tick(); if (t != NULL) { x = 5; *t = 3; CHECK(x == 5); } return &t; }`; other file: `static int **kept; void tick(void) { if (kept) *kept = &x; }`, and `main` runs `kept = where(); where();`.
  `tick` carries `t`'s atom and gives back "the block of `t`". So the 824 text's "rests on this unit's bodies, once question 828 is closed" is false as drafted. Fix: rule (A) counts "leaves" as it counts "handed out".
- **F2 (blocking, unsound; inferred). "that carries its atom" lets out every local that only `main` reaches.** A bodiless method carries only the locals reached from an escaped function (`escaped_functions`, `encode.cpp:28791`; `main` and internal functions are not). Program P2:
  `int *get(void) ENSURES(r, r != NULL && owns(*r)); void keep(int *p) REQUIRES(live(p)) ENSURES(live(p)); static void f(void) { static int s; keep(&s); int *g = get(); s = 3; *g = 5; CHECK(s == 3); } int main(void) { f(); return 0; }`; other file: `keep` stores `p`, `get` returns it.
  `get` has no atom of `s`, so neither the draft nor (C) nor 824 looks at `s`. All of Table S3's holders are exported, so the table and the survey never saw it. Passing the address is accepted today (`static_local_ext_address_arg_internal.c`, `verified`). The owner's 828 (a) says "refused beside a function of another file that hands back a permission", with no such condition: keeping it narrows his answer.
- **F3 (blocking, text). As written the rule refuses every handed-out local beside a LISTED output.** `return &s;` is a "leave", and the draft says "listed or not". The survey measured something else: the prototype applies 828 only where `static_handed_out` is null (`s2_refused_on`). The record must say so, or the one-flip count is not this rule's.
- **F4 (blocking for (b), text). An assignment is a consumer AND a value.** `return p = &s;`, `q = p++`, `keep(p += 1)`: under the draft the address stops at "the assigned value of an automatic pointer variable", and the value that goes on (`AssignE`, `vir.h:525`) is not looked at. The prototype is right (any `AssignE` leaves); the text is not.
- **F5 (should fix, (b); inferred). A C `inline` function with external linkage is not "a function with a body in this unit".** C lets the call run another file's external definition (gcc -O0 does), which may keep the pointer. The encoder accepts such a body (`has_internal_linkage_or_inline` is used only for `main`, vlibc's sources and missing bodies). Count it, a `pure` one included, as without a body; C++ `inline` is one definition and stays.
- **F6 (should fix, code).** The prototype knows vlibc by a path substring (`third_party/vlibc/`), which a user's directory can hold. Use a mark that the encoder sets from its own trust test (`lib_trust`, `contract_only`), default "not vlibc". The same for F5's mark. `check.cpp` reads both.

## Q1 (824: only sites rooted at the result)
- **Soundness: fails closed, with F1.** I found no site rooted at a parameter or a file-scope global that brings the local back with every stated clause kept: no partner is refused (row 13), a wider guard is an error (22), a load needs the tie (14 to 19), a formal cannot change (21, 23, 24; the same for a function type's parameter), and under `reads(*pp)` the function may not write the pointer (20). At entry the block cannot be `s`: the caller proves `owns_block`.
- **Ruling: settled, option (i),** stated positively: harmless is a root that is a parameter or a file-scope global; every other root refuses, also one that `atom_place` cannot read (`kNoPlaceKey`). The prototype's 824r does this; the draft lists the bad roots instead.
- **It does not narrow his 824 (a)** ("no block site that its `requires` does not hold"): a site there that the `requires` does not hold is already refused or an error. Say so in the record.
- **The alternative (ii):** closes nothing more, and refuses every tied borrow (`refill(o)`). **Agrees: yes.**

## Q2 (828: "leaves"; (a) or (b))
- **Soundness: (a) fails closed with F1 to F3; (b) also needs F4 and F5.**
- **Your list.** Read back through memory, a `static` or global pointer, a structure: left at the store. `p++`: F4. `p = c ? p : q`: leaves (`?:` is not listed). An assigned parameter, `goto`, `switch`: no effect, the rule has no order. A pointer whose address is taken: leaves. References and lambdas: refused today; write that a capture leaves. A call through a pointer leaves, whatever else calls the function; a dispatcher is no "function with a body". A body also called from another file: harmless here, its other direction is Q4 (1). Ghost code and annotations: erased, let nothing out; the draft does not say it, and the survey assumed it.
- **Also missing:** another variable's initial value (`Global::target`, the `target` of its leaves and elements) is no `GlobalAddr` node. Refused today (0041 item 2), but the definition must name it.
- **Flow-insensitivity:** strong enough with one more sentence: any VIR node that names the variable and is not on the list lets it out, so nothing rests on EDG's `address_taken` alone.
- **Ruling: settled as to soundness; the width is 831's. I recommend (b) now.** `bump(&n)`, `fill(buf)` and `int *p = buf;` verify today, and the owner has taken the wider form each time. (b) refuses a subset of what `828v` refused, so its flips are at most the one test. **Fallback:** if the audit finds a leak through the third point that one round does not close, drop the point: (a) stays, fail closed.
- **The alternative (a) now, (b) in M8:** less code, sound, and a regression a user meets. **Agrees: yes.**

## Q3 (refuse, not cover)
- **Fails closed. Settled, yes,** for a local that is not handed out (F3) or beside a method that does not carry its atom (no cover exists there). Extending the cover would change accepted Viper. **Agrees: yes.** Proof: regeneration identical.

## Q4 (what is left open)
**The sentence "the two gaps are closed" is not true as drafted** (F1, F2). After the fixes it is true of what a function of another file gives back. Still open, all unsound only where another file breaks its contract, except (1) with a permission (726):
1. **The parameter direction, also without a permission, and with no bodiless function at all.** P3: `int *where(int *p) REQUIRES(p == NULL || owns(*p)) ENSURES(r, r != NULL && (p == NULL || owns(*p))) { static int s; if (p != NULL) { s = 3; *p = 5; CHECK(s == 3); } return &s; }`; the other file calls `where(where(NULL))`. The page describes this only for `where` with `owns(*r)`.
2. **A write without a right.** For a local that only `main` reaches, a kept address and a later `fire()` that writes through it: the value is taken as unchanged. The same trust as for a file-scope variable ("changes only the globals its contract names"); the page must say it for `static` locals.
3. **A `static const` array** has no atom, so no rule looks at it; it can leave only as an argument. The other file must give write permission on a `const` object. State it.
4. The way out in the message (a file-scope variable) is trusted in the same way: the page must not suggest that it closes the gap.

Checked and closed: a partnered `owns(**pp)` is no output atom, but 0045 item 5 asks its tie; predicate instances in a bodiless contract are refused (p40); `pure` functions always have a body here.

## Sentences
**824's sub-point.** Replace "a block site rooted at the result: ..." by: "**a block site whose root is neither a parameter nor a file-scope global** (the test names the harmless roots; one it cannot read refuses): the result itself (...), a member of a structure returned by value, or a place behind the result, whatever atom gives that place (...). This is answer 824 (a) as it was asked: a site rooted at a parameter or a global that the `requires` does not hold is refused already (record 0047 item 4) or an error of the contract's own check (record 0054 item 2)." In *Harmless*: cite 0054 item 2 for the tie, add "or a `reads` of the cell that holds the pointer", and replace the last clause by "a site rooted at another `static` local is written by the encoder; it rests on this unit's bodies (item 8) as long as that local's address does not leave, and rule (A) refuses it where it does (below)".
**828's sub-point.** Replace "So a `static` local **whose address leaves** is refused ... rooted at the result" by: "So a `static` local **whose address leaves** is refused at its declaration in two cases. (1) It brings a block (rule (A)) and a method without a body carries its atom, with an output or without: the other file can store any address in it, and the method gives back 'its block'. (2) The program has a method without a body, vlibc's routines apart, **whether or not it carries the local's atom**, with an output atom of any kind or a block site that question 824's test refuses. Where the local is handed out (item 8) and the method carries its atom, the cover is there and rules (A) to (C) and question 824's decide instead: a listed output stays accepted."
**The definition.** After "leaves at every other one (...)": "an initial value of another variable that is the address; a capture by a lambda. The value of an assignment, of `++` and `--`, and of the right side of a comma is the address again, and its own consumer is asked too. Annotations and ghost code are erased and let nothing out." The `pure` point: "an argument of a `pure` function whose result is a scalar and no pointer". The vlibc point: "or is not used (the call is a whole expression statement)". Third point, after "a function with a body in this unit": "(no dispatcher, and in C no `inline` function with external linkage: another file's definition may be the one that runs)"; at its end: "Every node of the VIR that names the variable counts as a use; one that is not on this list lets it out."
**The closing bracket:** "(A local that is not handed out has no cover, so a listed output is refused too.)"
**Item 8, "There is no other way out: an argument `&s` ... is an error at the call"**: add "(where the callee carries the atom; for a local that only `main` reaches the call is accepted, and item 19's rule on an address that leaves applies)".
**`verifying.adoc`.** Lines 1704 to 1716, the other direction: add "also where `where` promises no permission". Replace "A `static` local that this file hands out with a permission ... is trusted." and the paragraph "A known gap ..." (1723) by: "The address of a `static` local is not left to that trust. Where it can reach another file, with a permission or without one, and a function defined elsewhere hands back a permission or heap memory, cerastes rejects the local unless it can list every address of the local that the result could be. Still trusted, as for a file-scope variable: a function defined elsewhere writes an object only while its contract gives it the right. A `static const` array is not covered by this rejection."

## Before the code and before the commit
1. **Run P1, P2, P3** (cerastes and native) and add them to Tables S2 and S3. If P1 or P2 is not `verified` today, tell me: that finding falls.
2. **Survey what `828v` did not measure:** case (1), and methods that do not carry the atom. By a text scan I expect no more flips (the `*_internal` and `*_not_escaped` tests have no address that leaves beside an output). Any flip joins question 831 before the code; if he refuses it, F1 or F2 stays open by his word only.
3. **831 (1) covers the `expect:` line** of `static_local_ext_live_no_output.c`; its `Pins:` line states the old rule and changes with it.
4. **Tests.** Must-fail: P1, P2, d04 in three kinds, each result form of Table S2 rows 1 to 8, `return p = &s;`, a chain of two variables, two functions that pass it to each other with one that keeps it, a C `inline` helper, `strcpy`'s result used. Must-verify: `bump(&n)`, `fill(buf)`, `int *p = buf;` in a loop, the same two functions with none that keeps it, `strcpy` as a statement, `malloc` and a tied borrow beside a handed-out local, a listed output beside a handed-out one.
5. (note) The new refusals come after (A), (B) and (C), so no existing message changes; the message names the line where the address leaves.
6. (note) The plan gives this part a Fable round. Under answer 829 it is Opus now; add the "leaves" helper to Fable's read of B1 and B2 in session 8.

## Checked
The brief; the draft; `edg-backend-report-1.md` and its probes p11b, p40, p41, p43, p56, p57, p62, row 30, `ctl_arg_to_body_fn`, `body_hands_on`; the prototype's diff; `survey.sh`; the state log; `s6/advisor-report-2.md`; questions 726, 824, 828; plan §4 and §7; record 0076 items 8 and 19 and Consequences, 0045 item 5, 0054 item 2, 0075 item 11; `vir.cpp` 3885-4287, `check.cpp` 6063-6167, `encode.cpp` 11559, 20352-20660, 28786-28811, 29036-29140; vlibc's headers; both pages; the `*_internal` and `*_not_escaped` tests. **From the brief and reports, unverified:** every run, the survey's counts, the native results.

## Needs
The outcomes of P1, P2 and P3, and the survey of point 2.

# Follow-up (same day): a fourth point, the result of a function that only this file can call

**Verdict: build it. Settled: 3. The owner's: none** (tell him; a second flip would be his). The fourth point corrects my definition: "a `return` leaves" is true only of a function that something outside this file can call. I ran nothing; I read the point as it stands in `s2c-dev` (`all_calls_here`, `mark_all_calls_here`, `keeps_result`, the walk's `Call` and `Return`).

## 1. Soundness: fails closed; I found no way out
- **Recursion through its own result:** the result flows into itself, which adds no leak; the least fixpoint is right.
- **A call in an uncalled function:** its body is walked too, so it can only refuse more.
- **A call outside every body:** none exists. A dynamic initializer of a global or a `static` local is refused (`read_global_init`, `encode.cpp:18529`; 0041 item 2). The point rests on that, so the record says it.
- **A dispatcher, a conversion read after the `return`, a table's initializer:** every conversion registers an implementer, table elements included (`fn_initial_constant`), and the mark is set after the last body (`refuse_handed_out_static`). `check.cpp` refuses a marked function that is an implementer of any type. Good.
- **C++ `static`, an unnamed namespace, `static inline`:** `nlk_internal`, and the definition here runs. `extern "C"` inside an unnamed namespace is external (il-inventory 9882), so it gets no mark.
- **A declaration that changes the linkage:** the linkage is one value on the routine, read after the unit; `static` first and a definition without it stays internal.
- **A structure returned by value that holds the address:** leaves at the aggregate; the point is for a pointer result only (`f->ret.is_ptr()`).
- **One probe to run:** `#pragma weak pub = pick` with no declaration of `pub`. It gives an internal function a second, external name. If the file is accepted, it is a hole of item 8 too (`escaped_functions` rests on the same "no other unit can name it"), older than this part: bring it back at once. `alias` and `used` are off the attribute allow-list.

## 2. Inside 831 (b): settled, build it and tell him
- 828 as he answered it is about a local "whose address **this file hands out**", and (b) is "provably keeps nothing". A `return` to a caller in this file is neither. The point accepts only programs that the base accepts, refuses every wrong program of Tables S2 and S3 still, and changes no expectation.
- Log it in `questions.md` as settled with the advisor under 831 (b), and name it to him with the next message.
- **Fallback:** if the audit finds a leak through it that one round does not close, drop the point (`keeps_result` returns false). The test's flip is then his question, before the commit.

## 3. The alternatives
- **Flip the test:** fails closed, but it is a false refusal of a common idiom, it needs his word (his yes to 831 (1) named one test), and it loses 0055 item 3's pin. Not recommended.
- **Give the test's `get` a body:** no. It edits a test to dodge the rule and leaves the idiom refused.
- **The self-test's `owning_cover_pick_leak` is the same program.** With this point, set the two marks on `pick` and leave `get` without a body, instead of the body that was planned. It is a smaller correction of the setup, inside his yes to 831 (2), the expected line stays at L199, and the case keeps what it was written for. Tell him this too.

## Sentences for the record (item 19, filed before the code lands)
New point after "A variable that keeps it": "*The result of a function that only this file can call* (settled with the advisor under question 831 (b)): the operand of a `return` of a function with a pointer result, a body here and internal linkage, which nothing in the program converts to a pointer. Its result is one more variable of the test above: it takes the value of every `return` of the function, and every `Call` of the function is a use of it. So `static struct config *cfg(void) { static struct config c; return &c; }` lets nothing out while each caller keeps to this list. Every call is in a body that the test reads: a call in the initializer of a global or of a `static` local is refused (record 0041 item 2). The encoder sets the mark after the whole unit is read; the default is that others can call the function, and `check.cpp` refuses the mark on a function that is converted."
In the definition, replace "(a `return`," by "(a `return` but the last point's,". Table S3: in the first row, "a `return` of a function that another file, or a pointer, can call"; add the row "a `return` of an internal function whose callers let nothing out | verified, rightly | accepted".

## Tests and audit
- **Must-verify:** `cfg()` beside a declared-only function with an output; the same through two internal functions; a recursive internal function.
- **Must-fail (rejected):** `keep(cfg())`; `gp = cfg();`; an exported function with `return cfg();`; `cfg` converted after its definition, and in a table's initializer; `cfg` without `static`; `cfg` that returns a structure holding `&c`. **And one wrong `check`** beside the accepted form, an error of the prover.
- Add the point to `auditor-s2.md`, attack 1; name the mark and the pragma.
- The survey runs again with this code: expected one changed test, `static_local_ext_live_no_output.c`.

**Checked:** record item 19 as filed; the test; the final code in `s2c-dev` (`vir.cpp`, `vir.h`, `check.cpp`, `encode.cpp`); `encode.cpp` 18519, 28598, 28791, 39671 of `W`; `il-analyst-d-report-1.md`; question 831. **Unverified:** that P1 to P3 ran as you say, and the survey. **Needs:** the outcome of the pragma probe.

# Follow-up 2 (same day): rulings 834, 835 and "a method counts only when it is called"

**Verdict: proceed after the changes.** (1) is the right rule, and its scan must see more than the scan it stands beside. (2) is complete for `static` locals and not for what else the encoder concludes from a body: widen it. (3) holds. None is the owner's; tell him about (2). I ran nothing.

## (1) 834, a specification function's body: fails closed; complete if the scan sees constants
- **Blocking for the code: the walk beside it is blind to constant initializers** [read]. `reject_globals_in_spec_body` sets only `process_statement` and `process_expr`. EDG's walk skips a constant unless `process_non_dynamic_constants` is set (`il_walk.c`, `traverse_dynamic_init`, `dik_constant`), visits nothing at `stmk_decl`, and for `dik_constructor` walks the arguments, not the constructor. So `[[cerastes::pure]] int *peek(void) { int *(*f)(void) = slot; return f(); }` can pass a scan for function names in expressions. Look at: a routine node, a constant that is a routine's address (`abk_routine`), inside aggregates and compound literals, each declared variable's initializer, constructors and destructors.
- **The older global scan has the same blind spot:** `int *p = &g; ++*p;` in a body that nothing applies. Fix both in one walk, with a probe for each (`int *p = &g;`, `int *a[1] = {&g};`).
- A chain of specification functions is covered, since each body is scanned. A file-scope `static` variable is the global scan's, once it sees constants.

## (2) 835, a C `inline` function with external linkage: fails closed; not complete
- **Complete for `static` locals.** File-scope variables, `owning` globals, literals' and read-only groups need nothing: contracts name the first two, and the last never change, as for any function that is only declared. `escaped_functions` holds the inline function already.
- **Not complete for the callback recursion (item 8), with no `static` local at all.** Marked edges come only from callees that are `contract_only` (`encode.cpp:29544`), and here this file's body is read instead. Program P5, in C23: `typedef void cb_fn(void); inline void run(cb_fn *f) ENSURES(true) { } static void again(void) ENSURES(true) { run(again); } int main(void) { again(); return 0; }`; other file: `void run(cb_fn *f) { f(); }`. The other file keeps the contract, and at -O0 the program never ends. With `run` only declared, the same file is refused (`function_pointer_recursion`). Inferred: run it, with that control.
- **Nor for a predicate instance in its contract.** In a function without a body it is refused because the other file may define the predicate differently; the inline one passes.
- **Ruling: refuse every C `inline` function with external linkage and a body in a verified file, `static` local or not, specification functions apart.** About 33 places in the encoder ask "has it a body"; one refusal is safer than a condition for each. My text search of the tests and doc examples finds two such C definitions, both in tests that expect a rejection. The survey must confirm it: any flip is a stop. If P5 is not `verified` today, keep (2) as you filed it.
- **Blocking for the text: exempt specification functions.** `CERASTES_PURE` and `CERASTES_PREDICATE` expand to `inline` (`cerastes.h:64`), so the filed sentence refuses every C file with a macro-marked `pure` function and a `static` local. Reason: code cannot call one, so which definition runs does not matter here.
- **The backstop in `check.cpp`:** `definition_runs` is false in every hand-built case of the VIR self-test, so "refuse a program that holds both" would hit existing cases with a `static` local. Leave the refusal in the encoder, and the mark where the walk reads it.
- `extern inline` in this file makes this file's definition the external one, so exempting it would be sound: M8.

## (3) A method counts in case (2) only when some body calls it: sound
- This file learns an `ensures` only at a `Call`. A function that is only converted and handed out gives this file nothing when another file calls it. What the other file then passes in as an argument is P3's direction, open and on the page.
- If the pointer is called here, the call goes through the dispatcher, whose body has a `Call` of each implementer and of `fnptr_ext_<k>`. A conversion alone writes the dispatcher, so a converted function still counts: more than needed, fail closed.
- Use the one existing walk over `Call` nodes, in the encoder and in `check.cpp`. Case (1) and rules (A) to (C) keep counting uncalled methods.

## Another body that is compiled and not encoded
I found none left. Refused where they have a body: lambdas, members, templates, `constexpr`, functions the compiler generates (`encode.cpp`, the run loop). A file-scope `asm` is refused. A header with `#pragma GCC system_header` is a verified file (the auditor's h1, h2 and h4 are refused). Headers of the configured system directories are trusted as the platform. Text that only the compilers read is the two-readings rule's (0011 item 4, 0074 item 18).

## Whose
Settled by the standing rule, all three: fail closed, no expectation, Viper or golden changes. The auditor calls (2) the owner's because it refuses accepted programs; 823, 827, 832 and 833 did so too and were logged for review. Tell him with the next message, since C headers do use plain `inline`, and say that he can reverse it.

## Sentences (item 8)
- **834**, at its end: "A mention is a call, a name, or the address in a constant, the initializer of a declared variable, an aggregate, a constructor or a destructor included; the scan for global variables looks at the same places."
- **835**, replace from "In a program with a `static` local ...": "Nothing here proves what the other definition does, and the encoder asks more of a function without a body than its contract: the `static` locals it may reach, the callbacks it may call (P5), a predicate that the other file may define differently. So such a function with a body is refused in every C file (write `static inline`), specification functions apart: code cannot call one."
- **Item 19, case (2)**, after "that some body calls": "(a dispatcher's body included: a function that is only converted and handed out gives this file nothing until a body here calls it)".

**Checked:** `auditor-report-3.md` and its probes h1 to h7, k26, k31, q14, s05, s09; commit 6ed277fee1; the briefing `il-analyst-5.md`; `encode.cpp` (the run loop, 20680, 20834, 28940, 29037-29140, 29544, 36999); `il_walk.c`; `cerastes.h`. **Unverified:** the runs. **Needs:** P5 with its control, the two initializer probes, and the survey of the wider (2).
