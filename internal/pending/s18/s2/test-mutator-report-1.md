# test-mutator report 1: T-U2 and T-R (S18 session 2)

**Outcome: no STOP.** By item 19, 3 programs get a `C` (the planning's three). T-R: every root form the annotations admit and the table names verifies; one further root face found (fails closed, 1712's route). Two things to settle before the encoder is written (D1, D2).

All runs are on `frozen/w0` (7069d73016). [R] = read or produced this session, [I] = inferred. `T` = `build/s18/s2/test-mutator`.

## Decisions for you
- **D1, conjuncts must be split (recommended, needed).** `have && n->next != NULL && n->next->value > 0` parses as `(have && n->next != NULL) && n->next->value > 0`. If the left operand of the enclosing `&&` is one conjunct, it reads memory, is dropped, and `C` is absent: the false alarm stays for the most natural spelling of the pin [I from item 19's text]. Recommend: split `&&` (and, under a false polarity, `||`) into conjuncts before the qualification, so `have` is kept. Item 19 says "the conjunction of what the place stands under" and "Any other conjunct is dropped", which admits that reading; the text does not say it in so many words.
- **D2, `n != NULL && n->next != NULL && n->next->value`.** With D1, `C` is `n != null`, a conjunct the guard already has (harmless, never stops a firing), and such a program's Viper changes. **No program of the corpus has this form** [R: all 55 programs' chain statements, `T/srclines.txt`], so the count is 3 under either reading. Recommend: keep it (no special case in the encoder).

## (a) The chain programs
- **55 programs** (110 `.vpr`, 184 chain steps) hold an inserted `unfold` over a chain [R: `T/chains.py` over `T/vpr`, 3419 files of the 2027 test and example sources that say `owning`, hook regeneration, 0 missing; list `T/chains-55.tsv`, source statements `T/srclines.txt`]. No doc example is among them. The planning's 55 stands.
- **Get a `C` (3):** `tests/memory/negative/own_via_limit_unset_link_written_unfold.c` (L33, `C` = `have`), `tests/memory/own_via_unset_link_guarded.c` (L42, `have`), `tests/memory/own_via_unset_link_mended.c` (L34, `have`; its L66 read stands in a source `if`, which is not part of the statement: no `C`).
- **Under a condition that does not qualify** (memory operands only): the `t->left != NULL && ...`, `n->next != NULL && ...`, `s->head != NULL && ...`, `t->items != NULL && ...`, `b->next != NULL && ...` statements, and `own_via_if_or_null.c` (`n->next != NULL || n->next->value > 0`). `own_walk_cond_chain.c` and `_null.c` are kept walk heads (not built).
- Method: chain steps found by shape (an `if` with a `> none` pair whose one statement is `unfold` over `loc(member(...`); every `unfold` of that argument shape in the corpus matched it [R].

## (b) The pin's Viper edited by hand (both modes) [R: `T/pin/`, `T/pin/results.txt`]
| File | Result |
|---|---|
| pin as emitted | `errors`: `perm(PL_node__0(v_o__0)) >= write` @ L127 |
| `C` = `v_have__1 != 0` in front of the chain step | **verified** |
| the same, `assert false` before the end | fails at the `assert false` |
| guarded and mended with `C` | verified; with `assert false`: fails |
| `C` = `false` (pin, both modes; guarded, mended, c23) | **verified** |

**The last row matters:** the three existing programs never need the chain step under a true flag (a block-site node and a fresh node are open already). A `C` that is too strong passes all of them. A program that needs it under a true flag: a list's tail moved into the fresh node under the flag (`n->next = p->next; p->next = NULL;`, the tail is then folded). `T/probe/move.c` [R]: on w0 `permission` at the `CERASTES_UNFOLD(o)` (the false alarm); with `C` verified; with `C` = `false` `permission` at the read (`have != 0 ==> perm(...v_int) > none`). The drafts use this shape, and `viper_mutate.py` should get a mutant `C := false` beside "C dropped".
(A first variant with a callee that takes and gives back the node does not serve: `cerastes_owns_block` gives the node back open.)

## (c) Later uses that relied on the opening
Only the three programs get a `C`, so only they can change. None has, behind its read, a written `CERASTES_FOLD` of the link's node, an `&chain->x`, or a read through a form item 18 does not open (their written folds are of `o`) [R: the three sources; a grep of the 55 for these forms finds only written folds of `o` and of user predicates `nodes(...)`, and one `&n->value` without a chain or condition]. **No verified test or example relies on the opening.**

## T-R [R: `T/tr/*.c`, each run once on w0]
| Program | Result |
|---|---|
| `root_freed.c` (planning's) | verified |
| `p2_unassigned_root.c` (planning's) | verified |
| local holds a node only under the flag, else `NULL` (`param_flag_only.c`) | verified |
| parameter `n == NULL \|\| owns_block(n)`, disposed under `!have`, read under `have` (`param_disposed.c`) | verified |
| parameter `n == NULL \|\| owns_block(n)`, read `have && n != NULL && ...` (`param_disj.c`) | verified |
| parameter owned **only under a flag**: `!have \|\| ...`, `have == 0 \|\| ...`, `have ? ... : true`, `have ? ... : n == NULL` | **all rejected** `unsupported_annotation` (0071 item 4: a guarded site over a list) |
| **further face, not in the table:** `struct node *n = o; if (have) { n = malloc ... } v = have && n->value > 0; CERASTES_UNFOLD(o)` (`root_alias.c`) | **`permission`** at the written unfold, a correct program |

So no admitted node parameter is "owned only under a flag". `root_alias.c` is the variable's own `unfold` (0071 item 6, item 19 "Not built"): the record's reason ("an unset variable starts at `null`; the freed and the unassigned forms verify") does not cover a variable that holds another held list where the flag is false. It fails closed; the root's `unfold` is older than S13's chains, so I infer it is not 1210's regression. 1712's route: counsel, then M8 or a question. I recommend M8 with a pin; I will draft `own_via_cond_limit_root_alias.c` unless you say otherwise.

## Counsel
None.
