# il-analyst (M4.7 session 2, Part A): the VIR, `check.cpp`, the lowering, the self-test cases

Read first: `$S/briefings/common.md`. Role `il-analyst`: report `$S/il-analyst-report-<k>.md`, state
`$S/il-analyst-state.md`, scratch `$S/il-analyst/`. **Machine share: 1 verifier run** (2 once `$S/base/steps.txt` ends
with `ALL`). Your files: `src/vir/*`, `src/viper/*` (the self-test cases go in a new `.inc`: `git add -N`),
`internal/encoding.md` stays the edg-backend's (send it the text). You are the one holder of `lower.cpp`.

Also read: `internal/pending/m4.7/planning/survey-arrays-enums.md` section 6 (every site that tells an enumeration
apart: **your list; each is revisited for `is_fn` and the outcome of each is in your report**), `survey-values.md`
sections 1 to 6, `survey-calls.md` section 5, `internal/pending/m4.7/s1/il-analyst-s62-report-1.md` ("What the lowering
must emit that it does not today") and two or three of the fixtures `internal/pending/m4.7/s1/s62/fixtures/s62_a_*.vpr`
(the emission that Silicon accepted: yours should look like it).

**Step 1, first and fast (the edg-backend waits for it; aim at 40 minutes):** `vir.h` and `vir.cpp` after
`$S/briefings/interface.md`: `IntType::is_fn`, `FnType`, the Program's and the Builder's functions, the fields on
`Function`, `Clause` and `Stmt`, with `check.cpp` refusing everything new until step 2 opens it. It compiles, the VIR
self-test still has 0 problems and the regeneration hook gives an unchanged file for a handful of programs. Write
`$S/interface-notes.md` (what differs from interface.md, one line each, or "nothing") and `$S/INTERFACE-READY`.

**Step 2:** `check.cpp`: the typing rule (record item 3: the backstop of the encoder: two `is_fn` types are one type
only if they are one `IntType`; every source and destination compared: argument, assignment, initializer, `return`, the
arms of `?:`, the operands of `==`), the refusals, the shape of the two synthesized functions and of the dispatcher's
body, `no_ptr_`-like contexts (measures, constants). An `is_fn` value in a trusted contract's `==` is allowed (record
item 4: rule P does not concern it).

**Step 3:** `lower.cpp`: `is_fn` as `Int` with no range fact anywhere (a formal, a result, a loop's automatic
invariant, a carried row: a missing arm that falls through to `*t.int_type` is an internal error, never a silent
range); `== N`, `== 0`, `ToBool` as `!= 0`; no `ptr_use`, no one-past-end row; `dummy_value`; the `d_` flag of a local
without an initializer (`uninitialized` on a read, the call through it included); the dispatcher and the trusted method
(`decreases` empty and `decreases _`; the trusted tag with the record's reason, exactly); the `fp != NULL` row at the
call (`null-dereference`, its message names the called expression, its note the call's own need, not a clause of the
user's: propose the text in your report); the category override inside a branch (one place where a map entry is made:
`lower.cpp:3588` `meta` is the precedent; show in your report that no entry made inside a branch escapes it, the leak
and return rows after a branch's `return` included: they are lowered for that `return`); everything outside a branch
`internal`; the implicit atoms the encoder puts on the two methods are a **set** (a duplicate is an internal error in
`check.cpp`: one `owns(s)` twice makes the `requires` infeasible and every implementer's proof vacuous); `compute_cycles`
and `check_cycles` (a cycle through the dispatcher never reaches lowering: an internal error there).

**Step 4:** self-test cases (lowering and rejection): one per new acceptance and one per refusal, the S62 (a) shapes
among them (a type over integers, one that owns, reads and consumes through a pointer parameter, one with
`cerastes_old`), an implementer of two types, no implementer, a `void` type, a dispatcher with a duplicate branch, a
missing branch, a wrong number, a `Const` of another K's number, a value of one K passed for another.

The lint-owner reads your emitted text from the self-test's output: tell it (through your report 1 or a file
`$S/il-analyst/EMITTED.md`) the exact spelling of the method heads, the tag, the branch conditions and the wrapped
message as soon as step 3's first program emits.

**Question 722's second form, at your end (reading only, 20 minutes):** size a user predicate over a structure with a
function-pointer member (record item 9's last sentence; Part C builds it): the sites of `check.cpp`, `lower.cpp` and of
the encoder's `predicate_use`/`read_predicate` that need an arm, the value clause `p->cb != NULL` in the body, `fold`,
`unfold`, a getter over such a structure, `free` and the leak rows; an estimate in lines and in tests, and what could
go wrong. It goes to the owner.

Proofs you run yourself before each hand-back: the build, the VIR self-test (0 problems), its lint only when the
lint-owner has its rules in. Hand back after step 1 (a short report 1), and after step 4 (report 2).
