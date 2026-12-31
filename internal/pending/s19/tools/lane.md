# S19's lane on clang4 (made by edg-backend, 2026-12-30 01:10Z)
Box matt@clang4.cpp.al (172 threads, 251 GB). Container `s19-lane` (--init true, --memory 40g, image cerastes-e1d:26.04; cerastes-s8:26.04
has no clang 21, g++-16 or shellcheck), lane ~/cerastes-lanes/s19 = /work/cerastes in it: the s19 branch at 1a51161637 (the code of the base
6a648313a2; only documents differ), submodules from GitHub at the pins, bootstrapped (rc 0; log in the container /tmp/lane_setup.log).
Before (01:06Z): load 65.7 44.5 33.1; 221 GB of 251 available; disk 453 GB free; zombies 0; containers drone-* (20), runner,
cerastes-vlibc-shim, cerastes-vlibc-shim-ref, fedora; other sessions of today: cerastes-s20, cerastes-m4.8 (never touch any of them; check the load: they share it).

## Running programs (T = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/tools)
Commands file: one per line, "label<TAB>command" (or the command alone). In a command: $CERASTES, $CERASTES_FE, $SELFTEST (the binaries
chosen with -b, default base), and `silicon [options] FILE.vpr` = the driver's own Silicon command line (-Xss128m, --z3Exe,
--numberOfErrorsToReport 0, --numberOfParallelVerifiers 16, --exhaleMode=2 when a predicate is declared). Commands start in the run's
directory, which holds the files given with -i (a file or a directory; keep names distinct).
    $T/lane_run.sh run <name> <cmds> [-i file]... [-b bin] [-t secs per run=900] [-m GB per run=10] [-j slots=4]
    $T/lane_run.sh wait <name>     (returns within 4 minutes; repeat)      $T/lane_run.sh fetch <name>
A run's <name> is used once; prefix it with your role. Results: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/lane-runs/<name>/{table.tsv,out/<n>.log, *.vpr, *.vpr.map}
(table: n, label, outcome = "exit N" or "not measured (...)", seconds, peak_MB, summary line, command).
Example (C23 and C++20 of one file, kept .vpr, then Silicon on a hand-edited one):
    printf 'c23\t$CERASTES verify t.c --std=c23 --timeout=600 --keep-vpr=t.vpr\ncxx20\t$CERASTES verify t.c --std=c++20 --timeout=600\n' > cmds
    printf 'edit\tsilicon edited.vpr\n' > cmds2
    $T/lane_run.sh run il-1 cmds -i t.c ; $T/lane_run.sh run il-2 cmds2 -i edited.vpr

## Job slots
All invocations share flock slots in the container: 4 by day; 21:00-05:00 UTC a larger -j is allowed by the box's load (look with
`ssh matt@clang4.cpp.al uptime`). A run that waits for a slot does not count against its time limit. A batch of more than about an hour
goes to the orchestrator as a command. Stop a run of yours only by its time limit (or ask edg-backend).

## A new binary
`$T/lane_build.sh <name> <your checkout>`: the checkout's changes of src, include, cmake, CMakeLists.txt and scripts against the lane's
commit, built in the lane (ninja -j4, holding all four slots), frozen as -b <name>; the lane's tree is put back. Binaries built here on the
workstation do not run there (the tool paths are compiled in). One build at a time (flock).

## Memory and outcomes (added 01:40Z)
The container's 40 GB is the limit that binds: one run peaks at several GB (16 provers), and at 10 runs it was full (01:35Z, no OOM kill
then). Keep all jobs together at 8 or fewer. A new run now waits while the container's anonymous memory is within 8 GB of the limit.
Outcomes: "exit N"; "crash (signal N)" (SIGSEGV, SIGABRT ...: the tool crashed, an outcome); "not measured (...)" (time, memory, --timeout,
SIGKILL, or a container OOM kill during the run). Jobs started before 01:40Z wrote a crash as "not measured (signal, exit -11)": that is a
crash, not a limit.
