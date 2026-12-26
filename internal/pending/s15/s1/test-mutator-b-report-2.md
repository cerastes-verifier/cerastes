# test-mutator-b, report 2 (S15 session 1): the four warnings, table T-L, drafts for the owning pointer and the copies

Below, `W` is the worktree, `S` = `W/build/s15/s1`, `D` = `S/test-mutator`.

**Outcome.** 1 and 2 are done in place; 3 and 4 are drafts under `D/O/tests/memory{,/negative}` (nothing of them in `tests/`).

## 1. The four pins with unlisted warnings [R]
- `const_obj_reject_struct_result.c`: the result type is named by a typedef (`typedef const struct P const_p;` on the former blank line), so C
  gives no warning; still refused at L14 in both modes. The `expect:` line is unchanged.
- `..switch_first_array.c`, `..switch_first_struct.c`: `(void)a;` / `(void)&p;` behind the `case` label; the error lines stand.
- `..switch_first_init.c`: two `// expect: frontend-warning` lines (`initialization_not_reachable`, `declared_but_not_referenced`, both L12);
  one blank line removed so that L12 stands. (A `(void)a;` there is refused as "not an array local", so it was not used.)
- Check: `scripts/rejections.py`'s own code over the `const_obj_reject_*` tests (`D/rej4.py`): 29 runs, exit 0; `run_tests.py` on the four
  files: 5 of 5 pass; headers 13949 of 13949. Binary: `build/cerastes` of 11:45.
- The whole-tree `rejections.py` with `--bin-dir` on a copy of `frozen/l1` failed for 30 vlibc fixture runs: that binary has `l1-wt`'s paths
  compiled in (my choice of binary, not the tests). Not repeated over the whole tree.

## 2. Table T-L [R]
`S/table-t-l.md`: the 8 programs of `tests/run_contracts/` added, 24 files (17 positive, 7 `error`); objects from `unfreeze-l1.log`.

## 3 and 4. Drafts (not run by cerastes; clang and g++ with `-Wall -Wextra -Werror` pass in both modes, `D/native3.sh`)
- `const_obj_local_owning.c` (freed, returned by an `owning` function, handed to an `owning` parameter, `&p` lent to two readers then freed)
  with `_leak` (`leak`), `_freed_twice` (`invalid-free`), `_wrong` (`check`). No `switch`.
- `const_obj_struct_copies.c` (`*cp`, a `const` by-value parameter, `{c, 3}`) with `_wrong` (`check`).
- The outcomes and lines are pre-registered, not measured [I]. `D/drafts34.py` writes them.

## Next, on your word
Copy the drafts into `tests/`, run them and the three c++20 cases of finding 1 (`const_obj_local_copy{,_wrong}.c`, `const_objects.c`).
No counsel call. No process of mine is left running.
