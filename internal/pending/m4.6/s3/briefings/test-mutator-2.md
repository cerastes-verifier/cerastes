# test-mutator-2, M4.6 session 3: the 597 lift's tests finished; V1's tests written; the runs when told

Read first: `build/m4.6/s3/briefings/common.md`; your predecessor's state file `build/m4.6/s3/test-mutator-state.md` and
report `build/m4.6/s3/test-mutator-report-1.md` (read only; start your own `build/m4.6/s3/test-mutator-2-state.md`);
its lists `build/m4.6/s3/test-mutator/part-q-tests.md` and `part-v1-tests.md` and generator `gen/gen_q.py`;
`build/m4.6/s3/GO-Q`; record 0075 item 14's block "The negated quantifier, as designed"; the designs
`build/m4.6/s3/part-q-encoder.md` (§3, the probe table) and `part-q-vir.md` (§5, §6's notes for you); the V1 design
`build/m4.6/s3/part-v1-encoder.md` (its refusals and tags). **Your files:** `tests/` (`viper-smoke` included), the doc
examples, the harness (`scripts/run_tests.py`, `scripts/test_run_tests.py`, its tables), `scripts/viper_mutate.py`;
not `tests/vlibc/trusted_contracts.txt` (the vlibc-owner's). Role name: `test-mutator-2`. Machine share: 0 until the
orchestrator gives you a frozen build and the runner; then 5.

## 1. The 597 lift's tests, finished to the decisions (now)

`GO-Q` settles the shape: the **whole `ensures` clause** is `L || !cerastes_forall(...)`, `L` any quantifier-free
expression (`r || c || !F` is accepted: it groups as `(r || c) || !F`). So: P11/N18 (`(!r || F) && (r || !F)` in one
clause) and every `&&`-conjunct form are **pins** with the generic message (the encoder's message G); a right-nested
chain `c || (r || !F)` is a pin; P10 is a positive. Corrections from the VIR design: `check(bytes_equal(a, b, 0, n) ||
n > 0)` verifies **without** the converse (the Viper function's body unfolds), so it is no consumer of the converse; the
caller that needs it is the loop shape (`build/m4.6/s3/il-analyst-q/Q/src/allsame.c`: `r == bytes_equal(a, b, 0, n)`
learned by a loop; over 300 s without the converse, 13.9 s with it): add that positive and its twin. N8 (a read past
the held range inside the negated quantifier) expects `error permission` at the line of the `ensures` clause that
holds the quantifier (with a note at the read). Finish the files the predecessor left (the or-chain file, the
two-clauses file, `forall_not_trivial.c`, their twins, pins for a predicate, a lemma, a quantifier in a `pure` body, a
getter if writable, a `pure` function that owns if the design refuses it). Each pin's `expect:` line is the message
the design's probe table gives for that shape (`part-q-encoder.md` §3, "Today" column; no message changes). Update
`part-q-tests.md` to what is in the tree. `run_tests.py --check-headers` on the new files.

## 2. V1's tests (now, after 1)

The priority-A set of `part-v1-tests.md` (about 70 files), to record 0075 items 12 to 14 and question 616 (`strcpy`'s
`ensures` restates `__dest[cerastes_strlen(__src)] == 0`: "`strlen` after `strcpy`" needs no user `check`). A caller
that makes two string calls over the same arrays is split into one caller per call (the performance limit, question
614; the spike is still measuring: if its verdict changes this, the orchestrator tells you). `strcmp(a, b) == 0 &&
strlen(c) > 0` (V21) enters the tree only after the lint-owner's fix lands (the orchestrator says). The pins whose tag
you cannot know yet (`byte_range`, which the edg-backend adds to `diagnostics.def` in V1's build; the `restrict` pins;
the user definition of a reserved name; the fortified-glibc pin) wait: write them after V1's binary exists, reading
each tag from a no-Silicon probe on it (the regeneration hook), and say which you read that way. Hand back report 1
(`build/m4.6/s3/test-mutator-2-report-1.md`) when 1 and 2 are written: the file lists, what waits, your expectations
marked as reasoned (none is observed yet).

## 3. Later (the orchestrator sends it): the runs

The 597 tests on the frozen `q` build (all, both modes, timed, `-j 5`, one runner), `viper_mutate.py` on their
must-fail twins in a private `--vpr-dir`; then V1's on its build. Not now.
