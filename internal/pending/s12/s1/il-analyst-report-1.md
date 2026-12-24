# il-analyst report 1: T-A (read only; 16:11 to 16:32Z)

No source file changed. Tree at `8ad68eb3`. `L` = `src/vir/lower.cpp`. [R] = read or run in this session, [I] = inferred.

## Outcome: row 1 of T-A applies. 7a can be built as written; no stop.

No row's text reads loop state; there is one writer of `goto l_end`; no pass depends on a row's place. Every local the moved rows assign is
assigned before its reads, with two vacuous exceptions that are the same as today (section 2, "Qualifications").

## Functions (for the record)

`ret` 22743; `scope_end` 6009; `array_scope_exit` 6216; `scope_exit` 6327; `owners_exit` 5770 (`ending_row` 4666/4672, `returned_owners` 5732);
`emit_assert`, `emit_ending_assert` 21205, `emit_marked_row` 6081; the two `wf_expr` row blocks in `ret` (22779 to 22808); `postconditions` 25053;
`literal_returns` 25012; `atom_returns` 23295; `range_returns` 23995; `block_returns` 24885 (`block_rows` 9554); `instance_returns` 10857
(`separation_rows` 10692, `instance_rows` 10594, `fold_on_demand` 10419, `null_instance_fold` 10337, `payload_rows`); `getter_frame_rows` 11000.
I read atom_returns 23295 to 24290 in full, 23800 to 24080 included [R].

## 1. Loop state: none is read [R]

Method: a name-based call graph of `L` (`S/il-analyst/callgraph.py`, `q2.py`, `q3.py`) from the rows after the value, then every use of each member.
Two edges are cut, each for a stated reason:
- `call()` (19973): a call in a contract is refused (`check.cpp` 9655 to 9657), and `getter_frame_rows` lowers only a `Formal`/`Result` argument (11017 on).
- `result_splits` (23014, reads `active_w_` 23042 and `active_lbs_` 23080): from `mem_read` only past `track_mem()` = `in_full_ && cmode_ == CMode::None`
  (15889 to 15892). At a statement `in_full_` is false (set 22051, restored 22127), and the clause and atom rows run in `CMode::Ret`.

With those cut, no function on the path uses `loop_stack_`, `cur_loop_`, `active_w_`, `active_lbs_`, `framed_ghosts_`, `hs_ghost_`, `heap_entry_`,
`heap_holders_`, `heap_arrs_`, `loop_owner_ids_`, `loop_owner_list_`, `wsite_vars_`, `wsite_keys_`.
- `loop_stack_` is read at 10730, 10743, 10747, 10846 (all `instance_call_rows`, from `call()`) and 26321 (loop places). The return's fold at 10923
  passes `second_of_its_predicate` alone.
- Members a loop also writes that the path does read: `cmode_`, `cf_` (under `CtxSave`, 11397) and `inv_places_`/`ranges_`/`arrays_`/`harrs_`/
  `loop_stmt_` (set 29915 to 29926, restored 30080 to 30084): all restored before the body is lowered (30220). `derived_`, `derived_count_` are a key
  memo filled in construction order. `fn_`: the path reads `f`, `flagged`, `garrays`, `gowners`, `ntemp`, `scopes`, `snapshots`, `temps`, `var_names`.

## 2. Viper locals the moved rows assign [R]

| Local | Assigned at | Read by |
|---|---|---|
| `t__<n>` (array member of a struct local in a scope left) | `scope_exit` 6357, 6358 | the rows that follow in the same member's block |
| `t__<n>` (array part of a struct atom) | `atom_returns` 23781, 23782 | the rows that follow |
| `t__<n>` (array block of an `owns_block` site) | `block_returns` 24941, 24942, `assign_guarded` 22156 | the rows that follow, under the site's guard |
| `out_<n>` (a partnerless output amount) | `atom_returns` 23523 | the next row, and the method's `ensures` at exit (34174) |
| `exm_L<n>__0` | `instance_returns` 10967 | the leak row after `label l_end` (24471 to 24479) |

Nothing else assigns. The temporaries that quantifier lowering takes in a contract (15283, 35818) sit in obligations of a scratch `Full` that is
dropped: declared, never assigned, unchanged by the move [R `pure_full` 33384 checks effects only].

**Read by moved rows, assigned in the loop by the value's rows:** `res` and the `res_<leaf>` names only; the value's own temporaries are not read
by any contract row [I, from `contract_env()`]. Locals the body assigns (formals, `held_*` ghosts, cells) keep their values on the out-edge:
`Executor.scala` 96 to 107 `handleOutEdge` replaces `h` and `invariantContexts` only, not the store [R].

