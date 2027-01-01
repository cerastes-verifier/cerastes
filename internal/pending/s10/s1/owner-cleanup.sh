#!/usr/bin/env bash
# For the owner, on the Mac. The harness denied an agent of S10 session 1 an `rm -rf` of its own test binaries, so the session left this directory (about 7 MB).
# It holds compiled probe programs and nothing else; every source is in internal/pending/s10/eval/R1/confirm-programs/.
D=/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/confirm/R1/nat
[ -d "$D" ] && rm -r "$D"
