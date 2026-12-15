# edg-backend-m report 1 (Part M, driver half)

Outcome: DONE. `src/driver/silicon_output.cpp` and `src/driver/report.cpp` accept the id `predicateinstance.no.access` with the reason `insufficient.permission` on a map row that carries that id, and nothing else newly. Not built in build/cmake (as told). No verifier run used.

## The diff (full: build/m4.5f3/s4/edg-backend-m.diff) [R: git diff -- src/driver]
- `silicon_output.cpp` `kErrorKinds`, after `Loop might not terminate.`: `{R"(Accessing predicate instance might fail\.)", "predicateinstance.no.access", "termination"}`. `kReasons` is unchanged: `insufficient.permission` already matches "There might be insufficient permission to access ...".
- `report.cpp` `map_errors`: `instance = (e.viper_id == "predicateinstance.no.access")`; `reason_ok` for an unmarked row is `insufficient.permission` when `instance`, as before otherwise (`tuple.false`/`tuple.condition.false`/`termination.condition.false` for `termination.failed`, else `assertion.false`); the failure text names the expected reason for the instance case.
- `clang-format` (pinned 23.1.3, `$CERASTES_CLANG_FORMAT`) applied to the two files; `--dry-run -Werror` clean.

## Why each accepted shape is positive identification [R]
1. The message must match `^Accessing predicate instance might fail\.\s+(...)$` (the regex is `prefix + \s+([\s\S]*)` and `regex_match`), then the rest must match exactly the reason pattern for `insufficient.permission`; any other rest gives reason `unknown` -> "not a known kind", exit 3 (probe 3 below).
2. The error is explained only by a map row with the same `.vpr` line AND the same viper id `predicateinstance.no.access` (`report.cpp` `hits`). A `termination.failed` row at that line does not explain it (probe 2: "which the position map does not explain"). So it is accepted only where the encoder wrote a row with that id (il-analyst's second row on an instance-measure `decreases` line); the lint (lint-owner) restricts where such a row may stand.
3. The id passes only with the reason `insufficient.permission`; any other reason on that id (probe 3) is a failure ("not the missing permission ... on a measured instance"), exit 3. The id cannot ride the marked-row path: the map parser allows `[reason]` only on `assert.failed[insufficient.permission]`.
4. The other ids keep their rules: `assert.failed` with `insufficient.permission` is still refused (probe 4).
5. The user's error is the row's own (category/file/line/message from the map), so the category `termination` and the C position come from the encoder's row; the driver adds no text.
6. The `ErrorKind` harness category is `termination`, so `VIPER_CATEGORIES`/`DRIVER_CATEGORIES` gain nothing (record item 21). **Coordination for test-mutator:** `run_tests.py` `_VIPER_ERRORS` needs `(r"Accessing predicate instance might fail\.", "predicateinstance.no.access", "termination")` at the same place (after `Loop might not terminate.`), and the `.vpr` pin's expect line then reads category `termination`, reason `insufficient.permission`; `_VIPER_REASONS` needs nothing. If test-mutator picks another category the two tables diverge: tell me.

## Checks [R]
- `clang++-21 -std=c++20 -Wall -Wextra -Werror -I src/driver -I src/vir -I src/viper -I build/cmake/src/driver -c -o /dev/null` on both files: ok.
- g++-15 with the two commands of `build/m4.5f3/s4/gcc15/cmds.txt` (extracted to `build/m4.5f3/s4/edg-backend-m-cmds.sh`, `-o /dev/null`): ok.
- A scratch program (`build/m4.5f3/s4/edg-backend-m/t.cpp`, linked with the two sources only, no build/cmake): (1) P3's message + a row `predicateinstance.no.access` at line 162 -> one `termination` error at the row's C position; (2) same message, only a `termination.failed` row -> failure "the position map does not explain"; (3) the same id with an `Assertion ... might not hold` reason -> failure naming the expected reason; (4) `Assert might fail` + insufficient permission -> still refused.
- Not run: `scripts/check.sh`, `src/driver/selftest.cpp` (not mine, no case for the new id; I did not edit it), any `.vpr` through Silicon (needs the il-analyst's rows and the build).

## Open points for the orchestrator
- `src/driver/selftest.cpp` (driver self-test) could take a case per the probes above; it is outside my assigned files. Say if you want it.
- Nothing else deviates from the briefing.
