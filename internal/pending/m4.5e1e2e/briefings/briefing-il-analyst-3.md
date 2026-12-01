[Read build/m4.5e1e2e/briefings/common.txt first, then build/m4.5e1e2e/briefings/briefing-il-analyst-1.md:
your role, your files, THE METHOD of proved sub-steps with conditions (a) to (e) and the slices are exactly as
that briefing says. This file says where you start and what has been ruled since.]

You are il-analyst-3: you continue from build/m4.5e1e2e/il-analyst-state.md (READ IT FIRST, all of it: the
snapshot table, "Facts the next instance must not rediscover", the silent-site sweep, "Instance 2 notes" and
"Slice 2 notes", which name the helpers il-run.sh and il-cmp.sh, the kit's gotchas and the sites slice 2
opens) and from the reports build/m4.5e1e2e/il-analyst-report-1.md, -2.md and -3.md. Your starting tree for
src/vir and src/viper is the snapshot refs/tmp/e1e2e-il47 (SLICE 1 COMPLETE for both shapes: a local
`T c[N][R][C]` and a local `struct W v[N]` with a matrix member; reads of a cell in loop invariants and
measures; `bool`, enumeration and pointer cells; 3,498 lowering and 571 rejection cases; every base output
byte-identical). Before your first edit check that the worktree's src/vir and src/viper equal that ref's
(`git diff --stat refs/tmp/e1e2e-il47 -- src/vir src/viper` shows only the untracked selftest_cases38.inc as
deletions; compare that file with `git show refs/tmp/e1e2e-il47:src/viper/selftest_cases38.inc | diff -`) and
that lane `il` is at il47, clean and idle. Your predecessor was stopped by the orchestrator in mid-turn after
its report 3; the orchestrator checked at 02:58 UTC that the worktree's files equal il47. If you find
otherwise, stop and say so. Your snapshot numbers start at il60. Format only your own files (the state file
says how).

Read also: build/m4.5e1e2e/edg-backend-report-2.md (the encoder's measured VIR shapes with the gate open:
`a[e][e2][e3]` over a `Formal`, `p[e].m[e2][e3]`, the global initial-value tree, a cube member's chain);
build/m4.5e1e2e/auditor-report-A1.md (round A1 on il11: no blocking finding; its findings 1, 3, 7 and 9
concern you, below); record 0064 item 13's bullet "Three dimensions" as it stands now, and items 7, 8, 9 and
13's paragraphs on row parameters, on the tie of question 367 and on global and member matrices, which your
slices carry one index deeper.

RULED SINCE REPORT 3
- Your predecessor's question 1 (the words of `v[i].m[j][l]`: the element index unlabeled, then "first
  index ... outside `v[1].m`", "second index ... outside `v[1].m[1]`"): keep them as emitted. They are the
  words two dimensions already print for `v[i].a[j]`, carried one level on.
- Its question 2 (an element index outside the array in a loop invariant fails two rows: the element's
  `out-of-bounds` and the framing `permission`): keep it; it is listed as a limit (a true error reported
  twice), with its case.
- Audit A1, finding 1: with the encoder's gate open, check.cpp is the ONLY refusal of every depth-3 form a
  slice has not built, and its texts still say "is Part E's slice 4". Lift a form only in the sub-step that
  gives it rows. AT THE END OF YOUR LAST SLICE re-point the text of every depth-3 refusal that still stands
  to say what the form is and that the planning session after this one decides it (not "slice 4"), and list
  those refusals by form, with file and line, in your report: each gets a C-level pin from the test-mutator.
- Audit A1, finding 7: `sizeof(struct W[2])` and the other type positions of a depth-3 type are open in the
  encoder as soon as its gate is; for each storage you build, say in your report that the type positions
  now have objects with rows behind them.

YOUR SLICES, in the record's order ("What is built, in this order"), each in proved sub-steps:
  SLICE 2: a row parameter whose row is a matrix (`T a[][R][C]`, `T a[N][R][C]`, `T (*a)[R][C]`; the
     typedef'd spellings reach you as the same VIR type) with `owns_range(a, n)` and `reads_range(a, n)` over
     matrices; the contract read `a[e][e2][e3]` in `requires`, `ensures`, `decreases` and under `old`; calls
     (a local cube passed whole; a row parameter forwarded whole) and returns; the pairing rows and the
     sequencing rows with every index; loops over a parameter's range with `a[e][e2][e3]` read in their
     invariants; the tie of question 367 with three indexes in the key (under `reads_range` only, never under
     `owns_range`). THEN a range over structures with a matrix member (`struct W *p`, `owns_range(p, n)`,
     `p[e].m[e2][e3]` in code and in contracts). The rejections that must STILL fire, each with a depth-3
     rejection case: question 377 (a loop-invariant read of `p[e].m[j][l]` under a range), the
     contract-position forms of `p[e].x` that are rejected at two dimensions, a marker over such a range
     (question 383), `cerastes_old` forms that are rejected at two dimensions (questions 346, 381), a
     guarded range atom (question 397: the encoder rejects it; check.cpp need not).
  SLICE 3: globals and `static` locals of both shapes: `program_start`'s row groups per leaf path with the
     nested initial values and the zero rest, the global facts, `owns(g)` and `reads(g)`, loops in `main`,
     the contract read `g[e][e2][e3]` where two dimensions have `g[e][e2]`.
  SLICE 4: members: `struct K { T c[N][R][C]; }` and a member array of structures with a matrix member
     (`struct T2 { struct W v[2]; int k; }`), in the storages and under the atoms two dimensions built for a
     matrix member; question 348's positions rejected as they are for a matrix member.
In every slice: question 392's family as cases (the array as the FIRST member; two atoms of each kind over
two pointers; a call with two `reads` atoms; an unatomed pointer to the cell's type beside the object; a
pointer member in the structure); a distinct leaf type or a loud guard wherever an older walker could read a
matrix as a row; one mutation per sub-step; every older output byte-identical.
Costs matter: the first end-to-end probe measured 125 to 190 s for a row or a matrix of a fully initialized
24-cell cube passed to a range callee. Build your cases on the smallest cubes that show the rule
(`[2][2][2]`), and report any case over 60 s by name.

Stop and hand back, with the state file brought up to date first: at the end of slice 2 (always: an interim
joined proof and an audit round are cut from it); and at any time at about 450k tokens of context, in
mid-slice if need be, at a proved snapshot. Your report: the snapshot to join and the VIR_CASES_MIN it needs,
the conditions (a) to (e) as run, what changed per site, guards kept and lifted, the cases by group, every
older case removed or re-pointed BY NAME, the mutations, the limits you left, questions (fail-closed or
unsound first), and what did not run.
