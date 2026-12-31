# il-analyst-C, report 2: does item 3's cap apply to cell sites too? (S19 session 1)

**Answer: yes. Take the cap on EVERY liveness amount of a site rooted at a caller's parameter, cells and ranges.** A rule on ranges only leaves an ordinary program at exit 3. Base 6a648313a2, C23, local runs, load 70 to 107; hand-edited Viper proves nothing. No edit of `src/`. Files: `S/t-a/p2/*.c`, `S/t-a/run/<name>.d/`, `S/t-a/times.txt`.

## Two failing shapes, neither of them in the plan's entries
| program | body | base (and with item 1's naming) | cap on ranges only | cap on cells too |
|---|---|---|---|---|
| `z_range_k_own`, `_rd` | `int k = 0; g(a, n, &k);` with `a` a parameter range, `n >= 0`, `g` taking `owns(*k)` and `owns_range(a, n)` / `reads_range` | fail, `call.precondition`, internal | **verified** | (no parameter cell) |
| `w_localrange_cell_own` | `int a[2] = {0, 0}; g(a, 2, p);` with `p` a parameter, `g` taking `owns_range(a, n)` and `owns(*p)` in that order | fail, `call.precondition`, internal: insufficient permission to `lvloc(block_of(v_p__0)).lv` | still fails (the range is a local's: nothing to cap) | **verified** |

Wrong twins with the cap, all fail `permission`: `z_wrong_more_own`, `_rd` (`n + 1` elements), `z_wrong_borrow` (reads range passed as owned); `w_wrong_keep` (the callee keeps `*p`, the caller writes it), `w_wrong_size` (`g(a, 3, p)`), `w_wrong_borrow` (`reads(*p)` passed as owned).

The same `w` program with the callee's atoms in the other order (`p` first) verifies, and so does its `reads(*p)` form. My inference: the pairwise split (lower.cpp 23741 to 23755) covers two cells only; where a cell and a range are lent, Silicon tells them apart only from the permission sum, and it no longer can once the local's chunk has been partly exhaled by an earlier atom. So which lend fails follows the order of the callee's atoms.

## The five shapes asked for: all verify at base, with and without naming
| row | programs | note |
|---|---|---|
| (i) cell and range, both parameters, lent together | `i_own`, `i_rd` | the method's entry split compares the two parameters |
| (ii) range lent alone, a local passed to `init` before / never passed | `ii_own`, `ii_rd`; `y_range_own`, `_rd` | |
| (iii) `owns(*p)` with `&k` / alone beside a local | `iii_both`, `iii_alone`; `y_cell_own` | |
| (iv) the same with `reads(*p)` | `iv_both`, `iv_alone`; `y_cell_rd` | |
| (v) two atoms over one object | `v_whole`, `v_part`, `v_addr` (`owns(p->a) && owns(p->b)`) | `owns(p[0]) && owns(p[1])` and a cell beside a range of one parameter are refused by the base |
| also | `x_cell_by_range`, `x_range_by_cell`, `x_cell_by_cell`, `x_cell_by_two`, `x_rd_by_cell` (one lent, another parameter's atom held), cell analogues `c_m4e`, `c_m4f`, `c_m9`, a global's cell after a local's range | |

With the cap added, all 27 of these `.cap` runs still verify (the last on the global, which is outside the rule), so no lost verdict was seen. Twins were run only for the two shapes an edit mends.

## Files changed by the cap (beyond item 1's naming)
`t-a/corpus2.py S/base/vpr` (text estimate over 19,893 files): **ranges only 668 files** (1,672 lends); **cells and ranges 1,462 files** (822 of them have a capped cell lend; 1,136 cell lends). These differ from report 1's "about 1,090", which missed lends inside the minima of `reads` sites and member atoms; use these.

## For the code
- A parameter's atom for the cap is any of its atoms whatever the path: `owns(p->a)` caps a lend of `lvloc(block_of(p))` (`v_whole`, `v_part`, verified).
- `z_range_k_own` and `w_localrange_cell_own` should be Part A's tests, each with a twin above. E19's entry programs do not cover the cell case.
