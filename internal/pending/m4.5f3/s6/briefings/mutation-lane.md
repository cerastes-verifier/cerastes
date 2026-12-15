# The mutation lane (M4.5f3 session 6): the session's new must-fail tests

The plan's test budget: `viper_mutate.py` on the new must-fail tests, each part's end, in a background lane with its
own `--vpr-dir`; expected: every new check row killed (record 0067 item 10: a NEW unkilled (class, row shape) group is
closed before the part's commit by a twin or a stated reason; an OLD shape, one that occurs in the base regeneration,
is M4.8's list). Session 5's lane is the model: `internal/pending/m4.5f3/s5/mutation/` (`owed.md`, `run.log`) and its
state log line "mutation lane (viper_mutate.py on the session's 12 new must-fail files with error lines, --vpr-dir
preflight, --new-vs base/vpr, 6 jobs)"; read `python3 scripts/viper_mutate.py --help`.

**The set:** every must-fail test (an `expect: error ...` line; not `rejected`, not front-end errors) that this session
added: those of commit `a79d01a1` (`git show --stat a79d01a1 -- tests`; the `lemma_seq_row_line_*.c` negatives and the
re-expected `lemma_ensures_at_end.c`) and the uncommitted Part X negatives (`git status --short tests | grep '??'`,
the `.cpp` files under `negative/` whose `expect:` lines name an error, and `tests/memory/negative/lemma_seq_class_list_
values_wrong.cpp`). List them in your report with their count.

**Run:** the binary `build/m4.5f3/s6/frozen/x6/` (check build/ equals it by sha256; if the lane uses build/, say so),
a private `--vpr-dir build/m4.5f3/s6/mut/vpr`, `--new-vs build/m4.5f3/s6/base/vpr`, `--jobs 6`, `--out
build/m4.5f3/s6/mut/results.jsonl`, `--owed build/m4.5f3/s6/mut/owed.md` (or as session 5 did: read its flags from the
tool's help and session 5's files), logging to `build/m4.5f3/s6/mut/run.log`. No other verifier run of yours beside it.
**Report:** mutants, killed, survivors, the unkilled groups and how many are NEW; for each NEW group, the twin you would
write (do not write it before the orchestrator answers) or the stated reason it needs none (e.g. the C spelling's twin
already kills the same shape: then say which).
