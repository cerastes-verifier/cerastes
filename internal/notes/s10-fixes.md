# S10's fix list (draft; written while the evaluation runs, closed by the plan's §3.7)

Target `16b59a7724`. One row a bug file; classes: F-row (the rule text says it, the tool omits a row), F-rule (the rule text is wrong or silent: an
owner question), F-known (a new form of a class on record: a line, no code), F-tool (driver, harness, bench).

| Bug | Kind | Class | Cause's site | Holder |
|---|---|---|---|---|
| 0001 qualified function type; 0002 late asm label; 0003 invalid text | unsound (0001, 0002), wrong message (0003) | F-tool | `src/driver/verify_main.cpp` 757, 761: the list of front-end warnings that are errors | edg-backend |
| 0004 status 3 behind a loop over two owners | fail closed | F-row | `src/driver/report.cpp` 319 to 334 beside the emitted row in `lower.cpp` | il-analyst, il-analyst-2 |

## Without a bug file
- **F-known (A2, fail closed):** two implicit atoms that can each cover one result, with two `owning` parameters or one beside a `static int`: status 3
  (`internal/pending/s10/eval/A2/programs/h13i_covered_two_owning_right.c`; smallest: `A2/confirm-programs/r1_min.c`). On record at `m8.md` 874 with
  `owning int **`; missing from `m8.md`'s "The deferred list at M4's close", which says that it holds every entry: add the line there. Site:
  `lower.cpp` 15263 (`cov_of` sets `two_statics` for `static` locals only).
- **F-known (A2):** the handoff's §5 entry on a contract without a body that contradicts itself can name its program: `A2/programs/k01_bodiless_contradiction.c`.
- **Not classified yet (A2's auditor, fail closed):** `val(p) == cerastes_old(*p)` under a returned `reads(*p)` is a false `division-by-zero`
  (`A2/confirm-programs/a6d_pure.c` line 31; record 0062, l. 344).
- **F-tool (build, fail closed):** `scripts/bootstrap.sh` section 6a stops on a Mac that has `/usr/local/include` ("the search list of libc++ does not end
  in the C list"; the check came with `076022acd`); record 0011 item 4 means such a host to work. Workaround of this session:
  `internal/pending/s10/s1/tools/scrape-shim` on PATH. `internal/pending/s10/s1/edg-backend-report-1.md`.
- **Keepers of the corpus** (§4 makes tests of at most 40): `internal/pending/s10/corpus/ports/`, the 44 that are `reported` by the right error.
