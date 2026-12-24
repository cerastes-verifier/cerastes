# edg-backend report 7: the full check is running on 192.168.1.167 (b1683511)

[R] Started 20:53:28Z (unit s12-check; MemoryMax=26G, no swap, CERASTES_LONG=1 CERASTES_JOBS=10). Boot id 64c1a11e-d061-4694-bf9a-df5daf242be6 (booted 20:40Z): valid only if unchanged at the end.
[R] 20:54:43Z: in "harness self-test"; edg/vlibc tree, build, lint, edg configuration passed. Same boot, java=0/1, 28 GB available.
[R] Load tests, no reset: bootstrap (exit 0, ~3 min); run_tests.py -j 10 tests/memory, 300 s, 403 PASS, no FAIL line (stopped by the time limit).
    In it: temp mean 93 C, max 100 C, 43 of 60 samples >= 95 C, mean clock 4.6 GHz; package_throttle_count 65453.
[R] RAPL package limits (intel-rapl:0 constraint_0 and _1) read 4095 W: the OS sees no power limit; at 99-100 C the clock was 4.8-4.9 GHz.
    [I] the owner's "251 W boost off" may not have set a limit. MSI Z490-A PRO, BIOS 2.E0. Nothing changed.
[R] By hand before the start, all exit 0: edg/vlibc tree, shellcheck, format, check_paths, check-headers, doc examples, vlibc contracts, mutate --validate, check_parts verify, three edg/vlibc header checks, build_docs + html.
May be missing: harness self-test and later stages never run on this machine; Node 22 there (doc/.node-version 26; docs passed); no git identity configured ([I] tests set their own).
ssh session cannot inhibit sleep (needs auth); [I] low risk, no suspend line in the journal.

## Poll (from here)
    ssh -i ~/.ssh/id_ed25519 mborland@192.168.1.167 'date -u; cd ~/cerastes-lanes/s12; systemctl --user is-active s12-check; grep "^====" full-check.log | tail -3; cat full.exit full.meta; tail -3 health.log; cat /proc/sys/kernel/random/boot_id'
Log full-check.log (synced every 5 s), exit full.exit, recorder health.log, all in ~/cerastes-lanes/s12/.
Still running there: units s12-check, s12-health (stop at the close). Lane to delete at the close. base and m5b untouched.
Scripts: S/edg-backend/old/{health,cheap,full}.sh and s12.bundle.
