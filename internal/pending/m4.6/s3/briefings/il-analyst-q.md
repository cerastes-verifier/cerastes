# il-analyst-q, M4.6 session 3: the VIR half of question 597's lift

Read first: `build/m4.6/s3/briefings/common.md`. Then **record 0075** item 14's paragraph "The helper's own contract
(question 597; S61 (c))"; **record 0061** (`internal/decisions/0061-*.md`) whole (the quantifier: items 1, 3, 4, 6, 9
closely); S61's report `internal/pending/m4.6/s1/il-analyst-s61-report-1.md` section (c) and its fixtures
`internal/pending/m4.6/s1/s61/fixtures/s61_c_memcmp*.vpr`, `s61_c_strcmp*.vpr` (hand-written Viper of the helper with
both `ensures`, and of `memcmp`'s and `strcmp`'s bodies); `internal/pending/m4.6/s1/edg-backend-report-5.md` (the first
`ensures`, accepted today, 4.9 s). **Your files:** `src/vir`, `src/viper` (you are the one holder of `lower.cpp`),
the self-test cases. The edg-backend designs the encoder half at the same time
(`build/m4.6/s3/part-q-encoder.md`, after its baseline). Role name: `il-analyst-q`. Machine share: 1 Silicon run at a
time.

**The lift** (the owner's answer to question 597; question 603): a `cerastes_forall` under `!`, as the right operand of
`||`, is accepted in a read `pure` function's `ensures` and nowhere else. Consumer (vlibc's helper, record 0075 item
14):

```c
CERASTES_PURE bool __vlibc_bytes_equal(const char* __a, const char* __b, size_t __i, size_t __n)
    CERASTES_REQUIRES(__i <= __n && cerastes_reads_range(__a, __n) && cerastes_reads_range(__b, __n))
    CERASTES_ENSURES(__r, !__r || cerastes_forall(__vlibc_byte_same, __a, __b, __i, __n))
    CERASTES_ENSURES(__r, __r || !cerastes_forall(__vlibc_byte_same, __a, __b, __i, __n))
    CERASTES_DECREASES(__n - __i)
{ return __i == __n || (__a[__i] == __b[__i] && __vlibc_bytes_equal(__a, __b, __i + 1, __n)); }
// __vlibc_byte_same(k, a, b, i, n) == !(i <= k && k < n) || a[k] == b[k]
```

## 1. Design (no `src/` edit before `build/m4.6/s3/GO-Q` exists)

Write `build/m4.6/s3/part-q-vir.md`; it becomes record text, so every claim about soundness is argued:
1. **VIR:** how the negated quantifier is represented, and `check.cpp`'s rule (the twin of the encoder's position
   test, `mark_forall_positions`): exactly the one position, positively identified; every other position keeps its
   refusal.
2. **Lowering** in the Viper function's postcondition (and in its `__wf` method, if the function has one): the text
   emitted for both `ensures`, against S61's hand-written fixture. Where the well-formedness obligations of the
   quantifier's body (reads inside the held ranges) are checked, given `||`'s short circuit (the quantifier is
   evaluated only when the left operand is false): show that every read under the negated quantifier is still
   checked, for every `k` in range, and that nothing is checked only on the branch where it holds trivially.
3. **0061 item 6's class rows** (and any other row the lowering adds beside a quantifier: bounds, triggers,
   `ForallArg` reads): list each one and say what it means **under `!`**. A row that is sound as a conjunct of a
   positive quantifier may change meaning under negation (an added conjunct inside `forall` weakens `!forall`'s
   claim in the wrong direction, or an implication guard flips): for each row, keep it outside the negation, keep it
   inside, or refuse the shape, with the reason. This is the point the audit attacks first.
4. **Triggers:** the negated quantifier is an existential for a caller that learns the postcondition with `r` false
   and for the function's own proof; say what Silicon/Z3 does with each (skolemization, the trigger of the positive
   form) and measure it: emit the helper and S61 (c)'s `memcmp` and `strcmp` bodies in the form you design (hand-made
   from today's output plus your change), each on Silicon one at a time, with the time; a vacuity twin and a
   false-converse twin (a helper whose converse `ensures` is false: it must fail at that row).
5. **Self-test cases** you will add (one verify and one fail per new row), and the old outputs unchanged (no existing
   program's Viper changes: the new text is printed only for a function with the new shape).
Hand back (report 1) when the design is written. The orchestrator writes the record text from it and writes `GO-Q`;
then you implement (VIR, `check.cpp`, lowering, self-test), coordinate the joint build with the edg-backend through the
orchestrator, run the self-test (old outputs identical, new cases on Silicon one at a time) and hand back (report 2).

Later in the session you may get a second task (what shape (B), record 0075 item 12, needs in `check.cpp`); not now.
