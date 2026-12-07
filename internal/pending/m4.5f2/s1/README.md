# M4.5f2 session 1: details kept for later commits

- `partR-encode.md`, `partR-vir.md`: Commit R's classification of every source text that named M4.5f2 (by
  edg-backend and the il-analyst). Texts marked **MIXED** cover a form this row lifts and one that stays; each is
  split by the commit that lifts its form (audit AR, should-fix 1: encode.cpp ~24710, ~24720, ~9425, ~10265;
  check.cpp ~1296, ~1402, ~7087/~7093, among others). **Gate for the row's last commit:** `git grep -n 'M4\.5f2' --
  src/ scripts/lint_viper.py` returns only hits that are justified (history comments).
- Audit AR's note 2: encode.cpp ~8597's text holds only while invariant instances are refused earlier (~8419);
  Commit 4 (record 0070 item 10) must not route an invariant's instance through that branch with the text unchanged.
- Audit A1's should-fix items (build/m4.5f2/s1/auditor-report-A1.md, kept here in substance), taken by Part A2 to A4
  unless marked: (1) an unfilled `pbody` reads as 0069's shape: a `shaped` flag set by the reader's step 2, refused
  by `check.cpp` and the lowering when unset, `nullable` set where the shell is built; (2) `has_atom`
  (lower.cpp ~346) gets an explicit `Instance` branch with a case; (3) the silent-drop backstop for `fold_statement`
  now, for loop invariants and `check` by Part D; (5) self-test cases for check.cpp's "over a link that does not
  point to the structure" and lower.cpp's "an instance without a predicate reached lowering"; note 9: must-fail
  pins for near-miss guard spellings; note 10: whether `Type::operator==` compares a link's pointee qualifiers;
  note 11: lower.cpp ~9896's unchecked `inst.callee`.
- **Texts that still name M4.5f2 after Commit 1** (`git grep -n 'M4\.5f2' -- src/ scripts/lint_viper.py`), each for a
  form a later commit lifts: Commit 2 (Part B) — the lint's value-clause and getter-over-a-nullable-predicate texts,
  encode.cpp's getter `ensures` (~8012), value clause (~8689), getter over a nullable or nesting predicate (~9043,
  ~9048, ~10315/10316); MIXED, split by Commit 2 — a loaded read in a `pure` function (~9755), a getter's value that
  applies a function (~9862), a getter applying a getter (~9907), check.cpp's read of a member under an unfolding
  (~1563), a getter applied outside a contract (check.cpp ~7208/~7214); Commit 4 (Part D) — an instance in a loop
  invariant (~8922), a predicate in a `decreases` (~8926, also Commit 2), `fold`/`unfold` in a function with a loop
  (~30626, check.cpp ~1743); MIXED, split by Commit 4 — a measure applying a function (~9871), a getter in a `check` or
  a loop invariant (~9911, ~10805, check.cpp ~1515; the `check` half is M8). History comments (selftest_cases50.inc,
  check.cpp ~1318/~1380, lower.cpp ~9525/~31205, vir.h) are justified.
- **Owed to Part D** (from the lowering's and the reader's state files): the back edge's leak rows need the
  `perm(P(a)) <= write` row per invariant instance of a nullable predicate (as the return has, audit A 1); the
  reader's silent-drop backstop (`dropped_clauses_`) covers `encode_contract` and `fold_statement`, not yet loop
  invariants and `check` (audit A1, 3); the MIXED texts above that name Commit 4; `encode.cpp` ~8597's text (audit AR,
  note 2). Session 1's reports and audit reports are under `build/m4.5f2/s1/` (git-ignored, kept until the row closes).
- **Leak-row placement and presence** (audit BL, 2; the sweep): a leak end row moved to a loop's back edge with the
  loop row's map message lints clean, like its deletion, and a must-fail test then verifies. Part D writes the back
  edge's leak rows and their lint rule, so it is where a presence rule (after `label l_end`: the token row and one
  `forperm` row per declared predicate; at a back edge: the loop's rows) is built, with twins.
