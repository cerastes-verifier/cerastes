# edg-backend-check, report 1 (lane preparation; no part of the check started)

## Outcome
Two lanes stand and passed a smoke test (clang4, this workstation).  The third does not: **the old computer hard-reset**
during our bootstrap.  By the test-machines note it is not to be used again until the owner has looked at it.

## The old computer (tell the owner: power supply or board first) [R]
- Boot ID before b6e70ab3-ab8c-43e9-a4b9-1ad3dc1c0964 (up since 12-23), after 06568b4a-2ea0-4389-a873-58119b79d173 (boot at 19:54:18 EST 12-27).
- `journalctl -b -1`: the last entries are the start of cerastes-s18-boot.service at 19:52:39 EST and that ssh session closing; no shutdown
  sequence, no thermal or MCE line (the OOM lines found are from 12-24, another session's).
- Our files date it: stock EDG build 19:52:43 to 19:52:57 (186 edges, 14.6 s, 12 jobs), then Silicon's `sbt assembly`; last write of
  silicon-build.log 19:53:39.  So the reset came between 19:53:39 and 19:54:18, about a minute into the bootstrap.
- PL1 125 W / PL2 250 W were still set.  Cause not known [I: the load, as on 12-22 and 12-23].
- Left there: ~/cerastes-lanes/s18 (a partial build), no unit, no java, no compiler process of ours; zombies 0 before.

## clang4: ~/cerastes-s18/base, container s18-check (--init, 160 GB) [R]
- Full bootstrap 00:48:09Z to 00:53:51Z, exit 0.  Smoke tests/scalar/abs_value.c c23 and c++20: 10 passed, 0 failed.
- Lane since updated (`box.sh update`) to 67c4f6525e (the s18 tip at 00:56Z), clean, submodules at pins.
- 00:56Z: load about 1,400; 213 GB available; boot ID a1d25e47-... unchanged; S15's e3-check still there; oom_kill 0.
- `box.sh part` is new: its remote script was dry-run through `bash -n`; it has never started a real part.

## This workstation: s2/check-wt (tests-K-of-7) and s2/check-st (static), at 5d82dd191a [R]
- Both `bootstrap.sh --build-only` exit 0; edg_tree check, vlibc_tree check and `describe --verify-build` green; clean.
- Smoke in each: abs_value.c c23 and c++20: 10 passed, 0 failed.
- 00:56Z: java 0, 47 GB available, no unit of ours running.  Disk / 187 to 202 GB used; zombies 4 before (none ours), 1 now.

## Start commands (D=$S/edg-backend-check)
- clang4: `$D/box.sh update refs/heads/s18`; after S15's check ended: `$D/box.sh part long 24`, then `$D/box.sh part tests-6-of-7 <jobs>`.
- here: `$D/local.sh update <hash>`; `$D/local.sh part tests-1-of-7 14`; `$D/local.sh part static 1`.
- state: `$D/box.sh status`, `$D/local.sh status`.

## Needed from the orchestrator
1. The final hash (the s18 tip moved to 67c4f6525e at 19:55 EST, floors 5938/1895: is that it?).
2. **No S18 agent calls tools/memrun while a part runs here:** memrun resets cerastes-s18.slice from 36 GB to 20 GB, which would get
   the part's runs killed.
3. The split without the old computer.  What I would do: tests-7-of-7 joins the queue; whoever is free takes it.

Counsel calls: none.  No repository file edited.
