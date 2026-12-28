# The cold read of M4.5e3's plan (2026-12-26; a Plan agent on Opus, read only)

Read against the plan's first full draft; then a re-read of the repaired text by the same agent. The planner's
repairs follow each report.

I found three gaps in the rule text through which a wrong contract could verify: two in A1 (item 8) and one in fact (d) (item 5). I also found three places where the plan stops itself mid-session, and session 1 is too large.

I read only. "By reading" means I ran nothing. `L` = `src/vir/lower.cpp`, `C` = `src/vir/check.cpp`, `E` = `src/backend/encode.cpp`, `Lint` = `scripts/lint_viper.py`, all at `c29229d6fd`.

# Blocking: soundness of the rule text

**1. Item 8 lets a memory-reading argument become an index, and three rules rest on "an index reads no memory".**
- `a[r]` with `r := s->top` passes item 8: `r` is "not the pointer argument of a read class".
- The two guards look at the body, where `r` is only a `ForallArg`, so they stay silent (`E` 2282-2287; `C` 10919-10921).
- The lowering then substitutes the argument into the read. The comment at `L` 15723-15725 gives the premise: "an argument reads no memory, so a place over it is a place over the formals". The result is `a[s->top]`. Two consequences:
  - **Fact (b)** lowers the index again at `L` 39961-39966 in a context that sets only `cmode_` (39896-39899). `cens_` is no longer the clause's, so a post-state ghost is tied at the pre-state value of `s->top`. That equates two values that may differ. It may instead crash: the comment in `wf_place` (`L` 39282-39285) records that crash for the same situation. The lint would accept the tie, because its index test takes any formal of the `__wf` method, `hv_*_pre` included.
  - **`cerastes_old(a[r])`** in an `ensures`: under `old` the whole chain is one `old(...)` when its address reads the heap (`L` 16433-16436, `wrap_whole`). So `s->top` is read at entry, while item 8 promises "an `ensures`: the post-state".
- **Must change:** item 8 says that an argument that reads memory is refused (M8) when `E` uses its parameter in an index or under `cerastes_old`. `E` and `C` both enforce it, each with a pin.

**2. Item 8 says "in every position", and only item 7 excludes `pure` functions.**
- `value_reads_memory` returns false for any `Forall` (`E` 15747-15751). So `requires(reads(*n) && cerastes_forall(f, a, *n))` on a `pure` function would pass once `E` 28036 is lifted.
- That clause is then instantiated at every application, over substituted arguments (`L` 38147-38173).
- Record 0062 item 7 also says the callee's trailing arguments "must then be what 0061 item 3 admits". A1 amends 0061 item 3, so it silently lifts the refusals at `C` 13931-13941 and `E` 16628-16637.
- **Must change:** item 8 states that A1 is not for a `pure` function's own `requires` or `ensures`. It also states that an argument that reads memory stays refused for a parameter that a callee's quantified clause names.

**3. Item 5, fact (d), names no interval, and as worded it admits a false fact.**
- The text is: "tied to an atom of that root whose element type has the leaf, with its partner, under both guards".
- For the ghost of `p->a` (root path `[a]`), a `reads_range(p, n)` atom fits that wording. At `n == 0` nothing is held and another parameter may write `*p`, so "post == pre" is false.
- **Must change:**
  - for a member root: only a cell atom `reads(*p)` or `reads(p->a)`, over `0 <= s < N`;
  - for a leaf path: the atom's own slot interval, offset included;
  - for a global: `0 <= s < N` from `reads(g)`;
  - a range atom gives no fact for a member root.

# Blocking: the plan stops itself, or a form cannot work

**4. A1 in a `check` fails on every program that bounds its index by the count.**
- `fq_check_rows` drops each guard conjunct that reads the heap (`L` 16343-16357, `if (!lreads_heap(part))`).
- In a `check`, `s->top` lowers to a plain heap read (`mem_read`, `L` 7930 on, returns `cell_value`).
- So `i < s->top` is dropped, and the bound, marked and flag rows range over every `i >= 0`. The lint also requires that row's reach to be heap-free (`Lint` 16675-16676).
- S50 lists this position under "Not tried", and T-S would miss it, because its fixtures are hand-written Viper.
- **Must change:** item 8 says that in a `check` the value is bound to a fresh local before the quantifier's rows.

