#!/usr/bin/env bash
# cut3.sh: Commit 3 (Part F) as a commit object on HEAD, from W's working tree without the files of Commit 4 and Commit E; ref refs/tmp/s14-s2-c3
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s2; C=$S/cut-c3
[ -e "$C" ] && git -C "$W" worktree remove --force "$C"
git -C "$W" worktree add -q --detach "$C" HEAD >/dev/null 2>&1
{ git -C "$W" diff --name-only HEAD; git -C "$W" ls-files --others --exclude-standard; } | sort -u | grep -vE \
 -e '^tests/memory/verifast/push_all\.c$' -e '^tests/memory/negative/push_all_' \
 -e '^doc/modules/ROOT/pages/tutorial/' -e '^doc/modules/ROOT/examples/tutorial/' \
 -e '^internal/decisions/00(38|71)-' -e '^internal/notes/m4.8-triage.md$' -e '^\.claude/' > "$S/cut3.list"
while read -r f; do if [ -e "$W/$f" ]; then mkdir -p "$C/$(dirname "$f")"; cp -p "$W/$f" "$C/$f"; else rm -f "$C/$f"; fi; done < "$S/cut3.list"
# the source is the proved snapshot f3, whatever W holds by now (Commit E goes into W on top)
git -C "$C" checkout -q refs/tmp/s14-s2-f3 -- src include scripts/check.sh internal/encoding.md; rm -f "$C/src/viper/selftest_cases104.inc"
python3 - "$W" "$C" <<'PY'
import subprocess, sys
W, C = sys.argv[1:]
old = lambda f: subprocess.run(["git", "-C", W, "show", "HEAD:" + f], capture_output=True, text=True, check=True).stdout
# Commit E's sentences: record 0077 item 8's last one and m8.md's entry on question 1421 stay as HEAD has them
f = "internal/decisions/0077-walks-that-keep-their-structure.md"; t = open(f"{C}/{f}").read(); o = old(f)
key = "A function whose contract hands the head over by its block site"
i, j = t.index(key), t.index("\n\n**9. Nested**"); oi, oj = o.index(key), o.index("\n\n**9. Nested**")
open(f"{C}/{f}", "w").write(t[:i] + o[oi:oj] + t[j:])
f = "internal/notes/m8.md"; t = open(f"{C}/{f}").read(); o = old(f)
k = o.index("- **A `return` whose `ensures` has a block site over a node"); line = o[k:o.index("\n", k) + 1]
if line not in t:
    a = "- **A `for` step that reads the cursor after moving it**"; assert t.count(a) == 1; t = t.replace(a, line + a)
open(f"{C}/{f}", "w").write(t)
PY
git -C "$C" add -A -- src tests scripts internal doc include
c=$(git -C "$C" commit-tree "$(git -C "$C" write-tree)" -p "$(git -C "$W" rev-parse HEAD)" -F "$S/rec/msg-3.txt")
git -C "$W" update-ref refs/tmp/s14-s2-c3 "$c"; git -C "$W" worktree remove --force "$C"
echo "$c"; git -C "$W" diff --stat HEAD "$c" | tail -1
