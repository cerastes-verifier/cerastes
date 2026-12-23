# il-analyst-g report 1 (M4.7 s5): S62 (e), `&head` of a pointer local as a by-reference argument (record 0076 item 17)

**Outcome: the plan's row is met. The positives verify and every twin fails, so item 17 can be built.** [R] The
rows are all cerastes's own rows: no new Viper row, no lowering rule, no lint rule. The work is in the encoder
(a value copy of the cell, and accepting `&x`) plus a small `check.cpp` rule. No soundness question is open; the
five boundary calls below are all fail-closed choices.

Paths: A = build/m4.7/s5/il-analyst-g (src/, vpr/, fix/, logs/, gen.py, sil.sh).

## Method [R]
- Today's build = frozen n1f. Base emission: `A/src/seg.c` (push, nodes_filter through `int_predicate *`,
  dispose_ref, nodes_dispose, fold, unfold, loads, a store, all over `s->head`; emitted through the
  `silicon_timeout` hook) and `A/src/cell.c` (cerastes's cell of an address-taken `struct node *`:
  `alloc_ptr_struct_0_node`, the exhale at scope end).
- `A/gen.py` splices: `loc(member(v_s__0, 0), 0)` becomes `v_head__0`; the two `v_s__0` member rows per call go.
  `fold(nodes(head))` / `unfold` / `nodes_dispose(head)` are then "load the cell into a local, use the local", the
  text of `struct node *x = s->head; fold(nodes(x));` today.
- Silicon `--exhaleMode=2` under memrun, 2 at a time, 7 to 23 s each.
- Hand-made, not cerastes text: the copy of head into head2 (two_alias), and `kept_after_end`/`kept_alive`
  (a saved Ref stands for a pointer the callee kept).

## Runs [R] (A/logs/<name>.log, A/fix/<name>.vpr)
| Fixture | Result (failing row) |
|---|---|
| `pos`: NULL, fold, push, push, filter, unfold, `head->value`, fold, dispose_ref(&head) | verified 8.8 s |
| `pos_byval` (nodes_dispose(head) by value), `pos_null` (null head: fold, unfold, fold, dispose), `pos_two` (two locals), `kept_alive` | verified |
| `assert false` after: alloc, fold, push, push, filter, unfold, read, fold, dispose_ref; end of byval; end of two (11) | each fails at its `assert false` only |
| `stale_push`, `stale_filter`, `stale_dispose` (`old = head;`, call, `old->value`) | fail: `perm(loc(member(v_old,1),0).v_int) > none` (dispose also `v_old != null`) |
| `lost_scope` (not disposed), `overwrite` (`head = NULL` over a held list), `two_lost` | fail: `forperm x [P(x)] :: false` (leak) |
| `overwrite_nofold`, `no_fold` (no `fold(nodes(NULL))` first) | fail at the held row `perm(P(head)) >= write` |
| `two_alias` (`b = head` after a push, then push on both) | fails at the held row (3 sites) |
| `uninit` (`struct node *head;` then push) | fails at `v_head__0.d_ptr_struct_0_node` |
| `no_unfold` (`head->value` after pushes) | fails at the member's permission |
| `kept_after_end` | fails: `perm(saved.v_ptr_struct_0_node) > none` |
Categories were not read from the driver (a spliced file has no map); the rows are cerastes's, so their
categories carry over [I].

Lint [R]: the working-tree `scripts/lint_viper.py` (mid-edit by lint-owner at 17:45Z, run from a copy) on `pos`,
`pos_byval`, `pos_two`, `pos_null` reports only "no position map". No lint change is needed for these shapes.

## Today's build [R]
- `A/src/want.c` (the user's program): 7 errors: fold/unfold over `head` ("whose address is not taken", 0069
  item 6) and each `&head` call ("not built yet (record 0076 item 17)").
- `A/src/today.c` (`pp = &head`): four further refusals over such a local: `struct node *head = create_list();`,
  `head = create_list();`, `check(nodes_count(head) == 0)`, `nodes_dispose(head)` by value.
- `return head;` of an address-taken local in a function with `ensures(r, nodes(r))` already verifies (`A/src/ret.c`).
- Pins: `pred_reject_call_address_taken_argument.c` rejected `unsupported_expression` L51;
  `own_list_unfold_addr_taken.c` `permission` L27; `own_list_store_through_alias.c` `lifetime` L25, `permission`
  L26 twice. All three should keep their lines: the first takes the address as `pd = &d`, not as a by-reference
  argument [I]; the second is a list predicate (`list_access_var` requires `!address_taken`).

