Your role is il-analyst, instance 2. You CONTINUE from build/m4.5e2/il-analyst-state.md (read it first) and
build/m4.5e2/il-analyst-report-1b.md: instance 1 built and proved sub-step X1 of Part X as refs/tmp/e2-il25
(lane il is clean at e2-il25 and built from it; the next free snapshot name is e2-il26). You do NOT change
src/ in this task. Yours: src/vir/** and src/viper/**, and spike S52 under build/m4.5e2/s52/ with its paragraph
in internal/il-inventory.md (chapter "M4.5e2") and its kept fixtures tests/viper-smoke/memory/s52_*.vpr (cap
40). Never yours: src/backend, tests/ (but those spike fixtures), scripts/. Your lane is ~/cerastes-e1e2/il
(4 jobs).

Read: the plan's sections 3, 4, 5.2 (the facts and the traps of Part C), 5.3 (for rows c and d), 6 (item 5);
record 0065 items 7 to 10 and 14 AS AMENDED (the paragraphs "Amended before Part C's code") and the S52 table
under "Facts and the branches taken"; record 0060 items 3 to 8 and 11 (the range atom's Viper meaning, calls,
loops); record 0061 items 3, 6 and 12 (the quantifier's read classes; `old` in an invariant);
internal/il-inventory.md's chapter "M4.5e2" (how S51's rows were written up: the model for yours) and session
1's il-analyst-report-1.md under internal/pending/m4.5e2/s1/ (how S51 was run).

Task 2, spike S52 (record 0065's S52 table; Silicon only, single .vpr files, each alone in lane il). Start each
spike file from the kept Viper of an existing test (`build/cerastes verify <test> --keep-vpr` in lane il; the
table names range_call_*.c and forall_*.c), edited by hand to the row under test; the e2_*.vpr fixtures of
M4.5a predate the emitted prelude and are not the starting point. Every claim cites the file and an excerpt you
produced; say which branch of its table each row took; time a deciding run alone with `uptime` beside it;
anything outside a table goes to the orchestrator and you do not build on it.

ROWS (a), (b) AND (e) FIRST: they gate record items 8 to 10, whose code is not briefed before them.
- (a) a range atom with the bounds offset_of(p) + k (trigger unchanged, loc(block_of(p), slot); the shape line
  gains 0 <= k): callee, caller (a derived base at the call bound to a Ref local first, as today), return,
  f__wf (the framing interval with the offset; a read p[k + j] framed; a read p[0] NOT framed: must fail),
  a loop place with the bounds at their entry values. Positives verify; each twin fails with ONE error at its
  row. Include the partner hazard as a twin: requires owns_range(p, n) with ensures owns_range(p + 1, n) written
  as if matched must NOT verify a caller that then reads p[0] (say what Silicon does with it).
- (b) an element atom as a range of one (owns(p[i]) as owns_range(&p[i], 1)): call rows, a read p[i] in the
  same clause, and its time against a cell atom (owns(*q) with q passed as &p[i]) on the same program, alone,
  with uptime.
- (e) a quantifier whose base has an offset (forall(f, p + 1, n - 1), forall(f, &a[1], n - 1)): the read class
  i = q0 - offset_of(base) - c with the trigger over the root. ADDED by the orchestrator (edg-backend's finding
  F7, the advisor's instructions): FIRST run today's `cerastes_forall(f, p, p)` shape, a quantifier whose
  function takes TWO pointer arguments given the same root, on the lane's build with a real C file (does it
  verify, reject, or misbehave today? it is the same overlap without an offset); THEN a two-argument spike
  program over one root with different offsets (forall(f, p, p + 1) in Viper as the lowering would write it)
  WITH A TWIN THAT WOULD VERIFY SOMETHING FALSE IF THE TWO READ CLASSES WERE TREATED AS INDEPENDENT (for
  example a body that states a[i] == b[i] + 1 with b = a + 1, used to derive a false fact about one slot): the
  twin must fail. If that is not clean, say so: the default is then to reject one root named twice (M8).
Hand back REPORT 2 after rows (a), (b), (e), with the il-inventory paragraphs written and the fixtures kept;
do not wait for (c) and (d).
THEN rows (c) and (d) (they govern record item 14, Part D, next session; run them last, as REPORT 3):
- (c) a written range atom in an invariant (the WArr shape): entry, back edge, an empty range, a stepped base.
- (d) old(...) under a quantifier in an invariant, on as-built text (the tutorial's inc_all, plan section 15).

Report: each row's branch with the file and excerpt, the times with uptime, the fixtures kept (count against
the cap of 40), what you did not run, and your token count if you know it. You will be replaced by a fresh
instance for Part C's lowering: keep build/m4.5e2/il-analyst-state.md exact.
