# test-mutator-c, report 3: the tests of questions 834 and 835 (M4.7 s7)

`S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`. [R] = run or read this session, [I] = inferred.

## Outcome
- **Set in `S/test-mutator/Q834/`:** 7 verified in `tests/memory/`, 17 in `negative/`, and `DELETE.txt` (1: S2's `negative/static_local_ext_leaves_uncalled_output.c`). It goes on top of the S2 set.
- **On a copy of il-analyst-e's binary** (`test-mutator-c/bin834/cerastes`, sha256 `3e5c41fb...`, built 16:24Z; his state file does not yet say it stands): **all 24 files give their header's outcome**, in two runs: 64 passed and 8 failed (4 files, my faults), then the 4 corrected: 20 passed [R: `q834-run.log`, `q834-rerun.log`]. **To rerun on the frozen build of 834/835.** Headers ok (13126) [R].
- **Natively:** all 10 rejected programs are false with their other file under gcc-16 and clang-21 at -O0 (exit 1; the recursion one dies with 139) [R: `test-mutator-c/Q834-native/`]; the C positives compile `-Wall -Wextra -Werror` as C23 and C++20, the `.cpp` one as C++20 [R]. Verification on the base was not run by me (the audit's probes did).

## Files (names after `static_local_ext_` unless given)
| rejected | from | category |
|---|---|---|
| `unread_pure_call`, `unread_pure_converts`, `unread_pure_reentry` | q8, q14, q5 | `call_in_annotation` at the mention |
| `unread_pure_initializer`, `unread_pure_global` | c1, c2 | `call_in_annotation`; `unsupported_expression` |
| `unread_predicate_call` (added: a predicate, unread) | - | `call_in_annotation` |
| `inline_tick`, `inline_giver`, `inline_owning`, `fnptr_ext_inline_recursion` | a2, i1, i3, p5 | `unsupported_declaration` at the `inline` definition, `// c-only` |

Verified, each with a `_wrong` twin (`check`): `inline_static`, `fnptr_ext_inline_static` (p5 written `static inline`), `inline_cpp.cpp` (C++ `inline` stays accepted), `pure_calls_pure`, `pure_macro` (`CERASTES_PURE` and `CERASTES_PREDICATE`, which are `inline`), `uncalled_output` (the flip), `difference` (`p - buf`).

## For you
- **The predecessor's uncalled pin cannot flip as written:** its `main` says `where();`, which discards a pointer with no liveness and gives `lifetime` once the refusal goes [R: first run, L28]. `uncalled_output` has no `main` and has a `check` in `where` instead.
- `pure_calls_pure`: a first version overflowed (`one() + one()` with no `ensures` on `one`); corrected before anything else saw it.
- Not covered: a lemma's body, a constructor or destructor in a specification body (C++; il-analyst-e's `gen.py` has them as probes).
- One command of mine was refused by the harness's safety check (an `rm -f` over a variable path while making `q834-wt`); I dropped the removal, which was not needed. Nothing was deleted.
- The pragma tests (832, 833): waiting for edg-backend-d's drafts from you.
