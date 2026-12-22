# il-analyst-c report 1 (M4.7 s3): the spike S62 (b)

## Outcome against the plan's table (row (b): "within 10 s -> items 9 and 10; the index does not split -> pin")
**Every verdict is inside the table. The time bound is not met by every shape, so read it before building.** [R]
- All 25 positives verify; all 41 twins fail at their intended row. The index **does** split: a `const` table read at a symbolic index and called verifies at 2, 8 and 16
  functions, straight-line and in a loop, so the "pin / tell the user to test the index" branch is not taken.
- Times are on a loaded machine (load average 18 to 27, other sessions; not my runs). Global `const` tables of 2, 8, 16: 7.4, 8.4, 10.5 s wall (Silicon 9.86 s for 16).
- **Over 10 s:** a **local** `const` table of 16: 37.0 s (Silicon 36.4 s). The same program as a plain `const int` table with no function pointer and no dispatcher
  takes Silicon 37.5 s (`c/ctl_int16_local.c`): it is the cost of today's local integer table (record 0075), not of this row. Local 8: 13.3 s wall.
- Some other positives took 10 to 16.6 s in one run (`copy` 16.6, `pred` 15.5, `mut16` 14.5, `mut8` 11.9, `contract_member` 11.5, `atoms` 11.3, `static` 11.1).
  Reruns alone at load ~20: Silicon `copy` 12.0, `pred` 11.2 s. The same emissions left with integer cells and range facts (`ctl_*`): 12.8 and 11.3 s (the second fails its call, having no clause); Silicon `mut16` 13.9 against 12.1 s.
  [I] load, not the `fn_` cells; no unloaded measurement was possible.
- My recommendation [I]: treat as inside the table and build items 9 and 10; if the 37 s matters, it is a question about record 0075's local tables (all integer tables), not about this row. The stop-rule call is yours.

## Method [R]
- C programs (`tools/gen.py`, output `c/`) write the pointer as `typedef unsigned long long fp_t` (a type nothing else there has), conversion numbers as literals, and
  `fnptr_call_k` / `fnptr_ext_k` as C functions carrying a contract type's contract (`requires 0 <= x <= 100`, `ensures x <= r <= 200`), plus a second one with `owns(*p)` and `cerastes_old`.
