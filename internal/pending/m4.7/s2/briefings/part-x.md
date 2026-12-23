# Part X (M4.7 session 2, Commit 2): what this unit did not convert. For every agent of the part

Read: `$S/briefings/common.md`; record 0076 item 8 with its amendments; `$S/advisor-report-2.md`; the plan's §4 "Part X".
Commit 1 (Part A) built item 8's first two bullets: the escaped functions' `static` locals on `fnptr_ext_<k>`, the dispatcher
and every caller through K. Part X builds the rest:

**X1. A function used only through its contract** (without a body here, and neither `pure`, a predicate nor a lemma; vlibc's
routines and the heap views apart) counts, for atoms, as calling **every escaped function** (converted, or with a verified
body and a name without internal linkage, `main` apart), **in every unit, function pointers or not** (question 717, the
owner's (a)). It carries their `static` locals' implicit atoms in its `requires` and `ensures` alike (a `noreturn` one in its
`requires` only), a set, never a literal's or a read-only object's group; its callers carry them as callers of any
function that holds such an atom do. Existing programs whose Viper changes: exactly those with a declared-only function
that is lowered and an escaped function that reaches a `static` local. In the suite's 12,696 regenerated files that is
**one test, `tests/memory/negative/owning_field_cover_fresh_leak.c`, both modes** (the scan of `$S/base/vpr`): any other
existing file that differs is a STOP.

**X2. The blocks those atoms bring** (the advisor's call 2; the text in `$S/drafts/record-x.md`). On a method without a body,
`f__wf` draws none of record 0054 item 2's bodiless rows for a block site **rooted at a `static` local**
(`Global::owner != nullptr`: the key, and nothing else: never `Expr::implicit_atom`, never "rests on a global"); it emits
nothing in their place. **A `static` local that brings a block and whose atom can cover an output `owns` atom of a function
of the unit is refused** at its declaration (`unsupported_declaration`; home M8), wherever a method without a body carries
its atom. This replaces Commit 1's wider refusal (`refuse_owned_on_trusted_method`). `check.cpp` stands behind both: on a
function without a body a block site rooted at a `static` local has the encoder's clause shape only, and no function without
a body holds an implicit atom that covers an output atom with a closure site.

**X3. A function pointer in the signature of a function without a body** (answer 715), as a parameter and as its result:
accepted. Such a function is called by its trusted contract, which may compare the pointer. A call of it that passes `f` is
a conversion site as any argument is. It counts as calling through K (every K its signature mentions): its callers get item
7's marked edges to K's implementers, so a cycle through it and an implementer is refused
(`function_pointer_recursion`), before the measures are settled. A returned pointer is a value from outside: any function,
or null; `(get())(x)` and `p = get(); p(x)` are calls through K. The results of functions WITH a body stay refused (Part R).

**Out of the part:** members, globals, `K **`, arrays, results of bodies, contract types.

**Question 725 is answered by the owner: (a).** X2's refusal stands; `owning_field_cover_fresh_leak.c` becomes `rejected
cerastes-unsupported_declaration @ L20` (the test-mutator edits that one line, by his answer), and
`owning_field_cover_static_leak.c`, the same program with `pick` declared `static`, keeps `error leak` at its closing brace.

**Snapshots and audits:** as in Part A. Audit X, 60 minutes, by a fresh auditor.
