#!/usr/bin/env bash
# Cleanup after M4.5e2 session 1 (2026-12-03). Written by the session's orchestrator for the owner.
#
# What this removes was made by EARLIER sessions (M4.5d1 to M4.5e1e2) and no later session needs it; the
# orchestrator may not delete what its own session did not create, so it is yours to run. What session 1 of
# M4.5e2 made and no one needs, the session removed itself on 2026-12-03 at 01:45 UTC: its lanes' build outputs
# (5.5 GB: build/e2-*, e2il, audit-A2, audit-B, audit-B2, lint-base-b9a35f5c), its 27 bundles on the box and its
# audit worktree .claude/worktrees/m4.5e2-audit. Its own worktree, which it ran in, is section 4's. Nothing here touches
# a live lane: the six containers cerastes-e1e2-{base,il,edg,work,lint,audit}, their directories
# ~/cerastes-e1e2/<lane>, the full check's container cerastes-fullcheck-ubuntu-26.04 and its directory
# ~/cerastes-s8/p-ubuntu-26.04, the image cerastes-e1d:26.04 and ~/cerastes-s8.bundle are kept (M4.5e2's next
# sessions use them).
#
# Usage:  bash cleanup.sh            # dry run: prints every command, runs nothing
#         bash cleanup.sh --run      # runs sections 1 and 2
#         bash cleanup.sh --run --optional   # also section 3 (the S8 CI rehearsal profiles)
# Every path and name is written out, except two places that use a pattern: the refs of section 1 (c), listed by
# their exact prefixes, and the lanes' build directories of section 2 (d), by the prefixes of M4.5e1e2's sessions
# (e1e2-, e1e2b- to e1e2f-; M4.5e2's own are e2-*, which no pattern here matches).
set -euo pipefail

RUN=0
OPTIONAL=0
for a in "$@"; do
    case "$a" in
        --run) RUN=1 ;;
        --optional) OPTIONAL=1 ;;
        *) echo "unknown argument $a" >&2; exit 2 ;;
    esac
done

do_cmd()
{
    echo "+ $*"
    if [ "$RUN" = 1 ]; then
        "$@"
    fi
}

REPO=/Users/mattborland/Documents/cerastes/cerastes
WT=$REPO/.claude/worktrees
BOX=matt@clang4.cpp.al
KEY=$HOME/.ssh/id_rsa

box()
{
    echo "+ (box) $*"
    if [ "$RUN" = 1 ]; then
        ssh -i "$KEY" "$BOX" "$*"
    fi
}

echo "== 1. The Mac (earlier sessions') =="

# (a) Worktrees of M4.5e1e2's sessions. Their branches are all ancestors of main (checked 2026-12-02 23:38 UTC).
# Clean, no submodule checked out (checked 2026-12-03 00:15 UTC):
for w in m4.5e1e2-audit m4.5e1e2c-audit m4.5e1e2d-audit m4.5e1e2e-audit m4.5e1e2e-audit3 m4.5e1e2f-audit; do
    do_cmd git -C "$REPO" worktree remove "$WT/$w"
done
# Clean but with their three submodules checked out, which `git worktree remove` refuses without --force:
for w in m4.5e1e2e m4.5e1e2f; do
    do_cmd git -C "$REPO" worktree remove --force "$WT/$w"
done
# m4.5e1e2b: its working tree has 6,845 tracked files deleted (its .gitignore among them) and one untracked entry,
# build/ (214 MB, a build directory); nothing uncommitted is lost: the branch is in main.
do_cmd git -C "$REPO" worktree remove --force "$WT/m4.5e1e2b"
# m4.5e1e2c-e: TWO UNCOMMITTED FILES (src/backend/encode.cpp, internal/encoding.md: a draft of Part E's encoder
# half from M4.5e1e2's continuation, superseded by what was committed). Their diff is saved first.
if [ "$RUN" = 1 ]; then
    git -C "$WT/m4.5e1e2c-e" diff > "$REPO/build/m4.5e1e2c-e-uncommitted.diff"
fi
echo "+ git -C $WT/m4.5e1e2c-e diff > $REPO/build/m4.5e1e2c-e-uncommitted.diff"
do_cmd git -C "$REPO" worktree remove --force "$WT/m4.5e1e2c-e"

# (b) Branches, each an ancestor of main (git branch -d refuses one that is not).
for b in m4.5e1e2-arrays-of-structures m4.5e1e2b-arrays-of-structures m4.5e1e2e-arrays-of-structures \
         m4.5e1e2f-arrays-of-structures; do
    do_cmd git -C "$REPO" branch -d "$b"
