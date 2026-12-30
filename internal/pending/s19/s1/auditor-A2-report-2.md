# Audit A, second reading, Part 2: where no cap stands (question 2234)

Snapshot `a2` = e7b2f83b5e (`refs/tmp/s19-s1-a2`, binary `$S/frozen/a2`), read against `a1`; base 6a648313a2. S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1. C23 only.

## Verdict: PASS. Blocking: none.

No wrong program verifies on `a2`, and I found no program whose `permission` error of the base becomes exit 3. One should-fix: **beside a string literal the caps are lost at every call that lends two places or more, by a false gap in `unname_gapped_lends`**; E19 and F14 stay exit 3 there. It is the same on `a1`, so the exception did not cause it.

## The four questions

**1. Does the exception equal `older_text` as `own_param` reaches it? Yes.** `lent_param` is `own_param`'s old body without its last line; `keeps_older_text` is `lent_param >= 0 && older_text(..)`; `own_param` and `capped` both call it (a2 `lower.cpp` 24300 to 24330, 24475). *The base's amount:* in 20 emitted files (28 functions each, `cand.py` and an expansion of `amt__`/`mn__`) every cell site under either exception passes the base's expression, 82 of 82: item 3's 18, item 4's 64. A call that is written out drops names, steps and caps alike, so nothing differs there; (T) of `older_text` also keeps such a lend out of another call's argument.
**2. Can it make a wrong program verify that the base refuses? No.** It restores the amount the base passes, drops no row, and the argument of Part 1 (b) covers any amount. The eight programs that change, on `a2`: the four `heldgroup_*_keep.c` give `permission` at their marked line alone, their twins verify.
**3. Another fixed share with the same loss? None found.** The only fixed share below `write` is a read-only group's `write/2`. A predicate instance holds its block at `write`, which excludes the one-block model; mutable globals, `static` locals and other parameters have ordinary amounts, and the rows sum them.
Measured on base and `a2`, wrong keepers, 135 functions: groups literal, `const` array, `const` scalar, `const` structure member, and a `static` local; with and without a predicate; under `if (p == k)` and without; kept atom `reads`, `live`, `reads_range`, `owns`; the lent place `p` or a call's result. **Base `permission` alone, `a2` exit 3: 0.** Base exit 3, `a2` `permission` alone: 2. My own three beyond C5's: the `static` local, the `live` atom in both exhale modes, `owns` of a result.
**4. Do E19, E20, E3, F14 lose their verdict beside a literal? Not by the exception.** Table T-A's programs with a literal, or a read-only array, held in the caller:
| entry | read-only array | string literal | base, literal |
|---|---|---|---|
| E20 (`copy`, `ie11`), E3 | verified | verified | exit 3 |
| E19 (`m4e`, `m9`) | verified | **exit 3** | exit 3 |
| F14 (`global`) | verified | **exit 3** | exit 3 |
| E20 `range` | refused by the front end (`owns_range` in a bodiless `ensures`) | the same | not run |
Their wrong twins are all refused with `permission`; `e19_wrong_keep` and `f14_wrong_put2` beside a literal print an internal check too (exit 3, as on the base). C5's two drafts (`tests-a5`) verify and their twins give `permission` at the marked line; they pass because the literal's call lends one capped place.

## `h15`, and the second exception

- **`h15` on `a2`: exit 3 alone; the base's `permission` line is not back.** `watch` takes `cerastes_live(p)`, and `older_text` is for `reads` atoms only. The base is exit 3 there too, so no category is lost, only the message beside the internal check. The same in 8 functions of the matrix (a `live` keeper under `p == k`, holder `reads(*p)`, all four read-only groups, both exhale modes), each exit 3 on the base. A line in the record would do.
- **Second exception (item 4):** right as written. `k_item4_w.c` and the draft `call_result_reads_kept_held.c` give the base's two `permission` errors. With `static` locals it does not apply (`holds_blocks` is about read-only blocks), and it need not: `permission` on both. Its price is as the record says: `heldkeptget_r.c` exit 3 on base and `a2`.

## Should fix (does not block; fails closed)

1. **The false gap.** `unname_gapped_lends` (a2 `lower.cpp`, the loop after `var_names(l.second, read, seen)`) takes `read` as the union over ALL names of the call. Beside a literal `literal_lend_cap` binds each site's own `t__N := perm(..)`; the second site's binding stands after the first site's names and is read by the second amount only, but its name is in `read`, so the call counts as gapped and is written out. In `f14_global_lit` that is `t__4 := ..`, in `e19_m9_lit` `t__3 := ..`.
   Proof: the emitted `a2` text has no `mn__`/`amt__` at those calls; with item 4's cap (F14) or item 3's (E19) put in by hand, both verify in Silicon (`audit-a2/e/q1`, `q2`).
   The cause is read from the code and the text, not shown with a rebuilt binary.
   Repair: an assignment breaks only a name assigned BEFORE it that reads its variable. In the repository's tests only `heldgroup_lend_two_cells_lit.c` and its twin have such a call (C23 text scan), so few files change. C5 saw the symptom (`capr.c`, `h_two_lit.c`) and not the cause.
2. **If it is not repaired,** record 0086's "Not built" and item 1 must say it: beside a string literal a call that lends two places is as before the record (E19, F14). "Where no cap stands" reads today as the full list.
3. **Tests.** Neither entry has a test with a literal and two lent places; `q4/f14_global_lit.c` and `q4/e19_m9_lit.c` are ready, with twins `q4/f14_wrong_put2_lit.c` and `q4/e19_wrong_m9_lit.c`.

## Not measured, not looked at

`static` local under a predicate on the base, 9 functions (time limit; `a2` refuses 8, the ninth is a dead branch). C++20. The self-test and the regeneration of C5 (not repeated). `selftest_cases119.inc` beyond its diff's head. Range sites' amounts were not compared by text.
**A lane run of mine still queues:** `aud2-m-a2` (20 commands, 5 done at last look; two slots, at most 450 s each). I replaced it by smaller local runs; the lane's rule lets me not stop it, edg-backend can. Its five results: every function that verifies has `owns(*p)` and `p == k`, which is a dead branch.