**5. Two flips are missing from section 2, and section 2 makes an unlisted flip a stop.**
- Self-test `fq_rej_argument_reads_memory` (`selftest_cases31.inc` 1218) passes `a[0]` as a trailing argument and expects "reads memory". Commit 6 makes it accepted.
- `tests/memory/negative/reject_pure_forall_argument_reads_memory.c` (`expect:` at L23) is on neither the flip list nor the "stay" list. By finding 2 it should stay, with its text re-pointed.
- Also list `fql_rej_base_address_taken_pointer` (`selftest_cases32.inc` 887) as text at risk: it pins "reads memory" for a pointer argument.

**6. Session 3's acceptance is false for one F-3 program.**
- `apply_member` applies `pos(1, p->a, 4)`, and `pos` has no contract (`struct_array_reject_annotations.c` 28-31, 74-78).
- An application makes `pos` a read function, whose body must be framed by its own `requires` (record 0062 items 2, 3 and 9; `pure_body_read_unframed.c` pins the error). The expected result is `permission` at L30.
- A `pos` with a contract could no longer be named by a `forall` (record 0061 item 3).
- **Must change:** the L75 positive uses a second function with `reads_range`.

**7. Item 6 lifts the wrong skip in `apply_frame`.**
- It says `apply_frame` "admits a site with a path". `owns(*p)` has no path; it is stopped by the aggregate-pointee skip at `L` 37845-37848. The survey says so (`survey-lowering.md` §4).
- As written, `sum(p->a, 4)` under `owns(*p)`, which session 3 tests, stays unframed.
- **Must change:** item 6 names the array part of an aggregate site, for a member argument only.

**8. Items 3 and 4 as record text break V-0, and the record wins over the plan.**
- **Item 4** ("a site of another type ... gives no disjunct") is written for every class read. Today a scalar class read is also framed by a structure atom's cells (`L` 16655-16670). Only section 4 of the plan says "for a class with a path only".
- **Items 4 and 6 conflict for F2:** the site `owns(*p)` has element type `struct S`, not `int`. "Site" must mean the range, the cell or the array part.
- **Item 3** says scalar classes keep "today's single set". In `f__wf` a class read in both states has one set per state (`L` 15927-15949; record 0061 item 7, question 257). The product is therefore leaf times state.
- **Item 3 against item 4:** "a clause and each of its rows carry one trigger set per choice" contradicts "per leaf read ... with that leaf's trigger".
- **Must change:** restrict item 4 to a non-empty leaf path, define "site", state the `f__wf` product, and separate a clause's sets from a row's trigger.

**9. The 8-set limit has no unit and no owner.**
- Three leaves compared with their `old` values give 3 sets in the method and 6 in `f__wf`. With two such slot classes that is 9 and 36.
- No agent in section 4 is given the check in `E` or `C`.
- **Must change:** say which count the limit applies to, and assign the diagnostic to edg-backend and the backstop to il-analyst-V.

# Should fix: rule text and lint

**10. Item 9 does not say what happens to pointer leaves.** Item 2 makes a pointer a leaf. Today `E` accepts only an integer or `bool` under `old` in a loop (26751-26756), and `old_loop_forall_reject_pointer_element.c` stays. `C` 8187 also refuses pointer elements in a `check`. State that pointer leaves are refused in both places.

**11. Item 11 (4) demands something the lint cannot see.** "A `__wf` row's ghost is the ghost of the read it stands for", but `f__wf` holds no heap text. The only source is the clause in the ordinary method, so T-L must name that comparison or the rule moves to the record's "cannot check" list.

**12. Hole H8 is missing from decision 1968.** Fact (b) per leaf leans on it. The leaf part is checkable, because `ghost_name` writes `_m<k>` (`L` 14390-14403). The root path of `p->a[e]` is not in the name, so list that as a limit.

**13. A guard that reads a leaf gives a false alarm in a `check`.** By the drop in finding 4, `!p[i].used || p[i].v >= 0` needs `.v` initialized for every `i`. S50 showed this shape only in a contract. Pin it or list it in the record.

**14. Two wordings differ from the settled list.**
- Item 2 names only `B[e].m`, but decision 1958 also accepts `p->x`.
- Decision 1964 says pointer arguments read no memory. Item 8 bars only "the pointer argument of a read class", which lets `*q` through a loaded `q`.

# Evidence and citations

**15. "Every verdict as expected" is not true of two files.**
- `c1_member_array_code_past_fail.vpr` states 4 errors and Silicon gave 5.
- `c2_member_count_from_memory_fail.vpr` states 3 and Silicon gave 1.
- Both still fail as twins should. Correct the sentence in the plan and in `spikes.md`.
- The plan counts 38 runs; `fx/` and `vac/` hold 28 outputs. The other 10 are not confirmed.

