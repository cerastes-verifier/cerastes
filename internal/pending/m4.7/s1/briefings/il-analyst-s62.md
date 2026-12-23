# il-analyst-s62, the second il-analyst (M4.7 session 1): the Silicon spikes S62 (a) and (c)

Read first: `$S/briefings/common.md`. Role `il-analyst-s62`: report `$S/il-analyst-s62-report-<k>.md`, state
`$S/il-analyst-s62-state.md`, everything you write under `$S/s62/`. **Machine share: 2 verifier runs.** You own no file
of `src/`, `tests/` or `scripts/`: the fixtures go to the test-mutator later, who commits them as
`tests/viper-smoke/memory/s62_*.vpr` with twins.

**Why.** Two designs of record 0076 rest on how Silicon treats them, and nobody has run them yet. A spike that verifies
only because its assumptions contradict each other is worse than one that fails: every fixture needs its `assert false`
twins, and each twin must fail at its own row and only there.

**Method: the emitted form.** Do not write idealized Viper. Take what cerastes emits today for the nearest accepted C
program (prelude, liveness lines, atoms, the way a call's rows are written), and edit it by hand to the form the
record describes. To get it: write the C program with a direct call in place of the pointer call, and run
`build/cerastes verify <file> --keep-vpr` (after `$S/BOOTSTRAP-DONE`; `internal/encoding.md` explains the emission).
Until the build exists: read the plan's items 5 to 8 and 13 to 16, `$W/internal/notes/m4.7.md`,
`$W/internal/pending/m4.7/planning/survey-instances.md` (its section 6, the ten hazards), and write the C programs.
Silicon directly: the command in record 0011 item 11 (`$CERASTES_JAVA`, `$SILICON_JAR`, `$Z3_EXE` from `build/env.sh`).

**(a) first: the dispatcher** (record 0076 items 2 and 5 to 8). A file with: two implementers with bodies and contracts;
the trusted bodiless method `fnptr_ext_<k>` (the type's contract, the pointer as its last formal); the dispatcher
`fnptr_call_<k>` (the same contract and `requires fp != 0`; its body: `if (fp == 1) …; elseif …; else` the trusted
method); a caller with `p != 0` that uses the type's `ensures`. Do it once for a type over integers only, and once for
one with a pointer parameter it `reads`/`owns` (the atoms pass through the dispatcher). The twins: an implementer with a
weaker `ensures`; one with a stronger `requires`; a caller without `p != 0`; `assert false` after the call, at the
dispatcher's entry and in each branch; an implementer that leaks or needs a permission the type does not give.
**The possible target:** the advisor's program (`advisor-read.md`, finding 1: an exported `g` with a `static` local that
calls through the pointer and then checks the local): with the atom of the local carried by the trusted method and the
dispatcher, the `check` must fail; without it, it verifies (show that too: it is the reason for the rule). The same
through a declared-only function.
**Outcome:** the plan's S62 row (a): all verify and each twin fails at its row only, or stop.

**(c) then: an instance over a place** (record 0076 items 13 to 16) on the shape of VeriFast's `byref.c`
(`~/Documents/verifast/tutorial_solutions/byref.c`, lines 60 to 105, `nodes_filter`): `requires owns(*n) &*&
nodes(*n)`, `ensures` the same over the new value; both predicate units over the value the cell holds; the liveness
amounts (`lvloc(block_of(n))` for the cell, `lvloc(block_of(*n))` for the pointee); the recursive calls on `&node->next`
and on `n` after `*n = next`; the measure (the length of the value sequence, or a count) that decreases. First get what
cerastes emits today for the same filter over a plain pointer parameter that returns the new head (accepted today: look
under `tests/memory/verifast/` and `tests/memory/pred_*.c`), then edit. The twins, one file each: `assert false` right
after the `requires`; `assert false` under `*n == null`; `assert false` after each call; the instance of the OLD value
returned; a recursion that does not shorten the list; a read of `*n` kept across the call; the cell inside its own node
(`n == &(*n)->next`). Use the separation row of item 16. **Every twin must fail at a row that can be mapped to a
category.** If a twin verifies, or `assert false` after the `requires` passes (the `requires` is infeasible): try the
variants item 16 allows, then stop and say exactly what is infeasible: this goes to the owner.
**Outcome:** the plan's S62 row (c).

Record for each fixture: the file, the expected and the actual outcome, Silicon's time (three runs of the main ones),
and what the lowering must emit that it does not emit today (a list the Part A and Part N1 implementers can work from).
Hand back report 1 after (a), report 2 after (c). A time box of 5 hours for both; say at 4 hours where you stand.
