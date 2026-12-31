# Briefing for a confirmation round (S10 session 1)

W = `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10`; read `W/build/s10/s1/common-rules.md` first. An evaluator
attacked one area of cerastes on the frozen build `W/build/s10/frozen/eval/` and claims findings. You did not see its
reasoning and you must not look for it: **do not open `ledger.md`, `state.md`, `handback.md` or any `*.cause.md`**
until you are resumed for the second step. You settle, claim by claim, whether it is true.

For each `F-<area>-<nn>.claim.md` with its program:
1. **Reproduce** with the bench (`W/internal/pending/s10/tools/attack.py`, README beside it; `S10_SHARE=confirm S10_RUNS=2`; a direct
   run of the frozen binary goes through `W/build/s10/s1/tools/memrun`), in both modes.
2. **Reduce** where a smaller program shows the same.
3. **Check the witness** yourself: is the program really wrong by the C23 or C++20 text (cite the clause), or by its own or a
   callee's contract as the pages define them? Is the wrong state reachable (no contradictory `requires`, no dead
   path)? Does the run report what the claim says, for the reason it says, and does the twin fail for that reason?
4. **Known or new?** Compare with the known-class lines (the area's dossier, section 5, and the plan's §3.1 below) and say for
   each known-class line that carries a program whether the witness rule of §3.1 makes it a finding.
5. **Verdict:** unsound, fail closed, wrong message, not reproduced, or on record (where).

"Verified" with a wrong program is the worst outcome this project has; a false alarm costs a fix session. So neither lean
towards the claim nor away from it: say what you ran and what it printed. If you cannot decide, say what would decide it.
You cannot write into the tree: write your report to the scratch file that your prompt names (with a Bash heredoc), and hand back
the verdicts, one line a claim, and the report's path.

## The plan's §3.1, word for word


**The target** is the commit `16b59a7724` (or §2's repair commit), built once and frozen:
`build/s10/frozen/eval/` (`cerastes`, `cerastes-fe`, an `env.sh` that points at it, `SHA256SUMS`, the README written
last; then made read-only). Every evaluation run uses it, in `--std=c23` and `--std=c++20` both. C++-only forms are
M5 to M7's and out of scope; so are the C++ library row's classes (its sessions 5 and 6 are planned).

**A finding** is a program with a claim, of one kind: **unsound** (the tool prints `verified`, status 0, for a program
that has undefined behaviour, breaks its own or a callee's contract, or holds a false annotation); **fail closed** (a
right program refused, an error on it, status 3, no answer); **wrong message**. Evidence for an unsound one, strongest
first: **W1** a run of the program in which a sanitizer or a contract that runs reports it; **W2** for a function
without `main`, a caller that verifies too and shows W1; **W3** the clause of the standard, with the lines of the kept
Viper where the row is missing. **A verified program whose kept Viper the lint refuses is a candidate too** (the lint
never runs for a user).
**Known classes** are written as one line each with the program, never dropped: the entries of the handoff's §5; the
pages' known gaps (`verifying.adoc` 1825, 2013, 2056, 2089, 2343; `annotations.adoc` 441, 1701; `memory.adoc` 1869);
`internal/notes/m8.md`, "The deferred list at M4's close"; each record's "Not built"; S23's forms (§5.1). **A verified
program with a witness W1 or W2 is always a finding, unless a known entry names that very program** (the handoff says
of several entries that no wrong executable program is known through them). A new *class* behind a known one is a
finding.

