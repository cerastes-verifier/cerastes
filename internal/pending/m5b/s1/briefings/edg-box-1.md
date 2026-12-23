# edg-box, Part E: cerastes built against the merged fork, compared with the pin's build (the rehearsal)

Read first: `$S/briefings/common.md` (`S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1`). Role `edg-box`; scratch
`$S/box/`; on the box the lane `~/cerastes-m5b/base` and the container `m5b-s1-edg`. No repository file is yours.

**Read:** the plan §0 ("The box"), §5 (Part E, all of it), §7; the model: `$S/tools/m47box/` (`README.md` step 3, `edg-fork-1.md` item 2,
`edg-fork-report-2.md`, `step2.sh`, `listing.py`, `compare-step2.py`); `$W/internal/notes/m5b.md` F2; `$W/internal/notes/m5.md` lines 106 to 157.

**Why.** EDG's own suites never compile EDG in cerastes's configuration, so this is the merge's only test there, and it tells the owner which
cerastes tests, goldens and pages will change when the pin moves.

**The box:** `ssh matt@clang4.cpp.al` (key `~/.ssh/id_rsa`; its clock is UTC+1: use `date -u`). Before every run: `docker ps`, `uptime`, `free -g`; nothing of
ours beside another session's *running* full check (the orchestrator tells you the agreed window). 24 jobs outside 21:00 to 05:00 UTC in all, **shared
with edg-fork-m's suite runs**: ask by looking (`docker ps | grep cerastes-edg-m5b`); if a suite run is on, use 12 or wait. Never touch others' trees,
containers or images. Container: `docker run -d --init --memory 120g --name m5b-s1-edg -v ~/cerastes-m5b/base:/work/cerastes -v
~/cerastes-m5b/compiler:/work/compiler -e CERASTES_CI_PROFILE=ubuntu-26.04 cerastes-e1d:26.04 sleep infinity`.

1. **The lane.** `git clone --no-hardlinks` of an existing lane on the box (read only: `~/cerastes-m4.7/base` or `~/cerastes-e1e2/base`), then a bundle of
   cerastes `main` = `6444c041` from here, detached at it, the submodules at its pins (EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `3e4d20f`; from the
   source lane's submodules by local fetch where possible), `git status` clean; the full bootstrap once. `~/cerastes-m5b/compiler`: a clone holding the fork's merge commit
   (from a bundle of the clone here; `$S/edg-fork-m-report-1.md` names the commit), detached, clean.
2. **The baseline** (the pin's build): bootstrap, `regen_vpr.py`, `rejections.py`, `rejtexts.py`, `listing.py`. It does not need the merge: do it as soon as
   the lane stands.
3. **The merge's build** (`CERASTES_EDG_SRC=/work/compiler scripts/bootstrap.sh --build-only`, `build/override/`; `build/override/edg/edg-tree.stamp` names the tip) and the same
   outputs, compared (`vprdiff.py --strict-new`, `rejections.py --base`, `compare-step2.py`), and the one `run_tests.py` run: the files that say `golden` or
   `frontend-*`, with `CERASTES_EDG_SRC=/work/compiler`. A build failure of cerastes against the tip is a finding with its fix listed for the pin move; if an uncommitted patch in the
   lane works around it, apply it there, save it as `$S/box/lane-patch.diff` and go on; if not, stop and say so.
4. **Every difference is explained by a named upstream or fork commit, or is a finding.** Expected: `#pragma GCC diagnostic` is accepted
   (`tests/scalar/negative/reject_pragma_gcc_diagnostic.c`, `tests/il/m3/p3d_diag_pragmas.cpp`); walker goldens that hold EDG's stderr; IL facts
   after `e88c89dc43`, `688bc21c9d`, `5177d83d23`, `8433d662c4`; `$S/il-analyst-report-1.md` once it exists. Group the differences by cause (the commit), one example
   each in full, all names in a list file. For each test: would its `expect:` line or golden change? **At once, before anything else, report a must-fail test whose
   Viper would now verify, or a rejection that vanished with no named commit.** No Silicon in the first pass: a `.vpr` that differs is listed with its reason, and
   the tests it belongs to are verified once with both binaries at the end (at most 12 jobs; only if I say so in answer to the report).
Keep the lane, the container and all outputs. **Report 1** when the comparison is done (the lists as files under `$S/box/lists/`, copied from the box). Later messages: the same at the
assembled tip, and the probe rows.

**Added 04:15Z, after the first findings (run these with both binaries, in the container; no Silicon):** the programs in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/lead-hole/` (`hole.c`, `hole.cpp`, `hole_twin.c`, `mix*.c*`, `lead*.cpp`; at the pin `hole.c` and
`hole.cpp` lose a contract silently; at the merge the same; at the assembled tip they must be refused), `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/m1-item2/` (four forms of ghost code in a statement expression: `rejected cerastes-ghost` at the pin; the same is expected at the merge and the tip) and `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/fd/`
(a wrong fold of the pin's front end; every one refused at the pin). Their verdicts go into report 1 as a table (pin, merge).
The three `decltype` tests `tests/annotations/negative/forall_function_template_decltype{,_plain_param,_unused}.cpp` and `doc/modules/ROOT/examples/annotations/errors/forall_decltype_parameter.cpp`: what each prints at the pin and at the merge.

**Changed 05:52Z.** The assembled tip exists already: `e5e358c3a9` on the branch `m5b-asm` (the merge `81af5f444b` + 14 commits; `$S/edg-fork-m-report-2.md`). Order on the box: edg-fork-m-2's runs M and T first (it says when they end); your lane (clone, bundles, submodules: git work) may be made beside them, your builds with 12 jobs. Then the baseline, **the merge**, and **the tip** as a third
build: `build/override/` is rebuilt for the tip after the merge's outputs are saved, so keep each phase's outputs under its own name (`base-*`, `merge-*`, `tip-*`). If the time is short, the tip comes before the merge: the tip is what the pin will take; the merge alone separates upstream's differences from the lanes'. M4.7's full check may start about 07:30Z; the orchestrator tells you.
The session's probes (`$S/lead-hole`, `$S/m1-item2`, `$S/fd`, `$S/kl`, `$S/audit-q-probes/z20*`, and the texts of `GH-first-decl-clang-body-ok`, `GH-first-decl` cases 12 and 19 with `cerastes::pure` in the place of the test attribute once the probe row sets the flag) run with all three.
**Probe row (after the tip's comparison):** an uncommitted patch in the lane that registers `predicate` and `pure` with `RAF_FIRST_DECLARATION` (`src/backend/register_attributes.cpp`, rows of `predicate` and `pure`), saved as `$S/box/probe-first-decl.diff`: which tests and page examples change (rejections, listings, golden and front-end tests), in full: Q's flips.
Type transforms (`internal/notes/m5b.md`, "Owed by the pin move" 8): cerastes's verdict at the tip on `__remove_pointer(int*) x = 0;` as a statement, as the first parameter, as a functional cast, under `sizeof`, and on `__remove_extent(int[n++]) x = 0;`.

**Now (05:55Z):** S16 still runs the last stages of its full check in `s16-check`. Until the orchestrator writes that the box is ours: git work only (the lane, the bundles, the submodules, `~/cerastes-m5b/compiler` with the merge and the tip), no container, no build. Say in your state file when the lane stands.
