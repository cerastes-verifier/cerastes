VERDICT: 124 probes, no wrong program found that verifies with e1 and failed before; nothing blocking. Two should-fix (must-fail tests), five notes.

Read: e1 = cd76232f3c against cac04e8c37, `src/vir/lower.cpp` (`guarded_unfold`, `block_returns`), the self-test cases and the test drafts. Checkout `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/il-analyst-l-b-wt`, binaries `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/frozen/e1` and `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/frozen/base`.
The record's new bullet (0071 item 6) is not in e1. I read that one file in W's working tree, because the briefing names it there; the launch message says not to read in W. No other source, record or page was read in W.
Probes: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/audit-e/p`, `p2`, `p3`, `p4`, `p5` (`<name>.new.out`, `.base.out`), pairs in `pairs/`, altered Viper in `cut/`.

## Blocking
None.

## Should fix
1. No new must-fail test has the category `leak`, and the leak rows are the only rows with no second defence behind the exchange. [R]
   `p/d2_rest_dropped.c` (`h->next = NULL; CERASTES_FOLD(cerastes_owns_block(h));`): base `permission` at the brace, e1 `leak` at the brace. With its leak rows cut from the emitted Viper (`cut/d2.vpr`) Silicon verifies it. The same change of category: `d1_second_node_folded.c`, `d8_tree_right_replaced.c` (tree).
   Add a list and a tree form as must-fail (`leak`), in `tests/memory/negative/` and as self-test cases. The nine drafts of e1 are all `permission`.
2. Three shapes whose verdict moved from the site's own row to a later row have no test in their folded form. [R]
   - Two open nodes, the site over the third: `p4/y1_deep_h_r.c`, `y1_deep_r_h.c`, tree `y4_*`: caught by the separation row inside the fold on demand.
   - A holder and its first node: `p/b2_holder_first.c`, `b2_holder_last.c`, `b2_push_both.c`: caught by `s->head` against `q`.
   - The result equal to a parameter: `p/b5_result_alias.c`: caught by the pair row.
   Less urgent than 1: with those rows cut (`cut/y1.vpr`, `b2.vpr`, `b5.vpr`) Silicon still fails each program.

## Notes
3. e1 leaves the pin in `tests/memory/negative/own_walk_limit_block_site_contract.c` with `expect: error permission @ L24`; the e1 binary verifies it, so the harness is red until the move, the `twin-exempt` text of `own_walk_block_site_contract_list.c`:5 and the record's bullet land in the same commit.
4. One redundant error is lost when a dead pointer is compared (`p/a4_copy.c`, as the author's `compared.c`). Every route that the reader admits still leaves `lifetime` at the comparison or at the call (a global fails earlier, for its missing contract).
5. The harness compares category and line only, so the six two-site drafts pass on the base compiler too (the author's `probe/two_*.base.out`: `permission` at the same brace): they pin the verdict, not which row catches it.
6. Point 2's "a node with a payload" cannot be written: `cerastes_owns_block` over such a node is refused (`p/b1_*`).
7. The author's "22/22" self-test log holds 26 passes (`st1421.run.log`); I take the other four for the changed older cases [I].

## Reproduced from the author's report [R]
- Viper: my own comparison of the two 16516-file trees: 140 `.vpr` files changed, 172 blocks, nothing else; every block is over a formal or `res`, at the method's top level (never in a `while`), and followed by `assert X != null` or another block; the 140 maps differ by one `unfold.failed internal` row a block and the line shift.
- Ten of the 47 changed must-fail tests (`ten.list`), base against e1: output byte-identical, messages included.
- The pin verifies; three drafts fail as expected.

## Attacked and held (e1, C23 unless said)
1. Dead pointer: copy, struct member, array element, `*pp`, `<`, `check`, `assert`, a stored `bool`, a callee that compares its arguments, a callee that loads one: all rejected. An integer cast, `memcmp`, `realloc`, `__builtin_unreachable`, a bodiless `ensures(a == b)`, an instance beside a site: refused by the reader. Freed, reassigned, swapped and ternary-chosen nodes: rejected, or verified where correct.
2. Two and three sites, both orders, list, tree, holder; depth two and three; result as parameter or its `next`: all rejected. Names decided only as `(k == a && o == b) || (k == b && o == a)`: the correct program verifies, the wrong one fails, no exit 3.
3. A false `ensures(1 == 2)` behind the exchange, 8 programs (reversed, rotated, rotated back, tree rotation, refolded unchanged, tails swapped with two exchanges, mutual pair, a walk in a loop with a landing): 8 of 8 fail at `postcondition` alone, so no vacuity seen. The plugin's facts are consistent by the depth of finite snapshots [I]; I did not read its source.
4. Leaks: second node, rest or middle of a list, a tree child, the other type of a mutual pair, a stack's old list, one path of two, a walked list left by `return`, a walk that cuts or frees: all reported.
5. `return` in a loop, in a walk, in a walk in a loop, in `do {} while (0)`, in a `switch`; the end of a `void` body; `main`. Refused by the reader: `ensures` on `noreturn`, a lemma, a function type, a member function, a constructor, a reference, a template. A `pure` function: my probe called it from code, which is refused; the site itself was not reached.
7. `internal_error`: not reached. The reader admits a node site only when it is unguarded and `Formal` or `Result` (`src/backend/encode.cpp`, the `lists` block near line 9900), the condition lowering tests; no probe gave exit 3.

Why it holds: `unfold` trades a held instance for its body and assumes nothing of ours; the method's own Viper postcondition is unchanged and still consumes every site and leaf, so a missing row would end as an internal check, not as an accept. Only the leak rows lack that, hence item 1.

## Not reached
- Base outputs of ten probes whose batch hit my time limit (`a9`, `c4`, `d5_walk_free`, seven of `p2`); their e1 outputs are complete. After such a cut, up to two runs finished beside the start of the next batch, so the share of 2 may have been passed for some seconds.
- C++20 mode for the `.c` probes; the 23 positives; the 22 self-test cases in Silicon; the other 37 changed must-fail tests; the lint and altered exchanges.
