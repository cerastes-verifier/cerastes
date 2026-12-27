# The survey of tests, records and documents (Explore, Opus, read-only; 2026-12-26)

The agent's report, verbatim. Line numbers are `main`'s at `437e6667b9`.

All paths are under R = `/home/matt/Documents/cerastes/cerastes`; "0060" etc. means `R/internal/decisions/0060-*.md`. Nothing was written or run.

## 1. Decision records

**0060 item 6, amounts** (0060:151-174, read)
- `amt_k := (g_k ? m_k : write) / (N + 1)`. For `reads_range`, `m_k = n > 0 ? min(perm(F.v_T), perm(F.d_T), perm(L), amt_1, …) : perm(L)`, F being the first slot.
- "**Listed limit:** a caller whose holding over the range is unequal for another reason gets a false `permission` (pinned; question 238…)" (161-162).

**0060 item 8, rows at a call** (0060:179-236, read)
- Built order:
  1. Base and count bound to locals.
  2. Shape row "before every other row of the atom" (184-186).
  3. First-slot row (reads) and liveness row.
  4. Separation.
  5. Amounts.
  6. Marked rows (value, flag), flags, type range.
  7. Sums.
- Forwarding `(p, n + 1)` "gets two errors… the tests expect both" (191-194). An unconstrained pointer gets three (195-197).
- Order D: "gave one error everywhere in S44 (b)…; it is not built" (201-203).
- Sum form for two read ranges that meet: 222-233.

**Where 238 and 242 are named** (read)
- 238: 0060:10, 28, 162, 226, 411. Also 0061:29, 98 and 0063:280, 0064:737.
- 242: not named in 0060. It is in 0061:30 and 0061:98. The spike row is 0061:388.

**"Amended by" lines** (0060:416-422, read): none names item 6 or 8. The changes are stated in the later records:
- 0064:740, item 8, "amends 0060 items 8 and 9": rows per leaf path.
- 0063:276-280 (amounts).

**First-slot amount passages** (read)
- 0063:278-280: a `reads` atom takes the minimum over cell leaves and each array leaf's first slot.
- 0063:494: that amount is bound to a `Perm` local.
- 0063:412-413: `copy_arr`'s `rd` is also a first-slot amount.
- 0064:736-737: ranges over structures, the minimum over each leaf path's first slot.
- 0064:1346 and 1389-1401: loop places. 0064:1838: the lint.
- 0065:776, 1042, 1114: loop places only. I found no first-slot call-amount text in 0065. At an offset the slot is `offset_of(B) + T` (`R/scripts/lint_viper.py:3459-3461`).

**Question 394**
- 0064:24 and 0064:56 only cite it.
- Text: `git show 9b785a0a:internal/handoff.md`, lines 2276-2290 and 2567-2571 (read).
- Program: a function owns `*p` (a structure) and `*y`. It calls a declared `int *pick(int *a)` that keeps `owns(*a)` and returns `r != NULL && owns(*r)`, writes `*r`, and returns under `ensures(owns(*p))`.
- Error: "returns without owning `*p`".
- Cause, "the auditor's reading… not a trace": the call lends half of all the function holds on that liveness cell.
- Decision: listed. M4.5e1f "decides whether the amount lent for an atom the callee keeps is bounded by that atom's own amount".
- **No pin.** My grep found none, and the S18 survey says the same (`s18:internal/pending/s18/planning/survey-m4.8-questions.md:266`, read). A probe exists: `R/internal/pending/m4.5e2/s3/audit-C-b/p/c1a_given.c` L8, L12 (named in `auditor-report-C-b.md:95`, read).

**Highest record** (read): main 0078, s15 0078, m5b 0078, s18 0077. 0079 is reserved for MA A1, so a new record takes 0080 (`R/internal/handoff.md`, §2 item 10, read).

## 2. Questions (`git show bdf3581:internal/handoff.md`, read)

**238** (line 970 on):
> "(restated by audit rounds 1–3) `cerastes_reads_range`'s ghost amount at a call is taken from the range's first cell, lowered by the caller's own read amounts (record 0060 item 6), and the marked rows check the whole range at that amount (in the sum form where two read ranges of one call meet). A caller whose holding over the range is uneven for another reason (a function it called kept part of one element's share and gave the object's liveness back, `requires(reads(*x)) ensures(live(x))`) gets a false `permission` at a later call that reads the whole range, passed once or twice (…unequal_pin.c, …two_atoms_pin.c). A local array cannot reach it (a fraction kept there is a real `lifetime` error). **Recommended:** accept it as a pinned, listed limit."

Owner: "This sounds like unsoundness, so we need to relook this case and how we can fix it."

