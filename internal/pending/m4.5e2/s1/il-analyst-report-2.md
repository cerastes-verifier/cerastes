# il-analyst-1, report 2 (P86 (g), (h), (i); S51 (c), (d); the inventory chapter; the fixtures)

Written 2026-12-02 about 17:50 UTC. Lane `il`. Report 1 (`build/m4.5e2/il-analyst-report-1.md`) holds P86 (a)-(f), (j), S51 (a), (b); this report
adds the rest. "read" = I read it; "ran" = I ran it. Evidence paths are under `build/m4.5e2/p86/` and `build/m4.5e2/s51/` (not committed).

## 1. What changed in the tree (mine)

- `internal/il-inventory.md`: a new chapter `## M4.5e2: pointer arithmetic and heap arrays (record 0065)` at the end (P86 and S51 paragraphs, ~110 lines).
- `tests/viper-smoke/memory/s51_*.vpr`: **40 files** (23 `s51_a_*`, 9 `s51_b*`, 8 `s51_c_*`/`s51_d_*`; the cap). Each passed alone in lane `il` through
  `scripts/run_tests.py -v` from `build/m4.5e2/fx_a`, `fx_b`, `fx_cd3` (the same bytes: `md5sum` of the lane copies equals `md5 -r` of the tree copies, IDENTICAL, 40 files).
  They are untracked in the worktree, not shipped to any lane, not committed (the orchestrator commits).
- Nothing under `src/`, `tests/` (but the fixtures), `scripts/`. **A permission was denied once**: `rm fx_cd/*` (a glob removal in a scratch directory under `build/m4.5e2/s51/`); I did not work
  around it and left that directory (`build/m4.5e2/s51/fx_cd/`, 7 old files, obsolete) in place; the kept fixtures are the ones above, regenerated into `fx_cd3`. Nothing else was removed.

## 2. P86 (g), (h), (i)

### (g) heap sizes: **Expected branch** (`multiply(cast(n), const)` keeping `constant.expr`; the cast draws record 0022's row); table of spellings below

Probe `g1.c` (both modes; the normalized trees are identical: `diff` empty), `python3 ex.py out/g1.c.c23.il`; constants' `expr` read from `out/g1.c.c23.il` (constant entries; `expr:` field).

