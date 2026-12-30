# Table T-P (M4.8 session 1, il-analyst-P-1)

Base: S/frozen/base/cerastes (6a648313a2). Prototype: S/p-wt/build/cerastes (patch S/t-p/part-p.patch).
Programs S/t-p/progs/<name>.c|.cpp (gen.py writes them; outputs S/t-p/out/{base,proto}/). Each row is a function of its own.
V = no error at the row's line (verified), E = reported there. "want" is the decision as record 0088 1a to 1e states it. C23 and C++20 agree on every row (checked).

## members (seconds c/c++: base 21/25, prototype 33/26)

| line | statement | want | base | prototype |
|---|---|---|---|---|
| 12 | `CHECK(px < py);` | V | E | V |
| 22 | `CHECK(!(px < py));` | E | V | E |
| 32 | `CHECK(px <= py);` | V | E | V |
| 42 | `CHECK(py > px);` | V | E | V |
| 52 | `CHECK(py >= px);` | V | E | V |
| 62 | `CHECK(py < px);` | E | E | E |
| 72 | `CHECK(py <= px);` | E | E | E |
| 82 | `CHECK(!(py <= px));` | V | V | V |
| 92 | `CHECK(px <= px2);` | V | V | V |
| 102 | `CHECK(px < px2);` | E | E | E |
| 112 | `CHECK(px + 1 < py);` | E | E | E |
| 122 | `CHECK(!(px + 1 < py));` | E | V | E |
| 132 | `CHECK(px + 1 <= py);` | E | E | E |
| 142 | `CHECK(!(px + 1 <= py));` | E | V | E |
| 152 | `CHECK(py > px + 1);` | E | E | E |
| 162 | `CHECK(!(py > px + 1));` | E | V | E |
| 172 | `CHECK(px + 1 < py + 1);` | V | E | V |
| 182 | `CHECK(px < py + 1);` | V | E | V |
| 192 | `CHECK(px + 1 < pz);` | V | E | E |
| 202 | `CHECK(pa < pz);` | V | E | V |
| 212 | `CHECK((pa + 2) < pz);` | V | E | V |
| 222 | `CHECK(py < pa);` | V | E | V |
| 232 | `CHECK(pa + 3 > py);` | V | E | V |
| 242 | `CHECK(pa + 3 < pz);` | E | E | E |
| 252 | `CHECK(!(pa + 3 < pz));` | E | V | E |
| 262 | `CHECK(py + 1 < pa);` | E | E | E |
| 272 | `CHECK(!(py + 1 < pa));` | E | V | E |
| 282 | `CHECK(pa + 3 < pz + 1);` | V | E | V |
| 292 | `CHECK(pz < pa);` | E | E | E |
| 303 | `CHECK(r == 1);` | V | V | V |
| 314 | `CHECK(r == 0);` | E | V | E |
| 325 | `CHECK(r == 0);` | V | V | V |
| 336 | `CHECK(r == 1);` | E | V | E |
| 347 | `CHECK(r == 0);` | E | V | E |
| 358 | `CHECK(r == 1);` | E | V | E |
| 369 | `CHECK(r == 0);` | E | V | E |

## nested (seconds c/c++: base 22/21, prototype 25/20)

| line | statement | want | base | prototype |
|---|---|---|---|---|
| 15 | `CHECK(ox < oy);` | V | E | V |
| 26 | `CHECK(!(ox < oy));` | E | V | E |
| 37 | `CHECK(ox < oz);` | E | E | E |
| 48 | `CHECK(!(ox < oz));` | E | V | E |
| 59 | `CHECK(oz < ox);` | E | E | E |
| 70 | `CHECK(!(oz < ox));` | E | V | E |
| 81 | `CHECK(ox < o2x);` | E | E | E |
| 92 | `CHECK(!(ox < o2x));` | E | V | E |
| 103 | `CHECK(oi < oi2);` | V | E | V |
| 114 | `CHECK(!(oi < oi2));` | E | V | E |
| 126 | `CHECK(r == 1);` | E | V | E |
| 138 | `CHECK(r == 0);` | E | V | E |
| 148 | `CHECK(e0 < e1);` | V | V | V |
| 158 | `CHECK(x0 < y0);` | V | E | V |
| 168 | `CHECK(x0 < x1);` | E | E | E |
| 178 | `CHECK(!(x0 < x1));` | E | V | E |
| 188 | `CHECK(x1 < x0);` | E | E | E |
| 198 | `CHECK(!(x1 < x0));` | E | V | E |
| 208 | `CHECK(y0 < x1);` | E | E | E |
| 218 | `CHECK(!(y0 < x1));` | E | V | E |
| 228 | `CHECK(c0 < c1);` | V | V | V |
| 238 | `CHECK(c0 < c4);` | E | E | E |
| 248 | `CHECK(!(c0 < c4));` | E | V | E |
| 258 | `CHECK(r1 < r0);` | E | E | E |
| 268 | `CHECK(!(r1 < r0));` | E | V | E |
| 278 | `CHECK(r0 < r1);` | E | E | E |
| 288 | `CHECK(!(r0 < r1));` | E | V | E |