**242** (line 1000 on):
> "S44 (b): with the plan's table branch built (the shape row first at a call), a callee forwarding `(p, n + 1)` of its own range fails two Silicon rows (shown as one error: the driver prints one per line, category and message). An order outside the table, the marked rows before the shape row for `owns_range`, gave one row everywhere (`s44_b_caller_orderD.vpr`). **Recommended:** keep the built order."

Owner: "Follow recommendation, but add where we are going to address this, because it seems incorrect."

**66** (`R/internal/notes/m4.8.md:210-214`, 252, read): the solving cost of aliasing `reads`/`live` parameters. The case splits at calls multiply (four and five parameters take 5.7 s and 22 s, six time out), and M4.8 is to fix it, e.g. with Silicon's joins or a per-call split order.

## 3. Spikes (`R/internal/il-inventory.md`, read)

- **S45 (r)**, 8708-8711. Fixtures are in `R/tests/viper-smoke/memory/`.
  - `s45_r_pin_min`: verifies in 2.4 s. Per field, one guarded bound `inhale` and one witness `inhale`.
  - `s45_r_slot_none_fail`: one error, `none < t__4`.
  - `s45_r_inhales_consistent_fail`: `assert false` is reported.
  - `s45_r_orderB_fwd_built`: two errors. `s45_r_orderD_fwd`: one.
- **S44 (b)**, 8467-8479, 8552, 8566.
  - Planned order A: two errors for null twins.
  - Order B (built): two errors for a forward.
  - Order D: one error in every twin (`s44_b_caller_orderD`, `s44_b_null_zero_orderD_fail`, `s44_b_fwd_toolong_orderD_fail`). The other D twins were run but not committed.
  - `reads` keeps its order, because its amount needs `perm(lvloc)` first.
- **S24**, 4938-4940: `perm(...)` under a quantifier in an `assert` is refused ("incompatible type `<impure>`").

**Not tried.** The section has no such list, so this is inferred from the fixtures present:
- ranges over structures or member arrays, and `reads` sites with array parts;
- a range at an offset, two meeting read ranges with the minimum, a loop;
- several calls in one method, or timing on large programs;
- order D beside a second atom, a separation row or a placement row.

The fixtures also say "Hand-modified, not lint-checked" (`s45_r_pin_min.vpr:3`, read).

## 4. Tests

**(a) Pins** (all in `R/tests/memory/negative/`, headers read)

| File | expect | Pins |
|---|---|---|
| `range_call_reads_unequal_pin.c` | permission @ L29 | 238, one atom |
| `range_call_reads_two_atoms_pin.c` | permission @ L29 | 238, sum form |
| `range_call_reads_two_atoms_local.c` | permission @ L29 | the same on a local array |
| `range_call_fwd_one_more.c` | permission @ L21 | two Silicon errors, one text |
| `range_call_unconstrained.c` | permission @ L20 | three Silicon errors, one text |
| `range_struct_forward_one_more.c` | permission @ L44, **twice** | shape row and leaf row, different texts |
| `array_rows_forward_past.c` | permission @ L21, **twice** | the same, rows |
| `ptr_spec_offset_struct_range_short_wrong.c` | permission @ L33 twice, L42 twice | the same, at an offset |

No test names 394 or 242. Headers of about 20 more files say "the shape row fails" (e.g. `range_call_too_many.c`, `range_call_null_positive.c`). Under order D that wording goes stale for owned ranges, while the verdicts stay (inferred).

**(b) Keep-style callees.** Method: a script over `R/tests` and the doc examples for an atom in `requires` that is absent from an `ensures` holding `live`. It found eight files.
- **Flip candidates:** the three 238 pins only.
- **Not candidates:**
  - `heap_char_free_slot_kept.c`, `heap_char_free_slot_kept_unsigned.c`, `heap_array_free_slot_kept.c`: the later operation is `free`.
  - `result_two_atoms.c`, `result_two_atoms_reads_only.c`: the result is owned, no range.
- The other files with `live` in an `ensures` have no such callee by the script. I opened only those that also mention `reads`.
- `range_return_sum_term_kept_element.c` keeps a slot but makes no later range call, so it is not one either (read).
- No doc example is a candidate.

**(c) Predictions** (inferred; the fractions are mine)

| File | Today | After |
|---|---|---|
| `…unequal_pin.c` | permission @ L29 | verified (the spike shows it) |
| `…two_atoms_pin.c` | permission @ L29 | verified: slot 1 holds a/2, the sum lent is a/3 |
| `…two_atoms_local.c` | permission @ L29 | `lifetime @ L30` (`return 0;`), as `const_obj_local_array_keep.c` expects at its own `return 0;` |

VIR cases that change, in `R/src/viper/selftest_cases30.inc` (read; outcomes inferred): `rngc_reads_meet_kept` (3281), `rngc_reads_meet_kept_local` (3296), `rngc_fwd_one_more` (2990, two `fail_only` rows).

## 5. Corpus (script over the 17,258 files)

