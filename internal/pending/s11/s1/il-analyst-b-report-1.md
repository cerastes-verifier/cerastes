# il-analyst-b report 1: table T-B (S11 session 1, Part B step 1)

W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11, S = W/build/s11/s1. [R] = read in code or output
produced this session; [I] = inferred. Line numbers: `src/vir/lower.cpp` as Part A froze it (`sha256sum -c
S/frozen/a1/SRC.SHA256SUMS`: all OK).

## Outcome

- **No stop.** At every site, every place of the other root is off where that root is null (19b's premise holds).
- **Row 3 fires for the value place against a heap array part (28282-28283, the non-whole `: apart` branch): a correct
  program that fails for the missing null test is constructed** (two: a parameter's part, a local's part). So by T-B
  that site takes 19b's form, `(h.hb != null) ==> apart`. Its premise is Audit B's.
- **This widens V-B beyond `S/lists/vb-prediction.txt`**: `S/tools/cut_lists.py` counts only lines that name a `.tok`
  slot or quantify over a part; this conjunct stands on value-place lines. By a script over `S/a1`: at least 5 programs
  outside the 47, and 6 self-test cases (list below). Re-cut the list before the proofs.
- One residual of another kind, outside T-B (receiver disjointness): confirmed, not proposed for the build.

## How searched [R]

`grep BinOp::Ne` over `src/vir/*.cpp *.h` (only `lower.cpp` has hits); a balanced-parenthesis script for every
`bin(..Ne|Eq..)`/`ne(..)` call whose argument text holds two `block_of`; `grep 'not_('` for negated `Eq` forms; every
assignment of a place guard (`gv`, `gl`, `gt`, `ha.guard`, `h.guard`) from 25950 on. A survey of the emitted
disjointness shapes in `S/a1/vpr` + `S/a1/st` (`S/il-analyst-b/survey.py`) was run; I did **not** map each emitted line
back to a site.

## Lines where a root's places are off when it is null [R]

| Kind of root | value `gv` | liveness `gl` | token `gt` | range place | array parts |
|---|---|---|---|---|---|
| parameter / derived key (`rootref != null`) | 26183 | 26186 (`= gv`) | 26218 | none | 26274, 26300 `ha.guard = gnull` |
| pointer local (`hb != null`; the param copy included) | 26526 (S11 cell: then `&& !tk`, 26532) | 26537 | 26588 | 26640 (`tp.gt && tk`, `tp.gt` begins with `gnull`) | 26666 `ha.guard = gnull` |

Later passes only `and_` onto these guards. A global's address has no `!= null` in `add_place` (never null). [I]: token
places come only from derived keys (`token_site` needs `via` non-empty, 26255-26275 region), never a global key.

## Table T-B

| # | Line | The two roots (this / other O) | O null? | Tested today | Row | What |
|---|---|---|---|---|---|---|
| 1 | 26224 `add_token` | derived key / an earlier derived key (a load, or the `eb_`/`lb_` pair of one global pointer) | yes | no | 1 | 19b's form |
| 2 | 26598-26605 heap token place `pl.gt` | pointer local / derived key or earlier pointer local | yes | only `whole_place` | 1 | 19b's form (the `?:` goes) |
| 3 | 28265-28271 part vs part (and range place) | part's root / `harrs[hj].hb` | yes | only `h.whole \|\| harrs[hj].whole` | 1 | 19b's form (the choice goes) |
| 4a | 28282-28283 value place vs part, non-whole | any value place (parameter, derived, local, **the S11 cell place**) / `h.hb` | yes | **no** | 3, program constructed | 19b's form, `O = h.hb` |
| 4b | 28283, whole | value place / whole-block part | yes | stands under `h.guard` | 2 | unchanged |
| 5 | 28205 value place vs array | O an array | no | n/a | 2 | unchanged |
| 6 | 28251 part vs array | O an array | no | n/a | 2 | unchanged |
| 7 | 27261, 27275 `written_array_checks` | written entries of the invariant, under `a.g && o.g` | a written atom's pointer is checked non-null by its own row [I] | under the sites' guards | 2 | unchanged |
| 8 | 31417, 31428, 31449 `wblock_part_distinct` | written part / value place (under `pl.gv`), array, heap part (under `h.guard`) | | under the other place's guard | 2 | unchanged |
| 9 | 31577 written site vs token place | under `pl.gt` | | yes, through `pl.gt` | 2 | unchanged (its lines gain the test through `gt`) |
| 10 | 31732 `wblocks_distinct`; 31923 site vs owner | | | both null-tested already (`live` = `ov != null`/held) | - | unchanged |

Not `Ne`, listed for completeness, all unchanged: 26482 `ad_` (null-tested), owners' `dup_` and `owner_place_now`
(null-tested), 32600/32635 `owner_pair_rows` (under the carriers' guards), the negated range hits (residual 3, T-C).
`Ne` over two blocks outside the loop's lowering: 7561 (pointer comparison), 8009 (array copy), 10701
(`separation_rows`: called for calls and returns only, 10818, 10906). The leak row has no conjunct of its own: it reads
`pl.gt` (31189). Liveness (`lvloc`) disjointness is already null-tested between roots (26203, 26552); against cells and
arrays (26749, 28213) O is not null. Case splits use `Eq` and do not change.

## The probe (row 3)  [R]

Files in `S/il-analyst-b/p28/`; binaries `frozen/a1` (and `frozen/base`); each program unit has no `int` array, so
this is a false alarm that predates S11.

| Program | base | a1 | hand edit: only the part conjunct gets `(s != null) ==>` | vacuity |
|---|---|---|---|---|
| `a_param_null.c` (`owns(*x)`, `s == NULL \|\| owns_block(s)`, `struct buf { int a[4]; }`; loop writes `*x`, `s->a[0]` under `s != NULL`; `free(s)`) | `:16 permission` writes `*x` (c23) | same (c23, c++20) | `a_new.vpr` verified 6.70 s | `a_vac`: `assert false` reported |
| `b_local_null.c` (`x = malloc`, `s` a local that may stay null) | `:24 permission` | same | `b_new.vpr` verified 9.04 s | `b_vac`: reported |
| `a_param_nonnull.c`, `b_local_nonnull.c` (controls, `s` never null) | - | verified | - | - |

Why: `block_of(x) != block_of(loc(member(null, 0), 0))` is not provable, so `x`'s place is off and the loop loses `*x`.

Part against part (row 1) today: `d_part_beside_part.c` (two `struct buf`, one nullable) **verifies** on a1, because
member blocks are told apart by their parents. So 19b's change there gave back nothing in that shape; a `s11b_*` case
"a part beside a null root" that fails before and verifies after must be the cell-against-part shape (`a`/`b` above).

## V-B beyond the prediction (site 4a)  [R by script `S/il-analyst-b/part_sites2.py`; a heuristic, a lower bound]

Programs with a value-place invariant naming a heap part without the test: 7, of which 2 are already predicted
(`heap_array_loop_struct_part_maybe_null_order.c`, `negative/struct_array_loop_owner_member_reassign_false_alarm.c`) and
**5 are not**: `heap_array_loop_struct_part_maybe_null.c`, its `_false_check`, `struct_array_loop_owner_member.c`,
`negative/struct_array_loop_owner_member_free.c`, `negative/struct_array_loop_marked_closure_unwritten.c`. Self-test
cases: `e1e2d_loop_owner_member{,_give_away_fail,_unnamed_give_away_fail,_vacuity}`,
`s11a_beside_array_part{,_vacuity}`. The false alarm
`struct_array_loop_owner_member_reassign_false_alarm.c` is in the changed set: it must still fail (else stop).

## Outside T-B: receiver disjointness against a null root's member (26198, 26548)  [R]

`e_recv_two_locals.c` (`struct pair *p` maybe null declared before `int *x = malloc(..)`; the loop writes `p->a` under
`p != NULL` and `*x`): `:29 permission` writes `*x` on base and a1; `p` never null (`e_control.c`) verifies; a hand edit
`(p != null) ==>` on `x != loc(member(p, k), 0)` verifies (`e_new.vpr`, 11.45 s; no vacuity twin run). It is not a
block disjointness, 19b's text and V-B's rule do not cover it, and `m8.md` does not name it. **I would not build it:**
one line in `notes/m8.md` beside the residuals, the owner told at the close.

## Decisions for the orchestrator

1. Take row 3 at 28282 (my recommendation: yes, the program is constructed, as T-B says), and have record 0065 item
   19b name "the value place against a heap array part" beside the other sites before code.
2. Re-cut `vb-prediction.txt` with that site (edg-backend: `cut_lists.py`'s filter also takes invariant lines whose
   other side is a heap part's first slot), or accept the 5 as "changed, outside the list, meets the rule".
3. The receiver residual: `m8.md` line (my recommendation), or ask.

No `src/` edit, nothing staged. Verifier runs: one at a time, all finished; no process of mine is left.
