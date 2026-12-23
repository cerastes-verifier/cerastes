# edg-backend-box report 2: cleanup done (step 6), 03:06Z to 03:07Z (box clock 04:06 to 04:07)

Outcome: the remainder (exit 0) log copied back; our container removed; the lane is clean at 0d353fb0; no process of ours remains.
- Remainder: `m46s10-remainder.exit` = 0; log copied gzipped to `$S/box-remainder.log.gz` (29769 bytes); its last lines: "vlibc tree: third_party/vlibc @ 3e4d20f8 (gitlink, clean)", "check-remainder: the stages after the tests: green", "check.sh: long tier: ran (CERASTES_LONG=1)" [R].
- BEFORE (03:06:45Z): zombies total 0, ours 0 (the 2 defunct java of the M4.7 run seen at the start are gone); `df -h ~`: 874G, 439G used, 391G free, 53%; load 17.84/19.78/58.97 [R].
- `docker rm -f m4.6-s10-check`: printed the name (removed). Nothing else touched [R].
- Lane `~/cerastes-e1e2/base`: `git rev-parse HEAD` = 0d353fb0ae178d4f8fd98caf8f679300876d5ec5 (detached, left there); `refs/tmp/m4.6-s10` deleted (`git for-each-ref refs/tmp` empty); removed build/m46s10-boot.log, m46s10-check.log (+ .gz I made), m46s10-check.exit, m46s10-remainder.log (+ .gz), m46s10-remainder.exit, check-remainder.sh (`ls build | grep -E "m46s10|remainder"` empty) [R].
- Bundles: `~/cerastes-e1e2/m4.6-s10.bundle` and local `$S/m4.6-s10.bundle` removed (no *.bundle left in either) [R].
- Processes: `docker ps` lists cir-config-m6g2-gate-crash-sweep-... , runner, cerastes-vlibc-shim-ref, cerastes-vlibc-shim, fedora (none ours); `m4.7-s1-check` and jovial_dubinsky no longer exist (not ours, I did not touch them). `ps` for m4.6-s10, check-remainder, run_tests, silicon: none [R].
- AFTER (03:06:53Z): zombies total 0, ours 0; `df -h ~`: 874G, 439G used, 391G free, 53% (same, the logs removed were small); load 16.45/19.41/58.43 [R].
- Not removed (not in the instruction): old `f2s2-check.*`, `m4.5f4-s3-check.*`, `s5-prebuild.*` in the lane's build/.