**Qualifications, both as today (the orchestrator judges them against the row's wording):**
1. A guarded block site: `if (g) { t__n := ... }`, then `assert g ==> rows(t__n)` or the rows inside `if (g)`. On `!g` the name occurs only in a vacuous
   implication.
2. A `noreturn` function's `return` (and a non-void fall-through) does not run `postconditions`, so `out_`/`exm_L` are unassigned there, after
   `assert false`.

**Corpus evidence** (`S/il-analyst/locals.py`; the planning's `move_ret.py` over the 113 baseline programs of `S/base/vpr`, the 37 self-test ones of
`S/base/st`, and spike1/3): the only local any landing assigns is `exm_L0__0` (F1, F2), read by the leak row alone. No landing assigns a `t__` or an
`out_`: **those three `t__` paths and `out_` are not exercised by any V-1 program.** Suggested for the `s12_*` cases: a struct local with an array
member, an `ensures` `owns_block` of an array block under a guard, and a partnerless `reads` output, each at a `return` in a loop.

## 3. Positions [R]

Every row's `meta` takes `at` = `s.loc`, the `return` (`ret` passes it to `scope_end` and `postconditions`; every `meta(`/`perm_meta`/`internal`/
`cat_meta` on the path uses `at`). `report_at_` (3600) is set only inside a `ReportAt` node (17371 to 17383), which no emitted row on this path is in.
What differs is the **note** (the `ensures` clause, on `permission`/`postcondition` rows). `exhale` and `:=` lines have no map entry.
Checked on the maps: every non-empty landing of the 37 self-test and 113 corpus programs has one C position, except as in the finding below.
9a (5) as written holds; no row outside the `return`'s position.

**Empty landings exist:** 14 of the 113 (returns in predicate loops with no end rows) get `label l_ret__<k>` directly followed by `goto l_end`.
9a (4)/(5) and `lint_return_landings` must admit an empty landing. [R: 12 by `move_ret`, plus the 2 below]

## 4. The other checks [R]

- **Writers of `goto l_end`:** one, `ret` 22812 to 22813 (`kEndLabel`, 208; the label at 34479). The other gotos go through `jump()` 22512 with
  `l_brk__`, `l_cont__`, `l_case__`, `l_default__`, `l_user_` names.
- **`loop_stack_` at a function's start:** pushed at 28234 (after the `DoOnce` exit, 28211 to 28215), popped at 28249 (error exit) and 30480; no
  other exit between (the `return`s there are in lambdas). `fn_ = Fn {}` (34012) does not reset it; it is balanced. A lemma holds no loop.
- **Passes:** `check_poison` 1072 recurses over `out_.methods[].body`, `check_cycles` 2618 likewise: both after the push. `emit.cpp` prints in order and
  keys the map by printed line (196 to 222). `report.cpp` 221 to 235 sorts by C position and removes duplicates. `drop_assert` counts at construction
  (6083, 21196, 21207). The only readers of earlier statements: `case_split_once` 27326 (no moved row is a case split) and `scope_exit`'s
  `out.back()` 6425 (a statement it has just pushed).
- **`selftest.cpp` 1876 to 1897:** `fails` = (emitted Viper line, `cat:reason`) pairs, **sorted by line**; header = doc line plus one
  `// expect: error <cat:reason> @ L<line + header lines>` each. So a move can reorder header lines, not only renumber them: `unland.py` should
  compare after re-sorting by the new numbers. On today's 37 cases (2 have more than one expectation) no order changes.

## Finding: the planning's `move_ret.py` mis-moved two programs (the design is not affected)

`tests/memory/own_list_loop_handover_then_return.c` (both modes), source lines 36 to 38 `if (i == 1) { consume(m); return; }`: the tool moved the
rows of `consume(m);`, **the call included** (`f_consume__1(v_m__1)` in the landing; positions 37:14 and 37:15, the `return` is line 38). Its rule for
a `void` return takes the preceding rows of the same C line when the `return` has none of its own. So the sweep's "keeps its expect lines" for these
two is for a different text. With the design the call stays in the loop and the landing is empty. T-U and the Silicon set cover them; a copy of
`move_ret.py` used by lint-owner for new-shape texts has this wrong shape for these two.

## Implementation note for Part A step 1

1. `struct Fn` (2664): `std::vector<std::vector<low::LStmt>> landings;` (k = index + 1; `fn_ = Fn {}` resets it).
2. `ret()`: `const size_t mark {out.size()};` after the value's `if`/`else`, before the scope loop. Everything down to `postconditions` stays as is and
   still writes into `out`: text, order, positions, temporary numbers and `out.back()` are unchanged by construction.
3. At the end: `loop_stack_.empty()` gives today's `goto l_end`. Otherwise move `[mark, end)` into `fn_.landings`, erase it from `out`, then
   `jump(out, "l_ret__" + std::to_string(fn_.landings.size()))`. Whatever M4.7 adds before the `goto` goes with the landing by the same cut.
4. Epilogue, between 34475 and 34476: if `!fn_.landings.empty()`: `jump(m.body, kEndLabel)`, then for each k `label(m.body, "l_ret__k")`, append the
   rows, `jump(m.body, kEndLabel)`. Then `label l_end` and `leak_row` as today; `out_.methods.push_back` (34511) comes later, so both passes see them.
5. An empty landing is still written (label and goto), so numbering and 9a (3) hold.
6. `noreturn`: the `assert false` of `ret()` is after the mark, so it lands; the fall-through's own stands before the one `goto l_end`.
7. `void`: the mark sits before `scope_end`; the fall-through's `scope_end`/`postconditions` stand before the one `goto l_end`.
8. `main`'s generated `return 0` is outside every loop: unchanged. `do { } while (0)` pushes nothing: a landing only inside a real loop.
