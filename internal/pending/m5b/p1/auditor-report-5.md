# Re-read R2 (Opus), 2026-12-26 16:33Z to 16:39Z: the diff `6e99617602..76269c883e -- src`

**Verdict: passed, nothing blocking. The hooks cannot be in force without the option, no run with one in force ends `verified` or exit 0, and nothing changes without the option.** The diff adds no inhale, assume, axiom or encoding rule. [R] = run or read here. Probes: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/auditor-r2/`.

**Attack 1, in force without the option: no.**
- `drop_scan_reports(true)` has one call site (`src/backend/pp_events.cpp:463`), behind `verify_config().hook`. The hook is written once (`src/driver/verify_main.cpp:740`), from `parse_args`. The flag starts false, and `cerastes-fe` never reaches the call (`back_end.cpp:46`, verify mode only) [R, read].
- Run: an empty hook name, an abbreviated option and the option inside a `-D` value are each exit 2. The two environment variables I tried change nothing.

**Attack 2, `verified` or exit 0: no.** The only `r.exit_code = 0` in `pipeline.cpp` comes after the hook test.
- By hand, C23, `drop_pp_scan`: nothing refused, 3; wrong postcondition, 3; `__COUNTER__` only in a skipped group and an unused macro (only the scan refuses it), 3; live `__COUNTER__`, 2; no function, 2. `refuse_pp_events`: 2 on all six programs.
- Sweep of the 57 files that expect one of the scan's two tags, 105 file/mode runs. `drop_pp_scan`: 65 exit 2, 40 exit 3. `refuse_pp_events`: 105 exit 2. No exit 0 and no `verified` line.

**Attack 3, a change without the option: none.**
- Read: with the flag false and `refuse_all` false, `report_at` and the gate's condition are the old ones. The gate order in `encode.cpp` is untouched.
- Run, c1b against c1c: the same 105 runs have identical exit, stdout and stderr. 70 more (pragma, attribute, `pp_*`, `two_readings_*`; one mode each) are also identical, with byte-equal `.vpr` and `.map` for the 24 that reach Silicon.

**Should fix**
1. **Snapshot `76269c883e` has no test of either hook**, while `internal/decisions/0011-verify-driver.md:641-644` says each hook has a harness self-test. The working tree already has one, uncommitted: `EventsReportingHookTests` (`scripts/test_run_tests.py`, from about line 20274). By reading, it pins the three placements, the texts and "neither ends verified" in both modes. I did not run it. It must be in the same commit as the hooks.

**Notes**
2. `src/driver/verify_main.cpp:107-133`: the comment that `verify_config.h:53` calls the list of every hook and what it does lacks `drop_pp_scan`, `refuse_pp_events` and `listing_failure`.
3. `0011-verify-driver.md:641` says `refuse_pp_events` refuses "every event". It refuses every *operator* event; attribute events are skipped (`pp_events.cpp:505`) and judged as usual by the next gate. The code comment at `:459` is right.
4. `src/backend/diagnostics.h:59-61` and `pp_events.cpp:458-459` call the two tags the scan's. `preprocessor_scan_incomplete` is also reported by a later gate, `report_evaluated_otherwise` (`annotation_checks.cpp:6208`, `:6233`), so the hooks drop those reports too. Harmless, since a hooked run cannot verify; the comment could say so.
5. Older than this diff: the last hook option wins. `drop_pp_scan` followed by `library_fixture` gives exit 0 and `verified`, but the drop is then not in force: the `__COUNTER__` program is still refused with the scan's own text. Sound. Refusing a second hook would be tidier.
6. The new comment in `verify_config.h` agrees with R1's report (first back-end open at 9.1 s, listing runs at 13.0 s). I did not redo that timing.

**Not run:** the Python self-tests, `format.sh`, a rebuild of c1c from the snapshot (I took the frozen binary as given; it accepts both hooks and behaves as the source reads), macOS. Nothing of mine is still running.

