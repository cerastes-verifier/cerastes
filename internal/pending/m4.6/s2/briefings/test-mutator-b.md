# test-mutator (a fresh instance for Part B), M4.6 session 2: Part B's tests (record 0075 items 3 to 7)

Read first: `build/m4.6/s2/briefings/common.md` (rules for every agent) and `part-b-common.md` (Part B's scope, the
order, your share: **5 verifier runs**, and **no test run until the orchestrator names Part B's frozen build**: the
Part A test-mutator holds the session's one `run_tests.py` runner until then); record 0075 items 3 to 7 and "Not
built"; `tests/README.md` (the `expect:` grammar and categories); Part A's tests as models of the style
(`tests/memory/char_*.c`, `tests/memory/negative/char_*.c`). **Your files:** `tests/memory/str_*.c`,
`tests/memory/negative/str_*.c`, `tests/viper-smoke/memory/s61_a_*.vpr` (new files only; any other file under
`tests/` is the Part A instance's until Commit 1). Role name `test-mutator-b`: reports
`build/m4.6/s2/test-mutator-b-report-<k>.md`, state `build/m4.6/s2/test-mutator-b-state.md`.

**1. The list first** (`build/m4.6/s2/test-mutator-b/part-b-tests.md`, about 90 files; each positive with
`verified` and `native-ok`, each twin naming its positive, failing for one cause at one line, each pin with its tag
and home), from the plan's §4 "Part B": `my_strlen` in index form with its invariant and measure; a caller from an
array; a caller that passes its own string on at an offset; `upcase` under the owned atom (**these four first**);
then each case of item 6 Part B builds ((ii), (iii) for a local, global and `static` array and a range parameter,
with offsets; (iv)) with a twin each (no terminator; a terminator outside the held range; a wrong length; an offset
past the length); `cerastes_strlen` in each position of item 4; a walking-pointer `strlen` with a stated bound; a
comparison of two strings; a string lent to a read-range callee; for the owned atom: a writer that stores a zero,
one that overwrites the terminator, a caller that holds only a read share, what the caller knows after the call; the
three character types; one pin per refusal of items 3, 4 and 6 (Part C's and H's forms pinned naming their part,
M8's naming M8) and per M8 form of "Not built"'s first group. Audit B's attacks (`part-b-common.md`, last paragraph)
each get a must-fail test or a must-verify test that shows the ghost is the first zero. Write the list and hand back
(report 1): the orchestrator reads it against the interface files before you write the rest.

**2. Then** write the four first; run them when the orchestrator names the build (`-j 5`, each once, timed); then
the rest; corrections per question 160 with the reason in the header; `run_tests.py --check-headers`;
`viper_mutate.py` on the new must-fail tests in a private `--vpr-dir`. S61 (a)'s fixtures enter
`tests/viper-smoke/memory/s61_a_*.vpr` with twins, regenerated to the agreed text (`build/m4.6/s2/part-b-vir.md`:
`str_fz_schar` / `str_fz_uchar`, the row as `str_fz`'s precondition, no separate `assert exists`) from
`internal/pending/m4.6/s1/s61/` (generators copied under `build/m4.6/s2/test-mutator-b/`, never edited in place).
