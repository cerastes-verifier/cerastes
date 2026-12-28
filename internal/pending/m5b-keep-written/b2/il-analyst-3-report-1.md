# il-analyst-3, report 1 (M5b keep-written b2, 2026-12-28): the comparison behind record 0084 C7

Outcome: on `frozen/dev2` no accepted operand of Table 2 or Part 1 has another type or size in gcc 16 or clang 21 (0 alerts; C 11,506
accepted rows, C++ 13,622; `check/out-dev2/`). The script bites on `frozen/base` (286 alerts in C). Found on the way, both unsound,
older, confirmed by runs against both binaries: `decltype(__extension__ x)` (now in C7) and `decltype(__real__ x)` (question 2034; on
dev2 the probes `hdl/re*.cpp` still verify: the word refusal is not built there).

## For the coordinator to decide: over-refusals (base accepts, dev2 refuses, three front ends agree; rows = operand x program)
1. `__typeof__(&f)`, `decltype(&f)`, `sizeof(&f)`: the address of a function (~50 rows). `decltype(&f) p = &f; p(1)` verified before.
2. Comparisons, `!`, `&&`, `?:` over function pointers and designators: `fp == 0`, `!fp`, `c ? fp : g` (~460 rows).
3. C: a fixed-type enumerator under `__typeof__` although the result is `int`: `__typeof__(!ES1)`, `x + ES1` (~210 rows).
4. C++ `c ? a : a` over arrays (7 rows), `c ? nullptr : nullptr` (3).
5. Calls through a function pointer under `__typeof__` (`gfe()`, `r_fp()(1)`, ~15 rows; (vi)).
By design: comma (~2,100 rows), other null-arm spellings (~2,300: `!1`, `0L`, `false`; C++ `c ? (void*)0 : p` 286), `u8` strings (~115).
Lists: `check/over-dev2.txt`, `check/cls-dev2.txt`.

## Findings of Part 1
Table of all forms: `forms.md`. Item 6 (the C qualifier test reads the operand node; hole: member of a qualified anonymous
struct/union, gcc only). Five computed `(void*)` arms: `int*` under sizeof/alignof/__typeof__; evaluated only `(void*)((void)0, 0)` is
`int*` (refused by C1(a)). `?:` two-operand: X is condition and arm. Words the front end consumes (closed search of expr.c):
`__extension__` 45564, `__real` ~30000, `__imag` (operand gone), `__generic` ~19830, pack index (templates unsupported).

## Deviations
- One counsel call allowed, none used.
- The first C++ type generation ran while /tmp was over quota (09:24-09:26 NY): its rows were corrupt; regenerated twice on disk, identical.
- `t2/light.py` replaces gen.py's candidate-mask method (too slow on the loaded machine): types from IL and DWARF, sizes from `-S`.
  Operands with an enumerator beyond `int` added to a string literal are skipped (the front end loops).
## Not run
Silicon (all runs used the hook, except the few wrong-verification probes of `hdl/`); `__alignof__` in check.py (C7 refuses it); deduced-type
programs in check.py (item 7 compared types only); VLA, vector, `_BitInt`, `_Complex`, `new`, lambdas, templates (refused), `-std=gnu*`.
No file of the worktree outside `build/m5b-keep-written/b2/il-analyst-3*` was changed.

## Rerun
    . build/env.sh; export TMPDIR=<on disk>; cd build/m5b-keep-written/b2/il-analyst-3/check
    nice -n 10 python3 check.py <frozen dir> out-<name> --jobs 4; python3 over.py out-base out-<name>; python3 cls.py out-base out-<name>
