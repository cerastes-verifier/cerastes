# harness-owner-b report 2 (the rejection count; Audit K's S1 to S4), 2026-12-24 about 03:10Z

**Outcome.** Both done. Five patches in `build/m4.7/s6/`, all against `refs/tmp/m4.7-s6-k3`; each applies in the order below
on a fresh archive of that ref [R]. **I did not edit W** (all work in a scratch copy of the snapshot, since removed).

| patch | files | what |
|---|---|---|
| `part-k1b.patch` | `run_selftests.py`, `test_run_selftests.py` | S1 to S4 (belongs to K1) |
| `part-k4.patch` | `check.sh`, `test_run_tests.py`, `test_check_parts.py`, `tests/README.md` | `VIR_REJECTIONS_MIN=1571`, its pins |
| `vcounts-1.patch` | `check.sh` | 5182 -> 5173, 1571 -> 1581 |
| `vcounts-2.patch` | `check.sh` | 5174, 1583 |
| `vcounts-3.patch` | `check.sh` | Part T: 5176, 1586 |

**On HEAD** [I]: `VIR_CASES_MIN` is already 5174 in W, so after `part-k4.patch` the number to set is `VIR_REJECTIONS_MIN=1583`.

## The rejection count [R]
- `check.sh`: `vir_rejections` is read from the whole line (cases, path, rejections, `0 problems`); another form gives no
  number and is red. Checked right after the case count, unconditionally, so in every part. `st.log`'s line parses to
  5182 and 1571. The number must be `[1-9][0-9]*`: with a leading zero bash's `(( 09999 < 1571 ))` errors and the `if` is
  false, i.e. it would PASS. (The case count's sed still takes `[0-9]+`; the tool prints `%zu`, so unreachable; unchanged.)
- `check_sh_problems`: `VIR_REJECTIONS_FLOOR = 1571`; the reading, the floor, the check with its exit block, and their place.
  22 mutations (floor lowered/zero/removed/commented/not a number/late; reading removed/commented/loosened twice/replaced;
  check removed/commented/turned round/inverted test/warns only/exit 0/no stderr/late/early/before the case count/under `if`).
- Three old case-count mutations replaced text the new block has too; each now aims at the case-count block alone.
- `test_check_parts.py`: the sandbox runs `check.sh` in the whole check and all five parts with the stub at both floors
  (green) and with 9 bad lines (red, no VIR case run). Weakening the real `check.sh` (block removed, under `if`, skipped in
  `long`, one short accepted, exact floor refused, any line read, leading zero accepted, case floor gone) makes it red.
- Green: `WiringCheckTests`, `LongTierWiringTests`, `CiGuardTests` (45), `test_check_parts.py` (51; 104 to 129 s under
  load 50, about 30 s of it the new test).

## Audit K S1 to S4 [R]
- S1: `ProcessTests` runs a copy of the script as a process over a fake suite for every name of its table: exit 0 green,
  exit 1 for a red pooled and a red ALONE class, pooled and `--serial`; and a `red(... alone=)` case.
- S2: the E2E test has a pooled and an ALONE class.
- S3: an exchanged id at the unit (`TallyTests`) and at the suite; a name that two classes match, split and ALONE.
- S4: `load_suite` refuses a module whose `__file__` is not `<dir>/<suite>.py`; test with a package. All 13 real suites of W
  still list under it (`--child-list`).
- `test_run_selftests.py`: 46 tests (was 40), OK.
- **The auditor's eight survivors, each now killed** (his `probes/mutrunner.py` against the patched tree, 22 of 22 killed):
  1. ids compared by count only, unit; 2. ids compared by count only, suite; 3. exit status of `__main__` dropped;
  4. `main` drops `run`'s status; 5. `main` drops the serial status; 6. two classes of one name accepted;
  7. ALONE units' problems dropped; 8. the E2E requirement lost for ALONE units. Also killed: S4's check removed.

## Not taken (not asked)
S5 (a `PoolTests` case in the lint's self-test: the lint-owner's file), S6 (record 0016's `fork` sentence), N1 to N6.