**16. The line citations are sound.** I checked more than 25 and all point at the named code:
- `L` 3514, 15255, 16623, 16665, 16677, 16736, 16799, 37837, 37845, 39893-40055
- `C` 7531, 8369-8386, 9754, 10148, 12490, 14032-14069
- `E` 1664, 2131-2148, 2517, 16336, 24052, 26693, 27226, 27252, 27675, 27707, 27725, 28036
- `Lint` 16423, `lint_mutate.py` 389, `check.sh` 210-211, and the self-test lines 5974, 6000, 916 and 2052

# Sizing and order

**17. Session 1 is too much, and Commit 1 should be two commits.**
- The surveys' figures for Part K and F1a, without tests:

| Area | Lines |
|---|---|
| Lowering | 280-500 |
| Encoder | 100-170 |
| Checker | 90-150 |
| Lint | 520-900 |
| Mutation classes | 250-450 |
| **Sum** | **1,240-2,170** |

- At the plan's own calibration (1.3 to 1.9 times the upper estimate) that is about 2,800 to 4,100 lines, plus tests, between hours 4 and 8. One lint-owner would carry more than half.
- Commit 1 is due at 10.5 hours with the full check after it. `plan.md` says to stop at the first split point after about 10 hours.
- **Safer order:**
  - Commit 1a: Part K and the lint's hardening, with no gate opened, so V-0 covers all of it.
  - Commit 1b: F1a.
  - This gives a split point before anything new is accepted.

**18. Four sessions is not credible.** The whole row sums to 2,670-4,920 lines by the plan's figures, so about 6,400 to 9,350 at the same calibration. Plan five and say six is likely. The eight-session question then moves to ten.

# Start condition and the live sessions

**19. Step 0 does not test the owner's condition 1953.** `9e83b3fe0d` is the pin move's Commit 1 and is already an ancestor of `s15` (I checked with `merge-base`). Once S15 merges, the test passes with the pin move's later commits still outside `main`. Test for the pin move's closing commit, or for the handoff saying the row is closed.

**20. Section 1's table misses functions that S15 also edits.**
- S15's snapshot `fb360787da` changes `element_base` (`E` 2608) and `member_array_decay` (`E` 3435). M4.5e3 lists both as its own, but the S15 column does not show them.
- T-L's third outcome changes the head-line witness: `params_witness` (`L` 36612 on) and `witness_entries` in the lint. S15 edits `lint_witness_needs` next to it. Neither is in the table.
- `src/vir/vir.cpp` is missing too: `collect_quantified_formals` and `quantified_callee_offset` (4590, 4640) decide item 10's cases.

**21. The document budget is exceeded.** The plan is 48.6 KB and its reading list 125 KB, against `plan.md`'s 40 KB and 120 KB.

# Attacks the text does close

| Attack | What closes it |
|---|---|
| `struct P *` and `struct Q *` on one block | item 4: "a site of another type or without that leaf gives no disjunct"; item 5 (c): "of one pointer type" |
| Fact (c) changing scalar programs | No change by reading: type equality and the cell field agree for scalars (`vir.h` 165-198, `L` 3774-3850) |
| `p->a` aliasing an `int *q` | item 5 (c): "none for member roots and globals"; framing by block equality is correct |
| A left-out fact doing harm | The facts are assumptions of `f__wf` and its rows are assertions, so fewer facts prove less |
| "The very place read" drop | item 4: "A class read never has a place key" |
| Two leaves, or a member number, taken as a formal | item 5: the four-part key, "never from `Expr::index`" |
| Marked parameter at an offset or through a member | item 4: "goes by the argument's **root**" |
| A1's value assumed before it is framed | item 8: "rows of the site before the quantifier's, in evaluation order" |
| A2 with a reassigned parameter or range | item 9: "the same roots"; `C` 12490-12535 refuses an assigned parameter |
| New trigger sets causing a matching loop | item 3: "no set's instance yields a new slot"; holds by reading |

**Verdict:** do not approve until findings 1 to 9 and 19 are repaired in the text. Findings 1 to 3 belong in record 0082 before the advisor reads it.

### Critical Files for Implementation
- /home/matt/Documents/cerastes/cerastes/src/vir/lower.cpp
- /home/matt/Documents/cerastes/cerastes/src/vir/check.cpp
- /home/matt/Documents/cerastes/cerastes/src/backend/encode.cpp
- /home/matt/Documents/cerastes/cerastes/scripts/lint_viper.py
- /home/matt/Documents/cerastes/cerastes/src/viper/selftest_cases31.inc

# The planner's repairs after the first read

