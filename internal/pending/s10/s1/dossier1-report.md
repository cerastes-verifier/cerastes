# dossier1 report (il-analyst, S10 session 1)

Done: `internal/pending/s10/dossier/A1.md` (7.7K), `A2.md` (7.2K), `A3.md` (6.4K), each ends `ready`. No `-more` files for A1-A3. No counsel calls. No deviation. No verifier run, nothing edited outside the three dossiers and `build/s10/s1/dossier1-*`.

Not checked:
- Nothing was run: every "verifies" comes from a page, a record, the handoff or a planning table, not from a run of mine.
- Record items are condensed from the items read in part (0065, 0076, 0087, 0077 by item headings plus the sections that state the rule); audits' reports not opened (their "did not reach" lines are taken from s10.md and the survey).
- Function lines: definitions checked by script and the main gates read; many listed stage lines in `call_atoms` and `loop` come from the functions' own comments, not from reading the rows.
- Open mutation units are mapped to functions by the enclosing function at 6a648313a2 (`dossier1-open.tsv`), not by the statement.
- "Combinations without a test" are regex searches over `tests/`, rough, and marked inferred.

Hints (places, not verdicts):
1. `lower.cpp` 26777 `struct_ptr_uses` registers no access to the liveness cell; `ptr_use` 8759 does (register_access, about 8786). A struct value's pointer leaf used beside a `free` in one full expression may draw no `unsequenced` row. Probe first.
2. `lower.cpp` 39546: the back-edge token `leak` row is emitted only if `loop_may_allocate(s) || !wbs.empty() || pred_loop`; a loop that loses a carried token without such a call leans on the write-time rows.
3. Record 0037 item 7: the facts `f__wf` assumes are unproved (also on record, T5).
