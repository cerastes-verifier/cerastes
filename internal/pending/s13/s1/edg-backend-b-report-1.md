# edg-backend-b report 1 (S13 session 1): encoding.md for Part F, the review of the reader's item-18 patch (to 16:08Z, 2026-12-24)

**Outcome: the Part F section of `internal/encoding.md` stands in W (for Commit 1). The review of `part-v.patch` found one fault (the chain's text), fixed in a new patch; no soundness finding.**
No verifier run; nothing committed. [R] = read or run this session.

## One action for you
**il-analyst-b must take the new patch `S/edg-backend-b/part-v.patch`** (it supersedes `S/edg-backend/part-v.patch`, on which il-analyst-b/v-wt was built: `part-v-rows.md` line 1).
[R] The old patch named a chain by the builder's derived text: `(s->head)->next`, `((s->head)->next)->next` (dump of `edg-backend-b/probes2/deep.c`), while item 17's rows write `s->head->next->next`.
That text is the instance's `arg_text`, so it stands in the `unfold`'s map message (`part-v-rows.md`: "unfold of the list `<chain text>` owns"). The new patch builds it as written; only `c_text` changes, no VIR node.
[R] It applies to W now (`git apply --check`), and the side tree with it conforms to `format.sh --check`.

## Step 1, encoding.md [R]
- New paragraph "Lists owned through fields (record 0073 item 17, S13 Part F: the nested fold on demand, as built)", behind the Part P section of 0073 (a bold paragraph like its neighbours, not a `###` heading:
  a heading there would have taken in the ghost-sequence paragraphs that follow). Pointers added at the two older sentences (Part A "Where the lowering takes over"; Part C "The lint's loop rule").
  No older sentence in `encoding.md` says "one node deep" in words. Written from `lower.cpp`, `vir.cpp` and `lint_viper.py` as they stand in W.
- The draft of Part V's section (the reader only): `S/edg-backend-b/encoding-v.md`.

## Step 3, the review [R]
Probes `S/edg-backend-b/probes*/` through `edg-backend/v-wt` with the VIR dump (no Silicon):
- holder chain inside a top-level `do {} while (0)`: opened; `case` bodies and a nested `switch` behind a `case` label: the `unfold`s stand behind the label;
- an array initializer, a compound literal, a `return`: opened; `sizeof(n->next->value)`: no `unfold`; `&n->next->next`: none; `n->next = n->next->next;` and `s->head = s->head->next;`: chain opened over the old value;
- refused before item 18 matters: C++ `if` and `switch` with an init-statement, a lambda, a reference parameter, a method, `delete`, a GNU statement expression. A lemma's reader accepts no `switch`.
- By reading: every `Ctx` save for a nested function resets `loop_stack` (`cx_ = Ctx()`), push and pop are balanced; `loop_prior` is cleared per loop and read right after the clauses; the chains stand with the variables'
  `unfold`s in front of item 11's and 0076 item 20's locals; each form of "Not built" keeps today's outcome.

## For the record or the plan
- `open_nodes` must count the distinct chain prefixes (item 17's openers): that is `vir.cpp`, not in the reader's patch (`part-v-shape.md` point 4). il-analyst-b's side tree lists `vir.cpp`; I did not read it.
- The decided identity cast: a cast that adds `const` is dropped the same way [I], so "a cast that changes the type" covers it.

## Next
`tools/unnest.py`'s item-18 mode: `part-v-rows.md` is there since 16:06Z; I start on it when you send me back to it (or a fresh agent from `edg-backend-b-state.md`).
Processes: none of mine. The predecessor's watchdog (pid 1317469) is left as its state file says.
