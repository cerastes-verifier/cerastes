# test-mutator-b report 1 (M4.7 s2): PINS-DONE, waiting for the frozen build's name

## Outcome
[R] The owning-`static` refusal is pinned: 7 new files, 14 of 14 runs match (c23 and c++20), the two positives also
pass `native-ok` with clang and GCC (`test-mutator-b/pins-run-2.log`: 26 passed, 0 failed; `build/cerastes` of
21:11 EST, unchanged during the runs). `--check-headers` 11167 of 11167; `cross_file_problems()` 0.

| File under `tests/memory/` | Expected | Twin of |
|---|---|---|
| `negative/fnptr_static_owning_pointer.c` | `rejected cerastes-unsupported_declaration @ L11` | `not_escaped` |
| `negative/fnptr_static_owning_member.c` | the same `@ L17` | `not_escaped` |
| `negative/fnptr_static_owning_reached.c` (extra: internal owner, exported caller) | the same `@ L11` | `not_escaped` |
| `fnptr_static_owning_not_escaped.c` | verified | |
| `negative/fnptr_static_owning_not_escaped_dangling.c` | `error permission @ L14` | `not_escaped` |
| `fnptr_static_owning_file_scope.c` (the way out; the holder keeps `p` across a pointer call) | verified | |
| `negative/fnptr_static_owning_file_scope_unnamed.c` (no contract names `p`) | `error permission @ L13` | `file_scope` |

[R] The three rejections print the new owning text (checked with `verify`, both modes), not another
`unsupported_declaration`.

## One correction of mine (question 160)
[R] First run: `not_escaped` and its twin failed with `function-type:precondition` on `inc`. The program was wrong: I
had given `inc` a `requires`, and a plain type has the empty contract (record 0076 item 1). I removed it (`inc`
saturates instead); the twin's line moved by one for the added `<limits.h>`. No expectation changed otherwise.

## Seen, no action proposed
[R] The twin's `static` local is reported as "owning global `p`" ("returns while owning global `p` does not hold its
block"). [I] That is the existing wording for owning `static` locals, not this session's.

No decision needed. No process of mine is left. State: `build/m4.7/s2/test-mutator-b-state.md`.