Findings 1, 2, 4, 14: item 8 rewritten (a non-pointer parameter only; refused where the parameter stands in an
index or under `cerastes_old`; not in a `pure` function's own contract; 0062 item 7's rule for a quantified
callee unchanged; a fresh local in a `check`). 3: item 5 (d) names its interval per kind of root. 5: the two
flips and the text-only cases joined §2. 6: F-3's application rows only stop being rejected; their positives are
new, with a callee that has a contract. 7: item 6 names the array part of an aggregate site. 8: item 4 keeps
today's framing for an empty leaf path and defines a site; item 3 separates a clause's sets from a row's. 9: the
limit counts the method's clause; its diagnostic and backstop have owners. 10: pointer leaves refused in a
`check` and under `cerastes_old` in a loop. 11, 12: item 11 (4) and "what the lint cannot check". 13: the
`check` guard limit listed and pinned. 15: the spike summary and two fixture headers corrected. 17, 18: Commit 1
is Part K alone; five sessions, likely six. 19: the start test. 20: §1's table. 21: Commit R cuts the rule text
from the plan; the reading is stated as measured.

# The re-read of the repairs (the same agent)

The repairs hold: I found no new way for a wrong program or contract to verify. Three things must still change before approval: the "marked rule by root" in Part K, one sentence in item 3, and the outcome of the self-test in F-4. This was by reading only, against `c29229d6fd`; I ran no build, test or lint.

# A. The findings

| Finding | Status | What is missing |
|---|---|---|
| 1 | Repaired | |
| 2 | Repaired | |
| 3 | Repaired | |
| 4 | Repaired | |
| 5 | **Partly** | The self-test's new outcome is wrong (below) |
| 6 | Repaired | |
| 7 | Repaired | Could add that the disjunct uses the array part's first slot and declared count, not `site_ref` with a count of 1 (`L` 37852-37859) |
| 8 | **Partly** | Item 3's sentence on obligation rows (below) |
| 9 | Repaired | |
| 19 | Repaired | `m5b` is not in `main` today. If the branch is deleted after its merge, the command errors and the session stops needlessly, so name the closing commit as the fallback |

**Finding 5.** `fq_rej_argument_reads_memory` will not "become a positive".
- Its helper gives `f` only a range over `a` for `n` elements, with nothing that says `n >= 1` (`selftest_cases31.inc` 1139-1150). Its argument is `a[0]`.
- By reading it will fail with `permission`, exactly as F-4 predicts for `forall_reject_argument_reads_memory.c`.
- **Write:** "becomes a must-fail case with `permission`, with a positive beside it under `1 <= n`". Otherwise the outcome differs from the approved flip, which is a stop in session 5.

**Finding 8.** Item 3 says an obligation row keeps "that leaf's single term".
- Today a class read in both states gives its `f__wf` **rows** one set per state too (`L` 16018-16026; record 0061 item 7, question 257).
- The next sentence protects only "a clause with every path empty", not its rows. By the letter, the scalar case changes text and breaks V-0.
- Rows that are no single leaf read, such as the overflow of `p[i].x + p[i].y`, have no trigger rule at all.
- **Write:** "A row of a class whose paths are all empty is today's text. A row of one leaf read has that leaf's term, one set per state the class reads that leaf in. Any other row has one set per leaf of its class."

# B. New ways to verify something wrong

None found. What I tried:

| Attack | Why it does not work |
|---|---|
| Item 8: the count changes in the loop body while `cerastes_old(p[k].y)` stands under a guard that reads it | The framing is an obligation line, proved again at the back edge, and `old` wraps only the read |
| Item 8: the count reaches an index another way | An index naming the bound variable must be `i ± c`, and the parameter in any index is refused |
| Item 5 (d): a zero count, a wider interval, or a range atom over a member root | Each interval is now named, and the range atom is excluded |
| Item 6: another array member with the same cell field | The blocks `member(p, j)` and `member(p, k)` differ, so the block test fails |
| Item 4: an atom on a nested member (`owns(h->in)`) framed at the slot of `h` | It could pass `f__wf`, but the method's own contract would read without permission, which Silicon refuses |

Two gaps that fail closed, one sentence each:
- **Item 4 never defines `B_site`.** Write: "`B_site` is the address of the structure object (or first array slot) that the site's leaf path starts from, not the atom's root pointer."
- **`*a` over an F2 or F3 argument in a contract is not covered.** `C` 8215 refuses it only in loops and `check`s. Say that a contract refuses it too, or list it as built.

# C. Is Part K neutral, and is the lint hardening safe?

