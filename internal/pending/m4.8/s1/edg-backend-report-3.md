# edg-backend-3: Part N, the driver (M4.8 session 1)

**Verdict: done; T-0 on `n1` gives record 0088 item 2e's statuses in both modes.** The Part P proof with `p1` (briefing item 7) is not started: it waits for your word.
No counsel call.

## Changed (mine only; nothing staged or committed)
- `src/driver/report.h`, `report.cpp`: `InternalNote`, `MappedVerdict::notes`, `render_note`, the owner of a row read from the `.vpr` text
  (`declaration_heads`, `c_function_of`); `map_errors` takes the text as a 4th argument (empty = no row is ever explained).
- `src/driver/pipeline.cpp`: passes the text only when no hook is active; prints the notes behind the errors, on standard output.
- `src/driver/selftest.cpp`: `test_internal_note` (all cases of briefing items 3 and 6; two runs through `run_pipeline` with Silicon, without and with a hook).
- `internal/encoding.md` section 5: one paragraph, "Who owns a row". `pipeline.cpp`'s lines near 28 were not touched.

## The rule as built
Explained = category `internal`, the row's owner non-empty, and a user error of the same run whose own row has that owner. Notes only when there is no other
failure and every internal row is explained; else the output is as today (same failure set, status 3). Three points to know:
- **No condition on Silicon's reason for an internal row** (2a has none): E12's row fails with "insufficient permission", so a condition would have lost it.
- An internal row picked from a marked pair (two rows on one line) is never explained (2b).
- Under the `library_fixture` hook the rule is on: `verify_main.cpp` passes the pipeline no hook for it (it is not one that forces status 3).

## The note for the harness's self-test (record 2c)
`cerastes --selftest` prints it on standard output, before `selftest: N checks passed`, rendered by `render_note`:
`t.c:3: note: an internal check of cerastes failed as well: internal check: Silicon's own check of the postcondition of `f` (mend the errors of this function first; a note that stays without them is a bug in cerastes)`
Notes are sorted by (file bytes, line, message), each once. `harness-n.md` predates the record (header form lacks `<message>`).

## Ran
- Build (live tree, under the lock): ok. `cerastes --selftest` (memrun): `selftest: 2319 checks passed`, exit 0. `scripts/format.sh --check`: no driver file
  listed (it lists other files of the worktree that are not mine: `src/viper/emit.cpp`, `selftest_cases125.inc`, `src/vir/lower.cpp`; il-analyst-P-2 should format).
- `n1`: refs/tmp/m4.8-s1-n1-src = 0a5114edcc (HEAD + src/driver + encoding.md only, temporary index); `S/tools/mkwt.sh n1-wt <it> n1` -> `S/frozen/n1/`
  (worktree `S/n1-wt` to be removed at cleanup).
- Lane: the four driver files copied into the clone, built, frozen as `/work/cerastes/frozen/n1/cerastes`; sources restored by `git checkout`, the clone's
  `build/cerastes` rebuilt (same sha256 as `frozen/base`). Run `runs/t0n1` (21 programs x c23, c++20 = 42 runs, `LANE-DONE`), compared by script with the base's
  `runs/t0`, `runs/e11`, `runs/e12`:

| programs (both modes) | base | n1 |
|---|---|---|
| E10, E11 (e11_empty, other, ret, swap, usep), E12, E13 a-d, E14 second form (e14c), E23 x2, E24 | 3 | 1, one note each |
| E14 first form (e14b), E8 body, E8 call | 3 | 3, stdout/stderr/status byte for byte |
| e11.c, e11_useq (no internal row) / e12_tied | 1 / 0 | unchanged, byte for byte |

  In all 30 runs with a note: stdout without the note = the base's stdout, stderr empty, and the notes = the set of (file, line, message) of the base's failure lines.

## Not run
No test under `tests/`, no script self-test (`DRIVER_SELFTEST_MIN` in test_run_tests.py may go up to 2319: test-mutator's), no check.sh, no mutation of the
driver's code to show the self-test catches it (the live build is shared).
