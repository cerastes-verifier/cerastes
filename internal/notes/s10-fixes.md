# S10's fix list (the close of S10 session 1, 2027-01-01; the plan's §3.7)

**Who reads this:** S10 session 2 (the fixes; the plan's §4), all of it. Target: `16b59a7724`, attacked on macOS on arm64. Every bug file `internal/cerastes_bugs/NNNN` holds its programs, its confirmation and its cause; its "Suggested fix" and "Impact" are the fix part's.
**Two traps for Step 0** (every reproducer on the merged tree): nothing ran on x86-64 Linux, and 0007 to 0009 do not show there, by reading, which is not "fixed": parts 10 and 11 need a Mac; and 0002's label is `_strlen` on macOS and has to be `strlen` on Linux.
Classes: **F-row** (the rule text says it, the tool omits or miswrites a row), **F-rule** (the rule text is wrong or silent: the owner's question), **F-known** (a new form of a class on record: a line, no code), **F-tool** (driver, harness, bench).
Witness: W1 a run shows it; W3 the clause of the standard and the kept Viper.

## The parts, in order (read by `counsel`; the order and the cut are the owner's, question 2418)

| # | Bugs | Kind, witness | Class and rule text | Cause's site | Holder |
|---|---|---|---|---|---|
| 1 | 0018, 0017 `noreturn` spreads, or is dropped, through a shared type | unsound, W1 | F-row; 0015 item 1 takes for granted that the front end's flag is right: amend | `src/backend/encode.cpp` 12300, 48614; `noreturn_writings` 15546. EDG's own two defects (`decl_spec.c` 10859, `decls.c` 6120): a change there is a stop | edg-backend |
| 2 | 0011 the stale guard behind `\|\|` and `&&` | unsound, W1 | F-row (0028 item 13, 0039 items 3, 4) | `src/vir/lower.cpp` 27201 to 27246, 27132 | il-analyst |
| 3 | 0012 the stale place behind a branch (0011's fix does not close it) | unsound, W1 | F-row; 0045 item 6 covers loaded places only: widen it | `lower.cpp` 27190 (`add_branch`), 21061 (`needs_snapshot`) | il-analyst |
| 4 | 0005 `free` beside a callee that asks `cerastes_live`, with F-R2-06's missing record | unsound, W1 | F-row (0028 item 13) | `lower.cpp` 26733 to 26744, the gate at 26479; 26777 | il-analyst |
| 5 | 0013 a dead pointer's value in its own operand | unsound; form (1) W1, form (2) W3, C23 | form (1) **F-rule, question 2419** (0026 item 2 says to emit this); form (2) F-row (0032 item 6) | `lower.cpp` 27100, 8805; 21119 to 21138, with 26126 as the model | il-analyst |
| 6 | 0016 an effect inside a literal | unsound; the copy W1, the list W3, C23 | F-row (lists: 0063 item 12, 0043 item 6); the copy's refusal needs a record item | `encode.cpp` 60701 (`first_effect`): ten sites; its nine other callers keep today's answer, or are measured | edg-backend |
| 7 | 0001, 0002, 0003 what the front end drops or accepts with a warning | 0001, 0002 unsound, W1; 0003 wrong message | F-tool (0011 items 4, 9) | `src/driver/verify_main.cpp` 757, 761. **A second cause:** `main(void)` without a warning (`decls.c` 13512), which no rule over warnings reaches | edg-backend |
| 8 | 0014 `&(c ? &s : NULL)->y` | unsound, W1 | F-row (0043 item 5; the page promises it) | `lower.cpp` 22532, 8737 | il-analyst |
| 9 | 0015 a read above an increment | unsound, W3 | F-row; 0039 item 3's list of pairs leaves the form out: amend | `lower.cpp` 21106 (`order_rel`) | il-analyst |
| 10 | 0007, 0008 the macros on macOS | unsound, W1, macOS only | F-row (0011 item 4; its list and exemptions were measured on Linux) | `src/backend/config_macros*.{cpp,inc}`, the driver's `-D`/`-U`; EDG's `sys_predef.c` and macOS base file | edg-backend |
| 11 | 0009 the sizes of `va_list` and `max_align_t` | unsound, W1, macOS only | **F-rule, question 2417** | no gate on types; `sys_predef.c` 1980 | edg-backend |
| 12 | 0010 `p != q` in a proved contract | unsound by the letter, W1 by a contract that runs | **F-rule, question 2416** | the clauses' comparisons (0037 item 12); after `git merge s23`, which changes the same ones | il-analyst |
| 13 | 0006 status 3 at a call through a loaded pointer (two triggers) | fail closed | F-row (a case split is missing) | `lower.cpp` 24683, 24718 (not traced) | il-analyst |
| 14 | 0004 status 3 behind a loop over two owners | fail closed | F-row | the emitted row; `src/driver/report.cpp` 319 to 334 | il-analyst; edg-backend for `report.cpp` |

**The riskiest, for the one Fable audit** (the plan's §2): **part 3.** It changes what a call's record holds (its place, a count, a guard), and a row that compares the wrong cell holds in silence. Part 2 gets its Opus round first; the Fable audit then reads part 3 with part 2 in the tree.
**More than ten F-row parts: question 2418.** `plan.md` has 1 (2) sessions for the fixes; 3 (4) are more likely.

**What the evaluation says about parts 2 to 6, 8 and 9.** No wrong program was found through a missing permission row: Silicon checks those again. Among the rows that only cerastes decides (an open order, a use of a pointer's value, a null test of a formed address) A1 found one cause, R2 six more, and R2's two auditors one each. So the class is not
shown to be exhausted, and no Mythos call is left for it. **Question 2420** asks for a generator of expressions (operators, positions, effects) with an oracle that tries every order that C allows, before these parts are designed. The compilers cannot be that oracle: each one tried stores `x++` at once and evaluates a list left to right, so
0015 and 0016's list never showed in a run. Beginnings: A2's sweeps, `eval/A6/programs/int/gen.py` (its `impl` form is wrong, and its runner counts any error as a success); the formalizations lane has the semantics as its unit U14 (Cerberus; `formalizations.md` 74).

## The ledgers' totals (M4's evidence)

"Held" means that no program that was tried broke the rule, not that it is shown. "Refuted" counts ledger lines, not bugs (R2's ten are six causes and one that is no finding; one of R1's two is the page's design).

| Area | Hypotheses | Held | Refuted | Known class | Not reached | Of these run by the confirmation round |
|---|---|---|---|---|---|---|
| A1 pointers and lifetimes | 36 | 32 | 1 | 1 | 2 | |
| A2 ownership at calls | 30 | 29 | 0 | 0 | 1 | |
| A3 loops | 32 | 25 | 0 | 1 | 6 | all 6: held |
| A4 heap, aggregates, predicates, strings | 48 | 40 | 0 | 0 | 8 | 5: held |
| A5 where the joined rows meet | 28 | 25 (1 in part) | 0 | 0 | 3 | 1: held |
| A6 the rest of the application | 34 | 28 (3 in part) | 4 | 0 | 2 | 1: held |
| R1 what the front end reads otherwise | 48 | 43 | 2 | 1 | 2 | |
| R2 rows that only cerastes decides | 20 | 9 | 10 | 0 | 1 | |
| **All** | **276** | **231** | **17** | **3** | **25** | **13** |

Ledgers, programs and confirmations: `internal/pending/s10/eval/<area>/`; some of a ledger's "held" lines rested on programs that tested nothing until an auditor replaced them (A5 H08; A6 `sw10`, `go04`; A2 rows 6 and 11): each `confirm.md` says which. The corpus: 296 programs of CH2O and 59 ports (`internal/pending/s10/corpus/table.md`).
**Not attacked by anyone:** x86-64 Linux by a run; twelve of the 25 lines not reached; A6's H24 (contracts reached only through a dispatcher's type: the gate at `lower.cpp` 1040); leak, overflow and flag rows as rows that only cerastes decides; programs of more than one file but for 0018 and a few of R1's; the long tier; MemorySanitizer but by the
bench's check; macro values in C++20; the strict flags in C++20 over `.c` files; the proof of the facts that `f__wf` assumes (T5); four of the six open reports on Silicon; the C++-only forms (M5 to M7) and the C++ library row (out of scope). **And whatever comes after `16b59a7724`:** S23, that row's later sessions and these fixes.

## Without a bug file
- **Undefined by the letter, W3, no run (the corpus; `corpus/confirm.md`):** `static struct s a;` before `struct s` is complete (CH2O `j089b`, verified in C23); `static int a[2]; static int a[];` (`j089c`; doubtful, the composite type is complete); a function named `_main` (`j004c`, both modes: the class of reserved names, the handoff's §5).
  Part 7 settles them with the list of warnings (#70 and #3369 are errors in C++ mode).
- **F-known (A2, fail closed):** two implicit atoms that can each cover one result, with two `owning` parameters or one beside a `static int`: status 3
  (`internal/pending/s10/eval/A2/programs/h13i_covered_two_owning_right.c`; smallest: `A2/confirm-programs/r1_min.c`). On record at `m8.md` 874 with
  `owning int **`; missing from `m8.md`'s "The deferred list at M4's close", which says that it holds every entry: add the line there. Site:
  `lower.cpp` 15263 (`cov_of` sets `two_statics` for `static` locals only).
- **F-known (A2):** the handoff's §5 entry on a contract without a body that contradicts itself can name its program: `A2/programs/k01_bodiless_contradiction.c`.
- **Not classified yet (A2's auditor, fail closed):** `val(p) == cerastes_old(*p)` under a returned `reads(*p)` is a false `division-by-zero`
  (`A2/confirm-programs/a6d_pure.c` line 31; record 0062, l. 344).
- **F-known (A3, lint only):** the lint refuses the back edge's leak row where its guard reads a heap cell and a matrix is among the places (six right programs,
  `A3/programs/fc_*_atom_off.c`; smallest `A3/confirm-programs/r_m_only.c`). The class is `s9.md` 786 to 790; its sentence that the rule does not look at such a
  row when it stands alone is wrong for a matrix local: correct it.
- **F-known (A3, fail closed, on the page):** a block moved from an `owning` local into a plain one is `leak` (`A3/programs/m1b_move_to_plain_freed.c`; `memory.adoc` 3282).
- **Page (A5, known class):** a walk whose first use of the cursor is `&n->value` (`memory.adoc` 3771 to 3783): the remedy "write the `unfold`" does not work in a walk of an owned list; "read a
  member first" does. Missing from record 0077's "Not built" and `m8.md`.
- **Wrong message (A5's auditor):** for a function type or a function without a body, the error says "write `h->p == cerastes_old(h->p)`" although the contract ends with it: it must stand before
  `cerastes_owns(*h->p)` (`A5/confirm-programs/M/m1`, `m3`, `m4`; `m5` verifies; `lower.cpp` near 15802 and 15843; `memory.adoc` 152 to 156).
- **F-known (A5's auditor, lint only):** a `CERASTES_KEEPS` clause that is a bare `bool` getter is refused by the lint (`A5/confirm-programs/V/v02t_zero.c`, C++20; `lint_viper.py` 37161): add it to `s9.md`.
- **Page (A5):** `verifying.adoc` 2183 to 2188 says that a `.c` file "verifies, or fails, identically in either mode"; `sizeof('a') == 4` verifies as C23 and is an error
  as C++20, both rightly. Narrow the sentence (0003's `int a[] = 1;` breaks it too).
- **Wrong message (A4's auditor, minor):** a call of a `pure` function in a quantified function's body prints "only `cerastes::old` and `pure` functions can be called here"
  although the callee is `pure` (`A4/confirm-programs/cyc/c3_three.c` line 8).
- **Slow (A4's auditor):** `strncpy` from a string parameter into a local buffer and then `strlen`: about two minutes a function; two in one file pass 6 GB.
- **F-tool (build, fail closed):** `scripts/bootstrap.sh` section 6a stops on a Mac that has `/usr/local/include` ("the search list of libc++ does not end
  in the C list"; the check came with `076022acd`); record 0011 item 4 means such a host to work. Workaround of this session:
  `internal/pending/s10/s1/tools/scrape-shim` on PATH. `internal/pending/s10/s1/edg-backend-report-1.md`.
- **Page (R1, by design):** `verifying.adoc` 1728 says that code under `#ifdef __CERASTES__` "differs on purpose and is not reported"; no page says that "verified" then says nothing about the other branch (`R1/findings/F-R1-01.c`), nor that the
  name can be read without an `#ifdef` (`R1/confirm-programs/s1_paste.c`, a paste). Say both, as a known gap.
- **EDG, for `internal/edg_bugs/`:** the two front-end defects behind 0017 and 0018, after a reproduction on unmodified upstream main.
- **0014's cause, wrong messages:** a read of `(c ? &s : NULL)->y` is `permission` and not `null-dereference`; a member array there is `out-of-bounds` with an empty name (`R2/confirm-programs/a/f02/m08`, `m09`).
- **0013's cause, status 3 on wrong programs:** `R2/programs/h02_step2_read.c` and three of R2a's. The same in place of an error: 0005's table, last line but one.
- **Not classified yet (fail closed):** `corpus/findings/confirmed/r1_invariant.c` (`permission` at line 27 on a program that is right by its auditor's reading); `A5/confirm-programs/L/h1b_fold_last.c` (a walk that folds the last node alone: `leak`): on record or not?
- **Page:** `verifying.adoc` 2376, "`[[noreturn]]` on a function of your own has no such difference", is refuted by 0018.
- **F-tool (the bench):** `attack.py` prints a crash or a link error of a callee without a body as a witness, and the C++ reading of an array literal: say "no witness" there. A clang build without sanitizers beside the sanitized ones (0008 showed only there).
- **Keepers of the corpus** (§4 makes tests of at most 40): `internal/pending/s10/corpus/ports/`: 44 are `reported`, 11 of them at another line than the one marked (`internal/pending/s10/s1/corpus-report-1.md`): session 2 chooses.