**One K change is not neutral: `marked_reads` "by root" and `reject_marked_read` "by root".**
- With every gate shut, the only form this can reach is the offset argument, `cerastes_forall(f, p + 1, n - 1)` with `p` marked. Today neither guard fires there (`E` 8499-8508; `C` 7529-7540).
- The result would change from `error permission` to a rejection. Where an unmarked alias frames the read, a program that may verify today would be rejected.
- That contradicts decision 1963 and "Not built" ("the marked rule's category at an offset root").
- V-0 would not show it: my search found no test with both a marker and an offset quantifier argument.
- **Write:** "by root for a member step (session 2) and for F2's arguments (session 4); an offset argument keeps today's path". Take both items out of Part K.

**The rest of K is neutral by reading:**
- The new key keeps the (formal, state) order for empty paths, and only a formal root can reach `L` 16799 today.
- `e2c4b_rej_forall_struct_pointee` keeps its expected text, which comes from the `Deref` rule that stays shut. Its second message ("no element read") may disappear.

**The lint's hardening can be done, but item 11 (2) as worded would refuse corpus text.** In order of risk:
1. **Flag lines.** They read `.d_int` at the trigger's receiver. "With that leaf's cell field" must mean the value field or the flag field.
2. **Framing and application rows under `forall q0`.** `apply_inv` puts the callee's count inside the binder (`L` 38470-38480), and an application's argument may read memory. A place reached through a loaded pointer may put its load there too; I did not confirm that for a loop.
3. **Clauses with one trigger set per state in `f__wf`.** None of the roughly 340 kept `forall q0` lines I scanned under `scripts/testdata` and `build/vpr` has two trigger sets. The kept fixtures therefore cannot test this form; only the full regenerated corpus can.
4. **H1's "not judged" exit** (`Lint` 16586-16587). Its own comment names a form that takes it: "a loop view's rows over another expression".

T-L's third outcome handles all four, provided the lint-owner runs the hardened lint over the whole baseline corpus before the snapshot. Say that in Commit 1.

# D. The re-cut sessions

1. **Record 0082 is not on the reading list.** Commit R cuts the rule text from the plan, but "Read at start" does not name the record for sessions 2 to 5. Add "from session 2: record 0082, items 1 to 12 and its tables".
2. **Audit G has no content.** It appears in session 4 and in the acceptance, with no scope or time box. If it is Commit 5's audit, write: "Audit G (Opus, 60 min, on Commit 5): a global taking a formal's ghost; a global read without its atom; `const` arrays and `pure` contracts still refused; the keep fact over `reads(g)`".
3. **The self-test at `selftest_cases43.inc` 5974 is in the wrong commit.** It applies a function to `g + 1` in a contract. F1a does not touch it, and it stays refused. Move it to Commit 5 as "stays, text only", because F3 re-words that message (`C` 14041-14047).
4. **"A non-formal root loud" may not be testable as an `fqm_*` case.** `check.cpp` refuses such a base before the lowering sees it (`C` 8196-8221). Use the form that `selftest_cases36.inc` 5473-5485 uses for texts of the form "reached ..." (`ru`), if it bypasses the checker; I did not confirm that it does.

Everything else in the five sessions has an owner, and each audit comes before its commit.

**Verdict:** approve once the K change is moved, item 3's row sentence is replaced, F-4's self-test outcome is corrected, and D1 to D3 are written in. None of these needs another cold read.

### Critical Files for Implementation
- /home/matt/Documents/cerastes/cerastes/src/vir/lower.cpp
- /home/matt/Documents/cerastes/cerastes/src/vir/check.cpp
- /home/matt/Documents/cerastes/cerastes/src/backend/encode.cpp
- /home/matt/Documents/cerastes/cerastes/scripts/lint_viper.py
- /home/matt/Documents/cerastes/cerastes/src/viper/selftest_cases31.inc


# The planner's repairs after the re-read

The marked rule left Part K (by root for a member step in Commit 2 and for F2's arguments in Commit 6; an offset
argument keeps today's path); item 3's sentence on rows replaced; `fq_rej_argument_reads_memory` becomes a
must-fail case with a positive beside it; the start test has a fallback; `B_site` defined; `*a` of an F2 or F3
argument refused in every position; item 11 (2) reworded for flag fields and for reads that name no binder, and
the hardened lint runs over the whole baseline corpus before Commit 1's snapshot; record 0082 on the reading
list from session 2; Audit G given its scope; the self-test case at `selftest_cases43.inc` 5974 moved to Commit
5 as text only; the "non-formal root loud" case only if the self-test can reach the lowering.
