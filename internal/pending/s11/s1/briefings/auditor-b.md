# Audit B (S11 session 1): Part B, the null test on the other root (60 minutes)

You are the soundness-auditor, a fresh instance. Read first `$S/briefings/common.md` (S =
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1`). You read the diff of the snapshot
ca24912459a5f40fe414617296a8cf65c455521a against Part A's text (aa555bda538c8048a6840d64a95882c0d6931f4e: `git diff aa555bda538c8048a6840d64a95882c0d6931f4e ca24912459a5f40fe414617296a8cf65c455521a -- src`) in the audit worktree `$S/audit-b-wt` (its
`build/env.sh` points at `$S/frozen/b1/`; Part A's binaries are `$S/frozen/a1/`, the base's `$S/frozen/base/`). Probes go to
`$S/audit-b/`, your report to `$S/auditor-report-B.md`. **Machine share: 1 verifier run.** Part A itself passed Audit A
(`$S/auditor-report-A.md`): do not audit it again, but attack where the two meet.

**The rule** (record 0065 item 19b, `internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md`): a block disjointness
against another root O reads `O != null ==> block_of(A) != block_of(O)`, at four sites: `add_token`, the heap place's `gt`,
part against part, and a value place against a heap array part. **It is sound only if every place of O is off where O is
null.** Table T-B (`$S/il-analyst-b-report-1.md`) claims that with lines per kind of root.

**The question that decides:** can a wrong program now verify? In this order:
1. **The premise at each of the four sites, for each kind of root**: a parameter, a root through a load (`p->q`, `*pp`), a
   pointer local, its entry ghost `hb_`, the `eb_`/`lb_` pair of a global pointer, an owner's value, a structure's part, 19a's
   cell place. Read the guards yourself; then attack with programs where O is null at the entry **and assigned in the loop** to
   A's block, to a new block, to a part of A's block.
2. **The leak row** (`loop_token_exemption` reads the same guard and widens with it): a program that drops, double-frees or
   hands on a block in an iteration beside a null root must still be reported (`leak`, `invalid-free`, `permission`), in a
   plain loop, under `break`/`continue`/`return`, at `main`'s end, with vlibc's allocator (`ktv_`).
3. Two null roots; a root that is null on one path only; two roots that are one block and both non-null (as before 19b).
4. The value place against a part: a pointer into the part itself (`x = &s->a[1]`) beside `s` null or not; two structures; a
   nested structure's part; the part's bound assigned from another root than the one tested.
5. `$S/tools/nulltest_pairs.py` (V-B's rule): can it accept a wrong O, the place's own root, a dropped conjunct? Its result
   and the lists: `$S/lists/vb-prediction-2.txt` (52 programs) and `vb-selftest-2.txt` (13 cases, +2 new ones of Part A), cut from Part A's text before the build; the implementer's proofs in `$S/il-analyst-b-report-2.md`: exactly those changed, 0 failing. (`selftest_cases75.inc` differs from Part A's snapshot in layout only.) One departure to judge: a value place beside an array part of its OWN root keeps the bare conjunct (`own_root` in the code).
6. C++ mode for at least four of the programs; vacuity (a false check in a loop body and after it, on two shapes).

**Known, not to be reported again:** the receiver residual (`heap_loop_null_root_receiver_false_alarm.c`, home M8), the two
base defects of `internal/pending/s11/s1/base-defects/`, Audit A's notes N1 to N10.

**Report:** the verdict (passed / passed with should-fix / blocking), each finding with program, expected and actual result,
unsound or fail closed, severity; what you did not check. Hand back the path, the verdict and the blocking list. Never call
the advisor.
