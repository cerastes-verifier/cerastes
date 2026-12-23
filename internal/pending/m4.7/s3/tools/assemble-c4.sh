#!/usr/bin/env bash
# assemble-c4.sh: cut Commit 4 from the working tree: every change and every new file but the handoff.
set -euo pipefail
S=build/m4.7/s3
mapfile -t specs < <(git status --porcelain -uall | grep -v ' internal/handoff.md$' | cut -c4-)
"$S/tools/cut2.sh" c4 "$S/drafts/commit4-msg.txt" "${specs[@]}"
