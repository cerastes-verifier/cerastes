# edg-backend-e, report 1: tools and builds (Step 0)

Outcome: tools and both builds ready; BUILDS-READY written 14:41:20Z [R]. Nothing blocks.

- Tools: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/tools/ (README there): memrun (slice cerastes-m5b.slice, 34 GB session, 10 GB a run, no swap), unit.sh and unit-wait.sh (batches as systemd --user units), watchdog.sh (worktrees m5b and m5b-lane; unit cerastes-m5b-watchdog, 50400 s, started 14:38:53Z, still running), runner.lock, copies of baseline.sh, proof.sh, mkwt.sh, snap.sh, sidecut.sh, land.sh, static-stages.sh, rejtexts.py, cmp*.py re-pointed (refs/tmp/m5b-p1-*, branch m5b) [R: bash -n; shellcheck clean on the new scripts].
- W/build is stale: its EDG stamp says head 76cfd06573 (2026-12-23) while third_party/edg is c8a18a5c47 [R: build/edg/edg-tree.stamp]. baseline.sh/mkwt.sh take W's build and CMake cache: bootstrap W before using them.
- Lane: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-lane (detached 6be6ba957d; submodules with --reference; build/tools, Silicon target and doc/node_modules copied from W).
- build/ (pin c8a18a5c47, stamp clean) and build/override/ (tip 9a224d16f2, m5b-fork, stamp dirty 0) [R]. Frozen copies and SHA256SUMS: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/edg-backend-e/frozen/{pin,tip}/; wrappers /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/edg-backend-e/bin/{pin,tip}-{cerastes,fe,cpfe}; smoke test: tests/scalar/abs_value.c verified by both [R].
