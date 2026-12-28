# The Fable read of S13's whole diff (owed by question 1202), read-only; its probes were run by the planning session (spikes/)

Kept from the planning of S18 (2026-12-25); the agent's final report, unedited.

# Fable read of S13's diff (76b9c7b7..3cc26a41), checked against the `s14` tree at 813b96edfc

## Verdict

No finding in S13's own code: I found no way for a wrong program to verify through item 17 or item 18. I ran no verifier, Silicon or test, as instructed, so this rests on reading alone. Question 3 gives four fail-closed design findings for S18 Part 2; two of them are regressions on programs that verify today, which the planner's argument does not show.

## Why items 17 and 18 hold in the current code

- **Nothing can add a permission or a fact.** The diff adds no inhale, assume or axiom (grep of the diff, reproduced). The emitter has no inhale statement at all; its only `exhale` is for address-taken locals at scope exit (`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/src/viper/emit.cpp:367`; `src/vir/lower.cpp:6306-6500`). Paths below are relative to that worktree.
- **Everything items 17 and 18 emit is an `assert`, a `fold`, an `unfold` or an `if` around them** (`src/vir/lower.cpp:10677-10881`, `11607-11676`). The predicate body demands everything the rows assert, so Viper's own `fold` stands behind each row.
- **A leak cannot be hidden by a fold.** The two leak rows stand behind every fold: the token row, and the instance row that exempts only `null` and the handed-over pointers (`src/vir/lower.cpp:26414`, `26437-26500`). A fold of a node not handed over is caught by the instance row.
- **Aliasing with an arbitrary or dangling link.** Where the guard is false the state is the pre-S13 state; where it is true a held instance was exchanged. Both models must verify, so opening the wrong node can only add failures (question 1210's shape), never remove one.
- **Two Silicon facts this rests on.** The driver passes `--exhaleMode=2` whenever a predicate is declared (`src/driver/silicon.cpp:90`). The second is from my memory of Silicon, not read in the pinned source: `perm` of a predicate sums over all chunks symbolically. The pinned outcome of `tests/memory/negative/own_via_unset_link_beside_lists.c` (three rows, no exit 3) is consistent with both.
- **Termination.** I read the pinned plugin (`third_party/silicon/silver/.../termination/transformation/NestedPredicates.scala`, `.../predicateinstance/PredicateInstancePlugin.scala:61-80`). The instance function requires the predicate, so it depends on the snapshot. The nested fact is taken after the `unfold` and is true of whichever instance was opened. An unfold of the wrong instance therefore justifies no measure.
- **`open_nodes`.** Its readers are `fold_depth`'s six callers (`src/vir/lower.cpp:11343`, `11458`, `23686`, `23734`, `37268`) and message texts. Too low ends at a held row, too high evaluates a guard for nothing. The record's "no soundness content" holds, and the same goes for the caps.
- **Loops, lemmas, `switch`, casts.**
  - A holder's chain is skipped in a loop and in a lemma (`src/backend/encode.cpp:39749`), with a checker backstop for the loop (`src/vir/check.cpp:8777`).
  - A lemma refuses any inserted unfold (`src/backend/encode.cpp:40976`; `src/vir/check.cpp:8748`).
  - A `switch` in a loop opens only what the innermost loop holds (`src/backend/encode.cpp:39812-39827`).
  - A chain is exactly `Deref(MemberAddr(..))` with equal structure types (`src/vir/vir.cpp:3142-3166`), so a cast to another structure is no chain.
- **Tests.** Both rules have must-verify and must-fail tests: 74 files under `tests/memory/negative/` and 39 under `tests/memory/` match `own_via` or `own_deep`.

## Question 2, the lint

I found no item 17 or 18 row whose loss Silicon would not notice. A lost row degrades the outcome to `internal` or exit 3 at the `fold` behind it.

One thing to know, not a hole: the lint takes the expected (C2) sites from the root's own separation rows (`separation_sites` in `scripts/lint_viper.py`). If those were lost, the nested (C2) rows would not be asked for either. Their presence rests on `viper_mutate.py`, as the record says, and their loss ends in a failing site row or Silicon's own precondition check.

I read S13's version of the lint diff, not S14's later edits to it line by line.

## Question 3, the design for S18 Part 2

The planner's argument is right about soundness: I found no reader for which "unfold only under C" is unsound. Leak rows, depth count, termination, kept walks and the lint all only lose an exchange. But "can only fail closed" hides regressions.

**Finding 1 (should fix in the plan; fail closed; regression).** A C that is stale and false refuses a program that verifies today.
```c
int v = (k = 1, k && n->next->value > 0);      /* k was 0 before */
int k = 1, v = k && n->next->value > 0;         /* one declaration statement */
```
- The inserted step stands at the statement's start (`insert_unfolds`, `src/backend/encode.cpp:39834`), so C reads the old `k`, the unfold is skipped and the read fails `permission`.
- Whether both declarators reach `insert_unfolds` as one statement I did not determine; probe P3 settles it.
- Fix: use C only where no local it reads is assigned, incremented or declared anywhere in the same statement; otherwise keep today's guard.

**Finding 2 (must be in the plan's flips; fail closed; regression).** A written `CERASTES_FOLD` after the statement relies on the unconditional opening.
```c
struct node *m = n->next; if (m == NULL) { return 0; }
int v = have && n->next->value > 0;      /* today opens m's node on both paths */
CERASTES_FOLD(cerastes_owns_block(m));   /* after the repair: permission where have == 0 */
```
- The written fold is the one reader that wants the node open and has no guard of its own. `free`, a callee's block site and a `return` under a block site each get their own unfold.
- This is inherent in answer (b). The plan should grep the corpus and pages for a written list fold after a short-circuit read, and list any flip for the owner (invariant 1).

**Finding 3 (note).** Carry C as a field of the inserted `Unfold` and emit one `if ((C) && ...)`; do not wrap it in a VIR `If`.
- Exact-shape readers would otherwise break: `src/vir/vir.cpp:6244`, `src/vir/check.cpp:11385-11535`, and the lint's exact head compare and three-line run in `chain_unfold_problem` and `unfold_block`.
- Exclude the head and step unfolds of a kept walk: `src/vir/lower.cpp:10786` relies on the head unfold having opened the passed node.
- `check_program` must validate C, and the lint needs a positive rule for it (method locals, literals, comparisons, `!`, `&&`, `||`; no `.`, no application).

**Finding 4 (note).** Restrict C to operations that are total in Viper.
- Use comparisons and logical operators over integer, `bool` and pointer locals and constants only. A `/`, `%` or shift would be an undefined `if` head with no map entry, so exit 3.
- Lower C with no row, as the root variable is read today. One chain prefix read at several places needs the disjunction of their conditions, and no C if any read is unconditional.
- The condition must also be read from the `If` statements the reader makes from `?:` expression statements (the `descend` case).

**The root's own unfold.**
- The unassigned-root case you describe should be no false alarm. A flagged local is reset to `null` at its declaration (`src/vir/lower.cpp:3600-3633`), so the root's guard stops at `v_n != null`. I did not read how `fn_.flagged` is computed for this program.
- A dangling root (freed under `!have`) is not determined. It depends on whether Silicon derived that the fresh block differs from `o` while both liveness cells were held. P1 settles it.
- My recommendation is to leave the root out of the repair. Covering it makes Finding 2's flip hit the common pattern (`v = a && n->value; CERASTES_FOLD(cerastes_owns_block(n));`). Cover it only if P1 shows the alarm, and then with the corpus grep.

## Probes to run

Each uses the header of `tests/memory/negative/own_via_limit_unset_link_written_unfold.c` (the two includes and `struct node`), with `cerastes verify <file> --keep-vpr` from S14's finished build, in C23.

**P1, dangling root.** Expected: `verified`. A `permission` at the written `CERASTES_UNFOLD` means the root has the twin of 1210.
```c
int root_behind_flag(struct node *o, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  n->next = NULL; n->value = 1;
  if (!have) { free(n); }
  int v = have && n->value > 0;
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (have) { free(n); }
  return v;
}
```

**P2, unassigned root.** Same contract and tail as P1, with this start; expected `verified`.
```c
  struct node *n;
  if (have) { n = (struct node *)malloc(sizeof(struct node)); if (n == NULL) { abort(); } n->next = NULL; n->value = 1; }
  int v = have && n->value > 0;
```

**P3, baseline for Finding 1.** Expected `verified` today for both forms, each as the body of a function `(struct node *n)` with the list contract of `tests/memory/own_via_if_and.c`.
```c
  int k = 0; if (n->next == NULL) { return 0; }
  int v = (k = 1, k && n->next->value > 0); return v;
```
and
```c
  if (n->next == NULL) { return 0; }
  int k = 1, v = k && n->next->value > 0; return v;
```
The `--keep-vpr` text of the second form shows whether both declarators share one run of inserted unfolds.

**P4, baseline for Finding 2.** Finding 2's program with the same contract, ending `return v;`; expected `verified` today.

## Not determined

- P1's outcome, and the Silicon runs behind P2 to P4.
- The 8 and 4 caps under Silicon, and C++20 runs.
- S14's kept-walk `package` scripts under a predicate measure: the plugin rewrites every `unfold` in such a method, those in scripts included. This is outside S13's diff and I did not read it.

No repository or worktree file was written. I did not write the report file or a plan file. I did create one read aid outside any repository: `/tmp/claude-1000/s/328428318149/scratchpad/lint.diff`, a copy of S13's lint diff.
