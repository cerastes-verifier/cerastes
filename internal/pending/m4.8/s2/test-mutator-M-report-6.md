# test-mutator-M instance 6: report, part 1 (the peel's runner and pilot)

## Verdict
The runner works; pilot of 30 units run on clang4 (mutation run's folder and container, 4 jobs). 11 explained (9 shadowed, 2 backstop), 19 open.
The full peel is ready to start (1,014 units), NOT STARTED. No tracked file changed; no process of mine left; counsel calls: none; no verifier run on the workstation.
Paths are under W/build/m4.8/s2/lane-m/peel2/.

## Pilot numbers
- Sample: 30 units, random (seed 1), of the 1,014 open units whose mutant drops or weakens a check row (from 65,555 results, 5,883 of 6,249 tests).
  Not peeled, not in the 1,014: 85 strengthening, 36 exhale, 13 freeze/walk/chain, 29 origins without a mutant.
- 11 explained: 9 shadowed, 2 backstop. 19 open: in none does R report in any of its (up to 5) tests; 5 of the 19 have only 1 test.
- Cost: 267 new Silicon runs, 1,871 s of run wall, 2,627 CPU s; first pass 6.5 min elapsed at 4 jobs (machine load about 77).
  For 1,014 units (projection): about 9,000 new runs, 18 job-hours: about 4.5 h at 4 jobs, under 1 h at 32.
- For question 2347 (b): 11 of 30 = 37 % (95 % about 20 to 56 %), so about 640 units (450 to 800) stay for the redundant/cannot-reach tables and twins,
  plus the classes not peeled. The machine time is small; that remainder is the cost of (b). Shares of the two tables: NOT MEASURED.

## Choices to confirm (each changes what "shadowed" means in the record)
1. **No explanation is a pair.** After making each set smallest (one row at a time), R's loss needs 2 to 7 other rows dropped (2: 6 units, 3: 1, 4: 2, 5: 1, 7: 1).
   These are the rows of one value's token, liveness, value and initialization cells, which all report the same (category, line). The record would name all of them.
2. **Rows behind R count.** 6 of the 11 need a row that reports only once R's mutant is in (it takes R's report over). The brief's wording ("R reports once F is gone")
   does not say that such a row is an F. Without them: 5 of 30. They are marked `(behind R)` / `behind: true` in every record.
3. **What may be dropped:** a failing `assert`; an `invariant`/`ensures` without `acc(` that reports at R's C line. Never a resource row or an `exhale`: an earlier
   pass allowed them and got one explanation of 14 rows that began by dropping a loop invariant's `acc` (the program is then another one). That one is open now.
4. A unit is `not-measured` (never open) if a run of it has no verdict. Stop at a unit's first explanation.

## Start command (the orchestrator's)
    ssh matt@clang4.cpp.al 'cd ~/cerastes-lanes/m4.8-mut && rm -f peel-jobs && docker exec -d cerastes-m4.8-mut bash -c "cd /lane && python3 peelrun.py >> peel.log 2>&1"'
- Progress: ~/cerastes-lanes/m4.8-mut/peel-progress.txt (ends `DONE`); records peel/<uid>.json; problems peel-failed.txt. Resumable (run.py's cache).
- Jobs: by itself 64 less the machine's other load, **at least 4**; by day outside `open-days`, 4. Override: `echo N > peel-jobs` (0 pauses; read every 5 s).
  While run.py still runs at 64, this is 4 more, 68 for the row: start it after run.py is DONE, or accept that, or pause one of them.
- Targets on the box are from the results at 5,883 tests. At phase 1's end I refresh (all.jsonl, origins.py, mk_targets.py) and the same command runs what is new.
- For your judgement: run.py's phase 2 (66,873 mutants: guard-true, bound-strengthened, bound-moved) can make no kill under record 0067 item 20; it only adds
  strengthening rows that need their covering unit's kill. Running the peel instead of (or before) phase 2 would lose no kill.

## After a fetch
    python3 S/lane-m/peel2/join.py <fetched peel dir> S/lane-m/peel2/full/peel-units.tsv --out S/lane-m/peel2/full
gives explained.tsv (unit, class, test, R and every F with origin, Viper line, category@C line, text) and open-units.tsv.

## Not done
Items 2 and 3 (on resume). No self-test of peelrun.py (scratch tool; its criterion was not checked by a second implementation or a hand run).
More than 5 tests a unit: not tried (`mk_targets.py --max N`).