## unrelated (seconds c/c++: base 17/17, prototype 16/14)

| line | statement | want | base | prototype |
|---|---|---|---|---|
| 11 | `CHECK(!(p < q));` | V | V | V |
| 19 | `CHECK(!(q < p));` | V | V | V |
| 27 | `CHECK(p < q);` | E | E | E |
| 35 | `CHECK(!(p <= q));` | V | V | V |
| 41 | `CHECK(!(p < q));` | V | V | V |
| 47 | `CHECK(p < q);` | E | E | E |
| 54 | `CHECK(!(p < q));` | V | V | V |
| 62 | `CHECK(!(p < q));` | V | V | V |
| 70 | `CHECK(p < q);` | E | E | E |
| 77 | `CHECK(!(p < q));` | V | V | V |
| 85 | `CHECK(!(p < q));` | E | E | E |
| 91 | `int r = p < q;` | E | E | E |
| 99 | `int r = p < q;` | E | E | E |

## contracts (seconds c/c++: base 38/42, prototype 51/37)

| line | statement | want | base | prototype |
|---|---|---|---|---|
| 26 | `need0(px, py);` | E | E | E |
| 39 | `need0(py, px);` | E | E | E |
| 52 | `need0(v0, v0 + 2);` | V | V | V |
| 65 | `need1(px, py);` | E | E | E |
| 78 | `need1(py, px);` | E | E | E |
| 91 | `need1(v0, v0 + 2);` | V | V | V |
| 104 | `need2(px, py);` | E | E | E |
| 117 | `need2(py, px);` | E | E | E |
| 130 | `need2(v0, v0 + 2);` | V | V | V |
| 143 | `need3(px, py);` | E | E | E |
| 156 | `need3(py, px);` | E | E | E |
| 169 | `need3(v0, v0 + 2);` | V | V | V |
| 182 | `need4(px, py);` | E | E | E |
| 195 | `need4(py, px);` | E | E | E |
| 208 | `need4(v0, v0 + 2);` | V | V | V |
| 221 | `need5(px, py);` | V | E | V |
| 234 | `need5(py, px);` | E | E | E |
| 247 | `need5(v0, v0 + 2);` | V | V | V |
| 260 | `need6(px, py);` | V | E | V |
| 273 | `need6(py, px);` | E | E | E |
| 286 | `need6(v0, v0 + 2);` | V | V | V |
| 299 | `need7(px, py);` | V | E | V |
| 312 | `need7(py, px);` | E | E | E |
| 325 | `need7(v0, v0 + 2);` | V | V | V |
| 338 | `need8(px, py);` | V | E | V |
| 351 | `need8(py, px);` | E | E | E |
| 364 | `need8(v0, v0 + 2);` | V | V | V |
| 377 | `need9(px, py);` | V | E | V |
| 390 | `need9(py, px);` | E | E | E |
| 403 | `need9(v0, v0 + 2);` | V | V | V |
| 416 | `need_nlt(py, px);` | V | V | V |
| 429 | `need_nlt(px, py);` | E | V | E |
| 442 | `need_nlt(pa, pb);` | V | V | V |
| 455 | `need_nlt(v0, v0 + 2);` | E | E | E |
| 468 | `need_nlt(v0 + 2, v0);` | V | V | V |
| 482 | `INVARIANT(0 <= i && i <= 3 && px <= py)` | E | E | E |
| 498 | `INVARIANT(0 <= i && i <= 3 && !(py < px))` | V | V | V |
| 514 | `INVARIANT(0 <= i && i <= 3 && v0 <= v0 + i)` | V | V | V |
| 530 | `INVARIANT(0 <= i && i <= 3 && !(px < py))` | E | V | E |
| 546 | `INVARIANT(px <= py)` | E | E | E |
| 561 | `INVARIANT(!(py < px))` | V | V | V |

## Notes

- Rows of `contracts`: `need0..need9` have `requires` = in order: `p <= q`; `0 == 1 || p <= q`; `p <= q || 0 == 1`; `0 < 1 ? p <= q : 1 == 1`; `1 == 1 && (p <= q && 2 < 3)` (S, five); `(p <= q) ? 1 == 1 : 1 == 0`; `!!(p <= q)`; `(p <= q) == (1 == 1)`; `(p <= q) != 0`; `!(!(p <= q) && 1 == 1)` (C, five). px, py point at `s.x`, `s.y`; `need_nlt` has `requires(!(p < q))`.
- A row `check(r == 0|1)` follows `int r = <ordering>;` in code. On the base the code ordering of two members is reported at that line (`pointer-comparison`), so the check row reads V there.
- The one row where the prototype differs from want: members L192 `px + 1 < pz` (x and z are not adjacent, yet x at its end and z at offset 0 is the edge: undecided). Fail-closed; see the report.
- No wrong statement verified on the prototype in any row.
- Also run, not tabulated: S/t-p/progs2/params.c, heap.c, roots.c (negations over two parameters, heap blocks, globals, literals, statics: base and prototype give the same verdicts; heap.c: `a < b` of two members verifies, its negation is reported), S/t-p/zero (every size-zero form refused), S/t-p/acc (clause kinds).
