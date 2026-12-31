# test-mutator-M report 1: Part 1 done; Part 2 listed, counted, runner written, NOT RUN

## Part 1
Phase 1 is complete: 95,825 mutants; 300 without a verdict (162 the tool cannot place, all conjunct-dropped on a forperm leak row; 125 at 300 s; 13 of two tests whose base timed out).
Units (same basis as at 81,593: every result file but *.strong): 1,725 + 29 origins without a mutant = 1,754; OPEN 1,157 = 1,071 covering + 57 strengthening + 29 (before 1,138 of 1,728).
Of the 1,109 open then: 7 killed now, 1,102 still open; 26 new units, all open. No wrong program verified on the unchanged tool (the only base differences are two timeouts).
Changed: internal/pending/m4.8/mutation/{README,units.tsv,open.txt.xz,forms.tsv,summary.txt}; internal/pending/m4.8/s2/mutation-tools/method.md (section 5, a dated addition;
outside my directory, on the briefing's word). Acceptance text: S/tmM/acceptance.md (14 lines). Not committed.

Named entries (method.md section 5):
- 1116 scope exit at a return: killed for scalar, structure, one-dimension array; OPEN for arrays of matrices and of rows (lower.cpp 7168, 7201) and the exits at l_user_*/l_default.
- array of structures at a break: killed (array_loop_break_exit_read.c, loop_return_frame_array_break_read.c; first member's value only).
- 0038: perm < kv killed (36967), flag line killed (37011); the kv > none framing rows OPEN (37098), the value-kept line OPEN (37020).
- T5: the 13 must-fail programs each have kills and survivors; the 14th is a verified test (no mutant).
The numbers are lower than the 58,829 reading in places because a `new` error no longer counts as a kill (item 20).

Choices for you:
1. Phase 2 is NOT in the tables (56,999 of 66,873 at the fetch). Taking it in as the README's letter ("cat out/*.jsonl") would read 1,895 open of 2,782, mostly strengthening units
   of an unfinished phase that covers nothing.
2. origins.py could not be run again (its patched tree and binary are gone). 69 result lines took the origin of a resolved row with the same .origin record (64) or the same first
   six return addresses (5): S/tmM/fill.py, left.py.

## Part 2 (prepared; not run)
| group | must-fail tests with Viper | mutants that drop or weaken a row (--count-only, joined build fd18dc90ea, frozen/t) |
|---|---|---|
| S19 Part C (23; 3 are front-end rejections, no Viper) | 20 | 575 |
| S21's three long | 3 | 124 |
| S15 session 7, Part W: 172 unkilled groups never sorted (handoff of s15) | 25 | 636 |
| total | 48 | 1,335 |
Not added: S20 (all its must-fail tests were mutated; survivors have reasons, none on a new line); the C++ library row (adds no check row: lower.cpp unchanged).
S15's 25 were mutated on S15's own build; a rerun refreshes the list but sorts nothing. Drop it (`p2-s19 p2-s21` as arguments) if that is not wanted.
Also not in my list: the tests this session itself adds (2243, 2314 over S15's form, Audit J).

Estimate at up to 6 runs (rough, from the rows' test times, not measured): S19 about 25 min, S15 about 1 h, S21's long about 3 h (3 at once, 244 s or more a run).
Over an hour, so the orchestrator starts it. Without the long three: about 1.5 h.

Command, once S/frozen/join1 stands (T = the checkout join1 was built from; E = its build/env.sh); resumable, one results file a test:
    MEM_ONE=24G S/tools/memrun python3 S/tmM/part2.py T S/frozen/join1 E [p2-s19 p2-s21 p2-s15]
Results S/tmM/p2/out/, new unkilled groups S/tmM/p2/owed.md (--new-vs the base). If S/tmM/p2/vpr exists it is reused: remove S/tmM/p2 first if join1 moved.
The long tests share that 24 GB scope with 3 runs; an exit 137 is NOT MEASURED. Dry run with a stubbed prover over frozen/t: 87 Viper files, 48 result files, rc 0.

## Ran / not run
No Silicon run at all. No-Silicon: regeneration of the 48 tests (4 jobs), counts, table scripts (bymessage --self-check OK). On clang4: read only (results, lists, run.py,
viper_mutate.py copied); the container was not touched. counsel: no call. No process of mine is left.