| spelling (g1.c line in brackets) | tree | the constant's `expr` |
|---|---|---|
| `malloc(n * sizeof(int))` [27] | `multiply(cast(var n{int}){unsigned long:g}, const[integer 4UL]{unsigned long}){unsigned long}` | `enk_sizeof` |
| `malloc(sizeof(int) * n)` [28] | `multiply(const[4UL], cast(var n){unsigned long:g})` | `enk_sizeof` |
| `malloc((size_t)n * sizeof *p)` [29] | `multiply(cast(var n{int}){size_t}, const[4UL])` (the cast is not `g`) | `enk_sizeof` (of the operand's type `int`) |
| `malloc(sn * sizeof(int))` [30] (`size_t`), `ln` (`long`), `un` (`unsigned`) | no cast for `size_t`; `cast(var ln){unsigned long:g}`; `cast(var un){unsigned long:g}` | `enk_sizeof` |
| `malloc(2 * sizeof(int))` [32] | one constant `const[integer 8UL]{size_t}`: **no `multiply` node** | `multiply(const[integer 2UL], const[integer 4UL])` (the original expression) |
| `malloc(8)` [33] | `const[integer 8UL]{size_t}` | `cast(const[integer 8]{int}){size_t:g}` |
| `malloc(sizeof(int))` [34] | `const[integer 4UL]{size_t}` | `enk_sizeof{int}` |
| `malloc(n)` [35] | `cast(var n{int}){size_t:g}` | (no constant) |
| `malloc(n * 4)` [36] | `cast(multiply(var n{int}, const[integer 4]{int}){int}){size_t:g}`: a product in **`int`**, then a conversion | the `4` is a plain literal, no `sizeof` |
| `malloc((n + 1) * sizeof(int))` [37] | `multiply(cast(add(var n, const[integer 1]){int:p}){unsigned long:g}, const[4UL])` | `enk_sizeof` |
| `malloc(-1 * sizeof(int))` [38] | one constant `const[integer 18446744073709551612UL]{size_t}` | `multiply(const[integer 18446744073709551615UL], const[integer 4UL])`: re-encoded it draws the unsigned `overflow` row |
| `calloc(n, sizeof(int))` [39] | `call(routine calloc, cast(var n{int}){size_t:g}, const[integer 4UL]{size_t})` | `enk_sizeof` |
| `calloc(sizeof(int), n)`, `calloc(n, sizeof *p)`, `calloc(3, sizeof(int))`, `calloc(1, sizeof(int))`, `calloc(sn, sizeof(int))` | the arguments as written (a `size_t` count has no cast); constants `3UL`, `1UL` with `expr` `cast(const[integer 3]{int}){size_t:g}`, `4UL` with `enk_sizeof` | |
| `realloc(old, n * sizeof(int))` [44], `realloc(old, sizeof(int))`, `realloc(0, ...)` | `call(routine realloc, cast(var old{int *}){void *:g}, multiply(...))`; the null is `const[integer 0]{void *}` | |
| `aligned_alloc(16, n * sizeof(int))` [47] | `call(routine aligned_alloc, const[integer 16UL]{size_t}, multiply(...))`; `16UL` has `expr` `cast(const[integer 16]{int}){size_t:g}` | |
| `aligned_alloc(_Alignof(int), 4 * sizeof(int))` [48] | `const[4UL]` with `expr` `enk_alignof{int}`; `const[16UL]` with `multiply(const[integer 4UL], const[integer 4UL])` | |
| `malloc(n * sizeof(struct P))`, `calloc(n, sizeof(struct P))` [49,50] | `const[integer 8UL]` with `enk_sizeof{struct P}` | |
| `free_sized(p, n * sizeof(int))` [51], `free_aligned_sized(p, 16, ...)` [52], `free_sized(p, sizeof(int))` | `call(routine free_sized, cast(var p{int *}){void *:g}, multiply(...))` etc. | |
| `free(p + 1)` [54] | `call(routine free, cast(padd(var p, const[integer 1]){int *}){void *:g})` | |

Facts: (1) **a constant keeps its original expression** in `expr` (counted in `g1.c.c23.il`: 24 constants `4UL` with `enk_sizeof`, `8UL` with `enk_sizeof{struct P}`, one `4UL` with
`enk_alignof`, and `multiply`/`cast` for the folded products): item 16's "the element size is the factor whose `expr` is `enk_sizeof`" is readable; `2 * sizeof(int)` and `-1 * sizeof(int)` are one constant (the
original `multiply` of two constants is in its `expr`), not a `multiply` node. (2) **`malloc(n * 4)` is `int` multiplication then `cast` to `size_t`**: the "constant equal to the element size" of item 16 has no `sizeof` mark and the product is
in a different type; the record decides whether it is accepted or rejected. (3) **A negative `int` count draws the existing row** (`neg1.c`, `build/cerastes verify` in lane `il`, ran):
```
neg1.c:5: error: conversion: the value may not fit in `unsigned long` (a conversion must be exact)      (return n * sizeof(int); int n)
neg1.c:9: error: conversion: the value may not fit in `unsigned long` (a conversion must be exact)      ((size_t)n * sizeof(int))
neg1.c:13: error: overflow: unsigned `unsigned long` multiplication may overflow (cerastes does not wrap)  (size_t n)
```
so the table's "the cast draws record 0022's row" holds (category `conversion`), no new `0 <= n` row is needed for a count; a `size_t` count draws `overflow` from the product only.
(4) The result of each call is `cast(call(...){void *}){int *}` in C and the same in C++ (an explicit cast is written); `cast` is not `g` there.

### (h) global initializers with an offset: **Expected branch**

