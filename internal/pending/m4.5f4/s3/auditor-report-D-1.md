# Audit D report (soundness-auditor, M4.5f4 session 3, Part D) — saved by the orchestrator from the hand-back (substance verbatim, layout condensed)

Snapshot build/m4.5f4/s3/audit-D (c56cfa01 over 84454f46), frozen binaries build/m4.5f4/s3/base/bin; 09:03 to 09:17
ET; output /tmp/claude-1000/auditD/ (src/ copies, p/ probes, out/<dir>.<file>.<mode>.out, vpr/, run1.sh). Nothing
edited; no process left. Concurrency: viper_mutate had exited before its probes; the edg-backend's proof lane
(lint_viper, about 18 java) ran beside: at most 4 probes at once.

**Verdict: no blocking finding.** No wrong program verified in any probe, and no page says a wrong program is
accepted. 5 should-fix (memory.adoc or a missing test), 4 nits.

## Should-fix
- **SF1** memory.adoc:2602-2603 "(so `--strict-owner` cannot accept a program with such a list yet)" is wrong: two
  correct programs with a list verify under `--strict-owner` (p/c2_strict_owner_fold_list.c = fold_list.c: verified;
  p/h_strict_owner_push.c, malloc straight into `s->head` and `free(n)` of a parameter whose contract takes its block:
  verified). The consumer itself is refused (p/c2_strict_owner_stack.c: 7 x owner_result_unowned /
  owner_release_unowned): the sentence holds only for a program that keeps a `malloc` result in a local or frees a
  local. Record 0071 "Not built" speaks of "one pin" for `--strict-owner`: no test in tests/ or the doc examples has
  `verify-options: --strict-owner` over a list node.
- **SF2** memory.adoc:2594/2603 say a marked owning member whose pointee holds a list is rejected;
  tests/memory/own_list_marked_holder_uncovered.c verifies one (the record's listed limit: holder declared after the
  member, never covered by a site), which the page does not carry. Fail closed: p/g_marked_holder_drop_second.c leak
  L20, _use_after_free.c permission L16, _double_free.c invalid-free L16.
- **SF3** memory.adoc:2635 understates a false alarm: with the list written `n == NULL || cerastes_owns_block(n)`, a
  read of the FIRST node is reported too: p/c2_inv_reads_first.c (`CERASTES_INVARIANT(n == NULL || n->value ==
  n->value)`): "permission: this loop invariant reads `n->value`, which this loop does not hold"; p/d_contract_reads_first.c
  (`ensures ... (n == NULL || r == n->value)`): permission at :36 "the contract of `first_or` reads `n->value` without
  owning it", then postcondition at :41. The page names only `permission`; the record says "at an `ensures` a
  `postcondition` too". p/c2_inv_reads_below.c (`n->next->value`): permission L17 as the page says.
- **SF4** the refusal behind memory.adoc:2611-2613 (a `cerastes_owns`/`reads`/`live`/range in a contract whose
  `cerastes_owns_block` covers a list) has no test. True by probe (encode.cpp:7987, record 0071 item 4):
  p/c2_live_beside_site.c, p/c2_reads_beside_site.c, p/c2_range_beside_site.c: unsupported_annotation at L14 (and
  L15). The nearest pin, negative/own_list_reject_permission_beside_instance.c, reaches 0069 item 4's refusal instead.
  Wants a reject test (invariant 2).
- **SF5** memory.adoc:2594-2620 omits the M4.8 refusal: a holder with a list member and a second non-list owning member
  (`struct s2 { CERASTES_OWNING struct node *list; CERASTES_OWNING int *x; }`), and a written clause over that member.
  The tool refuses it (copy of negative/own_list_reject_sibling_under_site.c: "covers the owning field `s->x`, which is
  not a list, beside a list ... M4.8, record 0071 item 4"); no page mentions M4.8.

## Nits
- **N1** memory.adoc:2526-2527 "pointers to structures that own nothing (a `prev` link, say)": a `prev` link points to
  `struct node`, which owns its list. p/c2_member_ptr_to_holder.c (a node with `struct stack *owner`) verifies;
  suggest "non-owning pointers to structures".
- **N2** C++ prints "a list of `node`" where the pages quote "a list of `struct node`" (the console blocks are of `.c`
  files in c23 and match).
- **N3** own_list_stack_cycle.c:37: `n->next = n` makes the cycle and drops the old list; the pin is right
  (p/c2_cycle_empty.c with `s->head == NULL` still permission L40; p/c2_push_drop_rest.c `n->next = NULL`: leak L40).
  The message's advice "write `CERASTES_FOLD` for the nodes beyond" cannot mend a cycle (same text in
  p/i_second_free_no_relink.c, where the second node was freed).
- **N4** three page claims have no suite test, each confirmed by probe: a dereference through a comma pointer
  expression (p/e_comma_ptr_instance.c: permission L16 both modes); through a global (p/d_global_deref.c: permission
  L46); `restrict` on a parameter of a contract that holds a list (p/f_restrict_site.c, p/f_restrict_instance.c:
  rejected).

## Outside the audit
The orchestrator's waiter (`until ... ! pgrep -f viper_mutate.py`) matched its own command line and could not end (stopped
by the orchestrator).

## Reproduced
- Check 1: all 11 must-fail files, c23 and c++20 (22 runs): exactly one error at the expected line, exit 1
  (own_list_stack_pop_empty null-dereference L47; _pop_drop_rest leak L51; _dispose_no_loop leak L69;
  _use_after_dispose permission L86 "calls `stack_push`, which needs to own the whole allocation `s` points to, without
  owning it"; _cycle permission L40; owning_list_drop_error leak L17; permission_list_error permission L32;
  leak_list_error leak L26; termination_list_error termination L17; lists_owning_pop_empty_error null-dereference L47;
  lists_owning_second_no_fold_error permission L65). Each differs from its sibling by the one stated change; every
  sibling verifies in both modes (18 runs). No false alarm hiding in a must-fail file.
- Check 3: one-change mutants of the verified examples all fail as expected (owning_list.c without the written fold:
  permission L49; without the loop's free: leak L31; fold_list.c without the fold: permission L26, without the unfold:
  verified, as the page claims; decreases_list.c with an empty body: termination L18 at the clause;
  permission_list_fixed.c without nodes_dispose: leak L34; leak_list_fixed.c without free: leak L26, without `s->head
  != NULL`: null-dereference L23; termination_list_fixed.c without free: leak L21; lists_owning_second.c without
  `s->head != NULL`: null-dereference L61, without the free in stack_pop: leak L51).
- Check 4: all six console blocks of tutorial/lists.adoc and all three of error-messages.adoc match byte for byte.
- Check 2: a list loop beside a site whose object owns a buffer is rejected (unsupported_statement at the loop); beside
  an object that owns nothing it verifies; two lists in one invariant with an integer measure verifies. The page's
  "Not supported yet" and false-alarm lists match the record item by item apart from SF1 to SF5.
- Wrong programs tried, all fail: spin forever / grow (termination L17), list moved twice (permission L45), alias after
  dispose (lifetime L42), double dispose (permission L40), second free without relink (permission L35), the three
  marked-holder programs. The kept Viper of own_list_stack.c, owning_list.c and lists_owning_second.c holds no
  `inhale` or `assume`.
- Not determined: whether a source mutant dropping SF4's refusal would let a wrong program verify; the docs build's
  warnings (its log had one line); the mutation lane's results; the encoding.md and m4.5f.md diffs.
