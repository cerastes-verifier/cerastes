# test-mutator-1: drafts for Parts B1 and B2 (record 0076 item 23 as filed)

**Outcome: 110 draft files are written; none is in `$W/tests`.** `S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`; drafts under `S/test-mutator/{B1,B2,B1check}/tests/memory/...`, each directory with its `DELETE.txt`. I changed nothing outside `S`. The code they test does not exist: the `expect:` lines are predictions (question 160), with the evidence per file in column `ev`. Claims are [R] unless marked [I].

## Decisions for you

1. **Count.** B1 62, B2 45, B1check 3, against "about 25" and "about 20": the advisor's additions, one reason per twin, one pin per refused form. If you want it smaller, these can go without losing a row [I]: B1 `build_count_step`, `build_leak_list`, `filter_keep_block`, `jumps_continue_leak`; B2 `fill_count_entry`, `pop_break_dangling`, `pop_dispose_ref`, one of `pop_return_dangling` / `exits_return_count`.
2. **B1check is refused by the filed item 23** (a getter over `x` in a `check`, question 830). Keep `B1check/` only if the owner approves 830; else drop it, and `pred_addr_reject_getter_check.c` stays.
3. **The loop's separation row has no C program** (item 23): it needs the `.vpr` in `tests/viper-smoke/` and a lint class, which are not mine. No draft makes the cell a node of its own list.

## What was checked
- Front end, both modes: all 110 clean, except that `reject_ghost_init` and `reject_ghost_assign` stop without the driver with "ghost code is read only by cerastes verify" (expected; the base `cerastes verify` refuses them at the predicted line).
- Headers: `run_tests.py --check-headers` on a copy of the drafts in a fake root (`S/test-mutator/fakeroot`): 110 of 110, twin rule included. No name clashes with `$W/tests`.
- Positives: compile with `-Wall -Wextra -Werror` and run, gcc and clang, C23 and C++20.
- Frozen base on the drafts (c23; the pins also in c++20, same lines): 108 refused; the two `noinst` twins fail verification exactly as written.
- Frozen base on the plain-local forms (by-reference `push` written as `push_val` into a local, `S/test-mutator/today/`): the positives verify (c23 and c++20); the twins give the predicted categories and lines (c23). B2 has no such form.
- Times of three of the slower plain-local forms alone: 6 to 8 s (17 to 31 s with four side by side). The real drafts cannot run yet.

`ev`: **D** measured on the draft itself today. **M** measured on the plain-local form (no cell rows). **H** the same on a hand-written form. **P** predicted, not run.

## Line rules learnt from the plain-local forms [R]
- A held row or a leak row of the back edge: the **closing brace of the loop body**. Entry rows and `invariant-preserved`: the invariant's line.
- A leak at a `return` inside a loop: the **function's closing brace**. A postcondition at such a `return`: the `return`'s line.
- The invariant without the instance (accepted today): B1 two `permission` at the call and two at the later call; B2 two `permission` at the call, then two `permission` and one `postcondition` at the closing brace.

