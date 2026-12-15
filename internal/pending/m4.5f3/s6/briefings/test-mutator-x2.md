# test-mutator-x2 (M4.5f3 session 6): Part X's tests, continued from test-mutator-x

Read first: `build/m4.5f3/s6/briefings/common.md` (the rules), `build/m4.5f3/s6/briefings/test-mutator-x.md` (the
task), the previous instance's report `build/m4.5f3/s6/test-mutator-x-report-1.md` and state
`build/m4.5f3/s6/test-mutator-x-state.md` (its 76 files, its tools `tc.py`, `twincheck.py`, `chk_lines.py`, `mine.sh`
under `build/m4.5f3/s6/test-mutator-x/`), and record 0074 item 12 as it stands now (with its session-6 revision and the
two additions below). Role files: `build/m4.5f3/s6/test-mutator-x2-report-<k>.md`, `build/m4.5f3/s6/test-mutator-x2-
state.md`; scratch `build/m4.5f3/s6/test-mutator-x2/` (and you may read and reuse the previous scratch). Machine share
5. **No `run_tests.py` run until the orchestrator names the frozen reader build** (the edg-backend-x2 is building it).

**Two additions since report 1 (record 0074 item 12):**
1. **`s.subseq(i)`** (one argument; the owner, session 6): from index `i` to the end, read as `cerastes_seq_drop(s, i)`
   with its `out-of-bounds` row `0 <= i <= s.size()`. The header gains `template <class I> requires(detail_::integer_<I>)
   seq subseq(I from) const noexcept;` (use it in your scratch header copy until the edg-backend installs the real one).
   **Rewrite the five mixed-spelling files** of report 1 (`seq_reverse_class`, `seq_class_reverse_wrong`,
   `pred_seq_stack_reverse_class`, `pred_seq_class_stack_reverse_not_reversed`, `pred_seq_class_stack_reverse_swapped`)
   class-only with `subseq(1)` where they used `cerastes_seq_drop(s.c_seq(), 1)`, keeping each file's line numbers
   and expectations; and wherever another file used `last(size() - 1)` or `subseq(1, size())` only to get a tail with a
   bound added for that reason, prefer `subseq(1)` and drop the added bound if the C original has none (keep the files
   that test `last` and two-argument `subseq` themselves). Add `subseq(i)`'s own positive and must-fail twin (a count
   past the size, `out-of-bounds` at its line). Keep one mixed-spelling test of the `c_seq()` route in each of the four
   macros as the edg-backend's design asked (a must-verify and a must-fail twin), since item 12 says the positional rule
   excuses it.
2. **`cerastes::seq<const int>`** is refused (`cerastes-sequence`): add the pin.
Then: re-check every pin's expectation against the edg-backend's report 2 when it lands (`build/m4.5f3/s6/edg-backend-x2-
report-<k>.md`), run native compiles and your static checks again, and report 1 (the changed and new files) and hand
back. The run of all files comes when the orchestrator names the frozen build.
