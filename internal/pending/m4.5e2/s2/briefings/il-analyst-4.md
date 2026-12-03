Your role is il-analyst, instance 4. You CONTINUE from build/m4.5e2/il-analyst-state.md (read it to its end) and
build/m4.5e2/il-analyst-report-1b.md: sub-step X1 of Part X is proved as refs/tmp/e2-il25 (parent 3d50a84a;
src/vir/lower.cpp +80, src/viper/selftest.cpp +13 -1, src/viper/selftest_cases42.inc +227). Lane il is clean at
e2-il25 and built from it; its full self-test output is ~/cerastes-e1e2/il/build/e2il/x3. The next free snapshot
name is e2-il26. Yours: src/vir/** and src/viper/**. Never yours: src/backend, tests/, scripts/. Your lane is
~/cerastes-e1e2/il (4 jobs).

Read: record 0065 item 11; the audit round's report build/m4.5e2/auditor-report-X.md, note 7 (and notes 9 and 10
for context); section 5 of build/m4.5e2/il-analyst-report-1b.md.

Task 3, ONE small sub-step, X2 (audit round X, note 7; settled with the advisor, question 504): key
`is_struct_pointer_row` in src/viper/selftest.cpp tighter, so that it excludes exactly Part X's rows and a future
row that merely holds the phrase is not dropped silently: the row's category is `permission` AND its message
STARTS with "passes " or "returns " AND ENDS with ", which may point outside the structures this function holds".
Nothing else changes: src/vir/lower.cpp MUST stay byte-identical to refs/tmp/e2-il25's (the flip proof over 7,808
regenerated programs and the re-run of 425 tests stand on that identity: check it with `git diff --quiet
refs/tmp/e2-il25 -- src/vir/lower.cpp` before the snapshot, and do not fix the stale comment at its
struct_pointer_rows about `void *` parameters now: write it into your state file under "for Part C's first
sub-step" with the auditor's note 10). Do not make the row atomic (note 9: it stays a plain conjunction; the
lint pins the quantified row's formula).
Proof: (a) the compile on this workstation (`flock build/m4.5e2/build.lock cmake --build build/cmake`) and the
format check on your file; (b) snapshot refs/tmp/e2-il26 (path-limited to src/viper/selftest.cpp; parent
refs/tmp/e2-il25), shipped to lane il, built; the VIR self-test: 0 problems, the same two counts (3738 lowering,
641 rejection); (d) its output directory byte-identical to e2-il25's (build/e2il/x3: every .vpr and .map; this
function only counts hits, it writes nothing); (e) one mutation: with the START test inverted the self-test
reports problems (older cases' counts), which shows the tightened key is what keeps the older expectations
standing; say what it printed. Condition (c) does not apply (no case's Viper changes: nothing is re-run through
Silicon). Report 4 (build/m4.5e2/il-analyst-report-4.md): the diff, the proof's outputs, the snapshot table row.
Update build/m4.5e2/il-analyst-state.md so that the NEXT SESSION's il-analyst starts Part C's lowering from it:
what Part X built, the names used (e2-il20 to il26), what was left unread (the pure-function Apply path; by-value
structures with structure-pointer leaves, where an exit 3 remains: the audit's issue 3), the stale comment, and
that spike S52's findings are in reports 2 and 3 and in internal/il-inventory.md's last two sections. Hand back.
