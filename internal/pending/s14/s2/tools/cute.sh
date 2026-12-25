#!/usr/bin/env bash
# cute.sh: Commit E (question 1421) as a commit object on HEAD (Commit 3), from W without Commit 4's files; the encoding and lint patches applied; ref refs/tmp/s14-s2-ce
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s2; C=$S/cut-ce
[ -e "$C" ] && git -C "$W" worktree remove --force "$C"
git -C "$W" worktree add -q --detach "$C" HEAD >/dev/null 2>&1
{ git -C "$W" diff --name-only HEAD; git -C "$W" ls-files --others --exclude-standard; } | sort -u | grep -vE \
 -e '^tests/memory/verifast/push_all\.c$' -e '^tests/memory/negative/push_all_' \
 -e '^doc/modules/ROOT/pages/tutorial/' -e '^doc/modules/ROOT/examples/tutorial/' \
 -e '^internal/notes/m4.8-triage.md$' -e '^\.claude/' -e '^scripts/(lint_|test_lint|testdata)' > "$S/cute.list"
while read -r f; do if [ -e "$W/$f" ]; then mkdir -p "$C/$(dirname "$f")"; cp -p "$W/$f" "$C/$f"; else rm -f "$C/$f"; fi; done < "$S/cute.list"
git -C "$W" diff --quiet HEAD -- internal/encoding.md && git -C "$C" apply "$S/edg-backend-c/encoding-e.patch"
if [ -e "$S/lint-owner-b/READY-E" ]; then git -C "$C" apply "$S/lint-owner-b/commit-e-lint.patch"; else echo "(no lint patch yet)"; fi
git -C "$C" add -A -- src tests scripts internal doc include
c=$(git -C "$C" commit-tree "$(git -C "$C" write-tree)" -p "$(git -C "$W" rev-parse HEAD)" -F "$S/rec/msg-e.txt")
git -C "$W" update-ref refs/tmp/s14-s2-ce "$c"; git -C "$W" worktree remove --force "$C"
echo "$c"; git -C "$W" diff --stat HEAD "$c" | tail -1