done

# (c) Temporary refs of earlier sessions (810 of the 1,025 under refs/tmp on 2026-12-02). The prefixes are exact; this
# session's refs/tmp/e2-* are NOT removed here (section 4).
for prefix in refs/tmp/e1e2 refs/tmp/e1e1- refs/tmp/mut; do
    for r in $(git -C "$REPO" for-each-ref --format='%(refname)' "$prefix*"); do
        do_cmd git -C "$REPO" update-ref -d "$r"
    done
done

# (d) The recovered files of M4.5e1e2's third continuation session (28 MB).
do_cmd rm -rf "$REPO/build/m4.5e1e2d-recovered"

echo "== 2. The box (earlier sessions') =="

# (a) Containers whose directories are gone (the owner's cleanup of 2026-12-02 removed ~/cerastes-e1d* and
# ~/cerastes-e1e1*); they only hold memory.
box docker rm -f cerastes-e1e1-audit cerastes-e1e1-work cerastes-e1e1-edg cerastes-e1e1-il cerastes-e1e1-base \
    cerastes-e1d-audit cerastes-e1d-base
# (b) M4.5d1's probe image (its container cerastes-m4.5d1-p71 was removed by the owner) and its empty directory.
box docker rmi cerastes-m4.5d1:runner
box rm -rf /home/matt/cerastes-m4.5d1
# (c) Bundles of the M4.5d2b2 sessions and of M4.5e1e2's full checks.
box rm -f /home/matt/cerastes-d2b2a.bundle /home/matt/cerastes-d2b2b.bundle /home/matt/cerastes-d2b2c.bundle \
    /home/matt/cerastes-d2b2c-snapL2.bundle /home/matt/cerastes-d2b2d.bundle \
    /home/matt/cerastes-s8/e1e2d-c7.bundle /home/matt/cerastes-s8/e1e2e-c9.bundle \
    /home/matt/cerastes-s8/e1e2f-w-j4q.bundle
# (d) M4.5e1e2's corpora, probes and audit outputs in the six lanes (25 GB), by lane.
for lane in base il edg work lint audit; do
    box "rm -rf /home/matt/cerastes-e1e2/$lane/build/e1e2-* /home/matt/cerastes-e1e2/$lane/build/e1e2b-* \
/home/matt/cerastes-e1e2/$lane/build/e1e2c-* /home/matt/cerastes-e1e2/$lane/build/e1e2d-* \
/home/matt/cerastes-e1e2/$lane/build/e1e2e-* /home/matt/cerastes-e1e2/$lane/build/e1e2f-*"
done

echo "== 3. Optional: S8's CI rehearsal profiles on the box (record 0053; GitHub's CI does not use them) =="
if [ "$OPTIONAL" = 1 ]; then
    # The two 24.04 containers still run; the three 26.04 profile containers were removed by the owner on
    # 2026-12-02, their directories remain (about 37 GB with the 24.04 ones).
    box docker rm -f cerastes-s8-ubuntu-24.04 cerastes-s8-ubuntu-24.04-c20
    box docker rmi cerastes-s8:24.04
    box rm -rf /home/matt/cerastes-s8/p-ubuntu-24.04 /home/matt/cerastes-s8/p-ubuntu-24.04-c20 \
        /home/matt/cerastes-s8/p-ubuntu-26.04-clang20-gcc15 /home/matt/cerastes-s8/p-ubuntu-26.04-clang22-gcc14 \
        /home/matt/cerastes-s8/p-ubuntu-26.04-gcc15-build
    # ~/cerastes-s8/base (4.3 GB) is the checkout the profile directories were copied from; keep it if a CI
    # rehearsal may run again.
else
    echo "(skipped; pass --optional)"
fi

echo "== 4. Not removed by this script =="
echo "refs/tmp/e2-* (M4.5e2's snapshots, named in its reports): remove after M4.5e2 closes:"
echo "  for r in \$(git -C $REPO for-each-ref --format='%(refname)' 'refs/tmp/e2-*'); do git -C $REPO update-ref -d \"\$r\"; done"
echo "After you merge m4.5e2-s1 into main: the session-1 worktree (1.0 GB of build outputs, its three submodules checked out)"
echo "  and the branch:  git -C $REPO worktree remove --force $WT/m4.5e2-s1 && git -C $REPO branch -d m4.5e2-s1"
echo "Other older refs under refs/tmp (146: e1d*, r*, rb* and the like) are left; they are not sorted out here."
