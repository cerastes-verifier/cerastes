# T-Q survey: who writes a read-only block's share (src/vir/lower.cpp, base 9591cb2729 + session 2; il-analyst-4, 2026-12-29)

## Can a function that holds a `const` array and keeps a share return?  NO (except the entry).
- `held_group_rows` (16548) puts the group at `write / 2` in `requires` (40676) AND `ensures` (40694) of every non-entry holder;
  `literal_returns` (31021) asserts the value/flag and liveness rows at every `return` ("does not give back the share", 31035); the entry has none.
- Probe il-analyst-4/q/a_ret.c: `error: permission: `f` does not give back the share of the read-only array `K``.  k_abort.c (ends in `abort()`): verified.
- Read predicates on a `const` object are refused (l_pred.c), so nothing gives a kept share back.
- So a correct program of F1/F2 is `main`, or a function that never returns.  `while (1)` needs a measure (e_noret_loop.c).

## Every place that writes the share
| place | where | at every slot `write / 2` after a keep? |
|---|---|---|
| `program_start` | 2185 | ensures, once |
| `requires`/`ensures` of a holder | 40673 to 40697, rows `read_only_group_rows` | entry contract / return: yes (the return fails: correct) |
| `held_group_call_rows` | 22608, called 24600 | yes, only for a callee that HOLDS the block: `permission` (intended) |
| `literal_returns` | 31021 | yes, `permission` |
| loop group rows | 36289 to 36293 (`held_group_rows`, `auto_invariant`), gate `loop_carries_groups` 16567 | YES, as an `internal` row: **exit 3 "cerastes bug"** |
| loop place snapshots less the groups' shares | 35798 (`held_groups`), 16745 | amounts of the place's own; not a demand |
| `call_atoms` lend-or-hold (`gp_lend`, `held_now`) | 23707, 23778 to 23989 | a lend's amount, not a group demand |
| `may_be_read_only` | 14241, used 23194 | a base that may be read-only keeps the FIRST slot's amount (`first/2`) |

## Forms measured (probes: il-analyst-4/q/; base = p4)
- F1 (call, `main`): ONE keep verifies (b_main_call.c: the lend is half the first slot, K[1] has a quarter). TWO keeps of a non-first element: `permission` (b2_main_call.c).  `peek(&K[2], 2)`: verified.
- F2: not only a loop over the array.  ANY loop that touches memory in a holder after ANY keep of ANY read-only share is exit 3: a loop over K (c_main_loop.c, one keep),
  over an unrelated local array (g2_loop_other.c), writing a global after a keep of a `const int` (n_loop_other_field.c), over a string literal (j2_lit.c), with the keep INSIDE the body
  (o_body_keep.c, the back edge), and in a non-entry function that is wrong anyway (a_const_loop.c: should be `permission`).
- F3 (parameter range beside a read-only block of the type): out by item 6's time rule, clause (a), whatever Q does; nothing built.
- F4 (structure copy): `const` structure and `const` array of structures after two keeps of one member: verified (i_copy.c).  No refused copy found.
- F5 (literal lends): unchanged (question 1914); but a LOOP after a keep of a literal element is exit 3 as above.