- cerastes's own emission (`tools/emit.sh`: `cerastes verify --std=c23 --keep-vpr` with `--cerastes_verify_selftest=silicon_timeout`), on a copy of `build/cerastes`.
- `tools/edit.py` then renames the cells to `v_fn_0_step: Int` / `d_fn_0_step` and removes **every** range fact and range row on such a value (552 replacements over the 66 programs; none left). Zero is null.
- Silicon as record 0011 item 11 (`tools/run.sh`); `tools/rows.py` maps each error to the C line; all rows in `logs/rows.txt`.
- **Hand splice for the predicate (722 (b)):** `&& (loc(member(p, 0), 0).v_fn_0_step != 0)` added to the predicate body, and an `assert` of it on each `fold`'s own line.
- **Limits of the evidence:** C23 only (no C++); the dispatchers are ordinary functions (no `function-type` override, no escaped `static` locals' atoms; S62 (a) and Parts A, X cover those); not the real encoder, `check.cpp` or lint.

## Results [R] (seconds wall, one run each; L<n> is the failing line of `c/<name>.c`)
| Shape | Positive | Twins that fail, each at its row |
|---|---|---|
| member, automatic | `auto` 8.8 | null not tested: precondition; value beyond the type: check |
| member, through a parameter `owns(*s)` | `param` 8.5 | wrong test: precondition |
| member, `ensures s->cb != 0` / `requires` it | `contract_member` 11.5 | caller's member is zero: precondition |
| member, global structure | `gstruct` 6.6 | zero member called: precondition; wrong value: check |
| member, heap `malloc` | `malloc` 6.9 | read before written: **uninitialized**; wrong test: precondition |
| member, heap `calloc` (zero is null) | `calloc` 7.2 (`p->cb == 0` proved) | call without the test: precondition; `p->cb != 0` claimed: check |
| member read before written, automatic | `member_uninit` 6.3 | **uninitialized** |
| global `= f`, `e2 = f` external, `e` unknown | `global` 7.5 | `= 0`: precondition; unknown `e` called untested: precondition; wrong value: check |
| `static` local | `static` 11.1 | a path leaves it null: precondition |
| `fp_t *pp`: `reads(*pp)`, `owns(*pp)`, address-taken local | `pp` 7.9 | callee without `*pp != 0`; caller passes null: precondition; wrong value: check |
| structure copy `b = *p`, `*q = *p`, `c = a` | `copy` 16.6 (12.0 rerun) | wrong test: precondition; wrong value: check |
| callback owning `*p`, in a structure | `atoms` 11.3 | wrong test: precondition; value the type does not say: check |
| predicate with `h->cb != NULL`, getter, unfold, call, fold | `pred` 15.5 (11.2 rerun) | **no clause: precondition at the call**; fold of null / of `calloc`'s zero: the clause's row; fold unwritten: uninitialized + the clause's row; `mk(0)`: precondition; getter value: check |
| `const` table 2 (global / local) | `tab2` 7.4 / `tab2_local` 7.3 | hole: precondition; `i <= N`: out-of-bounds; value: check; hole with `if (tab[i] != 0)` verifies 7.2 |
| `const` table 8 | `tab8` 8.4 / `tab8_local` 13.3 | hole: precondition (16.4, local 21.4); bound: out-of-bounds; hole tested verifies 10.0 |
| `const` table 16 | `tab16` 10.5 / `tab16_local` **37.0** | hole: precondition; bound: out-of-bounds; value: check; hole tested verifies 10.7 |
| mutable table 8, quantifier over `t[k] != 0` | `mut8` 11.9, written non-null 9.4 | no quantifier: precondition at the call; hole, or `tab[2] = 0`: precondition of the reader |
| mutable table 16 | `mut16` 14.5 | hole: precondition |

- Vacuity [R]: `assert false` added at the end of every method with a body in 16 positives (`fn/vac_*.vpr`): each fails once per added line (4/4 to 20/20). Loop bodies were not probed.
- `tab*` literal, symbolic and loop calls are three functions of one program; the 16-branch dispatcher adds nothing measurable (`tab16` 9.86 s Silicon against 9.68 s for `ctl_int16`, no dispatcher).

## What the real lowering must do, seen here
1. The value clause's row at `fold` needs a user category and its own map entry. My splice shares the `fold` line's entry, which is `internal` (it would print as a cerastes bug). Without the row Viper's own `fold` check is the only guard.
2. The unknown global's `program_start` row and every leaf row must have **no** range conjunct for `fn_` (my edit leaves `true`; the lowering should emit nothing: the lint's `leaf_value` must accept that).
3. Not covered by this spike: the value clause under a guard or in a recursive predicate; a predicate with a clause is not `plain()`, which refuses some getter positions (s2 `il-analyst-report-2.md`); a nested or array member (Part R); an integer local table over 16.

## The lint for `fn_` cells (read, not built; current `scripts/lint_viper.py`; from s1 `lint-owner-report-1.md` section 2)
- L22172 `FNPTR_FIELD_RE`, used at L23151: refuses every `fn_` field. Part C replaces it: `v_fn_` declared `Int`, `d_fn_` `Bool`, `v_ptr_fn_` `Ref` (`_leaf_kind` already says `ptr` for that).
- L4865 `_leaf_kind` returns `int` for `fn_`: the heap views (`view_problem`, L4875) would want a range line. It needs a kind `fn`: no range row; zero `0` (`zero_literal` L1757 goes by field type: right already).
- **Silent direction** (a range on `fn_` accepted, in trusted rows too): L1796 `_own_int_range` via L1806 `leaf_value`, L11705 `_std_type_range`, L13141 `_block_type_range`, L14119 `_type_range_problem`, L17349 `lint_integer_range_consistency`: each must refuse; a known literal must be >= 0.
- **Loud direction:** `leaf_value` must accept an unknown `fn_` leaf with no value conjunct; L6085 `pred_body_problem` (leaf-type list at L6249) refuses an `fn_` leaf and has no `!= 0` conjunct over an own leaf; L22481 (`ranges_of`) knows only `enum_`.
- [I] Method names `alloc_fn_...`, `alloc_arr_fn_...` need nothing (s1 report: suffixes are split against declared fields). Not run: the lint on any spike file.

## Housekeeping [R]
- Silicon: never more than 2 at once (about 110 runs); no run timed out or was killed; no `java` of mine is left; nothing changed outside `part-c/spike/` and this report.
- One command of mine was denied by the built-in check (an `rm -f` with a wildcard after `cd`): nothing in it ran; I reissued it without the removal. Nothing was deleted by me except empty Silicon temp directories.
- Two positives failed on their first emission through my own programs (an `ensures` that did not keep `s->data`, and one that did not keep `holder_v(h)`): correct behaviour, programs fixed, rerun.

Files: `build/m4.7/s3/part-c/spike/{tools,c,vpr,fn,logs}`.
