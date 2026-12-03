[the common block: build/m4.5e2/briefings/common.md, sent verbatim above this]

Your role is il-analyst, instance 1. Yours: src/vir/** and src/viper/** (you make no change there in this
instance: your task is the probe and the spike), and P86 and S51 under build/m4.5e2/p86/ and build/m4.5e2/s51/,
with their paragraphs in a new chapter `## M4.5e2` at the end of internal/il-inventory.md and their kept
fixtures under tests/viper-smoke/memory/s51_*.vpr (at most 40). Never yours: src/backend, tests/ (but the spike
fixtures under tests/viper-smoke/memory/), scripts/. Your lane is ~/cerastes-e1e2/il (4 jobs outside the
window).

Read: the plan's sections 3, 4, 5.1 (the facts and the traps) and 7 (items 1 to 6, 13, 16, 22 and the tables
of P86 and S51), and the il-analyst column of section 8 for Part A; records 0028 items 2 and 3, 0059 item 4,
0060 items 4 and 11, 0047 items 1, 2 and 6 (for P86 (g)), 0060 item 13 (for P86 (i)); internal/il-inventory.md's
P51, P52, P63, P79, P80, P82 paragraphs where the plan cites them.

Your lane is being shipped and built by edg-backend now: wait for the line "LANE il READY at <ref>" in
build/m4.5e2/edg-backend-state.md before your first box run (write your probe programs meanwhile). The Mac
build at build/ in the worktree is bootstrapped and current at b9a35f5c; use it only to compile, never to run.

Task 1: run the rows of the plan's tables P86 (front end only, both modes) and S51 (Silicon). Order, so that a
row that lands outside its first branch shows early: P86 (a) to (f), then S51 (a) and (b), then P86 (j), then
P86 (g), (h), (i), then S51 (c) and (d). Start each spike file from the kept Viper of an existing test
(`build/cerastes verify <test> --keep-vpr` in your lane), edited to the row under test; the e2_*.vpr fixtures of
M4.5a predate the emitted prelude and are not the starting point. Every claim cites the file and an excerpt you
produced; say which branch of its table each row took; time a deciding run alone (S51 (b)'s three programs,
S51 (c)'s 30 s): the file alone in your lane, with `uptime` beside each figure; until 21:00 UTC the other lanes
are busy, so give each deciding time with its load and say whether its margin is wide enough that the load
cannot change the branch (if it could, say so: it is re-timed inside the window). Anything outside a table goes
to the orchestrator and you do not build on it.

Report in two parts so the orchestrator can revise record 0065 early:
- Report 1 (build/m4.5e2/il-analyst-report-1.md), as soon as P86 (a) to (f) and S51 (a) and (b) are done: each
  row, its branch, its evidence (file and excerpt), the IL node kinds and operand orders the encoder will meet.
- Report 2, when the rest is done: P86 (g) to (j), S51 (c) and (d), the same way, and the inventory chapter's
  paragraphs written. For S51 (c) say exactly what `*q` needed (the facts in the Viper that made the walking loop
  verify, or the failing row if none did) and the times: these become an owner question (460) in full.
Keep build/m4.5e2/il-analyst-state.md current. After report 2 you are replaced by a fresh instance for Part A's
lowering (the plan: the il-analyst is replaced after the spikes).