## IL [R] (A/src/il.c, il.cpp; `cerastes-fe.sh --c23|--c++20 --il_display`, A/logs/il-c.txt, il-cpp.txt)
`&a` as an argument is `eok_address_of` over `enk_variable` (il-c.txt:10566 for `&a`, 10300 for `pp = &d`); `(&(b))` sets
`is_parenthesized` and adds no node. `a_variable::address_taken` (il_def.h:11389) is TRUE for `f(&a)`, `f((&(b)))`,
`pp = &d` and not for `sizeof(&c)`, in both modes. The flag does not say HOW the address was taken: that needs a scan.

## Interface notes (sizes are estimates [I])
Encoder (`src/backend/encode.cpp`), about 120 to 160 lines:
- a new predicate "item-17 local": a pointer local (not a parameter, not static, no marker, not `owning`) that is
  address-taken and whose every `eok_address_of` is a direct argument at a `place_instance_params` position. A
  per-routine IL pre-scan with `traverse_statement` (model: `reject_globals_in_spec_body`, 20233), about 55
  lines. The IL traversal may not visit attribute expressions, so `check(&head != 0)` must be caught too: settle
  on the built VIR after the body, or leave it to check.cpp's rule below (preferred: one walk).
- a helper like `link_argument_local` (13293): `b_.decl(local, load of x)` named by the spelling, then the
  local is the argument; about 25 lines. Used (a) in `instance_call_stands_alone` (13338) for a by-value
  argument, (b) in `fold_statement` (36668) for `fold`/`unfold`.
- `place_argument_ok` (13414): accept `eok_address_of(enk_variable)` of an item-17 local, with the
  `predicate_takes` type test on the variable's type; the VIR argument is `AddrOf(x)`. About 20 lines; the
  "not built yet (item 17)" text goes.
`src/vir/check.cpp`, about 50 lines + 2 or 3 self-test cases (about 80):
- `instance_call_rules` (4871): at a place position accept `AddrOf` of a pointer variable (a local, no marker,
  not owning, not a compound literal), exact parameter type (the test at the "not exactly the parameter's type"
  branch must include `AddrOf`).
- a variable whose `AddrOf` is such an argument has no other `AddrOf` anywhere in the function. (The by-value and
  fold copies are ordinary locals to check.cpp: nothing for them.)
`src/vir/lower.cpp`, about 6 lines: `place_arg_text` (10366) would print `*&head` for an `AddrOf` argument
(it prefixes `*` to the c_text) [I]; print the variable's name. Rows: none. The atom, lending, separation,
instance and leak rows all take the cell ref as they take `loc(member(..))`.
Lint: 0 lines. Tests: about 25 to 30, the plan's figure. Docs: the refusal message and the chapter.

## For the auditor
1. Stale value: the copy is made at each statement from the cell, never one copy per variable.
2. **Do not widen `instance_call_argument_ok` (13177) itself.** `place_argument_ok` uses it for the base `v` of
   `&v->m`, and `list_fold_statement` and `loop_instance` use it too: widened, `&head->next` over an
   address-taken `head` would be let through to a `check.cpp` refusal or worse. Use the new predicate only at
   the three sites above.
3. The "only as such an argument" scan is scoping, not soundness: every use reads the cell under its permission,
   so a missed use accepts a program that is still checked [I]. A place function may `return n;`, giving the
   caller an alias of `head`'s cell; that satisfies the syntactic rule and is sound by the cell's permission [I].
4. The end of `head`'s block exhales the cell: a kept `&head` is dead (row above).

## Stays refused
- **A loop that carries an instance, or holds `fold`/`unfold`, in a function with such a local** (record 0070
  item 11: "a function with the cell local"; encoder `settle_predicate_loops_of`, check.cpp's loop rule) [R: code].
  So a user cannot build a list with `push(&head, i)` in a loop and an invariant `nodes(head)` [I, not run].
  Worth a sentence on the page.
- The list predicates of `owning` variables; `&x` for any other use; `&head->next` and `&h.head`.

## Boundary calls for you (each fail-closed; my recommendation)
1. By-value arguments (`nodes_dispose(head)`): **open** ("every predicate instance may be written over it";
   `pos_byval` verifies).
2. An instance-returning call into `x` (`head = create();`, `head = filter(head, p);`, the initializer):
   keep refused and pin; the user goes through a plain local (`struct node *first = create(); struct node
   *head = first;`). Opening it is not spiked.
3. A getter or `cerastes_unfolding` over `head` in a `check`, a lemma argument: keep refused and pin
   (`first = head;` is the way).
4. `&p` of a parameter: keep refused (the record says "pointer local").
5. `&head` to a function whose contract has no instance over the place (`owns(*n)` in both lists only): it
   disqualifies `head`, as the record words it. Sound either way; keep.

Runs not done: C++20 verdicts (the IL shape is the same), the real encoder, check.cpp, the self-test.
Processes: none of mine left; the binary copies removed.
