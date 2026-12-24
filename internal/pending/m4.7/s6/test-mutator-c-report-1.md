# test-mutator-c report 1: Step 1, the tests of question 823

**Outcome.** 20 drafts in `build/m4.7/s6/test-mutator/S823/tests/` (`DELETE.txt` is empty). On the 823 build all of them give their header's outcome: 40 runs (20 files, 2 modes each), 0 differences. Nothing is installed in `W/tests`. No finding against the rule.

**Binary.** `$S/test-mutator-c/bin/cerastes`, a copy of `$S/s3-dev/build/cerastes` (sha256 28bfb646...; `part-s823.patch` mtime 21:47:57 local, unchanged at the end of my runs). [R] `il-analyst-c-report-1.md` was NOT on disk when I ran; if the patch changes, rerun `bash $S/test-mutator-c/run.sh <binary> $S/test-mutator/S823/tests <logdir>`, then `python3 $S/test-mutator-c/table.py $S/test-mutator/S823/tests <logdir>`.

## Files (under `tests/memory/`; generator `test-mutator/tools/gen_823.py <W> <S823/tests>`)

Accepted (`verified`, `native-ok`), each with a twin in `negative/` that fails `check` at its line:

| positive | twin | what the local is |
|---|---|---|
| `static_local_ext_same_type_struct.c` | `..._struct_value.c` | structure, one scalar member (replaces the two held files of `$S/hold/`, same names: do not install those) |
| `static_local_ext_same_type_struct_nested.c` | `..._struct_nested_value.c` | the one leaf a level down |
| `static_local_ext_same_type_pointer.c` | `..._pointer_value.c` | `static int* s` |
| `static_local_ext_same_type_bool.c` | `..._bool_value.c` | `static bool s` |

Rejected (`cerastes-unsupported_declaration` at the `static` line):

| file (`negative/`) | form | pre-823 build `frozen/s2` | native (gcc and clang-21, -O0 and -O2) |
|---|---|---|---|
| `static_local_ext_same_type_later_member.c` | audit `h1b` | verified | 5, the check says 3 |
| `..._later_member_live.c` | `cerastes_live` | verified | `a != b` is false |
| `..._later_member_place.c` | `owns(r->in)` | verified | 5 |
| `..._later_member_nested.c` | one member, two leaves | verified | 5 |
| `..._array_member.c` | `struct row { int a[2]; }` | verified | 5 |
| `fnptr_ext_same_type_later_member.c` | through a function type | verified | 5 |
| `static_local_ext_reject_load_pointer.c` | (c) as briefed | rejected already | not run |
| `static_local_ext_reject_load_listed_type.c` | (c), added | rejected already | `next == NULL` is false |

(d) `static_local_ext_reject_{loaded,enum_loaded,member_load,tagless_loaded}.c`: the `Pins:` line only (diff against `W`: one line out, one in, each). Each new line names the first output of the message, read on the 823 build.

## Runs [R]
- 823 build: 40 runs, 0 differences; every run through `memrun`, 4 at a time (logs `$S/test-mutator-c/s823/`).
- `frozen/s2`: the six new same-type pins pass the encoder (no-Silicon hook) and are `verified` with Silicon (c23). So each fails for the one-address rule alone: s2 to the 823 build differs by that rule and the message words.
- Native: the other translation units are in `$S/test-mutator-c/native/gen.py`.
- `overlay_check.sh S823`: 12941 of 12941 headers ok, 0 orphan goldens; the overlay is deleted.

## Survivors and redundancy
- **(c) as briefed does not isolate the load** [R `vir.cpp` 4112, 3901]: in `int **get` with `owns(*r) && owns(**r)` the `**r` is an `int`, so the type refuses it too. `..._load_listed_type.c` (`static struct node { struct node *next; }`, `owns(*r->next)`) is refused by the load alone.
- `!k.via.empty()` in `output_listed` is redundant: `implicit_cover` answers `None` for a place behind a load (vir.cpp:3901). No program can kill its removal; the load pin kills removal of both [I, no mutant built].
- In `has_one_address`, `!leaves.front().array` is redundant beside `is_scalar(leaves.front().type)`: an array leaf's `type` is the array type (vir.h:278) [R]. No program can kill it alone.
- Dropping `Ptr` or `Bool` from `is_scalar` is killed by the pointer and bool positives [I, no mutant built]. Dropping `has_one_address` altogether is killed by the six pins [R, the s2 runs].

## Deviation
- Predictions were written before the first run and all held. One program was changed after it: the place variant's `struct box` was `{ long k; struct point in; }`, whose other file would have to return a pointer before `s`; it is now `{ struct point in; int k; }` (same line, same outcome; rerun on both builds).

## State
No process of mine is running. Files changed: only under `build/m4.7/s6/`.
