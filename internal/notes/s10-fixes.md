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
| 0009 sizes of `va_list`, `max_align_t` on macOS | unsound (macOS on arm64) | F-rule? (no record speaks of types of the compilers' headers) | `sys_predef.c` 1980; no gate | edg-backend |

## Without a bug file
- **F-rule, question 2416 (A1's auditor; `A1/confirm-programs/p2/id_requires.c`):** `p != q` in a `requires` means "not the same object and place" in the
  model (record 0037 item 12; `annotations.adoc` 218 to 233). With `&s.x + 1` and `&s.y` the program verifies and the contract that runs stops (`pre`, 4
  of 4 builds): the two pointers are equal in the machine. No wrong behaviour of code was shown: a body's own comparison is checked.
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
- **F-known or new, not classified yet (A5, fail closed):** a walk whose first use of the cursor is `&n->value` as an argument is `null-dereference` and `permission`
  (`A5/programs/a1_k1_back_value.c`, `a2_k1_back_fnptr.c`); after a read of `n->value` the same call verifies.
- **Page (A5):** `verifying.adoc` 2183 to 2188 says that a `.c` file "verifies, or fails, identically in either mode"; `sizeof('a') == 4` verifies as C23 and is an error
  as C++20, both rightly. Narrow the sentence (0003's `int a[] = 1;` breaks it too).
- **Wrong message (A4's auditor, minor):** a call of a `pure` function in a quantified function's body prints "only `cerastes::old` and `pure` functions can be called here"
  although the callee is `pure` (`A4/confirm-programs/cyc/c3_three.c` line 8).
- **Slow (A4's auditor):** `strncpy` from a string parameter into a local buffer and then `strlen`: about two minutes a function; two in one file pass 6 GB.
- **F-tool (build, fail closed):** `scripts/bootstrap.sh` section 6a stops on a Mac that has `/usr/local/include` ("the search list of libc++ does not end
  in the C list"; the check came with `076022acd`); record 0011 item 4 means such a host to work. Workaround of this session:
  `internal/pending/s10/s1/tools/scrape-shim` on PATH. `internal/pending/s10/s1/edg-backend-report-1.md`.
- **Keepers of the corpus** (§4 makes tests of at most 40): `internal/pending/s10/corpus/ports/`, the 44 that are `reported` by the right error.
