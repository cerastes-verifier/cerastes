# il-analyst-c report 2 (M4.7 s3): three follow-ups to S62 (b)

## First
**The quiet-machine times were not measured (left to session 4).** Item 2 verifies with every twin failing at its row; item 3 confirms 743 (c)'s premise. No decision is needed from you;
two things to act on: no planned test has a recursive function over a callback list (item 2), and one sentence of record 0076 item 8 (C) is wrong as worded (item 3).

## 1. The times on a quiet machine
**Not run.** From 19:23 to 20:08 UTC the script `part-c/quiet/quiet.sh` waited for no `java` and a one-minute load below 4 and never got both (`quiet/quiet.txt`: "deadline: not quiet, stopped before tab16
round 1"; the load was 4.5 to 17, with 1 to 7 `java` of other sessions, seen running from `worktrees/s16` early on). [R]
- Session 4: `part-c/quiet/quiet.sh $(date -u -d '+40 min' +%s)` runs `tab16`, `ctl_int16`, `tab16_local`, `ctl_int16_local`, `copy`, `ctl_copy`, `pred`, `ctl_pred`, `list`, `ctl_list`, each twice, one at a time, and writes load and
  seconds beside each. Paths are absolute to this session directory. `ctl_copy` / `ctl_pred` / `ctl_list` are the integer twins (`ctl_pred` has no value clause and fails its one call).
- No function-pointer shape was seen over 10 s without its integer twin matching. Under load, wall seconds, alternated, one of mine at a time (`rec/logs/pair.txt`) [R]:
  `list` 9.8, 10.6, 11.6 against `ctl_list` 9.2, 11.2, 9.7. So the 22.4 s of item 2's table is load and the second run beside it. These are not the quiet measurement.

## 2. The value clause in a recursive predicate and under a guard: verifies, every twin fails at its own row [R]
Programs `part-c/rec/tools/gen.py` -> `rec/c/`, the same method and splice as report 1 (`fp_t` for the pointer; `rec/tools/edit.py` adds `loc(member(p, k), 0).v_fn_0_step != 0`
inside the predicate's `(p != null) ==>` guard and its `assert` on each `fold`'s line). C23; rows in `python3 tools/rows.py <name>` from `rec/`. Seconds are wall at load 17 to 25, 2 at once.
- **The shape had to change.** A recursive function over `nodes(head)` needs a written measure (`missing_decreases`), a predicate is refused in `decreases` (M8), and a recursive call's
  argument must be a variable (M8), so `head->next` goes through a local. The only measure is a getter: `nodes_count` with the value clause `nodes_count(n->next) < INT_MAX`
  (the tree's `pred_loop_nodes_dispose.c` shape). So the predicate holds **both** kinds of clause, the getter's and `n->cb != NULL`. A user with a callback list meets this;
  `part-c/tests/pred-722b/tests/memory/fnptr_pred_list.c` has no recursive function, so no test there covers it.
- `list`: push, call the first, a recursive function that unfolds, calls, recurses, folds; overwrite first and second callback; a two-node build; dispose by loop: **verified** 22.4 s.
| Twin | Fails at |
|---|---|
| `list_noclause_fail` | the two calls through `head->cb`: precondition (one row per call site) |
| `list_push_null_fail` (first node), `list_tail_null_fail` (second node) | the clause's row at that node's `fold` |
| `list_clear_first_fail`, `list_set_second_null_fail` (null written between `unfold` and `fold`) | the clause's row at that `fold` |
| `list_measure_fail` (folds, recurses on the same list) | **termination** at the recursive call |
| `guard` (nullable holder, null instance folded and passed) | verified 12.4 s |
| `guard_noclause_fail` | the call: precondition |
| `guard_fold_null_fail`, `_fold_calloc_fail`, `_refold_null_fail` | the clause's row at the `fold` |
| `guard_fold_uninit_fail` | `uninitialized` at the `fold`, and the clause's row |
- Vacuity [R]: `assert false` at the end of each method with a body: `list` 10 of 10, `guard` 4 of 4.

### What the lowering and the lint need beyond report 1's list
- **Lowering:** the clause goes inside the guard, after the cell's `acc`; its `fold` row carries the same guard, `(v != null) ==> (v's cell != null)`, so that a null instance folds
  (none is needed at `fold ...(null)`). Category `fold`, as the getter clause's row has (`rec/fn/list.vpr.map`: "folds `nodes(n)` while `...` may not hold", note "this is a value
  clause of `nodes`"); my splice shows `internal` only because it shares the line.
- **Lowering/check:** a predicate with both clause kinds keeps both; `check.cpp` reads the getter clause through `only_link()` (L3913, L4297), and the own-member clause must not need a link (`guard`).
- **Lint** (read, not run): `_pred_value_clause_problem` (L5877) demands a getter in every trailing clause, so `loc(member(p,k),0).v_fn_.. != 0` needs its own form, both after a nested
  unit (L6181-6187, beside a getter clause) and after the block atom alone (no unit). `fold_value_row` (L6297) returns None for a row without a getter, so the new row is read as a plain
  `assert`; whether a lint rule should require it per clause, as for getter clauses, I did not check.

## 3. Rule (C), question 743 (c): the compiler probe (gcc-16 16.0.1, clang-21 21.1.8; `part-c/c17/`) [R]
The other file: `extern int (**where(void))(); int (**get(void))(int) { return where(); }` (`other.c`; `other_void.c` returns `int (**)(void)`); `-Wall -Wextra -pedantic`.
| | gcc-16 `-std=c17` | clang-21 `-std=c17` | gcc-16 `-std=c23` | clang-21 `-std=c23` |
|---|---|---|---|---|
| `other.c` | **silent** | conversion silent; warns only that `()` is deprecated (`-Wstrict-prototypes`, from `-pedantic`; silent without it) | error: incompatible pointer types | warning: incompatible pointer types (rc 0) |
| `other_void.c` | **silent** | same as above | silent | silent |
| control `nounproto.c` (`(void)` declared, `(int)` returned) | error | warning | error | warning |
- Linked with our file (`ours.c`, `static int (*s)(int)`), `-std=c17 -flto`: no link-time diagnostic from either; `get() == where()` at run time.
- So 743 (c)'s premise holds: the C17 file returns one as the other with no cast (and, under gcc, with no diagnostic at all).
- **Which prototyped parameter lists C17 takes as compatible with `int ()`** (`matrix.txt`; gcc and clang agree on all 29, by `__builtin_types_compatible_p` and by the conversion in both directions):
  - compatible, silent: `void`; `int`; `int, int`; `unsigned`; `long`; `long long`; `unsigned long`; `double`; `long double`; `int *`; `char *`; `float *`; `char[3]`; `const int`;
    `struct S`; `struct S *`; `int (*)(int)`; `int (*)(char)`; `enum E`.
  - **not** compatible, both diagnose: `char`, `signed char`, `unsigned char`, `short`, `unsigned short`, `_Bool`, `float`, `int, char`, `int, ...`, `int *, ...`.
  - In C23 only `(void)` is compatible with `()`.
  - A different **result** type (`long`, `unsigned`, `char`, `void`, `int *` against `int`) is diagnosed by both.
- The record's ruling (result types only, any parameter list) is wider than C17's rule by the second list: closed. No prototyped-pair here needs more.
- **A wording point for record 0076 item 8 (C):** "cannot return one as the other without a cast or a diagnostic" is not true as worded, for any pair: through `void *`
  (`viavoid.c`: `void *v = where(); return v;` into `int (**)(char)`) both compilers are silent in C17 and C23. [I] The line the rule draws is compatibility (an access through an
  incompatible type is undefined), not diagnostics; the sentence should say so. No change of rule follows from it that I can see.

## Housekeeping
Silicon: at most 2 of mine at once; no run timed out or was killed; no `java` or waiting shell of mine is left (the 2 running are others'). No compiler probe or program touched `src/`, `tests/`, `scripts/`, `doc/`.
A first set of list programs did not pass the front end (no measure, a predicate in `decreases`, a non-variable argument); they are kept in `rec/old/`.
