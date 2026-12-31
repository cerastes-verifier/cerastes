#!/usr/bin/env bash
# Self-test of stopours.sh on harmless processes that this script starts itself.
T=$(cd "$(dirname "$0")" && pwd); W=${T%/build/*}; so="$T/stopours.sh"
set -m # every background job gets a process group of its own
run() { "$so" "$@" 2>&1 | cut -c1-150; echo "    -> status ${PIPESTATUS[0]}"; }
alive() { ps -o pid= -p "$1" >/dev/null && echo alive || echo gone; }
claude=$PPID
while [ "$claude" -gt 1 ] && [ "$(basename "$(ps -o comm= -p "$claude")")" != claude ]; do claude=$(ps -o ppid= -p "$claude" | tr -d ' '); done
echo "A bad ids"; run -n ""; run -n abc; run -n 0; run -n 1; run -n -5; run; run -n --match abc
echo "B claude ($claude), its parent shell, a process of root, all with -n"
run -n "$claude"; run -n "$(ps -o ppid= -p "$claude" | tr -d ' ')"; run -n "$(ps -axo pid=,uid= | awk '$2==0 && $1>1 {print $1; exit}')"
cd "$W" || exit 1
sleep 301 & ours=$!
cd / || exit 1
sleep 302 >/dev/null 2>&1 & foreign=$!
cd "$W" || exit 1
bash -c 'sleep 303; : .claude/shell-snapshots/' >/dev/null 2>&1 & shell=$!
sleep 1
echo "C ours ($ours), -n then for real"; run -n $ours; echo "  after -n: $(alive $ours)"; run $ours; echo "  after: $(alive $ours)"
echo "D not of this worktree ($foreign)"; run $foreign; echo "  after: $(alive $foreign)"
echo "E a session shell ($shell)"; run $shell; echo "  after: $(alive $shell)"
echo "F one bad id beside a good one stops nothing"; sleep 304 & g=$!; run $g ""; run $g $foreign; echo "  after: $(alive $g)"
echo "G --match: only ours, and nothing for another's"; run -n --match "sleep 302"; run -n --match "sleep 303"; run --match "sleep 304"; echo "  after: $(alive $g)"
echo "H a group that ignores TERM is killed after 5 s"; perl -e '$SIG{TERM}="IGNORE"; sleep 305' & i=$!; sleep 1; run $i; sleep 1; echo "  after: $(alive $i)"
echo "I an orphaned loop script of this worktree"
printf '#!/bin/bash\nwhile :; do sleep 1; done\n' > "$T/loop-test.sh"; chmod +x "$T/loop-test.sh"
"$T/loop-test.sh" & l=$!; sleep 1; run -n $l; run $l; echo "  after: $(alive $l)"; rm "$T/loop-test.sh"
echo "J a run under memrun, stopped by --match (its group, not memrun's caller)"
MEMRUN_SLOTS="$T/../slots-test" "$T/memrun" sleep 306 & m=$!; sleep 1; run --match "sleep 306"; sleep 1; echo "  memrun: $(alive $m)"
rm -rf "$T/../slots-test"
echo "cleanup: the processes left are sleep 302 and 303, which stopours refuses; they end alone"