## Where the first run is likeliest to correct an `expect:` line [I]
- **Extra separation lines** in back-edge held-row twins whose cell holds a freed block (`pop_twice`; B2 `pop_dangling`, `pop_no_store`, `pop_return_dangling`, `pop_break_dangling`): the plain-local form has no separation row.
- `refold_kept_cell`, `pop_kept_cell` (the framing row): I wrote two `permission` lines at the invariant; how many rows really fail (framing, the `owns` rows in B2, separation, unit) is unknown.
- `pop_store_unowned`: two lines (S63's separation and held).
- `pop_return_dangling`: the `return`'s line or the closing brace.
- **Pin tags and lines.** Today the reader refuses every instance over a cell in an invariant at the invariant line (`unsupported_annotation`), so for `two_locals`, `three_instances`, `two_predicates`, `cell`, `two_places_one_loop`, `place_and_local`, `assigns_n*`, `address_of_n`, `lone_owns_ensures` I predict the loop-level refusal (`unsupported_statement` at the `while`); where the builder puts the refusal settles it. `do_while`: predicted `call_in_annotation` as for a plain local; today `unsupported_annotation`.
- Four pins already give their predicted tag today for another reason (the cell, R1): `read_no_instance`, `push_no_instance`, `nested_only`, `goto_unnamed` (B1). Once R1 is opened they hold only if the new rule fires.

## Findings for the builder
- **`&n`:** `push(n, i)` in a function that takes `&n` is refused on its own (`unsupported_expression`, the by-reference argument, item 15). The pins of an assigned or address-taken `n` therefore make no call with `n`.
- `pred_loop_reject_carrier_atom_place.c` (a lone `owns(*p)`), `pred_place_reject_invariant.c` and `pred_place_reject_getter_invariant.c` stay rejected under item 23. A grep of the rejected tests that have `owns(*..)` or `&x` and a loop showed no program beyond the three flips that item 23 would accept (a grep and a look, not a proof).
- The B1 `goto` positive needs a `goto` out of a predicate loop that names the cell (0038 item 7).

## Flips (the `DELETE.txt` files)
`N/pred_addr_reject_loop.c` (its program is `fill` in `pred_addr_loop_build.c`), `N/pred_addr_reject_loop_beside.c` (`drain` in `pred_addr_loop_beside.c`), `N/pred_place_reject_predicate_loop.c` (`walk` in `pred_place_loop_unnamed.c`). `B1check/DELETE.txt` only with 830.

## Not run
`run_tests.py` on any test (none given to me); any draft against built code; C++20 verification of the twins' plain-local forms; the mutation lane.

## Regenerating
The drafts come from `S/test-mutator/{gen.py,cases_b1.py,cases_b2.py}` (`python3 S/test-mutator/gen.py` rewrites `B1/`, `B2/`, `B1check/`, `today/`). Once a file is corrected by hand, do not rerun the generator over it.

## Table

### B1 (62 files; names after `pred_addr_loop_`; positives in tests/memory/, the rest in tests/memory/negative/)

| file | prediction | ev | what it pins | S63 / rule |
|---|---|---|---|---|
| build | verified | M | `push(&head, i)` in a `while` loop: the instance and the count in the invariant, the count after the loop, dispose by reference; `fill` is the program of the flipped pin pred_addr_reject_loop.c | b1_pos; flip 1 |
| build_count_entry | invariant-entry @ L72 | M | the count in the invariant is one too high on entry | t_count_entry |
| build_count_step | invariant-preserved @ L72 | M | two pushes where the invariant counts one | t_count_back |
| build_count_after | check @ L79 | M | a wrong count after the loop (off by one) | t_count_post |
| build_no_dispose | leak @ L78 | M | the list built in the loop is not disposed: lost at the end of `head`'s scope | t_c_no_dispose |
| build_leak_list | leak @ L93 | M | the body makes a second list and drops it | t_leak_list |
| build_null_dropped | leak @ L79 | M | `head = NULL` in the body drops the list the pass built; the new empty instance is carried | t_null_dropped |
| build_null_nofold | permission @ L78 | M | the body empties the list and does not fold the null instance: the invariant's `nodes(head)` is not held at the back edge | t_null_nofold |
| build_stale | permission @ L78, permission @ L80 | M | a stale value: `old = head; push(&head, i); nodes_dispose(old);` in the body (the push consumed the instance of `old`): the call, and the unit at the back edge | t_stale |
| build_noinst | permission @ L78, permission @ L78, permission @ L81, permission @ L81 | D | the invariant without the instance: the loop is no predicate loop, the cell is carried and the instance stays framed, so the call in the body and the one after the loop do not hold the list | t_noinst |
| build_vacuity | check @ L76 | M | vacuity probe inside the body: the invariant's state (cell, separation, unit) is feasible | S63 probes |
| for | verified | M | a `for` loop with a body without braces; `push(&head, i - 1)` (item 20's pure read beside the instance) | b1_pos; item 20 |
| for_bound | invariant-preserved @ L72 | M | off by one in the `for` condition: the last pass breaks `i <= k` | t_count_back |
| pop | verified | M | two loops one after the other over one local; the second reads `head` in its condition and pops by hand (`unfold`, `free`, `head = next`) | b1_pos; item 23 B1 |
| pop_no_free | leak @ L86 | M | the popped node is not freed: its block is lost at the back edge | t_leak_token |
| pop_twice | permission @ L85 | M | `head = next` is missing: the cell keeps the freed node, so the invariant's instance is not held at the back edge | t_stale |
| refold | verified | M | `unfold`/`fold` of `head` in the body (a predicate loop by the `fold` alone too); the list is disposed by reference and made again in one pass | item 23; b1_pos |
| refold_no_fold | permission @ L81 | M | the body unfolds `head` and does not fold it again | t_null_nofold |
| assign | verified | M | the loop writes the cell from a call that returns an instance (`head = push_val(head, i)`): the head of the loop havocs the cell and only the unit ties the value again | item 17 `x = create()`; item 23 'The value' |
| assign_stale | permission @ L77, permission @ L79 | M | a stale copy of the cell after the store: the call consumed its instance | t_stale |
| filter | verified | M | a walk over a plain `cur` that pushes what it keeps on `out` by reference (`push(&out, cur->value)`): `nodes(cur) && nodes(out)`, both may be empty (one over a cell beside one over a plain holder, the counted row); the list is returned by value | b1_pos `c_pos`; item 23 |
| filter_alias | permission @ L65 | M | `out` starts as an alias of `cur`: one list is held and the invariant claims two (the counted row at the entry) | pair: aliasing |
| filter_drop_out | leak @ L79 | M | the pair with one list dropped: the body drops the list built in `out` | pair: one list dropped |
| filter_keep_block | leak @ L76 | M | the walked node is not freed | t_leak_token |
| nested | verified | M | two nested loops over one local, each invariant with its own `nodes(head)` and count | item 23 'nested loops' |
| nested_double_push | invariant-preserved @ L76 | M | the inner body pushes twice where its invariant counts once | t_count_back |
| inner_local | verified | M | a local of item 17 declared inside the body is not carried (its scope ends before the back edge), beside a carried one and alone | item 23 B1 |
| inner_local_kept | leak @ L80 | M | the local declared inside the body keeps its list at the end of its scope | t_leak_list |
| beside | verified | M | a predicate loop over another list that does not name the local: the cell and its instance stay in the frame; `drain` is the program of the flipped pin pred_addr_reject_loop_beside.c | b1_pos; flip 2 |
| beside_count | check @ L99 | M | the framed list is not empty after the loop | t_count_post |
| jumps | verified | M | `continue` and `break` in the body of a loop that carries the local | item 23 'break and continue are 0070's' |
| jumps_break_leak | leak @ L89 | M | the list is dropped before a `break` | a leak at a break |
| jumps_continue_leak | leak @ L88 | M | the list is dropped before a `continue` | t_null_dropped |
| return | verified | M | a `return` inside the loop that hands the list back and one that disposes it first | b1ret_handback, b1ret_dispose |
| return_count | postcondition @ L78, postcondition @ L83 | M | the returned list is longer than the `ensures` says: at the `return` in the loop and at the one after it | t1_ret_count |
| return_leak | leak @ L101 | M | a `return` inside the loop that keeps the list | t1_ret_leak_void |
| return_lost | leak @ L84 | M | a `return` inside the loop that hands back an empty list and loses the built one | t1_ret_leak |
| strict | verified | H | one instance over a cell beside one of the same predicate over a plain holder, of a predicate that does not hold for null: the strict row | item 23 'keeps the strict row' |
| strict_alias | permission @ L74 | H | the plain holder is an alias of the cell's value: the strict pair row at the entry | pair |
| filter_call | verified | H | `nodes_filter(&head, neq_20)`, a by-reference filter with a function pointer, called in the loop beside `push(&head, i)` | the filter's other reading |
| filter_call_count | invariant-preserved @ L100 | H | the filter may drop a node: the count is not the number of pushes | filter twin |
| refold_kept_cell | permission @ L81, permission @ L81 | P | a callee kept the cell before the loop: the framing row of the instance's argument, and the held row | item 23 'framing row' |
| goto | verified | M | a `goto` out of a loop that names the local (record 0038 item 7) | item 23 'outward goto beside a named cell' |
| goto_leak | leak @ L85 | M | the list is dropped before the `goto` | a leak at a goto |
| unnamed_return | verified | M | a `return` inside a predicate loop that does not name the local (the landing has the cell's scope exit) | item 23 'the loop does not name x' |
| unnamed_return_lost | leak @ L87 | M | the framed list is lost at the `return` in the loop (the path through the loop's end disposes it) | framed list at a return |
| reject_read_no_instance | rej unsup_statement @ L73 | P; today unsup_statement@73 | a predicate loop that reads `head` without `nodes(head)` in its invariant | item 23; read.c |
| reject_push_no_instance | rej unsup_statement @ L73 | P; today unsup_statement@73 | a predicate loop over another list that pushes onto `head` without `nodes(head)` in its invariant | t_c_push_head_unnamed |
| reject_two_locals | rej unsup_statement @ L76 | P; today unsup_annotation@74 | two locals of item 17 in one loop (two instances over cells) | item 23 'Two instances over cells' |
| reject_three_instances | rej unsup_statement @ L74 | P; today unsup_annotation@72 | three instances with one over a cell | item 23 'three instances' |
| reject_measure | rej unsup_annotation @ L72 | P; today unsup_annotation@71 | a getter over `head` as the loop's measure | item 23 'A getter' |
| reject_do_while | rej call_in_annotation @ L71 | P; today unsup_annotation@71 | an instance over the local in the invariant of a `do ... while` loop | 0070 'Not built' |
| reject_cell | rej unsup_statement @ L76 | P; today unsup_annotation@74 | an ordinary cell (`int x; int *p = &x;`) beside item 17's local, unused by the loop | 0070 item 11 audit D |
| reject_unfolding | rej unsup_annotation @ L72 | P; today unsup_annotation@72 | `cerastes_unfolding(nodes(head), ...)` in the invariant | item 23 'Refused' |
| reject_instance_after_getter | rej unsup_annotation @ L72 | P; today unsup_annotation@72 | the instance after the getter | 0070 item 10 |
| reject_instance_twice | rej unsup_annotation @ L72 | P; today unsup_annotation@72 | `nodes(head)` twice | 0070 item 10 |
| reject_two_predicates | rej unsup_statement @ L84 | P; today unsup_annotation@82 | two different predicates with one over a cell | item 23 'Two different predicates' |
| reject_nested_only | rej unsup_statement @ L75 | P; today unsup_statement@75,unsup_annotation@77 | only a nested loop names `head`: the outer predicate loop names it too | item 23 'What a loop names' |
| reject_goto_unnamed | rej unsup_statement @ L74 | P; today unsup_statement@74 | a `goto` out of a predicate loop that leaves the cell in the frame | item 23 'goto' |
| reject_old_value | rej unsup_annotation @ L72 | P; today unsup_annotation@72 | a getter over `head` under `cerastes_old_value` | item 23 'A getter' |
| reject_ghost_init | rej unsup_annotation @ L71 | P; today unsup_annotation@71 | a getter over `head` in a ghost initializer (question 830) | item 23 'A getter' |
| reject_ghost_assign | rej unsup_annotation @ L72 | P; today unsup_annotation@72 | a getter over `head` in a ghost assignment (question 830) | item 23 'A getter' |

### B2 (45 files; names after `pred_place_loop_`; positives in tests/memory/, the rest in tests/memory/negative/)

| file | prediction | ev | what it pins | S63 / rule |
|---|---|---|---|---|
| fill | verified | P | `push(n, i)` in a loop of a function that holds `owns(*n) && nodes(*n)`: the pair in the invariant, the count over `cerastes_old_value(nodes_count(*n))`, and a caller that passes `&head` | b2_pos |
| fill_count_entry | invariant-entry @ L71 | P | the count in the invariant is wrong on entry | t_count_entry |
| fill_count_step | invariant-preserved @ L71 | P | two pushes where the invariant counts one | t2_count_post |
| fill_count_after | postcondition @ L77 | P | a wrong count in the `ensures`, after a loop whose invariant is right | t2_count_post |
| fill_caller_count | check @ L85 | P | a caller's wrong `check` | caller twin |
| fill_dropped | leak @ L79 | P | the body overwrites `*n` with an empty list: the one built is lost | t2_leak_list |
| fill_vacuity | check @ L75 | P | vacuity probe inside the body: the invariant's state is feasible | S63 probes |
| for | verified | P | a `for` loop with a body without braces; the argument `i - 1` is a pure read (item 20) | b2_pos; item 20 |
| for_bound | invariant-preserved @ L71 | P | off by one in the `for` condition | t_count_back |
| exits | verified | P | a `return` and a `break` inside a loop that names `n`: the function's `ensures` rows at the landing | b2_ret_pos |
| exits_return_count | postcondition @ L75 | P | the early `return` leaves fewer nodes than the `ensures` says (the closing brace's path is right) | t2 ret count |
| pop | verified | P | no count: the loop pops `*n` by hand and its condition reads `*n`; the head of the loop havocs the cell it writes | b2 without a count |
| pop_no_store | permission @ L71 | P | the popped node is freed and `*n` keeps it | t2_dangling |
| pop_no_free | leak @ L78 | P | the popped node is not freed | t_leak_token |
| pop_dangling | permission @ L77 | P | the body frees the list and leaves `*n` dangling at the back edge | t2_dangling |
| pop_dispose_ref | permission @ L76 | P | the body empties `*n` and folds no null instance | t2_dispose_ref |
| pop_store_unowned | permission @ L79, permission @ L79 | P | the body stores a pointer whose list the function does not hold: the separation row and the held row | t2_store_unowned |
| pop_return_dangling | permission @ L77 | P | a `return` in the loop frees the list and leaves `*n` dangling: the landing's rows | t2_ret_dangling |
| pop_break_dangling | permission @ L85 | P | the list is freed before a `break`: `*n` is dangling at the function's end | t2_dangling at break |
| unnamed | verified | P | a predicate loop that does not name `n`: what the function holds over `*n` stays in the frame (`walk` is the program of the flipped pin pred_place_reject_predicate_loop.c: it consumes the list `*n` held) | flip; loop beside a place |
| unnamed_kept_pointer | postcondition @ L80 | P | `*n = NULL` is missing after the loop | flip twin |
| move | verified | P | a loop that drains a plain list into `*n`: `nodes(*n) && nodes(src)`, one instance over the cell beside one over a plain holder, both may be empty (the counted row) | item 23 'At most one instance' |
| move_keep_block | leak @ L78 | P | the drained node is not freed | t_leak_token |
| move_alias | permission @ L72 | P | the plain holder is an alias of `*n`: one list is held and the invariant claims two (the counted row at the entry) | pair: aliasing |
| two_places | verified | P | a function with two places (item 22) whose loop names one: the other place and its instance stay in the frame | item 23 B2 |
| two_places_other_count | postcondition @ L78 | P | the list the loop does not name did not grow | frame twin |
| unnamed_return | verified | P | a `return` inside a predicate loop that does not name `n`: the function's `ensures` takes the framed instance at the landing | item 23 'The loop does not name n' |
| unnamed_return_lost | leak @ L85 | P | the framed list is lost at the `return` in the loop (the path through the loop's end disposes it) | framed list at a return |
| pop_kept_cell | permission @ L80, permission @ L80 | P | a callee kept the cell before the loop: the framing row of the instance's argument, and the rows of `owns(*n)` and of the unit | item 23 'framing row' |
| fill_noinst | permission @ L78, permission @ L78, permission @ L81, permission @ L81, postcondition @ L81 | D | the invariant without the instance: the loop is no predicate loop, the place is carried and the instance stays framed, so the call in the body does not hold the list, nor does the function's end | t_noinst |
| reject_assigns_n | rej unsup_statement @ L72 | P; today unsup_annotation@70 | the function assigns `n` inside the loop | t2_assign_n |
| reject_assigns_n_after | rej unsup_statement @ L72 | P; today unsup_annotation@70 | the function assigns `n` after the loop | item 23 B2 |
| reject_address_of_n | rej unsup_statement @ L72 | P; today unsup_annotation@70 | the function takes `&n` | item 23 B2 |
| reject_two_places_one_loop | rej unsup_statement @ L72 | P; today unsup_annotation@70 | a loop that names two places | item 23 B2 |
| reject_place_and_local | rej unsup_statement @ L74 | P; today unsup_annotation@72 | one instance over a place and one over a local of item 17 in one loop (two instances over cells) | item 23 'Two instances over cells' |
| reject_owns_no_instance | rej unsup_statement @ L72 | P; today unsup_statement@72 | a predicate loop that names `n` with `owns(*n)` and no instance over `*n` | item 23 B2 |
| reject_name_no_atom | rej unsup_statement @ L72 | P; today unsup_statement@72 | a predicate loop over another list that reads `*n` without the pair in its invariant | item 23 B2 |
| reject_instance_first | rej unsup_annotation @ L70 | P; today unsup_annotation@70 | the instance before the atom | item 13 |
| reject_reads | rej unsup_annotation @ L70 | P; today unsup_annotation@70 | `reads(*n)` beside the instance | item 23 B2 |
| reject_measure | rej unsup_annotation @ L71 | P; today unsup_annotation@70,unsup_annotation@71 | `nodes_count(*n)` as the loop's measure | item 23 'A getter' |
| reject_do_while | rej call_in_annotation @ L71 | P; today unsup_annotation@71 | the pair in the invariant of a `do ... while` loop | 0070 'Not built' |
| reject_assigns_n_before | rej unsup_statement @ L76 | P; today unsup_annotation@74 | the function assigns `n` before the loop | item 23 B2 |
| reject_lone_owns_ensures | rej unsup_statement @ L76 | P; today unsup_annotation@74 | a `requires` with `owns(*n)` alone, the instance in the `ensures` only | item 23 'A lone owns' |
| reject_lone_owns_unnamed | rej unsup_statement @ L76 | P; today unsup_statement@76 | a lone `owns(*p)`: the loop is refused as before, also where it does not name `p` | item 23 'A lone owns' |
| reject_goto_unnamed | rej unsup_statement @ L73 | P; today unsup_statement@73 | a `goto` out of a predicate loop that leaves the place in the frame | item 23 'goto' |

### B1check (3 files; names after ``; positives in tests/memory/, the rest in tests/memory/negative/)

| file | prediction | ev | what it pins | S63 / rule |
|---|---|---|---|---|
| pred_addr_getter_check | verified | M | a getter over `head` in a `check`, outside a loop (the program of the flipped pin pred_addr_reject_getter_check.c) and inside and after one | b1_check; question 830 |
| pred_addr_getter_check_stale | check @ L85 | M | the getter over `head` is read at the state of the `check`, after the push, not before it | b1_check twin |
| pred_addr_getter_check_wrong | check @ L71 | M | a wrong count in a `check` outside a loop | b1_check twin |
