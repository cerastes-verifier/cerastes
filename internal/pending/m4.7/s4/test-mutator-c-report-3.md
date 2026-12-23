# test-mutator-c report 3 (M4.7 s4): strings in a contract type's contract

**Outcome.** str/: 53 files, **all pass** [R: `test-mutator-c/str-run1.log` 160 passed, 2 failed (one file, my error); `str-run2.log` that file fixed, 2 passed], C23 and C++20, native-ok on the positives, 2 workers through `memrun`, on `sidestr/build/cerastes` sha256 `b666c73c2517c384` (still the side's binary).
Nothing verified that should not. Nothing written in the tree; no lint or mutation run.

## Files (land by copying each tree over `$W`)
- `$S/part-d-tests/str/tests/memory/`: 12 positives; `negative/`: 40 (32 `error`, 8 `rejected`). No name collides with a file in `$W/tests/memory`.
- `$S/part-d-tests/str/doc/modules/ROOT/examples/annotations/function_type_strings.c`: the page example.
- Generator: `test-mutator-c/gen_str.py` (produces all 53).

## Against edg-backend-d's programs
Taken over: an implementer holding a literal; pointer local, the same array twice, written after the call; counted block, walking pointer, range parameter; freed buffer (`permission`); implementers that consume or cut an owned string; null member callback; `check(false)` vacuity (caller, implementer, global); a static initializer. Not taken: their `x + 1` past-the-end twin (mine passes `i == strlen + 1`, the same row), `vacuity_length`, and `misc/reject_with_call.c` (exit status of a refused unit that also calls: no header says it). Land one set: theirs stay out.

## The advisor's additions [R]
- Member and global callbacks: verified; member with no terminator, null member, global with no terminator, vacuity after a global call each fail at their line.
- Static initializer: a satisfying implementer verifies; one returning 2 is `function-type:postcondition` at the initializer.
- Parameter names swapped (`b`, `a`): judged by position. The implementer whose `a` is second verifies; the one that a by-name pairing would accept is `function-type:postcondition`; an implementer needing a string on the second parameter named `a`, where the type gives one on the first only, is refused.
- Every argument shape at a call through the type verifies: literal, `&"abcd"[1]`, `"abcd" + 1`, own parameter, `p + i`, `&p[i]`, local buffer, walking pointer, `const` array, `calloc`ed counted block, range parameter. One two-string call per function everywhere.

## Predictions
One wrong: `second_length_caller` also failed `top` (my twin changed `ask`'s claim and left its caller's). The two I marked unsure (`function-type:permission` for two cells; `out-of-bounds` after overwriting the terminator) were right.

## Flip
`tests/memory/negative/fnptr_ct_reject_string.c` is now accepted. **Proposal: delete it.** What is left of the refusal is pinned by `fnptr_str_reject_guarded_atom.c` (an atom a type may not have) and `fnptr_str_reject_plain_type.c`. It is a `rejected` twin of `fnptr_ct_permissions.c`, so that positive loses no `error` twin [I, from the twin rule].
`fnptr_reject_designator_string.c` keeps verdict, line and tag; its message is new (edg-backend-d).

## Worth knowing
- **The page example is not the briefing's "find a name in two strings":** two calls with two strings in one function is past the known limit, so it is `is_name(cmp, name, candidate)` with one call (13 s, C23).
- `f((const char *)"abcd" + 1)` is refused ("a string literal as a value at this place"), at a direct call too [R: `probe/direct.c`]: older than this commit, not a finding against it.
- `"abcd" + 1` cannot be in a `native-ok` file (clang `-Wstring-plus-int`, and the harness forbids the pragma): it stands in the twin `fnptr_str_arg_literal_offset.c` alone, with a correct function beside the wrong one.

## Cost
Whole set at 2 workers: 12 min 19 s (04:32:53 to 04:45:12Z, other agents' runs on the machine). Of five files timed one at a time (C23): `compare_roots` 18.8 s, `compare` 15.3 s, `member` 13.8 s, the example 13.2 s, `arg_kinds` 6.5 s. Not every file was timed. No process of mine is left.
