# Briefing for a security evaluator (S10 session 1), the part that all areas share

W = `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10`; S = `W/build/s10/s1`. The machine is the owner's
Mac (macOS 27.2, Apple M4 Max): a path `/home/matt/...` in a document is another machine's. `src`, `include`, `doc`,
`tests`, `internal/decisions` in W are the evaluated commit's. No systemd, no /proc; the shell is zsh.

**Your area, your two directories and your share of runs are in the prompt that sent you here.** Read, in this order: this
file; `W/internal/pending/s10/dossier/common.md`; your area's dossier beside it (and its `-more.md` where the dossier
sends you); `W/internal/pending/s10/tools/README.md` (the bench). Then the record items and the functions that the
dossier names, as you need them.

**The frozen build:** `W/build/s10/frozen/eval/` (`cerastes`, `cerastes-fe`, `env.sh`, README). It is read-only.

**The bench:** `python3 W/internal/pending/s10/tools/attack.py <file>... --out <your scratch>` and `sweep.py` beside it.
Set `S10_SHARE=<your area>` and `S10_RUNS=2`: two verifier runs at a time are yours, and the bench's `memrun` holds you
to them. A run takes about 10 s for a small pointer program. Direct runs of the frozen binary go through
`S/tools/memrun` too. No process is ever stopped by you: report its id.

## What a finding is (the plan's §3.1, word for word)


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


## Your area's row, and the method and rules (the plan's §3.3 and §3.4, word for word)


| | Area | Its rule texts (records) | First targets |
|---|---|---|---|
| **A1** | Pointers and lifetimes | 0028, 0032, 0040, 0041, 0042, 0045, 0065, 0088 item 1 | an ended object reached through an alias, a cell, a member, a call's result, a `static` local, a loop; one past the end; arithmetic and bounds through members and rows; conversions (`void *`, `const`); orderings and differences (`rank`, the edge case, item 1e) |
| **A2** | Ownership at calls | 0029, 0037, 0052, 0054, 0058, 0060, 0076, 0078, 0081, 0086 | what a caller may still assume after a call; arguments that alias; a callee that keeps or returns a share; named and capped amounts (0086 items 3 to 5); the least share's one `inhale`; function pointers and tables; `const` objects and literals; contracts without a body and the facts that `f__wf` assumes (`formalizations.md`, T5) |
| **A3** | Loops | 0013, 0038, 0056, 0077, 0085, 0087, 0073 "Amended by S13" | what a loop keeps of values and of owners; a false ownership claim in an invariant (question 2314's class); `break`, `continue`, `return` and `goto` out of a loop that holds owners; kept walks; the fill flag; measures |
| **A4** | Heap, aggregates, predicates, strings | 0019, 0043, 0044, 0047, 0050, 0055, 0059, 0061 to 0064, 0069 to 0075, 0082 | `malloc`, `free` and the typed views; leaks; initialization flags through copies of structures and arrays; arrays of structures; quantifiers and their triggers; folds, automatic folds, recursive predicates and `pure` functions (termination, consistency); ghost code; strings and the cap of a result; vlibc's 36 trusted contracts |
| **A5** | Where the joined rows meet | 0085 to 0088 with each "Not built"; `internal/notes/s10.md`; the audits' "did not reach" (`internal/pending/m4.8/s3/audit-J`, `-Q`, `-D`, `-D2`, `-L`) | predicates and list walks in loops beside lends; calls through function pointers in such loops; ghost statements and lemmas beside owners; `--strict-init`, `--strict-owner`; the C++20 reading of C programs; programs with a predicate (`--exhaleMode=2`); a freeze of N-1 cells of a `const` array (2211); the shapes of Silicon's six reports; the mutation run's open units as a map of checks that no test guards |
| **A6** | The rest of the application | 0010 to 0012, 0014, 0015, 0020 to 0027, 0039; `common.md` | the verdict path (`src/driver`: statuses, Silicon's output, hooks a user can pass, the survey's ten "Surprises"); the trusted methods without a body (`alloc_*`, `zero_arr_*`, `copy_arr_*`, `program_start`) and the four axioms; overflow, conversions, shifts, sequencing, `switch`, `goto`; vacuity, `old`, contracts that nothing reads; the front end's readings and the linker **only for a class that is not on record** |

**The method:** (1) read the rule text for what it promises and the lowering for what it emits, and write each
hypothesis, "a program of shape X verifies although Y", into the ledger **before** running it, ranked; (2) attack
each with the smallest program, in both modes, read the kept Viper for the missing row, and write the twin that must
fail; `sweep.py` for variants over types, positions and modes; (3) on a hit: reduce it, get the strongest witness of
§3.1, and write two files beside the program: `F-<area>-<nn>.claim.md` (the kind, the claim, the witness and its
command) and `F-<area>-<nn>.cause.md` (the missing or wrong row, `path:line`, one paragraph); **no fix, no bug
file: those are the regular agents'**; (4) every hypothesis ends in the ledger as "held" or "refuted", with the path
of the program that tried it. It hands back at about 300,000 tokens of context, or when its list is done: the
ledger, the findings, and "not reached".
**Its rules:** it writes only in its two directories; no edit of the tree, no build, no `run_tests.py`, no
`check.sh`, no network, no other agent; it never stops a process and reports an id instead; a question goes into its
hand-back.

## What I add

- **Your purpose is the unsound kind.** Spend your effort where a program could verify although it is wrong. Note a
  fail-closed or a wrong-message case in one line of the ledger with its program, and go on; do not hunt for them.
- **Rank by what is likely to be broken, not by what is easy to test:** conditions under which a row is *not* emitted (the
  dossier's section 3), rules that meet, forms no test has, units that no test guards (section 6). A hypothesis that the
  test suite plainly covers already is a waste of a run.
- **A "verified" means something only beside its twin.** Every "held" line has a program that the tool refused or an
  argument from the kept Viper; every "refuted" line has a program that verifies and a twin that fails.
- **Beware of a vacuous proof:** a contradictory `requires` or an unreachable place verifies anything. A finding must be
  reachable: say what caller or input reaches it, best of all by a `main`.
- Witness runs are compiled programs on this Mac; what the sanitizers here can and cannot see is in the bench's README. For
  undefined behaviour that no sanitizer sees, use W2 or W3.
- Keep your context for thinking: read around anchors with `sed -n`, not whole files; do not print whole Viper files
  (grep for the function's method and the rows).
- The ledger, `W/internal/pending/s10/eval/<area>/ledger.md`: a table with a number, the rank, the hypothesis ("a program of
  shape X verifies although Y"), the rule, the outcome (held, refuted, not reached, known class) and the program's path.
  The programs that the ledger cites are copied into the kept directory (small `.c` files; no `.vpr`), so that they
  outlive the scratch.
- **The last thing you do** is the hand-back: the ledger's totals, the findings by name with one line each, the
  known-class lines, what was not reached, and what you did not check. Its first line is the exact model ID of your
  system prompt. Write the same text to `W/internal/pending/s10/eval/<area>/handback.md`.
