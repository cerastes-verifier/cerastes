[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation, at most 8 jobs; runs
through Silicon, the self-test and regenerations under build/m4.5e2/local-run.lock; a single file through
Silicon needs no lock.]

Your role is il-analyst, instance 18. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc) and build/m4.5e2/il/c3-mutations.md. Never yours:
src/backend, tests/, scripts/.

You continue from build/m4.5e2/il-analyst-state.md; read it first (last PROVED snapshot refs/tmp/e2-il75; the
worktree's src/vir and src/viper equal it; next free name e2-il76), then build/m4.5e2/il-analyst-report-17.md
(instance 17's fix of X1: `clause_unindexed_read`, the shared predicate `read_not_indexed_by_bound`) and
build/m4.5e2/auditor-report-C-d.md IN FULL (the re-read of that fix on refs/tmp/e2-j43: X1 IS NOT CLOSED:
findings F1 and F2, two more families of a `pure` application at an offset that still end in an internal
error; its probes are in build/m4.5e2/audit-C-d/x/). The session worktree is the joined tree (the encoder's
final form with the gate open; tests/ holds Part C's tests): `build/cerastes verify <file> --std=c23|c++20`
there runs the real tool; rebuild only under build/m4.5e2/build.lock.

THE RULING (question 543; the plan's rule for a second finding in one rule after its fix: THE CONSTRUCT IS
REJECTED, not patched a third time). Record 0065 item 10 is ALREADY amended (commit d838002f: read the
paragraph "Amended before the code (session 3, 2026-12-04; question 543 ...)"):
  A `pure` APPLICATION WHOSE POINTER ARGUMENT IS AT AN OFFSET IS REJECTED AT THE APPLICATION'S C LINE WHEN THE
  CALLEE'S CONTRACT HOLDS A QUANTIFIED CLAUSE, whatever the clause reads (M8).
YOUR TASK:
 1. check.cpp, `apply()`: that refusal. DO NOT WALK THE CLAUSE: key the rule on EXACTLY the condition under
    which the lowering instantiates a callee's quantified clause at an application: find those entries in
    lower.cpp (apply_site_forall and whatever else lowers a callee's `forall` for an application: in a
    contract, a `check`, a loop invariant, a do-once invariant, f__wf; a clause in the callee's requires AND
    in its ensures; a clause under `||` or in a `?:` arm; a callee of the callee) and NAME EACH in your
    report with the checker condition that covers it. Instance 17's `clause_unindexed_read` walk at the
    application goes (the shared predicate stays for `forall_shape`, where it was). The text names the
    callee, says that a function whose contract holds a `cerastes_forall` cannot be applied to a pointer at
    an offset, how to write it instead (apply it to a pointer parameter or variable that equals the
    offset pointer: `q == p + 1 && g(q, n)`), and the home (M8). An application with EVERY pointer argument
    bare is NOT touched by the rule, in any position (the older internal error of such a callee in a
    `check`, the auditor's N1 and x07n/x07x, stays as it is: M4.8's list; show that b5c still prints what it
    printed).
 2. lower.cpp: ONLY a loud guard (an internal error) at each of those entries for an argument at an offset,
    with a comment that names the checker rule in front of it; nothing else in lower.cpp changes.
 3. Cases: REJECTION cases from the auditor's programs: round three's b5a, b5b, b5d (audit-C-c/b/), b5f (the
    clause uses its pointers as values: it verified before: now rejected), round C-d's x15a (contract and
    invariant), x07a (check), x07w (do-once invariant), one with the clause in the callee's ENSURES (x02a's
    shape), one with `&p[1]`, one with a global array plus a constant in a check; b5e (the bare argument in
    a contract) stays a POSITIVE; a callee with NO quantified clause applied at an offset stays a positive
    (instance 15's cases). Every older case of this session that applied a callee with a quantified clause
    at an offset and verified (instance 15's `_quant_clause_check_*`, instance 17's
    `e2c4b_clause_value_at_offset_*` and others: grep) becomes a rejection case or is removed BY NAME: list
    each.
 4. MUTATION: the rule removed: named rejection cases fail (they reach the loud guard: an internal error,
    not a verdict); the loud guard removed with the rule in place: nothing changes.
 5. S2 of the re-read, check.cpp TEXT only (no change to what is accepted): (a) V1's message ("... its value
    is not one the checker can compute (a shift, a 128-bit operand, an enumerator in an operator in C++)
    ...") names three of the spellings that draw it: say instead what to WRITE (a number, an arithmetic
    expression of numbers, a macro or a `constexpr`/`const` integer object) and do not leave a C++ user with
    the encoder's advice to cast an enumerator (a cast enumerator is refused by this very rule: say so in
    the text: "in C++ an enumerator cannot be used in an offset"); (b) an ELEMENT atom (`owns(p[1 << 1])`)
    is told about "the offset of a range permission atom": name the element's index for an element atom.
THE ZERO FORM'S TEXT DOES NOT CHANGE BY ONE BYTE: (d) over the baseline's 3,738 cases, with a command whose
errors are visible. ONE snapshot (e2-il76), five conditions RUN locally. Hand back when done or when your
context passes about 35 minutes, with the state file exact.
Report 18 (build/m4.5e2/il-analyst-report-18.md): the lowering's entries with the checker condition for each
(a table); the cases changed or removed by name; the five conditions' outputs; the C probes of the auditor's
files after the fix (each: exit status and the line of the rejection, both modes); every run with its
command, as "local"; your token count.