- **First-slot row:** 1,273 files, 2,954 rows.
  - Plain scalar receiver: 1,107 files. Scalar at an offset: 72. `member(`: 106. A file can be in two groups.
- **Cell fields, by files:** `v_schar` 823, `v_int` 325, function-pointer cells 108 + 14 + 6 + 6 + 4, `v_ptr_schar` 18, `v_uchar` 16.
- **String functions:** 117 files with `vlibc` in the path. 586 files call a `*strlen/strcmp/strcpy/memset/memcpy/memcmp*` function, 347 of them the tests' own `my_strlen`.
- **More than 10 rows:** 30 files (15 tests in two modes). All are `R/tests/memory/[negative/]fnptr_str_*`:
  - 22: `compare_roots_overwritten`
  - 20: `compare_roots`
  - 16: `compare`, `compare_vacuity`, `compare_uninit`, `compare_offset_past`, `compare_no_terminator`, `compare_impl_vacuity`, `compare_impl_range`
  - 13: `arg_literal_offset`
  - 11: `arg_walking`, `arg_range_no_zero`, `arg_freed`, `arg_const_array`, `arg_kinds`
  - The most in one method is 6 (the `compare` family).
- **In `tests/long/`:** 40 files, at most 4 rows each. The likelier timing risk is there, in the `strcmp` and `memcmp` tests (inferred).
- **`reads` sites with array parts** have no such row but do have a first-slot amount: about 43 files, none long (heuristic).
- **Order D:** your regex matches **0** files, because full permission is emitted as `acc(….v_int)` without `, write` (read: `range_call_fwd_one_more.c.c23.vpr:108`). Matching that form on a base that also has a shape row gives **720 files, 1,505 rows, 12 files long**.

## 6. Documents (read)

- `R/doc/modules/ROOT/pages/memory.adoc:1055-1060`: "A function that only reads a range lends each callee the same share of every element, computed from the range's first element… a known limit." This is the only such sentence in the pages.
- `memory.adoc:1034-1038` (too-long range, null, negative count) stays true. 1049-1053 ("reported twice") is about accesses, not calls.
- `error-messages.adoc` and the tutorial: grep found nothing on first elements, forwarded ranges or 394.
- `R/internal/encoding.md`:
  - 1222-1238: the call rows. "In the built order" is at 1224, amounts at 1228-1230, "`call_atoms` step 4b" at 1232, the pin at 1238.
  - 1412: `reads` sites. 1499: call rows at an offset. 1737: the lint's `inhale` rule.
- Step comments in `R/src/vir/lower.cpp`: 1 (rows per atom), 2 (separation), 3 and 3b (splits, 20317, 20352), 4 (amounts, 20421), 4b (marked rows, 20652), 5 (sums, 20884).
- `R/internal/notes/m4.5e1f.md`: the session's own notes. Line 42 adds array leaves and `owns(g)`.
- `R/internal/notes/m4.8.md:248, 270`: M4.5e1f as a need, and 66. `m4.8-triage.md:9` names the row.
- `R/internal/notes/m8.md`: nothing on M4.5e1f, 238 or 394.
- `R/plan.md:202, 214, 226`; `R/internal/questions.md:50, 63, 72`.
- `R/tests/README.md`: describes `viper-smoke/` (39, 1440, 1484) but does not list the `s45_r` or `s44_b` fixtures.

## Surprises

1. **The owner has an open question on this very row.** S18's question 1705 (`s18:internal/handoff.md:221-223`, read) asks whether to build it after S15 or send it to M8. It recommends M8, says "not before S15's close" because S15 edits `range_perm` and `ap_perm`, and offers "order D only". I found no answer on main, s15, m5b or s18. The number 1705 is also used on main for a CI question.
2. **Order D probably changes `expect:` lines.** Three tests expect two `permission` errors at one call, because the two texts differ for structures and rows. They would likely drop to one each (inferred). `heldgroup_lend_strcpy_into_range_param_over.c` (L16, twice) may drop too, if its marked row ends the path before the separation row.
3. **The encoder has no `inhale` statement.** `LStmt::Kind` lacks it (`R/src/vir/lowered.h:244-265`), and the emitted corpus has none.
4. **The lint expects today's text.** `_range_amount_inner` demands the first slot's `perm`s, and `_offset_amount_windows` finds a call group by its shape row above the call (`lint_viper.py:3441-3490`, 3882-3900, read). Record 0067 item 3 says "No new R rule is written", but its freeze is parked, and `Perm` locals are in the gate family.
5. **The amount code has grown since the spike.** Held groups (`own_live_perm`), `less_kept_statics` and `literal_lend_cap` now shape the same amounts (`lower.cpp:20421-20560`, read).
6. **A slot held at `none`** would fail at `none < amt` instead of the marked row. Both rows carry the same `permission` text (`lower.cpp:20646-20651`, read), so the user sees no change (inferred).
