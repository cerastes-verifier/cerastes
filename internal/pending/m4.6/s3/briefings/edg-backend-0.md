# edg-backend, M4.6 session 3: the baseline, then the encoder half of question 597's lift

Read first: `build/m4.6/s3/briefings/common.md`. Then: session 1's baseline report
`internal/pending/m4.6/s1/edg-backend-report-2.md` (its table has every command); session 2's proof reports
`internal/pending/m4.6/s2/edg-backend-b3-report-2.md` and `edg-backend-check-report-1.md` (the counts at Commit 2);
**record 0075** item 14's paragraph "The helper's own contract (question 597; S61 (c))"; **record 0061**
(`internal/decisions/0061-*.md`) items 1 (its table of positions), 3, 4, 6 and 9. **Your files:** `src/backend`,
`src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`, `internal/il-inventory.md`. The il-analyst-q
(`src/vir`, `src/viper`) designs the VIR half of the same lift at the same time (`build/m4.6/s3/part-q-vir.md`). Role
name for report and state files: `edg-backend`.

## 0. The baseline (first; nothing in `src/` changes before it is cut)

The worktree's build is session 2's (`build/cmake`, `build/edg`, `build/tools`, `build/env.sh`; pins unchanged). At
the branch tip `31ca9b27`, with no edit:
1. `flock build/m4.6/build.lock cmake --build build/cmake` (say whether it rebuilt anything).
2. The baseline into `build/m4.6/s3/base/`, the five parts of session 1's report 2: `bin/` (the three binaries, the
   fixed `cerastes-fe.sh`, a README with the sha256 sums, **written last**: other agents wait for it), `vpr/`
   (`regen_vpr.py`), `selftest/` (the VIR self-test), `rejections.txt` (`rejections.py`), `rej-out/`
   (`internal/pending/m4.5f5/s4/tools/rejtexts.py`), with logs. **Machine share for the baseline: `-j 8`** (no
   Silicon). Then your share is 1.
3. Write `build/m4.6/s3/edg-backend-report-1.md`: the table (command, exit, counts, time), compared with Commit 2's
   (11061 programs; 4474 + 1181 self-test cases; the rejection counts of `edg-backend-b3-report-2.md`). Session 2
   found that 11 rejection texts quote `include/cerastes.h`'s line numbers; this baseline absorbs them. Say when
   `base/bin/README` is written (the spike and the lint-owner wait for it).

## 1. The 597 lift, encoder half: design (no `src/` edit before `build/m4.6/s3/GO-Q` exists)

Record 0075 item 14 (question 597, the owner's answer; question 603): **a `cerastes_forall` under `!`, as the right
operand of `||`, is accepted in a read `pure` function's `ensures` and nowhere else**; every other position keeps its
refusal (`encode.cpp` `forall_site_read` ~22160 to 22215: `forall_ok_`, `forall_left_of_or_`,
`forall_not_conjunct_`; `check.cpp`'s twin `mark_forall_positions`), `r == cerastes_forall(...)` included. The
consumer is vlibc's helper (record 0075 item 14; S61 (c) fixtures `internal/pending/m4.6/s1/s61/fixtures/s61_c_memcmp.vpr`,
`s61_c_strcmp.vpr`):

```c
CERASTES_PURE bool __vlibc_bytes_equal(const char* __a, const char* __b, size_t __i, size_t __n)
    CERASTES_REQUIRES(__i <= __n && cerastes_reads_range(__a, __n) && cerastes_reads_range(__b, __n))
    CERASTES_ENSURES(__r, !__r || cerastes_forall(__vlibc_byte_same, __a, __b, __i, __n))
    CERASTES_ENSURES(__r, __r || !cerastes_forall(__vlibc_byte_same, __a, __b, __i, __n))
    CERASTES_DECREASES(__n - __i)
{ return __i == __n || (__a[__i] == __b[__i] && __vlibc_bytes_equal(__a, __b, __i + 1, __n)); }
```

(the first `ensures` is accepted today: `internal/pending/m4.6/s1/edg-backend-report-5.md`). Write
`build/m4.6/s3/part-q-encoder.md`, the **narrowest** form that serves this consumer, positively identified:
- the exact IL shape accepted (the `!` node and its operand, any conversion EDG inserts in C and in C++, the `||`
  node; at which depth the `||` may stand: I expect "a whole `ensures` clause, or a top-level `&&` conjunct of one",
  with a left operand that holds no quantifier); what "a read `pure` function" means in the code (a `pure`
  function whose `requires` holds only read atoms: say how you identify it, and what happens to the same text in an
  ordinary function's `ensures`, a predicate, a lemma, a `requires`, a loop invariant, a `check`);
- what the encoder hands the VIR (agree it with `part-q-vir.md`: read that file when it exists);
- every position that stays refused, with its message (the messages that say "under `!`" must not change for the
  positions that stay refused; a new message only where the text would now be wrong);
- the `internal/encoding.md` paragraph you would add.
Then hand back (report 2). The orchestrator writes the record text from both design files and writes `GO-Q`; then you
implement, build (`flock`), run the encoder-side probes and hand back (report 3). The il-analyst-q's VIR edits land in
the same build: coordinate builds through the orchestrator (one joint build).
