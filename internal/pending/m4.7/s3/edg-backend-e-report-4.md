# edg-backend-e report 4 (M4.7 s3): Part B's snapshot on the box: STOP, two existing rejection messages changed [R]

**STOP (the recipe's "every existing file identical").** The raw outputs of two existing C23 rejection tests differ from
the baseline. Tag, line, exit status and verdict are the same, so their `expect:` lines pass and `rejections.py` does not
list them; only the message text changed (`rejtexts.py`):
- `tests/memory/negative/fnptr_reject_conditional_arms.c` [c23], line 14
- `tests/memory/negative/fnptr_reject_enum_result_value.c` [c23], line 14

      old: a value that is no pointer to `int (void)` where one is expected (function types are not converted into one another: M8, record 0076) is not supported ...
      new: a pointer to `enum sign (void)` where a pointer to `int (void)` is expected (a conversion between function types is not supported: M8, record 0076) is not supported ...

The new wording is `src/backend/encode.cpp:26596` at b2; both match the baseline at 63c1c6ef/5aead166. That it is Part B's
intended new message is [I]; I changed nothing. Everything else is as expected.

## Run
Lane `~/cerastes-m4.7/base`, container `m4.7-s3-edg`, 24 jobs. Steps 1 and 2 at b2 a4d7a4aa (16:59Z to 17:15Z), step 3
again at b3 6bcaf141 (17:15Z to 17:43Z). b2 and b3 have identical `src` trees and an identical `scripts/lint_viper.py`
(same blob ids). Pin 0fb5ec0f, `edg_tree.py check`: `EDG tree: fork third_party/edg @ 0fb5ec0f (gitlink, clean)`.
Logs `$S/b2/box/`, `$S/b2/box-b3/`; drivers `$S/b2/step-b2.sh`, `step-b3.sh`, `compare-b2.py`.

1. **Against `build/m47s3/base-*`**
   - `vprdiff.py`: 13500 entries (13376 in both): 13376 identical, 0 differences. Bytes: 0 gone, only `MANIFEST` differs,
     new 124 `.vpr` + 124 `.map`: 102 of Part B's new tests and 22 of 736's, none of any other test.
   - `rejections.py --base`: 4976 runs, 7175 lines. Removed: 1 (F3, `negative/requires_on_typedef.cpp` c++20,
     `wrong_entity_for_attribute` 8). Added runs: all from new files (736's and Part B's). No "changed".
   - `rejtexts.py`: 1 gone (F3), 69 new (all from new files), **2 differ (above)**.
2. **The 84 new files** (`git diff --diff-filter=A 5aead166 b2`; all match your patterns), `run_tests.py -v -j 12`:
   **236 passed, 0 failed, 0 skipped**, native-ok clang 40, GCC 40. 150 verify runs (102 Silicon, 48 rejections).
   The ten slowest (s):
   - 185.4 `fnptr_ct_static_not_handed.c` c++20
   - 177.0 `fnptr_ct_static_not_handed.c` c23
   - 9.1 `negative/fnptr_ct_forall_caller_gives_less.c` c23
   - 8.9 `negative/fnptr_ct_forall_impl_needs_positive.c` c23
   - 8.9 `negative/fnptr_ct_forall_caller_gives_less.c` c++20
   - 8.6 `negative/fnptr_ct_forall_needs_more.c` c23
   - 8.6 `fnptr_ct_forall.c` c23
   - 8.4 `negative/fnptr_ct_forall_impl_needs_positive.c` c++20
   - 8.2 `fnptr_ct_forall.c` c++20
   - 8.1 `negative/fnptr_ct_static_handed_stale.c` c++20

   **Look at the first:** about 20 times the next one, and 62% of the 300 s default limit, at a moment when the box's load
   average was under 20. Under a full check's load it could time out.
3. **At b3:** self-test `4869 lowering cases ..., 1493 rejection cases checked, 0 problems`. `lint_viper.py`: self-test
   output `4869 files clean`; the new tests' Viper `102 files clean`. No refusal. (The same at b2.)
   Extra, not asked:
   - `lint_viper.py` over the whole regeneration (`b2-vpr`): `13500 files clean`.
   - `test_lint_mutate.py`: 112 tests, OK.
   - `test_lint_viper.py`: **not completed**: cut by my 900 s limit (rc 124) after 1639 tests passed, no failure shown.
Not run: the self-test's cases through Silicon; the 604 golden and front-end files; the walker listing.

## State
Lane left at 6bcaf141 (b3), built, `git status` clean; baseline kept. Container stopped, not removed; no process of mine
left. **The box is shared with M4.6 now:** container `m4.6-s11-check` (up about an hour at 17:49Z) is running a full check
with `CERASTES_LONG=1` there; my runs overlapped it. Say whether further box runs should wait or use fewer jobs.
