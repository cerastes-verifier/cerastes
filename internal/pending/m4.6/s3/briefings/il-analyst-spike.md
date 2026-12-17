# il-analyst-spike, M4.6 session 3: the spike on slow two-string callers (question 615)

Read first: `build/m4.6/s3/briefings/common.md`. You are a second il-analyst instance with **no file of `src/`,
`tests/`, `scripts/` or `doc/`**: everything you write is under `build/m4.6/s3/il-analyst-spike/`. Role name:
`il-analyst-spike`. Time box: **120 minutes from your start**; then report what you have.

**The question** (session 2's handoff §8, default (a) taken: `internal/questions.md` 614 and 615): since Part B, a
caller that makes two or three string calls whose arguments are two strings over the same arrays takes minutes in
Silicon (one call on one array: 10 to 20 s). Session 2's spike (`internal/pending/m4.6/s2/il-analyst-b3-report-2.md`
and `-3.md`, read both; their Viper in `internal/pending/m4.6/s2/perf/m1-spike/`; the unsplit C reproducers in
`internal/pending/m4.6/s2/perf/*.unsplit.c`) found that the cost tracks the prelude function `str_fz_<cell>`'s
quantified read precondition, and that a **verified prelude method** (M1, exact text in report 3) cut two calls from
496 s to 54 s and three from over 300 s to 104 s, measured at load 12. The decision: **M1 is built only if it brings
two-call callers under about 30 s**; otherwise the limit stays pinned and the tutorial tells users to split callers.
The consumer that writes such callers is `strcmp` (`strcmp(x, y) == 0` and `strcmp(x, x) == 0` in one function;
`strcmp(a, b) == 0 && strlen(c) > 0`).

**Method.**
1. Write C programs in your scratch (never `tests/`): a user `my_strcmp(const char* s1, const char* s2)` with record
   0075 item 14's `strcmp` contract (`cerastes_string` on both, `ensures` both back and `(r == 0) ==
   (cerastes_strlen(s1) == cerastes_strlen(s2) && bytes_equal(s1, s2, 0, cerastes_strlen(s1)))`, with a user `pure`
   `bytes_equal` that `requires` both read ranges, no `ensures` of its own), a user `my_strlen` (as
   `tests/memory/str_strlen_index.c`), and callers over local arrays initialized from string literals (the case (iii)
   path): (a) one `my_strcmp` call (control); (b) two calls in two statements (`my_strcmp(x, y)`, then
   `my_strcmp(x, x)`); (c) `my_strcmp(a, b) == 0 && my_strlen(c) > 0`; (d) three calls. C23 is enough.
2. Generate Viper with the **frozen baseline binaries** `build/m4.6/s3/base/bin/` (wait until
   `build/m4.6/s3/base/bin/README` exists) through the regeneration hook (no Silicon:
   `--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py` does; `--keep-vpr`). Time the callers
   without the callees' own proofs (bodies of the other methods removed), as reports 2 and 3 did; say exactly what you
   removed.
3. Write the M1 transform again (session 2's `tom.py` is deleted; the call-site text is in report 3), and if time
   allows the variant report 3 leaves open: passing the share the call already computes as `p` instead of half the
   first cell's permission.
4. **Timing:** one Silicon run at a time (your share is 1 run; 2 cerastes runs without Silicon while preparing), the
   function form and the method form of the same case **back to back**, `uptime` recorded before each run. Start timed
   runs only after the baseline regeneration is over (no `regen_vpr.py` process; the edg-backend's report 1 exists)
   and when the 1-minute load is below 4; if it is not, wait (up to 3 tries of 2 minutes) and record the load you ran
   at. A run over 300 s is stopped and recorded as "> 300 s".

**Report** `build/m4.6/s3/il-analyst-spike-report-1.md`: the table (case, form, time, load); the verdict **GO** (every
two-call caller under about 30 s with the method form, at a load below 4) or **NO-GO**; for a GO, the list of what M1
changes (record 0075 item 7's text, the map id at the call, the lint's fixed block, `scripts/run_tests.py`'s
mapping, which existing tests' Viper and map change) and whether any existing test's `expect:` line would change. A
GO is not built by you or anyone until the owner answers. Stop every process before you hand back.
