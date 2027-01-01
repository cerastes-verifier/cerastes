# S10's fix list (draft; written while the evaluation runs, closed by the plan's §3.7)

Target `16b59a7724`. One row a bug file; classes: F-row (the rule text says it, the tool omits a row), F-rule (the rule text is wrong or silent: an
owner question), F-known (a new form of a class on record: a line, no code), F-tool (driver, harness, bench).

| Bug | Kind | Class | Cause's site | Holder |
|---|---|---|---|---|
| 0001 qualified function type; 0002 late asm label; 0003 invalid text | unsound (0001, 0002), wrong message (0003) | F-tool | `src/driver/verify_main.cpp` 757, 761: the list of front-end warnings that are errors | edg-backend |
| 0004 status 3 behind a loop over two owners | fail closed | F-row | `src/driver/report.cpp` 319 to 334 beside the emitted row in `lower.cpp` | il-analyst, il-analyst-2 |
| 0005 `free` beside a callee that asks `cerastes_live` of a pointer that is no argument | unsound | F-row (0028 item 13 says it) | `src/vir/lower.cpp` 26733 to 26744, the gate at 26479 | il-analyst |
| 0006 status 3 at a call through a pointer to one of two cells | fail closed | F-row (a case split is missing) | `call_atoms`, `src/vir/lower.cpp` 24683, 24718 (not traced) | il-analyst |
| 0007 predefined macros on macOS; 0008 the macro gate on macOS | unsound (macOS) | F-row (0011 item 4 says it; its list and exemptions were measured on Linux only) | `third_party/edg/src/sys_predef.c` 467 and EDG's macOS base file, or the driver's `-D`/`-U`; `src/backend/config_macros*.{cpp,inc}` | edg-backend |
| 0009 sizes of `va_list`, `max_align_t` on macOS | unsound (macOS on arm64) | F-rule, question 2417 | `sys_predef.c` 1980; no gate | edg-backend |
| 0010 `p != q` in a proved contract | unsound by the letter | F-rule, question 2416 | the clauses' comparisons (0037 item 12); after `git merge s23` | il-analyst |
| 0011 stale guard behind `\|\|`, `&&` | unsound | F-row | `src/vir/lower.cpp` 27201 to 27246, 27132 | il-analyst |
| 0012 the place of a call read after the call | unsound | F-row | `lower.cpp` 27190 (`add_branch`), 21061 (`needs_snapshot`) | il-analyst |
| 0013 a dead pointer's value in its own operand | unsound | F-row | `lower.cpp` 27100, 8805; 21119 to 21138; 26126 as the model | il-analyst |
| 0014 `&(c ? &s : NULL)->y` | unsound | F-row (the page promises it) | `lower.cpp` 22532, 8737 | il-analyst |
| 0015 a read above an increment | unsound | F-row | `lower.cpp` 21106 (`order_rel`) | il-analyst |
| 0016 an effect inside a literal | unsound | F-row | `src/backend/encode.cpp` 60701 (`first_effect`) and its ten callers | edg-backend |
| 0017 `_Noreturn` through a typedef is dropped; 0018 `noreturn` spreads through a shared type | unsound | F-row (0015 says it) | `src/backend/encode.cpp` 12300, 48614, 15546; EDG `decl_spec.c` 10859, `decls.c` 6120 (an EDG change is a stop) | edg-backend |

## Without a bug file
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
- **Keepers of the corpus** (§4 makes tests of at most 40): `internal/pending/s10/corpus/ports/`, the 44 that are `reported` by the right error.
