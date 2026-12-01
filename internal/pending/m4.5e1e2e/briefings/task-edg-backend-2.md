TASK 2 for edg-backend: the encoder's half of THREE DIMENSIONS, built AHEAD of the lowering and kept closed.

Read first: record 0064 item 13, the bullet "Three dimensions" (written on 2026-12-01, before code: it is the
rule text), with items 2, 5, 6 and 12 as far as that bullet names them; the comment above `kOpenDepth3` in
src/backend/encode.cpp and every use of `kOpenDepth3`, `kOpenIndexDepth`, `kOpenValueDepth2`,
`vir_index_depth` and `depth_limit_text`; internal/pending/m4.5e1e2d/recovered/
edg-backend-report-18-lines-37-116.md (the encoder's statements for a whole copy, from the last session).

Where things stand. The encoder's half for depth 3 was written in the last session and is gated: with
`kOpenDepth3` false the encoder rejects every type whose leaf path has three index steps at its C line. The
lowering has nothing for depth 3 yet; il-analyst-1 is building it now, in slices (locals; row parameters and
ranges; globals and static locals; members), each proved with hand-built VIR cases. Until a joined proof,
`kOpenDepth3` STAYS FALSE in every tree that anyone but you builds.

What to do, on a tree of your own (your lane `edg`; snapshot refs refs/tmp/e1e2e-edg<N>):
1. RE-READ the gated half against the record's bullet, function by function (the last session's draft of
   the two-dimension half lacked three things when it was re-read): for each of the bullet's paragraphs say
   what the encoder does today with the gate open, and what it lacks. In particular:
   - "The two shapes that are built": `T c[N][R][C]` and an element structure with a matrix member. EVERY
     OTHER type whose leaf path has three index steps must keep the rejection it has today with the gate
     open too (an element whose member array holds structures or arrays of another kind; question 382's
     nested element; a matrix of structures, question 363; a fourth index step, M8). Show each by a probe.
   - "Not built at this depth": a structure VALUE whose type has a leaf path of three index steps (a
     by-value parameter or result, a literal, an argument, `return u;`, a whole copy `w = u;`, `*p = *q;`)
     and the element copy `v[i] = v[j]` of elements that have a matrix member are rejected by the encoder at
     the C line (`unsupported_type`, the message naming record 0064 item 13 and the session that follows).
     `kOpenValueDepth2` opened values of depth 2: with `kOpenDepth3` open it must not thereby open values
     of depth 3. Item 12's two depth-2 types and its limit of 7 are unchanged.
   - "Carried over as written": every rejection that names a matrix, a row, a matrix member or an element
     with an array member applies to the depth-3 shapes with the tag it has (the list is in the bullet).
     For each, a probe at depth 3 with the gate open.
   - The bound rows' words ("the third index", "the third bound of `c`"), the row parameter's three
     spellings and the typedef'd ones with a matrix as the row, `sizeof` and computed types at depth 3,
     initializers with C's zero fill at depth 3 (nested lists per matrix and per row; brace elision follows
     item 16's measured rule: say what the encoder does with `{0}` and with a flat list at depth 3).
2. Build what the re-read finds missing, with the gate still closed in the tree you leave. Prove your half
   by your build and by scripts/rejections.py --base against R3's base
   (build/m4.5e1e2e/s0/rejected-base.txt, which the test-mutator is producing in the `work` lane now; if
   it is not there yet when you need it, produce your own base in your lane from the base build and say so):
   with the gate CLOSED nothing may differ from the base. A throwaway build with the gate OPEN, in your
   lane only, is how you probe (`build/cerastes verify <file> --keep-vpr`, single files): what reaches
   check.cpp and is refused there, what ends in an internal error, what the VIR of `c[i][j][l]`,
   `v[i].m[j][l]` and `a[e][e2][e3]` is (the il-analyst builds its cases from that shape: put the VIR text
   of each into your report).
3. Do NOT edit src/vir or src/viper (the il-analyst holds them), tests/ or scripts/lint_viper.py. A change
   you need there goes to the orchestrator. Do not ship into the `il` or `work` lanes.
4. internal/encoding.md: draft the paragraph for three dimensions in your report, not in the file yet.

Report 2 (Write tool, build/m4.5e1e2e/edg-backend-report-2.md): the re-read as a table (bullet paragraph;
what the encoder does with the gate open; what was missing; what you built), the probes with their
outcomes, the VIR texts, the proof with the gate closed, the snapshot ref, every place where the record's
bullet and the encoder disagree or the bullet is silent (as a question: fail-closed or unsound first, the
facts, what you would do), and what did not run. Then stop: the next task is the first interim joined proof,
when the il-analyst's slice 1 snapshot exists.