Probe `h2.c` (`h1.c` minus `int *gneg = &g[-1]`, which is **error #175 "subscript out of range" in both modes** and never IL), `python3 gi.py out/h2.c.c23.il`, the C++20 listing identical (`diff` empty):

```
gp0 = g        ck_address abk_variable base=g offset=0   (no subobject_path)
gp1 = &g[1]    ck_address abk_variable base=g offset=4   (subobject_path non-null)       h2.c.c23.il:1096  `kind: ck_address ... address.offset: 4`
gp2 = g + 2    offset=8       gp3 = &g[5]   offset=20       gp4 = g + 5   offset=20      (int g[5]: N = 5, one past)
gp5 = &h       base=h offset=0 (no path)     gp6 = &h + 1  base=h offset=4 (path non-null; a scalar's one past)
gm0 = gs.a     base=gs offset=0 (path)       gm1 = &gs.a[2] offset=8       gm2 = gs.a + 1 offset=4
gm3 = &gs.n    offset=16 (path)              gm4 = &gs.a[4] offset=16 (path, one past a member array)
garr = { &g[1], g + 3 }    ck_aggregate of two ck_address (offsets 4 and 12)
gs2 = { {0}, 0, &g[2] }    nested ck_aggregate ending in a ck_address (offset 8)
static int *sq = g + 4     local-static-variable-init, constant &g[4], offset 16;   static int *sp = &g[1] offset 4
gl = (long *)&g[1]         ck_address base=g offset=4, type: long *, orig_type: int *, explicit_cast_applied: TRUE, is_reinterpret_like_cast: TRUE
```
(`address.offset` is in bytes; the element size is the base's type's. `il_def.h` 3684-3687 for `abk_*`. A `subobject_path` entry is printed by il_display with no fields.) So `&g[k]`, `g + k`, `&s.a[k]`, `&g[N]` and a member's decay all have
a recoverable target (base variable, byte offset, path non-null for everything that is not the plain decay of the whole object): the first branch. Two refinements: a cast carries the offset and marks itself (`is_reinterpret_like_cast`): the encoder
compares the constant's `type` with the target's element type (`gl` is `long *` over `int g[]`); the same `ck_address` form arises from `h + 1` over a scalar (`offset=4`, path non-null).

### (i) `owning(n)` targets: **Expected for constants; names need the encoder's reading rule (R10, R11)**

Probe `i3.c` (`i1.c` with the lines the front end refuses removed), `--cerastes_walk` (`out/i3.c.--c23.walk`; il_display prints the attributes of the member, the globals and the routines (`i3.c.c23.il` has 11 `"owning"` names) and **only a pointer for a local variable's attribute**: `ex.py out/i3.c.c23.il attrs` lists the others, the locals' `attributes: file-scope attribute@...` have no entry):

| target | where the argument is kept | what resolves |
|---|---|---|
| a member (`struct R { OWNING_N(4) int *a; }`) | `attr [[cerastes::owning]] on field a`, `arg 1 const 4` | a constant |
| a global `gp`, `gp2`; a static global `sgp` | `attr on variable`, `const 4`, `8`, `3` | a constant |
| a function, leading position (`[[cerastes::owning(4)]] int *mk4(void);`) | `attr on routine`, `const 4` | a constant |
| a function, **trailing** position (`int *mk_n(int n) [[cerastes::owning(n)]];`) | `attr on routine`, `node enk_param_ref param_num=1 levels_up=0 type=int (unmapped)` | the parameter by number; **cerastes's own check reports `error #cerastes-unsupported_annotation_expression: ... a parameter reference that is not understood` (`i3.c.c23.err` line 9)**, so this form is refused today for lack of the `levels_up=0` reading rule (P79 F4's analogue) |
| a local (`owning(n)`, `owning(4)`, `owning(n + 1)`), a `static` local (`owning(4)`) | walker only: `attr on variable loc`, `var n: int decl=L10:14 lvalue`; `const 4`; `eok_add(var n, const 1)` | `enk_variable` and expressions of the function's own variables |
| a parameter (`void param_ref2(int n, OWNING_N(n) int *p)`) | `attr on param p`, `arg 1 param 1 _: int lvalue` | an earlier parameter by number |
| **not expressible at all** | none | `struct Q { int n; OWNING_N(n) int *a; }` (a member's count naming a sibling), `[[cerastes::owning(n)]] int *mk_n2(int n);` (leading position naming a parameter) and `OWNING_N(n) int *p, int n` (a **later** parameter): **error #20 `identifier "n" is undefined` in both modes** (`i1.c`, the first run's `.err`); never IL |

The C++20 walker listing equals C23's plus the structure's implicit `R::operator=` routines. So item 22's "a count that is a constant" on a function, a global, a static, a member is on the attribute list for all four targets (the first branch);
"a count naming a parameter" of a function works only in the trailing position and needs a reading rule for `levels_up=0`; **a member's count naming a sibling is not writable in this front end**, so the record's member count is a constant only.

