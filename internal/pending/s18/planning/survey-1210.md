# Survey of S18 Part U (question 1210), Opus, read-only, on s14 at 813b96edfc

Kept from the planning of S18 (2026-12-25); the agent's final report, unedited.

All paths are under W = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14`. I ran nothing. W's `build/vpr` lacks these tests, so emitted Viper is quoted from S15's frozen base, `.claude/worktrees/s15/build/s15/s1/base/vpr`, which contains S14's Commit Q but not Commit E.

**The task brief names the wrong item.** The opening through links is record 0073 **item 18**, not 17 (`0073…md:357-376`). Item 17 is the fold on demand. `s18.md` repeats the slip.

## 1. How it works today

**Collection:** `list_derefs` (`encode.cpp`, in the block 39505-39900) walks the finished VIR trees into `NodeAccess{vars, chains}`, each prefix once. It ignores the read's position. `inserted_unfolds` (39755) builds one `Unfold` with `inserted=true` per variable, then one per chain prefix.

**Placement, always in front of the whole statement and unconditional:**

| Form | Site in `encode.cpp` |
|---|---|
| declaration, initializer, expression statement, `return` | `insert_unfolds` at 48037, 48044, 48053 (`descend=true`), 48062 |
| ghost statement | 47926 |
| `if` condition | direct, 48091 |
| `CERASTES_CHECK` | direct, 41513 |
| `switch` | `switch_unfolds`, 47674 |
| loop condition or step | `loop_dereferences_list_node` (39851): refused, except in a kept walk (39885-39886, cursor only) |
| lemma | refused (40979) |

**Fold back:** none is paired with the opening. The node stays open until a hand-over's fold on demand (call, return, loop entry, back edge) or a written fold.

**Guard** (`lower.cpp` `inserted_unfold` 11607, `guarded_unfold` about 11649): a null link stops at its own conjunct. For `v = have && n->next->value > 0` (pin's `.c.c23.vpr:113-126`, shortened; N = the link cell's value):
```
if (n != null && perm(n.link)==none && perm(PL(n))>=write) { unfold PL(n) }
if (n != null && perm(n.link)>none && N != null && perm(N.link)==none && perm(PL(N))>=write) { unfold PL(N) }
assert (have != 0) ==> (n != null)      // the read's rows already carry the condition
```

## 2. Why the pin fails

The pin is `tests/memory/negative/own_via_limit_unset_link_written_unfold.c`: `// expect: error permission @ L34`, both modes. Its body:
```c
n->value = 1; struct node *m = NULL;
if (have) { m = malloc(...); ...; n->next = m; }
int v = have && n->next->value > 0;
CERASTES_UNFOLD(cerastes_owns_block(o));  // <- here
o->value = 3;
CERASTES_FOLD(cerastes_owns_block(o));
```

- **Failing row:** line 127, `assert perm(PL_node__0(v_o__0)) >= write`. With `have` false, N is arbitrary and may equal `o`, so the second `if` has opened `o`.
- **The cure was tried:** Audit U put `have` in front of the guard by hand and it verified. The link's flag cell did not cure it (`internal/pending/s13/s1/auditor-report-3.md`, U-2).
- **Ways out:** both are in `tests/memory/own_via_unset_link_mended.c`; the page passage is `memory.adoc:3104-3109`.

**Other faces, from the code:**
- `||`, `?:`, an `if` condition, `return`, a call argument, `check` and `switch` are all unconditional, so all have the defect.
- The second operand of a comma always runs, so there is no defect of its own.
- `while (have && …)` is refused, or in a kept walk opened unconditionally from the cursor.
- An unset *variable* has no such alarm, since lowering starts it at `null` (Audit U). A variable whose node was *freed* may have it (inferred, not run).

## 3. Design facts

**(a) The condition is computable in the encoder.** The VIR trees are at hand at every site (`out[i]->expr`, `c`, `scrut`). `list_derefs` needs a condition threaded through `LAnd`, `LOr` and `Cond`, and `list_derefs_stmt` through the `If`s that `descend` enters. Because prefixes are deduplicated, a prefix read at two places needs the disjunction, or no condition if either read is unconditional.

**(b) "Plain locals only" is about completeness, not soundness.** The guard only decides whether a sound exchange happens (item 18, "Why it is sound").
- A guard that is too weak gives today's behaviour. So a conjunct that does not qualify can be dropped, and the rest kept.
- A guard that is false at the step but true at the read gives a **new false `permission`** on a program that verifies today.
- The text must also be well-formed in Viper: no heap read, no division.

Requirements that follow:
- Use a positive list of kinds: `Const`, `Null`, `Local`, `!`, `&&`, `||`, comparisons, `ToBool`, `BoolToInt`, probably `Convert`. Exclude `/`, `%`, shifts and pointer ordering.
- No local in it may be `address_taken`. `vir::reads_heap` (`vir.cpp:2456`) does **not** catch this: an address-taken local is still a `Local` node.
- No local in it may be written or declared anywhere in the range from `mark`. `x = 1, y = x && n->next->value` becomes two VIR statements with the unfold in front of both (46198-46199). The outer target of an assignment is written last, so `ok = ok && …` can qualify.

Existing helpers:

| Helper | Where | Limit |
|---|---|---|
| `writes_local` | `vir.cpp:6042` | not declared in `vir.h` |
| `has_effect` | `check.cpp:11358`, `lower.cpp:21566` | two static copies |
| `collect_writes` | `lower.cpp`, just below 21590 | static |
| `value_reads_memory` | `encode.cpp:15720` | same gap on address-taken locals |
| `plain_local` | `encode.cpp:45505` | works on IL variables, not VIR |
| `sequence_problems` (0039) | `vir.h:1584` | rejects unsequenced writes only |

I found no predicate that already means "reads plain locals only".

**(c) No closing step changes.** The unfold is already conditional, so "maybe open" is today's normal state. `open_nodes` (`vir.cpp:3402`) is a static count "with no soundness content"; the field at `lower.cpp:8813` only caches it. Leaving it alone keeps every fold depth.

**(d) Shapes today, and what a guard adds:**
- **VIR:** `Stmt::inserted` and `at_head` (`vir.h:935-937`). Add one nullable field, for example `when`. Wrapping the unfold in an `If` would break the shape rules at `check.cpp:11385` and 11479-11535 (inferred).
- **Checker:** `check.cpp:8754-8784` and `instance_argument` (about 4700). Add: field only on an inserted unfold, `Bool`, the positive list.
- **Lowering:** the condition must be read without rows, as the root variable is now (`low::var`).
- **Lint:** `chain_unfold_head` (7005) and `chain_unfold_problem` (7021) compare the exact head text; the variable form is in `lint_list_blocks` (7150 on). `lint_list_loops`, `_kept_head_unfolds` and `unfold_block` do not read the head. The new conjunct needs positive identification (`v_<name>__<n>`, integers, `null`).
- **Map:** no new category. The entry stays `unfold.failed`, `internal`.
- **Mutants:** `chain-head-conjunct` and `chain-unfold-other-path` exist in `viper_mutate.py`; add one for the condition.

**(e) If nothing qualifies,** the step stays as today and still fails closed.

## 4. The corpus

I parsed S15's base output (16,516 files, both modes). 727 programs have an inserted unfold and 55 have a chain. 41 have an opened node whose dereference stands under a guard:

- **16 are over plain locals.** Only **3 of them guard a chain**: `own_via_limit_unset_link_written_unfold`, `own_via_unset_link_guarded`, `own_via_unset_link_mended`.
- **The other 13 guard only a variable:** `own_deep_entry_link_dangling`, `own_list_unfold_if`, `own_list_unfold_if_null`, `own_list_unfold_assigned_in_cond_mended`, `own_list_unfold_comma`, `own_list_unfold_do_once`, `own_via_after_free`, `own_via_read_freed`, `own_walk_append_early`, `own_walk_cond_search`, `pred_place_loop_owning_framed_return` and its `_cut` and `_freed`. Most are null tests that the guard already contains.
- **25 are guarded by memory** (`n->next != NULL && n->next->value`), so nothing would qualify.
- **No doc example is among the 41.**
- **Undercount:** guards that lower to an `if` are missed, for example `own_list_unfold_cond_stmt_fails.c`.

So the choice of scope sets the blast radius:

| Scope | Existing programs whose Viper changes |
|---|---|
| Chains only | 3 |
| Variables too | about 17, or about 7 if null tests of the root are skipped |

With a null field for a trivial condition, every other program should stay byte-identical (inferred from `guarded_unfold`'s structure).

`s18.md`'s "the Viper of every program with such a guarded read changes" therefore means very few programs. The pin's own `expect:` line flips to `verified`, which needs the owner's word (invariant 1).

## 5. Functions Part 2 would edit

| File | Functions |
|---|---|
| `encode.cpp` | `NodeAccess`, `note_chain`, `note_place`, `list_derefs`, `list_derefs_stmt`, `inserted_unfolds`, `insert_unfolds`, `switch_unfolds` (about 39570-39848); sites 41513, 48091 |
| `vir.h`, `vir.cpp` | `Stmt`, `unfold_stmt` (2062), a new classifier, perhaps exporting `writes_local` |
| `check.cpp` | `stmt()`, `Unfold` case (8737-8790) |
| `lower.cpp` | `inserted_unfold`, `guarded_unfold` |
| `lint_viper.py` | `chain_unfold_head`, `chain_unfold_problem`, `lint_list_blocks` |

- **S15:** its plan's §1 table and §4 lists name none of these functions, except that S15 adds fields to `Stmt`. Its live diff puts `Stmt::freezes` a few lines below `at_head` (a trivial conflict) and does not touch the unfold code. It uses `selftest_cases105.inc`, so S18 should take 106 or later.
- **Pin move:** its plan's mentions of `encode.cpp` that I found (lines 54, 149, 216) concern pragma and file filters, not these functions. I searched that plan and did not read it in full.
- **S14:** Commit E split `guarded_unfold` out and calls it with a null `held` before a `return`. That caller must stay unguarded, because `read_return_unfolds` (lint, 28920) demands its exact text.

## 6. Soundness

I met nothing unsound. Commits Q and E only add rows, or a guarded exchange with no row.

- **Commit E is not under a source condition.** It stands before the `ensures` block-site rows, and a guarded site there is an internal error.
- **Kept walks:** I suggest leaving their head and step unfolds unconditional. A walk's links come from a closed list, so they are always written (inferred), and the lint's walk rules then need no change.
- **Not cured by this repair:** a variable or link assigned in the same statement that reads through it (`own_list_unfold_assigned_in_cond.c`; Audit U, U-4).
