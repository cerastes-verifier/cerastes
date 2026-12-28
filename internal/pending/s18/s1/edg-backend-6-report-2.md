# edg-backend-6, report 2: rule (D) widened to every declaration (h2g), 2026-12-27

S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1`. [R] = read or run this session; [I] = inferred. Counsel calls: none.

## Outcome

Built and frozen: `S/frozen/h2g`. Patch: `S/edg-backend-6/h2-final.patch`, all of Part H2 against `61148e34f8`; [R] `git apply --check` passes. **No flip** in the whole tree.

## Built

- `same_declarations` (functions in C, variables in C and C++): runs for every function or variable that a user header declares, with or without a declaration of the primary file. Compared: the user headers' declarations, the primary file's, the composite. A protected file's is not.
- Order, which fixes where the report stands: (1) two declarations of two header files that disagree, at the primary file's `#include` that brings in the later one, naming both headers, lines and types; (2) each primary declaration against every header declaration, at its own line; (3) one header file that declares it twice with two types, where (2) found nothing, at the `#include`; (4) the composite. So the two `own_text_redeclared_two_declarations*` tests keep line 9 [R].
- The `#include` line is the front end's: the directive's last line (`include_of`). It differs from the `#` line only for a directive split over lines.

## Checks [R]

- `c.c`/`d.c` of point 1 (both include orders) refused; one header included twice, the same prototype in two headers, typedef spellings across headers accepted; a user header redeclaring `abs`, `strlen`, `exit`, `abort`, `malloc`, `free`, `memcpy`, `atoi` accepted (`probe/hh2/`).
- Whole tree, no-prover hook (13248 files, 24810 runs, binary before the order change): verified and `error` all reach Silicon (vlibc fixtures rerun from `h2-wt`: 57 runs, as h2f); the rejected tests without a baseline text against h2f: 1 differs, `own_text_redeclared_headers_disagree.c`, the new rule's. With the final binary: every test with a quoted include again (1002 runs: only the two `two_declarations*` back at line 9), the 342 rejected runs without a baseline against their `expect:` lines (no `own_text` test differs; the 23 others are numeric front-end tags and macOS tests), 900 audit probes unchanged from h2f.
- drafts 166 of 166; `--selftest` 1460; `format.sh --check` clean; build without warnings.
- **Not run:** Silicon, regeneration, `run_tests.py`, `check.sh`, lint, mutants.

## Note

[I] The composite check now also speaks where the primary file declares nothing: a user header that redeclares a library function whose system declaration uses another, compatible type (glibc's `getrlimit` with `_GNU_SOURCE` takes an enumeration in C) would be refused at the `#include`. Fail-closed; not probed.

No process of mine is left.
