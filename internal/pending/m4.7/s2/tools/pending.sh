#!/usr/bin/env bash
# pending.sh: copy the session's evidence into internal/pending/m4.7/s2 (idempotent; run again before the close).
set -euo pipefail
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7
S=build/m4.7/s2; D=internal/pending/m4.7/s2
rm -rf "$D"; mkdir -p "$D"/{briefings,tools,audits,probes,part-c-tests}
cp $S/*report*.md $S/interface-notes.md $S/orchestrator-state.md "$D"/
cp $S/briefings/*.md "$D"/briefings/
cp $S/tools/*.sh "$D"/tools/; cp $S/x5/proofs.sh "$D"/tools/proofs.sh; cp $S/x5/analyze.py "$D"/tools/analyze.py
for a in a a2 x x2 x3 x4; do
  (cd $S/audit-$a && find . \( -name '*.c' -o -name '*.cpp' -o -name '*.py' -o -name '*.sh' \) -size -64k -print0 | sort -z | tar --null -T - -czf "$OLDPWD/$D/audits/audit-$a.tar.gz")
done
cp $S/audit-x2/p/q726_*.c "$D"/probes/
cp $S/il-analyst-c/probes/p2.c "$D"/probes/q727_p2.c; cp $S/il-analyst-c/probes/p2_control.c "$D"/probes/q727_p2_control.c
cp $S/edg-backend-c/r2/e03g.c "$D"/probes/consumed_beside_global.c
cp $S/il-analyst-d/l/t0new.c "$D"/probes/two_made_two_destroyed_exit3.c
cp $S/test-mutator-d/probe3/all.c "$D"/probes/four_outputs_no_verdict.c
cp -r $S/pending-probes/* "$D"/probes/
cp $S/lint-owner-b/probes/statics_nofn.vpr $S/lint-owner-b/probes/deep.vpr "$D"/probes/ 2>/dev/null || true
cp $S/lint-owner-c/pr2/d.c "$D"/probes/lint_static_structs_helper_int.c 2>/dev/null || true
cp $S/part-c-tests/* "$D"/part-c-tests/ 2>/dev/null || cp -r $S/part-c-tests/. "$D"/part-c-tests/
cp $S/test-mutator-e/mutate-owed.md "$D"/mutate-owed-part-x.md; cp $S/test-mutator-b/mut-owed-2.md "$D"/mutate-owed-part-a.md
cat >> "$D"/mutate-owed-part-x.md <<'TXT'

## The reasons of the 18 new groups

- **V197, V199, V200, V203, V204 (record 0076 item 8's own rows; agreed by the advisor, `advisor-report-5.md`, follow-up, section 3): the
  callee's precondition refuses.** The declared-only callee requires `none < amt < write` for each passed amount (V199, V200), both cells'
  liveness together (V203, V204) and full permission to both cells (V197; this holds because both cells are of one field, `v_int`). A
  precondition is checked at the call and never assumed, so with a row dropped a failing state still ends in an error at the call: the
  rows give the category and the message, they do not carry the proof. This replaces the wording in `test-mutator-e-report-1.md`.
- The other 13: `test-mutator-e-report-1.md`.
TXT
gzip -9c $S/test-mutator-b/run-a2.log > "$D"/run-part-a.log.gz; gzip -9c $S/test-mutator-d/run-x3.log > "$D"/run-part-x.log.gz
[ -f $S/box-full-check.log ] && gzip -9c $S/box-full-check.log > "$D"/box-full-check.log.gz
du -sh "$D"; find "$D" -type f | wc -l
