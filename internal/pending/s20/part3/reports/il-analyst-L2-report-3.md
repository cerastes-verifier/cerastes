# il-analyst-L2 report 3: rule D applies on `c2`; d3b is frozen and re-proved on its changed texts

`S` = `build/s20/s1`, `L` = `S/il-analyst-L2`.

## Outcome [R]
`S/il-analyst-D/rule-d-final-onW.patch` applies on c2 without change. d3b = c2 + that patch: `refs/tmp/s20-s1-d3b` = aa59b23bbf, `S/frozen/d3b` (README last; `env.sh` beside it), worktree `S/f-wt` (keep it: its `include/` is compiled in). Nothing in `$W/src` changed by this job.
- `selftest_cases121.inc` and `selftest_cases122.inc` compile together; generation 6243 cases, 2012 rejections, 0 problems. `cases122` has no trigger needle: nothing to adjust.
- The trigger is c2's `row_triggers`: all 91 quantified `li_` lines in the changed texts have `{ ...v_T }` alone.
- **Regeneration against c2:** the 23 programs, C23 and C++20: 46 of 46 texts change, 226 lines added, 0 removed, every added line an `li_` line (`L/regen2.py`; `@ L` numbers normalised). Self-test: 20 old `.vpr` change by `li_` lines alone, 16 new, none gone; one `// expect:` header changes, `e1e2b_loop_keep_false_alarm` (error -> verified, the approved flip).
- **The 23 programs on the lane** (`L/v-c2.tsv`, `L/v-d3b.tsv`, same test files): the one verdict change is `negative/array_struct_loop_keep_false_alarm.c`, `check` L24 -> verified, both modes. No run past the limit; none not measured; 46 runs 558 s on c2, 560 s on d3b, longest 27 s.
- **Self-test files** (`L/st-both.tsv`, direct Silicon): the 36 as their headers on d3b; the 20 old ones also on c2 as c2's headers. No run past the limit; the 20 sum to 172 s on c2 and 179 s on d3b, longest run of the 36 is 13 s.
- The test flip of `array_struct_loop_keep_false_alarm.c` (its `expect:` line) is not in the patch and not made by me.

## Second critic: probes beside D's (`L/dprobe/`, C23, d3b) [R]
| program | what | result |
|---|---|---|
| R_param_index | a parameter as the index | verified (c2: `check`) |
| R_inner_steps_index | an inner loop that only moves `i` | verified: no exit 3, so it carries `i0 <= i` |
| R_inner_stores_at_index | an inner loop storing `v[i].x`, `i` not assigned in it | verified |
| R_do_cond_steps | `do .. while (++i < 4)` | verified |
| R_two_indices | `v[i].x` and `v[j].y` | verified |
| R_elem_with_array | `v[i] = s`, the structure holding `int a[2]` | verified (c2: `check`) |
| R_goto_into | a `goto` into the loop body (would skip the ghost's assignment) | refused, `unsupported_statement` |
| R_memset_elem | `memset(&v[i], ..)` on a structure element | refused, `byte_range` |
| W_pointer_below | also a store to `v[0].x` through a pointer | `check` |
| W_inner_resets | an inner loop sets `i = 0` | `check` |

## Second critic: the reading [R code unless marked]
No defect found. A write the walk misses or places too narrowly is an exit 3, never a wrong "verified": each line is a loop invariant Silicon proves, and nothing is assumed. The statement switch has no `default`, unknown kinds refuse, and conversions into unsigned types are checked (record 0022 item 3), so `v + c` cannot wrap. `writes_in` does not read `Stmt::keeps`/`walk` either.

What I would have written otherwise (none blocks):
1. `index_walk_call` rests on "every writer of a field adds a target with it" (`LoopWrites::field`). True today; one comment there would keep a later `fields.insert` from going past rule D unseen.
2. It looks at `one.cells`, `one.globals`, `one.targets`, `one.opaque`, not at `gleaves` or `unsaid`. I find no way to reach an array of structures by either (`gleaves` are leaves of a structure global; a `const` leaf has no store, so no index) [I]; the comment does not say why they are left out.
3. The walk runs once per leaf per place over the whole loop, and runs `writes_in_expr` again for every call on each: leaves x loop size, again for each enclosing loop. No time shows it here (46 texts generated in seconds); it would on a large structure in a deep nest [I].
4. Not read line by line: `selftest_cases122.inc`.

## Counsel calls
None.
