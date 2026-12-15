# edg-backend-m report 2 (driver self-test cases for Part M)

Outcome: DONE. `src/driver/selftest.cpp` gains `test_instance_measure_row` (called after `test_marked_rows`), 15 checks [R]. Report 1's driver change is unchanged. Full diff of src/driver: build/m4.5f3/s4/edg-backend-m.diff.

Cases (Silicon text of P3: "Accessing predicate instance might fail. There might be insufficient permission to access PL_tree__0(p_t__0) (program.vpr@162.13--162.31)"):
- classify: id `predicateinstance.no.access`, reason `insufficient.permission`, category `termination`, file/line 162; the same id with an "Assertion ... might not hold" rest classifies as `assertion.false`; the prefix with no reason leaves the reason `unknown`.
- map with a `termination.failed` row and a `predicateinstance.no.access` row at line 162: the error maps to one error `t.c:29: error: termination: <the row's text>`, no failures.
- map with only the `termination.failed` row: the error is a tool failure (exit 3 path), no user error.
- the instance id with reason `assertion.false`, `tuple.false`, `qp.not.injective`, `division.by.zero` on the two-row map: each a tool failure.
- `insufficient.permission` on a `termination.failed` error: a tool failure.

Checks [R]: formatted with `$CERASTES_CLANG_FORMAT` (`--dry-run -Werror` clean); `selftest.cpp` compiles with the CMake EDG flags under clang++-21 and g++-15 (`-Wall -Wextra -Werror`, `-o /dev/null`; commands in `build/m4.5f3/s4/edg-backend-m-cmds2.sh`). The new function was extracted into a scratch program with a stub `Checks` (`build/m4.5f3/s4/edg-backend-m/t2.cpp`) linked with report.cpp and silicon_output.cpp: "15 checks, 0 failed". Not run: `cerastes --selftest` itself (needs the build, and its pipeline tests start Silicon).
