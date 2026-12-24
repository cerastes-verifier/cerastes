# edg-backend report 3 (S13 session 1): Table T-V, and Part V in the reader as a patch (15:21 to 16:00 UTC)

Outcome: **T-V holds no stop** and **the reader's patch for item 18 is written and builds clean** (`edg-backend/part-v.patch`, `src/backend/encode.cpp` only, +213/-38, applies to the working tree now).
It cannot be verified end to end before `check.cpp`/`lower.cpp` admit a chain (il-analyst: `part-v-shape.md`). No tracked file of W changed. [R] = read/run this session.

## One decision for you
**An identity cast is dropped by the reader, so `((struct node *)n->next)->value` is opened** [R: dump of probe `nb_cast`: the VIR is that of `n->next->value`]. Record 0073 lists "through a cast" as not built; the VIR cannot tell, and item 6 already treats `((struct node *)n)->value` as `n->value`.
I recommend: accept (same program, the `unfold` is guarded), pin it as opened, and word the record's "Not built" as "a cast that changes the VIR"; tell test-mutator before it writes that pin. The alternative is an IL walk for casts in the reader (a second rule, no soundness gain).

## Table T-V
VIR shape of a chain, C23 and C++20 alike (C only adds `ToBool(BoolToInt(..))` around conditions): `Deref(MemberAddr.m(Deref(MemberAddr.m1(Local r))))`. [R: `edg-backend/tv/dump`, 51 probes plus 11 of the loop rule]
| form | VIR | at the base (frozen binary, c23) | the reader of the patch |
|---|---|---|---|
| `s->head->value` read, write, `++`, `(*s->head).value`, `s->head->next->value` | chain from a holder `s` | `permission` | prefixes, shortest first |
| `n->next->value` read, `= 3`, `+= 1`, `++`, `(*n->next).value`, `n->next->next = NULL`, three links, `t->left->right->value`, payload `n->next->rec->id`, mutual `t->kids->tree->value` | chain from a node variable | `permission` | root (as before), then prefixes |
| `free(t->left)`, `free(n->next)` | the argument is the chain | `permission` | root, then the prefix |
| `check`, `if` with `&&`, `else if`, `return`, declaration, `for` initialization (both), ghost declaration and assignment, scalar argument, comma and `?:` statements, `(void)` | chain inside the statement | `permission` | yes (C++20 refuses `(void)n->next->value` for its own reason) |
| `switch (n->value)`, `switch (n->next->value)` | a `Switch` whose expression derefs | `permission` | unfolds before the `switch` |
| `set(&n->next->value)`, `int *p = &n->next->value` | `MemberAddr` over a chain, no `Deref` of it | `null-dereference` (and `permission` at a call) | none, unchanged |
| conditional, comma expression, global, assignment in the same statement | `Cond`, `Comma`, `GlobalAddr` | `permission` | none, unchanged |
| `node_free(t->left)` (callee's contract holds an instance) | item 11's local | `precondition` (my probe) | unchanged |
| holder through a holder (`a->s->head`) | - | the contract is refused (`unsupported_annotation`) | not reachable |
| `stack_push(s, s->head->value)` | - | `unsupported_expression` (0076 item 20) | unchanged |
| chain in a loop condition (node root) | - | `unsupported_statement` | unchanged |
| identity cast | the plain chain | `permission` | opened (decision above) |

**Loops.** [R] Over the whole base corpus (15,534 runs' VIR, no Silicon) `is_predicate_loop` names the same loops with and without the patch: 4,661 `LOOP` lines, identical. `programs/loop_switch.c` keeps its VIR.
The loop rule, probed: `switch` in a loop over a node the innermost invariant does not hold (variable, chain, holder chain, outer loop holds but inner does not): no `unfold`; held (`while` and `for`): yes; `do { } while (0)`, after a loop, outside loops: yes; a holder chain in a loop body or a nested `for` initialization: none; in a top-level `for` initialization: yes.

**Corpus programs item 18 changes** [R, exactly the expected four]: `own_list_strict_owner_direct.c` (stack_push_first, lines 27, 28), its `_leak` twin, `negative/own_list_limit_load_deref.c:22`, `negative/own_list_limit_switch.c:31`. No other chain `unfold` and no other `switch` `unfold` anywhere in the corpus (tests and doc examples). The corpus has no chain that starts at a node variable at all.

## The patch
- `list_derefs`/`list_derefs_stmt` collect a `NodeAccess` (node variables, exactly as before and in the same order; chain prefixes), `link_chain` is the positive identification (first step `node_link_place` or `holder_link_place`, later steps `is_node_link`); a chain argument only for a callee whose contract holds no instance.
- `inserted_unfolds` builds each prefix fresh (`local`, `member_addr`, `deref`) behind the variables' own; holder chains are skipped inside a loop.
- `switch_statement` calls `switch_unfolds` before the `switch`; `Ctx::loop_stack` (while, for, do-while other than `do {} while (0)`) holds each loop's held node variables.
- `loop_dereferences_list_node`: behaviour unchanged.
- Probes: apart from added `unfold`s the VIR is identical and every old `unfold` stands in order (0 differences over 102 probe runs).

## Not done
- `unnest.py`'s item-18 mode: it needs the lowering's emitted `if` (il-analyst). Besides the chain blocks it must remove the variables' own `unfold`s that are new before a `switch`.
- `internal/encoding.md` for item 18 (with Commit 2).

## Processes and files
Watchdog pid 1317469 only. Side trees `edg-backend/tv-wt` (76b9c7b7ae, dump patch) and `edg-backend/v-wt` (6d1f43fef3, the patch; its `check.cpp` restored). The old computer's lane was not used.
