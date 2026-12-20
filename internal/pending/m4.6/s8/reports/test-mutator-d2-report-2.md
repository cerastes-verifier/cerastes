# test-mutator-d2 report 2: same_array removed; both files now ~20 s per mode alone

Outcome [R]: `same_array` (the `strcmp(x, x)` of a local array) is gone from `doc/modules/ROOT/examples/tutorial/strings_library.c` and `verifying/string_h.c`; `strcmp` stays only through parameters. Each file alone, `-j 1`, frozen/a: both pass in both modes, far under 60 s, so **no split**.

## Edits [R]
- strings_library.c: `same_array` deleted; `cmp_strings(const char *a, const char *b)` (already there) is its only strcmp. Header line 4 now says "strcmp through parameters"; derived-from line is now `string_strlen_after_strcpy.c, string_memcpy_port.c and string_strcmp_string.c` (dropped string_strcmp_same.c). Tag `source` kept.
- string_h.c: `same_array` replaced by the same `cmp_strings` (copied from string_strcmp_string.c's shape, as in strings_library.c), so the file still has a call of each of the six. Derived-from line now lists string_strcmp_string.c instead of string_strcmp_same.c. Tag `source` kept. (Page text that mentions `same_array` or `r == 0` for strcmp of one array would need adjusting; I did not read the pages.)

## Times, run alone [R] (runner granted 03:19:37Z, 1 job; nothing else of mine in parallel)
Direct `frozen/a/cerastes verify --std=<mode>` (`test-mutator-d/msg/times_alone.txt`):
| file | c23 | c++20 |
|---|---|---|
| tutorial/strings_library.c | 17.6 s | 21.0 s |
| verifying/string_h.c | 19.9 s | 18.4 s |
(before: 155.7 / 71.7 s and 55.1 / 73.8 s, under 4-way load, with same_array.)
Through the harness, `run_tests.py -j 1 <file>` through the wrapper: strings_library.c 10 passed, 0 failed, wall 38.0 s (both modes plus native-ok clang/GCC, 4 runs); string_h.c 10 passed, 0 failed, wall 32.9 s.

## check_doc_examples [R]
`OK: 30 pages, 578 source blocks, 579 example includes, 524 examples, 0 problems` (the orphans and markup problems of report 1 are fixed by the orchestrator).

## Process state
Nothing of mine running (checked `ps`). The runner is handed back.
