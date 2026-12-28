#!/usr/bin/env bash
# cut6.sh: Commit 6 (Part S) from HEAD, the src of c6b, and the working tree's documents and tests of Part S; prints the commit object, does not move the branch
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15; S=$W/build/s15/s4; D=$S/cut6-wt
git -C "$W" worktree add -q --detach "$D" HEAD
git -C "$D" checkout -q refs/tmp/s15-s4-c6b -- src
cp "$W"/tests/memory/str_result_* "$D/tests/memory/"; cp "$W"/tests/memory/negative/str_result_* "$D/tests/memory/negative/"
cp "$W/tests/README.md" "$D/tests/README.md"
cp "$W"/doc/modules/ROOT/examples/annotations/string_result*.c "$D/doc/modules/ROOT/examples/annotations/"
cp "$W/doc/modules/ROOT/pages/annotations.adoc" "$W/doc/modules/ROOT/pages/memory.adoc" "$D/doc/modules/ROOT/pages/"
cp "$W/internal/decisions/0078-const-objects.md" "$D/internal/decisions/"
python3 -I - "$W" "$D" <<'PY'
import sys
W,D=sys.argv[1:]
s=open(W+'/internal/encoding.md').read(); d=open(D+'/internal/encoding.md').read()
i=s.index('### The string of a result (record 0078 item 12'); j=s.index('### The address of a read-only block as a pointer',i)
open(D+'/internal/encoding.md','w').write(d.rstrip('\n')+'\n\n'+s[i:j].rstrip('\n')+'\n')
s=open(W+'/internal/notes/m8.md').read(); d=open(D+'/internal/notes/m8.md').read()
i=s.index('## From S15 session 4'); j=s.index('\n## ',i+5); n=s[i:j].rstrip('\n').split('\n')
keep=[l for l in n if not (l.startswith('- **A `const` object') or l.startswith('- **The address of') or l.startswith('- **In C++ a `const` pointer') or l.startswith('- **Exit 3'))]
keep[0]=keep[0].replace('items 11 and 12','item 12')
k=d.index('## From S15 session 3'); k=d.index('\n## ',k+5)
open(D+'/internal/notes/m8.md','w').write(d[:k].rstrip('\n')+'\n\n'+'\n'.join(keep)+'\n'+d[k:])
PY
mkdir -p "$D/internal/pending/s15/s4"
cp "$S"/{edg-backend-report-1,edg-backend-report-2,il-analyst-l-b-report-1,il-analyst-v-b-report-1,test-mutator-b-report-2,test-mutator-c-report-1,auditor-report-1,counsel-report-2}.md "$D/internal/pending/s15/s4/"
git -C "$D" add -A; git -C "$D" commit -q -F "$S/orch/msg6.txt"; git -C "$D" rev-parse HEAD
