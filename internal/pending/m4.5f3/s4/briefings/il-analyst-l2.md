# il-analyst (a fresh instance, "il-analyst-l2"), M4.5f3 session 4: Part L's VIR, checks and lowering (lemmas), built

Read first: `build/m4.5f3/s4/briefings/common.md` (rules for every agent; **your share: 3 verifier runs**); your
predecessor's briefing `build/m4.5f3/s4/briefings/il-analyst-l.md`, its state `build/m4.5f3/s4/il-analyst-state.md`
and **its design note `build/m4.5f3/s4/il-analyst/l-vir-form.md` — your plan** (it is also
`build/m4.5f3/s4/il-analyst-report-2.md`); the reader's design note by the edg-backend,
`build/m4.5f3/s4/edg-backend-l/l-reader.md` (what the reader will hand you; the two notes were written apart: the
reconciliation is below); **record 0074 items 16 to 18 as amended today** (item 16 "Settled before Part L's code
(session 4)", (a) to (g): they win over both notes).

**Your files:** `src/vir`, `src/viper` (you are the one holder of `lower.cpp`), the new
`src/viper/selftest_cases64.inc` (tell the orchestrator when it exists: it needs `git add -N`). Reports
`build/m4.5f3/s4/il-analyst-l2-report-<k>.md`, state `build/m4.5f3/s4/il-analyst-l2-state.md`. Format with
`scripts/format.sh` over your own files only (`--check` must pass).

**Gate:** you may edit `src/vir` and `src/viper` once the orchestrator says round 7's frozen build and snapshot are
cut (round 7 touches only `src/backend`; it is committed separately from a snapshot, so your edits do not mix with
it). **Do not build in `build/cmake` until the orchestrator says round 7's runs have ended**; until then compile-check
your files without linking (the commands of `build/m4.5f3/s4/gcc15/cmds.txt` for your files, with `-o /dev/null`; both
`/usr/bin/clang++-21` and `/usr/bin/g++-15`: the nightly CI builds with GCC 15 too and `-Werror=return-type` caught
Part G).

## The decisions settled on your predecessor's note (record 0074 item 16 (a) to (g))

1. Method prefix `f_` (as every function's method); the lint already refuses `decreases _` on a method with a body.
2. Markers on lemma parameters and `owning` locals: refused.
3. `GhostDecl` and `GhostAssign` inside a lemma body: refused.
4. **`instance_call_rules`: NOT simply dropped.** Before you write `ghost_call`'s checks, write in your report a table
   of every clause of `instance_call_rules` (and of any other rule the code `call()` path applies to arguments and
   callees: 0069 item 4 and its neighbours), what each protects against, and for a lemma call whether it is kept or why
   it is not needed (a lemma writes no memory, returns nothing; its call exhales the lemma's `requires` and inhales its
   `ensures`). Keep every clause you cannot show unneeded. **Every pointer argument** follows 0069 item 4's rule as the
   encoder implements it (`instance_call_argument_ok`, `encode.cpp` near 10794: a pointer variable that is not
   address-taken, or the null constant), whether or not the lemma's contract holds an instance; mirror exactly that in
   `check.cpp` (the reader and VIR must agree). Audit L will read the table and attack a lemma call whose argument
   reads through the instance the lemma consumes (`lem(n, node_values(n))` with `requires nodes(n)`): say what your
   lowering does with it (the argument is evaluated before the call's exhale) and give it a self-test case.

## Reconciliation with the reader's note

- **Position:** a `GhostCall` stands directly in a `Block`. The reader wraps an unbraced `if` arm in a lemma body in a
  `Block` (C wraps it already, C++ does not), so your direct-in-block rule holds as written.
- **Lemma locals:** ordinary `Decl` with an initializer (one declarator), integer, sequence or pointer; the
  initializer has the local's own type (`check.cpp` requires `var.type == expr.type`; a conversion comes as `Convert`
  with its `conversion` row, as for `GhostDecl`); a pointer local's initializer is a pointer variable, a pointer-typed
  member read, or null; `&x` and pointer arithmetic are refused (M8). Check that the expression path you share with
  Part G (`ghost_value`'s VIR counterpart, `Ctx::Annot`) takes pointer-typed values in a lemma body, and refuse
  anything else.
- **Predicate loop:** VIR decides (`stmt_holds_fold`): a `GhostCall` whose callee `holds_instance` makes the loop a
  predicate loop (0070 item 11).
- **Edges:** the reader records `edges_` for every lemma call; your `check_cycles`/`compute_cycles` see the `GhostCall`'s
  `Call` (your note §1).
- **Lemma over a cerastes-written list predicate** (record 0073; `cerastes_owns_block` sites): the reader refuses it
  (its rule R11); user predicates (`nodes(n)`, `cell(c)`) are built. If VIR can see the distinction, refuse it as a
  backstop too.

## Task 2: build it, prove it

As your predecessor's note says, step by step, each step with its self-test cases (a must-verify and a must-fail
case per row: invariant 2), in `selftest_cases64.inc`. Then, on a frozen build the orchestrator names (after the
reader is in): `scripts/regen_vpr.py` and `scripts/vprdiff.py` against `build/m4.5f3/s4/base/vpr` (**no existing
program's Viper or map changes**: Part L has no Flips; a change is a STOP), the VIR self-test against
`build/m4.5f3/s4/base/selftest` (only your new cases added), `scripts/format.sh --check`, the GCC 15 compile of every
file you changed. Report 1: the `instance_call_rules` table (as soon as it is written: the orchestrator relays it to the
reader); report 2: the build and the proofs, with the exact Viper shapes the lint will meet (for the lint-owner).
