# edg-fork-m, report 3 (2026-12-24 04:51Z): the shift fix, lane C assembled, the upstream to-do

## Outcome
**`cerastes-m5b` = `dccb4db94c`** (worktree clean, not pushed, no trailer). Nothing ran on the box since report 2.

| commit | what |
|---|---|
| `c0ad499c44` | the merge of upstream |
| `268d528b50` | the shift fix (mine) |
| `1fb8e95a7b` | = `c74f21075d`, events in the front end's own text |
| `ffe55e1e63` | = `f18f613287`, implicit declarations |
| `97334f0491` | = `9c007cdd8a`, structured bindings |
| `dccb4db94c` | re-wrap of the paragraph in `ext_intf.rst` (mine; same words) |

## 1. The shift (`268d528b50`, `folding.c` `integer_operation_wraps`, 4 lines)
A signed `<<` of a non-negative value whose result is negative now wraps. No "shifts back" test is needed: if a bit leaves the representation, `shift_left_integer_value` already says so (`5 << 62`, `(1 << 62) << 2`); if none does, the result is exact, and it is negative only when the true value is at least 2^63.

**Proof, native [R]** (`$S/m/ppdiff.py`: `#if a op b` over edge values of both signednesses, `<<` and `>>` with counts 0 to 65, double shifts, `+ - * / %` over all pairs, negation; against Python integers; C23 and C++20; 18528 expressions, 5969 of them wrap):

| build | missed | reported without a wrap |
|---|---|---|
| 128-bit integers off (`INT128_EXTENSIONS_ALLOWED=0`, fixed point off), parent | **36 in each dialect, all `<<`** | 0 |
| the same, fixed | 0 | 0 |
| the same with a host-integer representation (`unsigned long long`), fixed (parent not built) | 0 | 0 |
| normal stock build, parent and fixed | 0 | 0 |

A line counts as refused also when it is refused by another error (shift count outside the width; in C++ "integer operation result is out of range").
- `GH-pp-wrap*.sft.c[pp]`: normal build all pass on parent and fix. 64-bit-only build: `GH-pp-wrap.sft.cpp` 0 of 4 -> 4 of 4.
- **`GH-pp-wrap-c.sft.c` still fails there (4 cases), and `GH-pp-wrap-ok` (4 cases)**: their other lines need `__int128` (literals "too large"); line 68, the shift, is now reported [R]. So `run2.sh M-32` will still show those 8; expected, listed in the to-do. The box run is **not run** yet.
- Part I's pending note: no line. "an evaluated ... operation whose result does not fit its type" covers it.

## 2. Lane C (before its audit) [R]
Three clean cherry-picks, authors and messages unchanged, each build 0 warnings. Each commit's tests (logs `$S/m/pick-<commit>.txt`):
| commit | on the parent | on itself (`cpfe` and `cpfe-cp`) |
|---|---|---|
| `c74f21075d` | 2 of 2 fail | all pass |
| `f18f613287` | 5 fail (the `-ok` file's 4 pass) | all pass |
| `9c007cdd8a` | 4 fail (the `-ok` file's 4 pass) | all pass |

The verifier's mode forced and all `GH-*` against `base-bin`: at the tip, after lane O.

## 3. The upstream to-do (`$S/m/upstream-section.md`)
- The `legacy` crash is recorded.
- **The lost `)` is upstream's** [R: `git archive` of `edgcpp/main` `6c9d69db9f`, built with `-DRECORD_MACROS_IN_IL=1`]: `cpfe-cp --gnu_version=150000` writes `#define VA(__VA_ARGS__...) 0 __VA_OPT__(+ __COUNTER__`, also `#define G(a,__VA_ARGS__...) a __VA_OPT__(, __VA_ARGS__`, and the second pass says "missing closing parenthesis for __VA_OPT__". By CLAUDE.md a real upstream bug gets `internal/edg_bugs/NNNN-*.md`: not written (not a file of mine).
