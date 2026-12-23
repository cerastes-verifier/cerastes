# Record 0076 before filing: open points for the advisor (the orchestrator's reading of the plan's §2 against the code)

O1. **A declared-only function that does not mention K but calls a registered callback.** `void set_hook(K *h) …; void
    fire(void) …;` (both declared only). `static int cb(int x) { static int n; n = x; if (x > 0) fire(); check(n == x);
    return 0; }`, `set_hook(cb)`. `fire` calls `cb` through the registered pointer, which writes `n`. Item 8 covers a
    declared-only function "whose signature mentions a pointer to K"; `fire` does not. The caller keeps `n` across
    `fire()`: the `check` verifies and is wrong. Record 0041 item 3's assumption (b) covers globals ("states every
    global of this unit it changes, including through a call back into this unit"), but a `static` local cannot be
    named in a contract. *Today* (no function pointers) the same hole exists only for an EXPORTED `cb` that `fire`'s
    unit calls by name: to be probed on the base binary (probe `o1_*.c`).
    Proposal (fail closed, touches only units that convert a function): for the implicit atoms, **every function without
    a body that is not a library routine counts as calling every function this unit converts to any type**; the exported
    case that exists today stays what it is and goes to the owner as a question of its own.
O2. **A `static` function converted to another type of the same signature.** `static` `cb` converted to K' (plain or a
    second contract type) and passed out; a foreign unit hands it back as a K. It is no "possible target" of K (no
    external linkage). Proposal: a possible target of K is a function with a verified body and a type compatible with
    K's that is not an implementer of K and **that has external linkage or is an implementer of another type**.
O3. **"K's signature".** C's compatible types are wider than VIR's equality (an enumeration and its compatible integer
    type; `int f()` before C23). Proposal: compatibility as the front end decides it; where unsure, it counts.
O4. **"mentions a pointer to K"** must reach through pointees and members (`void run(struct handler *h)` calls
    `h->cb`). For the atoms O1's rule makes it moot; for the cycle refusal of item 8 the mention is defined through
    pointees and members (Part C).
O5. **Designators and comparisons in contracts.** Item 4 lists "an operand of `==` or `!=`" without saying whether a
    contract may name a function (`ensures(r, r == inc || r == dec)`). Proposal: yes for contracts of functions with and
    without a body (an integer comparison is exact for functions: no object identity, rule P does not apply), and the
    designator makes the function an implementer as anywhere else; in a contract TYPE's contract none can occur (its
    parameters are not function pointers).
    **O1 probed (21:22Z, base sources, `build/m4.7/s1/orch/o1_exported_static_callback.c`): `verified`, exit 0.** The
    hole exists TODAY for an exported function: record 0041 item 12's sentence "a caller in another unit (bodyless)
    cannot be given the atom, which only loses the two-call report, since the value is unknown on entry anyway" is wrong
    when that caller is itself called from the owner of the local. With a global instead (`o1_exported_global_callback.c`)
    it also verifies, by assumption (b), which the user can meet by stating the global in `fire`'s contract; a `static`
    local cannot be stated.

From the lint-owner's report 1 (`lint-owner-report-1.md`):
O6. **Item 5's override and the lint's category pins.** About 20 lint rules pin a row's category; an override makes them
    refuse or go blind inside a dispatcher. Proposal: the overridden message has a fixed grammar, "... `f` does not
    satisfy `T`: [<category>] <the row's own message>"; the lint normalises it once, only inside a branch of a
    `fnptr_call_<k>` body, and refuses `function-type` anywhere else and any other non-internal category inside one.
O7. **Notes.** A map line has ONE note field; item 5 asks for two. Proposal: the note is the row's own (the clause that
    fails: the implementer's `requires`, or the type's `ensures`), and where the row has none, the function's
    declaration; the message names the function and the type.
O8. **Atoms on bodiless methods** (item 8): only the `static` locals' `owns` atoms; never a literal's or a read-only
    group (immutable: the caller's frame is right). The dispatcher has a body and holds them as any holder.
O9. **A user predicate over a structure with a function-pointer member:** in no list of the plan. Its consumer: none
    named. Proposal by the consumer rule: refused at the predicate, pinned, home M8.
O10. **The trusted method's contract equals the dispatcher's** without `fp != NULL`: a lint rule (its `ensures` are
    assumed). Proposal: item 5 says so and item 18 lists it.

From the test-mutator's report 1 (`test-mutator-report-1.md`), settled in the draft unless marked:
O11. A marker or `owning` in a function type's parameter list is refused once a POINTER to the type is used; a function
    declared through such a plain typedef (`fn_t f;`, nine existing tests) stays as today (0042 item 4).
O12. `pure`, predicate, getter and lemma signatures refuse a function pointer themselves, with today's tags (existing pins).
O13. A typedef of a function type with an array parameter stays refused at the typedef (its pin
    `reject_typedef_function_array_param.c`): M8 (a pointer parameter says the same).
O14 (the owner, at the close: an `expect:` line outside the Flips). `forall_reject_form_pointer_global.c` loses its
    `unsupported_type @ L17` when Part C accepts globals; `range_reject_function_pointer.c` (F5) changes in Part A, not R.

From the test-mutator's report 2 (its INDEX.md's 11 questions), settled in the draft: a `check` and an invariant are sites
of item 4 as a contract is; a designator with no K beside it is refused (also `(*inc)(x)`, `(&inc)(x)`, `bool b = inc;`);
a declared-only function is an implementer (Part A); signatures compared after C's adjustment, by VIR's types (EDG accepts
C's compatible enumeration types silently: an Audit A point); the first site in source order; no `missing_decreases` beside.
O15. **A `const` LOCAL or parameter that is a function pointer** (`int (*const p)(int) = inc;`). The plan's §1 sends every
    `const` function-pointer object that is not an array to S15 (question 711). A `const` automatic local of an integer is
    accepted today and needs no storage model. By the consumer rule: refused, S15, pinned. (Fail closed.)
