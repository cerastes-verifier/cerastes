# edg-backend-F3, report 1 (2026-12-28; state in edg-backend-F3-state.md)

## Outcome
Done except the pin.  Six suites, both 64-bit configurations, on the final tip 9613577df0: the only differences from the
expectation files are half A's known 6 (edg_x86_64) and 5 (edg_x86_64_cp).  Question 2039 is not closed on the
cerastes side: the later contract of a redeclared typedef is not judged yet (re-read F5 item 3).

Fork tip 9613577df0 (branch cerastes-keep-written, not pushed; tree clean; src as of ad2b0948bf).  On top of F2's
9f40a6b41c:
- b624218d9f: the kept-operand search runs first, the function scope is asked for only when an operand is found
  (alias-template regression); an operand with a lambda stays a type also through a default argument or typeid; gh-470
  cp recordings removed.
- 62ca67cbd3: merge of 0046 amended to 84b81e94a5 (an #embed of a device says "embed file" again).
- 88171ec918: the type that begins a compound literal under sizeof/alignof is marked written.
- 161b5db60e: a_routine::unattached_contract_attributes, macro EDG_LATER_CONTRACTS_KEPT (question 2039).
- ed566dd154, ad2b0948bf (re-read F5: use after free on a block-scope repeat; the needed walk passes over the list;
  ext_intf), d0601649b0, 9613577df0 (tests and recordings).
The comparison of 8e3972783a is off the branch (kept as the local branch kw2-2039-compare).

## Deviations and what is left
- The kept list is a new routine field, not the source sequence entry's attributes: a definition has no secondary
  entry.  A redeclared typedef keeps its later contract on the declared_type of its secondary entry: cerastes does not
  read that yet (re-read F5 item 3).
- The multiversioning representative has no list (said in ext_intf.rst).
- 0047 on its own says "cannot open source file" for an unreadable #embed file (the series says "embed file").
- Branch 0046 amended (not pushed), so that it stays one commit.
- Upstream crashes seen and left (same at the pin): a lambda under decltype/__typeof__ in a sizeof; a statement
  expression under typeid under sizeof.  No bug note written.
- A first hook sweep used 20 processes at load 100+.

## Checks
- Six suites on 9613577df0 (X/suite/runs/six5/cmp.txt): 6 and 5, all known.
- Six suites on 8e3972783a: exactly half A's 6 and 5.  0046 `changes` on 84b81e94a5: 0 differences.  0047 unchanged
  since F2's run (0 differences).
- Block-scope crash programs of re-read F5 (m1, m2, r1 to r3, c2): exit 0, no file-scope pointer into a function.

## Not run
No prover but four hand probes.  Counsel calls: none.  The pin: not started (waits for "go").  The drafts in
S/drafts/ are the orchestrator's since 12:44.

## To remove at the end (mine)
X/suite/tree-{final,br,rec} (clones, most of X's 25 GB), X/cbuild; X/out is cerastes of W against F.  F2's list in
edg-backend-F2-state.md still stands.  Local branch kw2-2039-compare.  No container and no process of mine is left.
