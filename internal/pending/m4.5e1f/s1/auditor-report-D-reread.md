# Re-read of Part D after its narrowing (question 1918 (B)), 2026-12-27, 02:28Z to 02:37Z (21:28 to 21:37 New York time)

Trees: AW = S/d2-wt (source and tests equal to snapshot r1 plus Part D; `least_here` as in c1). Binaries, copied before use: `c1` = W/build/cerastes (md5 a2fc6fba, W's src equals snapshot c1), `d2` = AW/build/cerastes (md5 32ffb635). Scratch: S/auditor-d2/.

## Verdict

- **The code is clean. Nothing blocks it.** The narrowing is exactly the decided one, S1 and S3 are closed, no probe of a wrong program exits 0.
- **Two texts must change with Commit 2 before they land: item 7 (4) of record 0081 (F1) and the sentences of item 4 in F2.** The Memory page needs the text in F4.

## SHOULD FIX

**F1. Item 7 (4) of record 0081 contradicts the narrowed item 4, and the lint does not read the moved rows yet.** `internal/decisions/0081-least-share-over-a-range.md` 145 to 146: "`lint_offset_calls` and `call_mutants` read an owned atom's group from its first marked row; for an offset call the old order is refused."
- Over cells the old order is now the right one: a lint built from this text refuses every correct call of an owned cell range at an offset. It must say: over structures the marked rows stand before the shape row and the old order is refused; over cells the reverse.
- W's `scripts/lint_viper.py` `lint_offset_calls` (def at 15469) reads the window from the shape row `q` to the call (`for w in range(q, n)`). The moved rows of a structure range at an offset stand above `q`, so today nothing in that rule reads them. "lint_viper.py over the 176: clean" is therefore no evidence for those rows. Found by reading; I ran no lint and no mutant.
- Rows and matrices at an offset are refused by the front end, so for this rule only structures count.

**F2. Item 4's new text (S/orch/item4-b.md): three sentences are not true as written.**
1. "For cells that cost buys nothing, since both rows already print one text." F7 is the exception. `heldgroup_lend_strcpy_into_range_param_over.c` on d2 prints two errors at L16 with two texts ("needs to own the range ..." and "passes a range and a range to `strcpy`, which may be one object"); the wide order D printed one (Audit D). Say: "buys almost nothing: ...; one test, F7, keeps its two errors".
2. "one instead of two ... for an argument the caller holds nothing of (a count above 0)". True only where the function holds some other object or the pointer's liveness (`p/holds.c` L14, L17: two on c1, one on d2). A function that holds nothing at all had one error already; only its text changes (`p/nothing.c` L16, L17: one on both).
3. "a null pointer" prints the first leaf's text. Only with a count above 0. With a count of 0 or a negative one the marked rows hold vacuously, the shape row still reports with the plain text, and every later error comes as on c1 (`p/nothing.c` L18; `p/definite.c` L18, and L25 with L27 after it). Add this as a sentence: it is also why the shape row still needs its own tests.

**F3. Other texts that still state order D for every owned range** (they land or change with Commit 2):
- `internal/decisions/0060-ranges-in-contracts.md` 207 to 211 ("An `owns_range`'s marked rows ... stand before its shape row, so the forwarder above and an argument the caller holds nothing of are one error each");
- 0081, table T-A, "Order D moves the rows of 354 cases; in 87 ...": now 167 cases (my count, below); the 87 needs a new count;
- the approved flip list (question 1904 and the plan's section 2): F7 no longer flips. 1918 is not in `internal/questions.md` yet.

**F4. S4, the Memory page (now `memory.adoc` 1205 to 1209 in W).** The text is wrong for an OWNED range and right for a read one (`p/holds.c` L19: "needs to read `a[0..3)`, without the permission to read it", plain, on both binaries). Proposed:

> At a call the caller must hold every member of every element it passes. Where the called function owns the range, the message names the first member that is missing: an array one element too short is reported as "calls `fill`, which needs to own `v[0..3)`, without owning it (the member `x` of every element)", and a member that a called function kept in the same way, by its own name. (For rows of a matrix: "(every cell of every row)".) A null pointer with a count of 0, a negative count, and an array too short for a function that only reads the range are reported without a member. Errors further on in the function may appear only when this call is mended.

The last sentence is the user-visible half of S1 (invariant 8). I found no page that says it now (a text search of the pages, not a full read). `error-messages.adoc` stays right; its "without owning it" may get "(for structures, with the member)".

## The five questions

**(1) `agg_t` and the cells: yes, both.**
- `agg_t` (lower.cpp 3450) is `is_struct() || is_row(t) || is_matrix(t)`. The VIR has no other aggregate kind that an element can be (Kind: Void, Bool, Int, Ptr, Struct, Array, Seq); a sequence is refused as an element. `owned_first` (20314 to 20317) and `leaf_text` go by the same test.
- Self-test, my own script over st-r1 and st-d6: 5,378 programs byte-identical with their maps, 167 changed, 10 new. In all 167 the lines are the same multiset, every line that is not a marked row (or the `if (g) {` and `}` around one) keeps its order, every line keeps its map entry, and every moved row has a `member(` receiver.
- C programs, emitted by c1 and d2 (c23; 101 picked from 603 candidates in tests/memory): 90 byte-identical with maps, 10 differ, 1 refused by both. The 10 are 5 `range_struct_*`, 2 `array_rows_*` and 3 `matrix_*` tests; each has the same multiset of lines, and its moved rows are all over members. Among the identical ones without a structure: 9 with an element atom, 16 with a string atom or string call, 19 at an offset, 12 guarded, 40 plain (a file can count twice).

**(2) S1: closed as decided.**
- `later_hidden.c`, `two_mistakes_uninit.c`, `scalar_gain.c`: emitted text byte-identical on c1 and d2, same errors. `maybe_null.c`: the same eight errors, lines and categories; only L12, a structure range, names the member.
- Structures, `p/struct_later.c`: hidden on d2 are a later wrong call (L21), the same call's `uninitialized` (L34) and the same call's `precondition` (L39). The rule text covers all three ("another wrong call, a row of the same call such as ..."); naming the precondition row would help. A path that does not take the wrong call still reports (L28). Nothing beyond the text was hidden.

**(3) S3: closed; every conjunct is caught over both kinds.** Checked in Silicon on hand-edited copies (`mut/`):

| Conjunct | Over cells | Over structures |
|---|---|---|
| `0 <= k` | self-test `e2c3b2_call_negative_k_fail` (also `_symbolic_k_negative_fail`), expected at L167. Conjunct dropped: the error moves to the marked row L172, so the case fails | `ptr_spec_struct_range_offset_shape_neg_k_wrong.c`. Dropped at the call: only Silicon's own precondition error, which the map calls `internal`. Dropped everywhere: the program verifies. The test fails in both |
| the length bound | `e2c3b2_call_one_short_fail` (also `_symbolic_k_long_fail`, `_derived_base_fail`), expected at L154. Dropped: L159 | `..._shape_past_wrong.c`: the same two outcomes |

- Over cells the pin is the self-test alone. The C test `ptr_spec_range_offset_neg_k_wrong.c` keeps its line and category without the conjunct (Audit D). That satisfies invariant 2; a C twin over cells (`at(&p[2], 2, -1)` on `int`) would be cheap. Note only.
- Over structures it is the reverse: the self-test has no case that fails at an offset shape row (0 before, 0 now), so the two C tests are the only pin.

**(4) The rule text:** F2, and F3 for the places around it. The rest I found true: the sound-because sentence, "a wrong call still has a failing row, at its line and `permission`", the "fewer later errors" bullet, the scope sentence. The numbers "13038 to 13063" are the base's; after Commit 1 the two functions are at 13043 and 13065.

**(5) The page:** F4.

## Also run

All 14 changed and new C tests of Part D, and F7, on d2 in c23: 15 of 15 at their `expect:` lines (compared by eye). Among them: `range_struct_later_error_hidden.c` (one error, not run before), F4, F5 and F6 at one error a call, F7 unchanged at two, both new positives verified.

Total: 33 `cerastes verify` runs with a verdict, 2 refused by both binaries (my own probe `nothing.c`, first form), 8 Silicon runs on edited copies, 202 emissions stopped before Silicon; one at a time, all through memrun. Nothing of mine is running. I changed nothing outside S/auditor-d2/ and this file.

## Not checked

- The lint for the new order (item 7 (4) has no code in AW) and `lint_mutate.py`'s call classes; the 167 changed self-test programs in Silicon (il-analyst-report-4 says 176 passed; I read its log's last line only).
- c++20 mode of the 15 tests and of the probes; `native-ok` of the two positives; the other 502 candidate C files and the areas outside tests/memory; verification times.
- `least_here`'s last change, which is Commit 1's.