## 3. S51 (c) and (d)

### (c) a walking-pointer loop: **the table's first branch, with a refinement (the comparison's meaning alone does not carry `*q`)**

Fixtures `tests/viper-smoke/memory/s51_c_walk_*.vpr` (all passed in lane `il`: `run_tests.py -v build/m4.5e2/fx_cd3`: 8 passed, 0 failed). Program (C): `int search(const int *p, int n, int x) requires reads_range(p, n)
{ const int *q = p; while (q < p + n) { if (*q == x) return q - p; q++; } return -1; }` on the kept Viper of `range_loop_search.c` (all the range place quantifiers are the kept ones, based at the formal); the loop is `while (true)` with the guard's rows
inside (rows of `p + n`, then item 5's ordering rows), a `goto l_done` when the guard fails; `*q` is the rows of `deref` (null, lifetime, `perm(q.v_int) > none`, `q.d_int`) and the read `q.v_int`; the step `q++` is item 2's value with its rows; `return q - p` is item 4's value.
User part of the invariant, item 7's meaning of `p <= q && q <= p + n`: `(p != null && q != null && block_of(p) == block_of(q) && offset_of(p) <= offset_of(q)) && (q != null && block_of(q) == block_of(p) && offset_of(q) <= offset_of(p) + n)`; measure `(offset_of(p) + n) - offset_of(q) + 1`.

| fixture | invariant | result |
|---|---|---|
| `c_walk_wfconj` | user part + the automatic `WF(q)`: `(q == null) \|\| (q == loc(block_of(q), offset_of(q)) && 0 <= offset_of(q) && offset_of(q) <= len(block_of(q)))` | **verified** |
| `c_walk_nowf_fail` | user part only, no `WF(q)` | **one error**, `assertion.false` at the permission row of `*q` (`assert perm(q.v_int) > none`); nothing else reported |
| `c_walk_cmpwf` | no automatic conjunct; the user part also states `q == loc(block_of(q), offset_of(q))` and `p == loc(block_of(p), offset_of(p))` (the table's alternative: item 7's meaning gains it for both operands) | **verified** |
| `c_walk_leave_fail` | `c_walk_wfconj` with the guard `q <= p + n` | one error at the permission row of `*q` |
| `c_walk_nolower_fail` | user part without `p <= q` (only `q <= p + n`) | one error at the permission row of `*q` |
| `c_walk_vacuity_fail` | `assert false` after the guard | exactly the inserted assert |

**What `*q` needed (for question 460, in plain terms).** The read of `*q` is `q.v_int`, the field of the reference `q` itself; Silicon holds the loop's permission as a quantified chunk over `loc(block_of(p), k)`. To apply that chunk to `q` it must know two things:
(1) **`q` is the cell at its own block and offset**, `q == loc(block_of(q), offset_of(q))` (a statement about the pointer value, the `WF` fact of record 0028 item 2), and (2) `block_of(q) == block_of(p)` and `offset_of(p) <= offset_of(q) < offset_of(p) + n`.
The user's invariant `p <= q && q <= p + n` in item 7's meaning (same block, ordered) together with the loop guard gives (2) and does NOT give (1); the run without (1) fails at that one row (`c_walk_nowf_fail`). (1) is supplied either by the automatic `WF(q)` conjunct (the table's default,
item 13) or by the user's invariant if item 7's meaning of an ordering also states `q == loc(block_of(q), offset_of(q))` for both operands (`c_walk_cmpwf`); **both verify, so neither branch needs the advisor**. The upper bound `q <= p + n` is not needed for the read (the guard gives it): the first run of
`c_walk_noupper` (invariant `p <= q` only) verified, which is why that fixture became `c_walk_nolower_fail`. The lower bound is needed.

**Times (S51 (c)'s 30 s line), file alone in lane `il`, `uptime` beside each:** `scripts/run_tests.py build/m4.5e2/fx_cd3/s51_c_walk_wfconj.vpr`, harness wall (JVM start included): **8314 ms, 7867 ms, 8378 ms**, with `load average: 9.83, 20.68, 19.62` /
`9.16, 20.18, 19.47` / `8.67, 19.89, 19.38`; the same program's other variants verified in 8.4 to 9.0 s of Silicon's own time (`Silicon finished verification successfully in 8.42s` / `9.03s`, loads 13 to 15). **Margin: 8 s against 30 s; no load that could occur doubles
it past 30 s: the branch is decided, no re-timing is needed.** `no qp.not.injective` appears in no run (a positive would report it as an error).

### (d) the same loop over a stepped parameter: **first branch**

`s51_d_stepped_param.vpr`: the loop steps the body copy `v_p__0` of the parameter (a method parameter is an immutable formal `p_p__0` with a body copy, as emitted); the range place's quantifiers and the framing conjuncts are the kept `range_loop_search` text over the
**formal** (unchanged); the user part of the invariant is item 7's meaning with `old(p_p__0)` as the first operand (Silicon accepts `old(...)` of a formal in a loop invariant: it is the entry value); the guard is `p < old(p) + n` (rows of `p_p + n`, ordering rows with the copy); the return is
`v_p - p_p` (item 4's value). **Verified** (8434, 8339, 8126 ms harness wall at load 7 to 8; 8 s of 30). Twin `s51_d_stepped_param_leave_fail` (guard `<=`): **one error**, `assertion.false` at the permission row of `*p`. No change to the place quantifiers was needed:
this is item 12 with the range place based at the formal for an assigned parameter, as the plan writes it. (Whether the existing exclusion of an assigned parameter's cell and liveness places at `L` 20950 is in the way is a code question these fixtures do not answer: the fixtures keep the cell as the quantified range chunk and a separate
liveness `acc(lvloc(block_of(p_p__0)).lv, kl)` conjunct under `p_p__0 != null`, as the emitted text does.)

## 4. S51 (b) timing, for the record (details in report 1 and the chapter)

Medians: harness wall b1 10.27 / 10.18 s (C / C++), b2 8.09 / 8.36, b3 7.74 / 7.26; Silicon's own time (one prover, 7 rounds) b1 5.45 / 5.84, b2 3.66 / 3.86, b3 3.58 / 3.38. All ratios inside 10% with no consistent sign, **but one file's round-to-round spread (4.3 to 7.4 s) is wider than
10% and the load rose from 34 to 67 during the second run: not decided; re-timed inside the window** (three pairs `s51_b{1_loop,2_writes,3_walk}_{c,cpp}.vpr` in `build/m4.5e2/fx_b/` of lane `il`, alone, `timeb.sh`/`silt.sh` in `build/m4.5e2/` of the lane; or from the tree files once shipped).

## 5. For record 0065, collected (new since report 1 marked NEW)

1. NEW (g): a constant keeps its original expression in `expr` (`enk_sizeof`, `enk_alignof`, `multiply`, `cast`); `2 * sizeof(int)` and `-1 * sizeof(int)` are single constants whose `expr` is the original `multiply`; `malloc(n * 4)` is an `int` product then a `cast`.
2. NEW (g): a negative `int` count draws `conversion` ("may not fit in `unsigned long`"); no extra `0 <= n` row is needed (the plan's "otherwise" branch is not taken).
3. NEW (h): `&g[-1]` is a front-end error (#175); `ck_address` carries a byte offset and a non-null path in both modes; a cast keeps the address and sets `is_reinterpret_like_cast`.
4. NEW (i): a member's `owning(n)` count can only be a constant (a sibling name is error #20); a function's count naming a parameter is accepted only in the trailing position and is `enk_param_ref levels_up=0`, which the back end does not read today; a local's is an expression over the function's variables (walker only).
5. NEW (c): `*q` needs `WF(q)` (automatic conjunct or the user's statement of it), not just the comparison's meaning; the upper bound is not needed for the read.
6. From report 1: `&*(p + i)` folds in C only; `ga + k` and same-object differences/comparisons are folded to constants; `pdiff`/`lt`/`eq` can take `ck_address` operands; `void *`/function-pointer arithmetic reaches the encoder in C; `bool += pointer` in C++; `p < NULL` passes the front end; the overflow row of `p - q` needs a one-sided twin.
7. A fixture count note: the 40 `s51_*` fixtures are the cap; S52 and later spikes use their own number.

Not run: P86 (j) in C++ beyond the walker diff; a second `il_display` of statement attributes (not printed, see report 1); S51 (b) re-timing (to the window). Everything else listed above ran.
