# F1, loop reach by field (Opus, read-only)

Kept from the planning of M4.8 (2026-12-29); the agent's final report, unedited. Lines are of `6a648313a2`; nothing was built or run.

Line numbers are `W/src/vir/lower.cpp` unless a file is named. The four-way split in the earlier survey is nearly right, but the pins group differently (see c). Beyond the five pins, three self-test cases also flip.

**(a) The pins** (each a single error, both modes)

| Pin | Loop writes | `expect:` | Lost | Reason today |
|---|---|---|---|---|
| range_struct_loop_keep | `p[i].x`, `p` a parameter | postcondition L25 | `p[1].y == 3` | store records only field `int` (32484-32487); range leaf `y` has that field (32235) |
| array_struct_loop_keep | `v[i].x`, i from 1 | check L24 | `v[0].x == 0` | same field and same leaf (35007) |
| struct_array_loop_cell_store | `s.n` | check L24 | `s.a[2]` | `int` recorded; `s.a` tested by field only (35107) |
| struct_array_loop_store | `t.a[2]` | check L25 | `s.a[2]` | same; the object is not recorded |
| matrix_depth3_loop_reach | `wmat2(c[i])` | check L27 | `d[1][1][2]` | callee's `owns_range` adds its field (32409-32414); `d` tested at 35048 |

Emitted Viper exists under `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3/proof-js2/vpr/tests/memory/negative/` (I did not check its commit).
- In all five, the lost place has only `acc`, flag and range conjuncts. The missing one is `cell.v_int == old[lh_0](cell.v_int)`.
- range_struct line 94 is the last thing said of `y` besides its range: `... old[lh_0](loc(member(loc(block_of(p_p__0), k), 1), 0).d_int)) ==> ...d_int`.

**(b) Code map**

| Code | Role |
|---|---|
| `LoopWrites` 32072 | sets: `fields` (type suffix), `cells` (local ids), `globals`, `gleaves` (global id + member path), `unsaid` |
| `writes_in_expr` 32357, `writes_in` 32452 | classify stores and calls over the whole body, step and nested loops |
| `elem_array_var` 32336 | `a[i]`, `m[i][j]` by name go to `cells` |
| `note_global_member_write` 32288 | `g.x` goes to `gleaves`; false for locals |
| `range_places` 32089 | reach of parameter ranges: 32138, 32196, 32216, 32235, 32254 |
| `loop_places` 32908 | reach of cells and parameter places: 33751 |
| `loop` 34696 | reach of array places: 35007-35214; the comment at 34978 says no leaf-precise reach by name is built |
| Kept-value rows in `loop` | cells 36078, arrays 36212, ranges 36265, heap parts 36312, heap back edge 37016 |

How each write is classified:
- **`v[i].x`, `s.n`, `t.a[2]`, `p->x`, `*q`:** all by field.
- **Address-taken scalar assigned by name:** by object.
- **Call:** by field for each `requires` `owns`, `owns_range` or block site; by id for an atom on a global. The argument is never read.
- **Aliases:** handled by place guards (cells 33711-33735, arrays 35250-35275), not by the reach rule.

**(c) Refinements**

| Rule | Pins | Keeps when | Existing Viper that changes | Files, upper bound |
|---|---|---|---|---|
| A, named store | cell_store, loop_store | root local or full member path differs | loops storing to a member of a named local structure or array of structures, with another place of that field | 68 |
| B, member step through a pointer | range_struct | member indexes differ, compared from the innermost step (`member_inv`, prelude.cpp:220) | loops storing `p->x` or `p[i].x`, with another member of that type held | 269 + 44 |
| C, call | matrix_depth3 | argument is an address inside a named local, so only that local is reached | loops passing `&x`, `v` or `v[i]` to an owning callee | 153 |
| D, index | array_struct | index is below its entry value and only grows | loops storing `v[i].x` by name | 26 |

- Counts are a regex over the 2605 files with loops in `W/tests/memory`; A and B together are 367. Files that really change are fewer.
- **Check of the claim:** cell_store fits A or B. One named-store rule covers both `struct_array` pins, so no separate per-object rule is needed. The calls and index parts are right.
- **D is not reach by field.** A written quantified invariant is the route the pin itself names. Ask the owner whether D covers only structure leaves or also `a[i]` and `p[i]`.
- **Alternative for loop_store and matrix_depth3:** widen `struct_local_framed_in` (5816), which frames out unnamed, non-escaping structure locals but only those with an owning leaf. It changes many more programs.
- **Not pinned:** by my reading, `g[i].x` on a global array also goes by field, although the comment at 35181 says otherwise.

**(d) Lint and self-tests**

`W/scripts/lint_viper.py`:
- `_loop_conjunct` 17398, `index_row_problem` 14606, `loop_place_conjunct_problem` 22990; dispatched in `lint_quantified_rows` 23566 (at 23914).
- Framing readers: `loop_leaf_places` 21229, `loop_member_places` 21282, `_framing_problem` 21753.
- They check a row's form, not whether it should be there. A to C reuse existing forms, so I expect no lint change (inferred). D's extra antecedent is refused today.

Self-tests in `W/src/viper/`:
- Rule cases: `selftest_cases9.inc` 481-515, and files 34 to 38 and 110.
- **Flip beyond the pins:** `e1e2b_loop_param_place_same_field_fail` (35:938, by A), `e1e2c1_loop_values_lost_same_field_fail` (36:1259, by B), `e1e2b_loop_keep_false_alarm` (35:753, by D).

**(e) Traps**

1. Automatic conjuncts are checked at entry and back edge (`auto_invariant`, after 33760). A wrong keep therefore shows as an `internal` error, not a false proof (inferred).
2. Keep `fields` as it is and add a second, precise set. `fields` also feeds `need_lb` 32578, written atoms 33862-33983, `resolve_blocks` 38604 and `site_pointer_written` 38717.
3. Leave heap places coarse. Their back-edge value row is a user `permission` error (37016), so a body that frees and reallocates could gain a new false alarm.
4. `*q = ..` has no known path and must reach everything. A parameter place `*q` may itself be a member cell.
5. The same leaf through two pointers, or at two indexes, stays reached.
6. Structure copies, `ArrayZero`, `ArrayCopy` and `StoreE` must record every leaf path.
7. C: atoms through a load, block sites and pointer-variable arguments stay by field.
8. D: refuse unsigned indexes (wrap), an address-taken index, any other assignment to it (nested loop, step), and any second write to the leaf. Take the entry ghost per loop.
9. `break`, `continue` and `goto` need nothing new for A to C, because the whole body is scanned.
10. Silicon must prove the new conjuncts. `fqm_loop_write_sibling` (110:567) already proves one across an `int` sibling write. Probe `s.n` against `s.a`, and the call case, first.

**(f) Size: four rules, two pieces of work**

- **A, B and C: small to medium, one mechanism.** One write-target record (root, path), one recorder in the two `writes_in` functions, and one reach test replacing about a dozen sites. `ArrayPlace` and `RangePlace` need the full member path, since today they hold only the part after the slot.
- **D: new machinery, probably as large as A to C together.** It needs a growing-index analysis, an entry ghost, two new row forms, and lint rules with their twins.
- **Order:** A, B, C, then D separately.
- **Documents:** records 0043 item 11, 0063 item 10, 0064 items 10 and 13, and `memory.adoc` near 770.

### Critical Files for Implementation
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/vir/lower.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/scripts/lint_viper.py
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/viper/selftest_cases35.inc
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/viper/selftest_cases36.inc
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/internal/decisions/0064-arrays-of-structures-and-arrays-of-arrays.md
