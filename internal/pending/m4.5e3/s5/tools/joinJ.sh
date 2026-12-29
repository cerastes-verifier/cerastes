#!/usr/bin/env bash
# joinJ.sh <J>: merges the joined tree J into m4.5e3 (W), moves the submodules to J's pins, bootstraps W and writes J's test lists (S/j-lists),
# then takes S15's regeneration of J as the baseline: S/base and S/frozen/base become links to it (never written there) and it is checked against
# the lists (jlists.py).  JDIR=<S15's directory with vpr/ st/ rej-out/> FDIR=<S15's frozen driver> must be set for that step; without them the run
# ends after the lists (STEP=base resumes).  It stops at the first thing that is not as expected and changes nothing more.  STEP=build or
# STEP=base resumes after a failure (merge already done).  Then: assemble.sh, proofJ.sh.  Log: S/edg-backend/joinJ.log.
set -euo pipefail
export TMPDIR=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s5/tmp
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3
S=$W/build/m4.5e3/s5
T=$S/tools
L=$S/edg-backend/joinJ.log
J=${1:?usage: joinJ.sh <J>}
STEP=${STEP:-merge}
mkdir -p "$S/edg-backend" "$TMPDIR"
say() { echo "$(date -u +%H:%M:%SZ) $*" | tee -a "$L"; }
die() { say "STOP: $*"; exit 1; }
[[ "$(git -C "$W" rev-parse --abbrev-ref HEAD)" == m4.5e3 ]] || die "W is not on m4.5e3"
J=$(git -C "$W" rev-parse --verify "$J^{commit}") || die "no such commit"

if [[ $STEP == merge ]]; then
    dirty=$(git -C "$W" status --porcelain | grep -Ev '^\?\? (\.codex/|AGENTS\.md)$' || true)
    [[ -z "$dirty" ]] || die "W is not clean (someone's uncommitted work):"$'\n'"$dirty"
    for m in edg silicon vlibc; do
        [[ -z "$(git -C "$W/third_party/$m" status --porcelain --ignore-submodules=none)" ]] || die "third_party/$m has changes: left as is"
    done
    say "merge $J into $(git -C "$W" rev-parse --short HEAD)"
    if git -C "$W" merge-base --is-ancestor HEAD "$J"; then
        git -C "$W" merge --ff-only "$J" >> "$L" 2>&1 || die "fast-forward failed"
    else
        say "J does not contain HEAD: a merge commit"
        if ! git -C "$W" merge --no-ff -m "Merge the joined tree (${J:0:10}) into m4.5e3" "$J" >> "$L" 2>&1; then
            git -C "$W" diff --name-only --diff-filter=U | tee -a "$L"
            git -C "$W" merge --abort
            die "conflicts (merge aborted): resolve by hand, then STEP=build"
        fi
    fi
    say "HEAD is now $(git -C "$W" rev-parse --short HEAD)"
    STEP=build
fi

if [[ $STEP == build ]]; then
    # the pins J records (bootstrap.sh never moves a submodule that is checked out already); they were clean above
    git -C "$W" submodule update --init -- third_party/edg third_party/silicon third_party/vlibc >> "$L" 2>&1 || die "submodule update failed"
    git -C "$W" submodule status | tee -a "$L"
    say "bootstrap"
    flock "$W/build/m4.5e3/build.lock" env CERASTES_BUILD_JOBS=12 nice -n 5 bash "$W/scripts/bootstrap.sh" > "$S/edg-backend/boot.log" 2>&1 \
        || die "bootstrap failed (S/edg-backend/boot.log)"
    say "bootstrap done"
    say "J's test lists"
    python3 "$T/jlists.py" write "$W" "$S/j-lists" | tee -a "$L"
    STEP=base
fi

if [[ $STEP == base ]]; then
    if [[ -z "${JDIR:-}" || -z "${FDIR:-}" ]]; then
        say "merged and built; the baseline waits: STEP=base JDIR=... FDIR=... joinJ.sh $J"
        exit 0
    fi
    [[ -d "$JDIR/vpr" && -d "$JDIR/rej-out" && -d "$JDIR/st" ]] || die "JDIR has no vpr/, rej-out/ and st/: $JDIR"
    [[ -x "$FDIR/cerastes" && -f "$FDIR/README" ]] || die "FDIR has no frozen cerastes and README: $FDIR"
    [[ ! -e "$S/base" && ! -L "$S/base" && ! -e "$S/frozen/base" && ! -L "$S/frozen/base" ]] || die "S/base or S/frozen/base exists already: move it away"
    ln -s "$JDIR" "$S/base"
    ln -s "$FDIR" "$S/frozen/base"
    say "S/base -> $JDIR, S/frozen/base -> $FDIR ($(head -c 200 "$FDIR/README"))"
    python3 "$T/jlists.py" check "$S/j-lists" "$S/base" | tee -a "$L" || die "the baseline is incomplete"
    say "DONE: BASE READY"
fi
