[Read build/m4.5e1e2e/briefings/common.txt first, then build/m4.5e1e2e/briefings/briefing-il-analyst-1.md:
your role, your files, THE METHOD of proved sub-steps and the slices are exactly as that briefing says. This
file says where you start and what has been ruled since.]

You are il-analyst-2: you continue from build/m4.5e1e2e/il-analyst-state.md (READ IT FIRST: the snapshot
table, the facts the next instance must not rediscover, the re-argued table of the internal-error sites) and
from your predecessor's reports build/m4.5e1e2e/il-analyst-report-1.md and il-analyst-report-2.md. Your
starting tree for src/vir and src/viper is the snapshot refs/tmp/e1e2e-il11 (slice 0 and slice 1 shape (i):
a local `T c[N][R][C]` with allocation, access, scope exit, arguments, loop places and sequencing; 3,391
lowering and 555 rejection cases; every base output byte-identical). Before your first edit, check that the
worktree's src/vir and src/viper equal that ref's (git diff --stat refs/tmp/e1e2e-il11 -- src/vir src/viper
is empty) and that lane `il` is at il11, clean and idle; if either is not so, stop and tell the orchestrator.
Your snapshot numbers start at il20.

Read also, before sub-step 1f: build/m4.5e1e2e/edg-backend-report-2.md (the encoder's measured VIR shapes
with the gate open) and edg-backend-report-3.md (the table of whole-value positions); record 0064 item 13's
bullet "Three dimensions" as it stands now (it was amended after report 1: the paragraphs "The rows", "Not
built at this depth: whole structure values" and "A range atom under a guard").

WHAT HAS BEEN RULED SINCE REPORT 1
- 396, as measured: for an element `v[i]` of an array of `struct W` (W has a matrix member) every whole-value
  use the encoder could write reaches the VIR cell by cell, or as an `Aggregate` of cell reads; the encoder
  rejects all of them at the C line and check.cpp cannot see them. So there is no list of forms for
  check.cpp to refuse. What you owe instead: ONE rejection case showing that a hand-built STRUCT-VALUED
  node (a Load, and a Store, of type `struct W`) over a place rooted at an `ElemAddr` of an array of W is
  refused by check.cpp by type and path (if today's depth-2 position rule already refuses it, say which
  rule and pin it by its text); and positives showing that the cell-by-cell statements the encoder would
  write are ordinary three-index accesses.
- Through a pointer the predicate does not apply: `struct W *p = &v[i];` then `p->m[j][l]` and a whole
  `t = *p` (cell by cell through `p`) stay accepted. Give this a case pair in 1f (verifying; and failing on
  a wrong value), and say in your report what terms the cells have and why Silicon matches them to the
  array's three-binder permission.

YOUR SUB-STEPS, in this order
  1f  shape (ii) as an automatic local: `struct W { ...; T m[R][C]; ... } v[N]`, `v[i].m[j][l]`. As your
      predecessor planned it (its state file and report 2, "NOT DONE"): a distinct deep-leaf type with a
      member path (never an ElemLeaf), `agg_array_alloc_method` and its scope exit, loop places, the
      `split_candidates` aggregate_element branch, check.cpp's local-only allowance. Question 392's family
      as cases: the matrix as the FIRST member of W; a pointer member in W; an unatomed `int *q` beside `v`;
      a call with two `reads` atoms; two atoms of each kind over two pointers where the slice has them.
  1g  loop-invariant and measure reads of a cell, `c[e][e2][e3]` and `v[e].m[e2][e3]`, for the LOCAL shapes.
      Your predecessor refused them (rc `e1e2f_rej_cube_cell_in_loop_invariant`), so a loop that writes a
      cube loses its values and nothing can be proved about a cube a loop filled; two dimensions have the
      read (`inv_row_elem`). Build it as two dimensions built it, one index deeper: framing, the bound rows
      of the invariant's indexes, the fill loop and the sum over three nested loops (the shape of spike S48
      (m), tests/viper-smoke/memory/s48_m_cube.vpr) with a wrong-claim twin per row kind. IF it needs an
      assumed fact of a shape the lowering does not already emit, or a tagged inhale, do NOT write it: stop
      on 1g, keep the refusal, and report the limit with the exact fact it would need.
  1h  cell types: a case each for a cube of `bool`, of an enumeration and of pointers (the record's cell
      types; two dimensions have one each).
  Then report (slice 1 complete), and go on with SLICE 2 (a row parameter whose row is a matrix; ranges over
  matrices; the contract read `a[e][e2][e3]`; calls and returns; the tie of question 367 with three indexes;
  a range over structures with a matrix member and `p[e].m[e2][e3]`). When slice 2 opens those paths,
  check.cpp's refusals of question 377 (a loop-invariant read of `p[e].m[j][l]` under a range) and of the
  contract-position `p[e].x` forms that stay rejected must still fire: a depth-3 rejection case each.

Stop and hand back: at the end of slice 1 if you are past 350k tokens of context; otherwise at the end of
slice 2; and at any time at about 500k. Bring the state file up to date first.
