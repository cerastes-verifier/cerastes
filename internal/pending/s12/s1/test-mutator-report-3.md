# test-mutator report 3 (S12 session 1)
- Two new twins (both of `loop_return_frame_block_param.c`; no new positive): `tests/memory/negative/loop_return_frame_freed_in_loop.c` (permission@25) and `loop_return_frame_handed_over.c` (permission@23).
- [R] c23 and c++20, on `frozen/base` and `frozen/new1`: each reports exactly that one error, the postcondition row at the `return` ("returns without owning the whole allocation `q` points to"). On the base it is the true line too, so these pin no change of verdict.
- [R] One cause each: with only the cause removed (`return` only while `freed == 0`; `take` gives the block back) both verify, both modes, both binaries (`test-mutator/ctl/`). In both the loop carries the block: they test that the landing does not get back what the loop freed or handed over.
- [R] `run_tests.py --check-headers`: 11357 of 11357 ok. Run by the driver directly, not through `run_tests.py`.
- [R] `test_run_tests.py`, run to completion: `Ran 1462 tests in 878.456s`, `OK (skipped=2)`, exit 0 (tree with the flips and the 31 files; before these two twins; log `test-mutator/test_run_tests.log`).
- No processes of mine left. Waiting for Commit 1 and its mutation lane.
