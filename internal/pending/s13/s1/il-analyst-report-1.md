# il-analyst report 1: table T-F (15:07Z, 2026-12-24)

**Outcome: T-F holds no stop. `open_nodes` >= 2 in 98 programs (C23), the same 98 in C++20: the planning's 85, less 2, plus 15.** [R]
Added positives that run in Silicon before Commit 1 (4): `tests/memory/own_list_loop_alias_site_consumed.c` (d=2), `own_tree_adopt_left.c` (d=2), `own_tree_one_child.c` (d=2), `own_tree_two_children.c` (**d=3**).

## Method [R]
- `open_nodes` as drafted in a side tree (`il-analyst/wt`, HEAD, its own build) with a debug print in `fold_on_demand` (`il-analyst/tf-debug.patch`); regeneration through the hook over every test file that names "owning" (any case; 1673 files, 2762 Viper files).
- Those 2762 files are byte for byte the frozen baseline's (`base/vpr`): same=2762, diff=0, missing=0.
- The planning's rule (`il-analyst/deepen_rule.py`, deepen5's depth: openers (i), less frees) over the same Viper gives its numbers exactly: 563 C23 programs hold a fold on demand, 85 have d >= 2. The log names the same 563; all 2396 methods match by name in both directions.
- In the 83 programs of both lists, **no method's d differs** from the planning's (0 of them), and (i) alone gives it.

## Falls out (2): d stays 1, so their Viper is today's [R]
`negative/own_list_loop_continue_skips_free.c`, `own_list_loop_continue_for_skips_free.c` (both `leak` L21; model 2, record 1). `n = next` stands twice inside a loop whose body calls `free(n)`: the record says such a definition counts nothing; the model subtracted one per `free` call. The record's own rule, not a fifth opener.

## Added (15), by the first opener that suffices (record order) [R]
- (i), 1: `own_tree_rec_assign_param.c` (must-fail `termination` L31; `tree_reassign` d=2): `t` has two definitions, its `free(t)` is outside any loop, which the model subtracted. **It is near item 18's/D5's listed limit (a measure before a recursive call): run it.**
- (ii), 7: `own_list_loop_alias_site_consumed.c` (positive, d=2), `own_list_loop_alias_site_consumed_post.c`, `own_tree_adopt_left.c` (positive, d=2), `own_tree_adopt_left_drops_child.c`, `own_tree_adopt_left_no_store.c`, `own_tree_adopt_overwrites_left.c`, `own_tree_site_same_twice.c`
- (iii), 7: `own_tree_one_child.c` (positive, d=2), `own_tree_two_children.c` (positive, d=3), `own_tree_two_children_same_leaf.c`, `own_tree_leaf_right_set.c`, `own_tree_member_order_right_set.c`, `own_tree_one_child_post_wrong.c`, `own_tree_release_with_child.c`
- (iv): no corpus program needs it (the planning's `programs/two_new.c` would).

## Per program (C23; C++20 has the identical sets), with `d` per method and the opener counts
`ii`/`iii`/`iv` below are cumulative columns: ii = (i)+(ii), iii = (i)..(iii), iv = (i)+(iv); n = all.
```
== c23: programs with a fold on demand: model 563, log 563; model d>=2: 85; open_nodes d>=2: 98
   only in model (falls out): 2
     - tests/memory/negative/own_list_loop_continue_for_skips_free.c | error leak @ L21 | model {'f_cont_for__1': 2} | new {'cont_for': (1, 1)}
     - tests/memory/negative/own_list_loop_continue_skips_free.c | error leak @ L21 | model {'f_cont_dispose__1': 2} | new {'cont_dispose': (1, 1)}
   added: 15
     + tests/memory/negative/own_list_loop_alias_site_consumed_post.c | (ii),(iii) | FAIL error permission @ L29 | node_dispose_all:d=2[i=1,ii=2,iii=2,iv=1,n=2]
     + tests/memory/negative/own_tree_adopt_left_drops_child.c | (ii),(iii) | FAIL error leak @ L21 | tree_adopt_left:d=2[i=0,ii=2,iii=2,iv=0,n=2]
     + tests/memory/negative/own_tree_adopt_left_no_store.c | (ii),(iii) | FAIL error postcondition @ L21 | tree_adopt_left:d=2[i=0,ii=2,iii=2,iv=0,n=2]
     + tests/memory/negative/own_tree_adopt_overwrites_left.c | (ii),(iii) | FAIL error leak @ L20 | tree_adopt_left:d=2[i=1,ii=2,iii=2,iv=1,n=2]
     + tests/memory/negative/own_tree_leaf_right_set.c | (iii) | FAIL error postcondition @ L39 | tree_leaf:d=2[i=1,ii=1,iii=2,iv=1,n=2]
     + tests/memory/negative/own_tree_member_order_right_set.c | (iii) | FAIL error postcondition @ L41 | tree_leaf:d=2[i=1,ii=1,iii=2,iv=1,n=2]
     + tests/memory/negative/own_tree_one_child_post_wrong.c | (iii) | FAIL error postcondition @ L39 | tree_with_left:d=2[i=1,ii=1,iii=2,iv=1,n=2]
     + tests/memory/negative/own_tree_rec_assign_param.c | (i)-rule,(ii),(iii),(iv) | FAIL error termination @ L31 | tree_reassign:d=2[i=2,ii=2,iii=2,iv=2,n=2]
     + tests/memory/negative/own_tree_release_with_child.c | (iii) | FAIL error precondition @ L51 | tree_with_left:d=2[i=1,ii=1,iii=2,iv=1,n=2]
     + tests/memory/negative/own_tree_site_same_twice.c | (ii),(iii) | FAIL error permission @ L27 | tree_touch_both:d=2[i=0,ii=2,iii=2,iv=0,n=2]
     + tests/memory/negative/own_tree_two_children_same_leaf.c | (iii) | FAIL error permission @ L39 | tree_with_both:d=2[i=1,ii=1,iii=2,iv=1,n=2]
     + tests/memory/own_list_loop_alias_site_consumed.c | (ii),(iii) | POS verified; native-ok | node_dispose_all:d=2[i=1,ii=2,iii=2,iv=1,n=2]
     + tests/memory/own_tree_adopt_left.c | (ii),(iii) | POS verified; native-ok | tree_adopt_left:d=2[i=1,ii=2,iii=2,iv=1,n=2]
     + tests/memory/own_tree_one_child.c | (iii) | POS verified; native-ok | tree_with_left:d=2[i=1,ii=1,iii=2,iv=1,n=2]
     + tests/memory/own_tree_two_children.c | (iii) | POS verified; native-ok | tree_with_both:d=3[i=1,ii=1,iii=3,iv=1,n=3]
   added by: {'(ii),(iii)': 7, '(iii)': 7, '(i)-rule,(ii),(iii),(iv)': 1}
   common programs: 83  methods whose d differs from the model's (program, fn, model, (i) only, all, ii, iii, iv): 0
```
The depth lists: `il-analyst/deep-c23.txt`, `deep-c++20.txt` (98 each), `model-c23.txt` (85).
