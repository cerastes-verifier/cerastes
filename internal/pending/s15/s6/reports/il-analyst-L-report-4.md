# il-analyst-L report 4: the two no-initializer cases in selftest_cases117.inc
Added `const_arr_noinit` (verifies) and `const_arr_noinit_store` (`permission` at the store); lower.cpp unchanged.
Build rc 0 (no warning); self-test 6216 lowering and 2012 rejection cases, 0 problems; against the base no difference outside `const_arr_*`.
`run_tests.py` on the two `.vpr`: 2 passed; lint of both: clean; clang-format: clean.
The two C sources through the live tool (c23): the first verified, the second `permission` at line 17, as their `expect:` lines; their freeze rows match the cases'.
