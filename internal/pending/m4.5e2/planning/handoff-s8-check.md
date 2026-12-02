# Check list for handoff-s8.md (the new §8 of internal/handoff.md)

All line numbers are of `internal/handoff.md` at `9b785a0a` (= the working tree, clean). Nothing in the repository
was written; no git command that changes anything was run.

## Line counts

- Old §8: lines 1489 to 3059 = **1,571 lines** (the file has 3,059 lines; the brief said "about line 3077").
- New §8 (`handoff-s8.md`): **220 lines**. Each table row is one physical line (a markdown table cannot wrap;
  `plan.md` does the same). The "Still open" subsection copies the owner-facing items and the full questions 375,
  414, 416 to 418 and 430 to 437; **the one place the brief's letter ("copy each such question there VERBATIM") is
  not met:** the third session's other rulings without an owner's line (358 to 362, 364 to 368, 370 to 372, 376, 378,
  387, 388) are given by number, with item 13 and item 1 (392) verbatim and a pointer to lines 1983–2301 of
  `9b785a0a`; copying them would add about 250 lines.
- Lines over 118 columns outside the table are all inside verbatim copies (old 1544, and the long lines of the old
  texts of 414 to 418 and 430 to 437).

## Verbatim copies, proved by diff

- Old 1515 to 1546 (the "Standing answers" block, the blank line, and the paragraph "Other answers that steer …")
  = new lines 16 to 47: `diff` empty. Old line 1544 is 248 columns and stays so (verbatim over wrapping).
- Old 2521 to 2526 (item 1, 392) and 2576 to 2580 (item 13): `diff` empty.
- Old 2739 to 2740, 2744 to 2746, 2751 (items 2, 4, 7 of the list after the planning of 2026-12-01): `diff` empty.
- Old 3057 to 3059 (item 7 of the list after Part W): `diff` empty.
- Old 2103 to 2112 (375), 2701 to 2704 with 2709 to 2721 (414, 416, 417, 418) and 2916 to 2980 (430 to 437):
  `diff` empty.
- The table has 15 rows; each row (and the header and separator) has exactly five unescaped pipes; the `||` in the
  224–286 row is escaped.
- The pointer sentences for 65 to 263 (old 1506 to 1509) are copied word for word, re-wrapped. The `68384d1` clause
  (old 1550 to 1551, "the questions as asked, and the digests that stood here, are in `git show
  68384d1:internal/handoff.md` §8"; and old 1567 for 287 to 289) is kept with the prefix "For 224–289,". The
  `45d26bc` clause is old 1579's words. All nine hashes named exist (`git cat-file -e`: 2430529, 262edb3, f57ee43,
  bdf3581, 9ab9a1e, 68384d1, 45d26bc, 9b785a0a, 840576e6).
- **Departure from the brief:** the brief says 264 to 443 as asked and answered are `9b785a0a` §8. That file holds
  264 to 309 only as digests (old 1548 to 1596); the old text sends 224 to 289 to `68384d1` and 290 to 309 to
  `45d26bc`, so the new opening says so.
- **Not confirmed:** a read-only grep of `git show 68384d1:internal/handoff.md` §8 found 224 to 237 ("Answered
  224–237") and 273 to 286 ("Answered in M4.5e1d … 273–286. Record 0062's header holds each") only as digests there;
  264 to 272 and 287 to 289 are written out. So the opening's "every question as asked … is in earlier versions" is
  unconfirmed for 224 to 237 and 273 to 286 (their records' headers hold them, by the old text). The text is left as
  the old file had it.

## Each table row and the old lines it was read from

| Row | Old lines |
|---|---|
| 224–286 | 1548–1564 (the digest bullets, folded in); 1542–1546 for 225, 229, 230, 234, 236, 237, 241, 246 |
| 287–289 | 1566–1574 |
| 290–309 | 1576–1596 (304 at 1590–1596) |
| 310–312 | 1598–1609 |
| 313–319 | 1611–1628; the owner's word at 1500–1501 |
| 320–330 | 1630–1727 (the owner's 320, 322, 325, 326 at 1632–1665; the advisor's 321–324, 327–330 at 1667–1727); 1501 |
| 331–337 | 1729–1758; 1501 |
| 338–347 | 1760–1882; the owner's words at 1496–1501 |
| 348–357 | 1884–1981; the owner's answers at 2456–2502 |
| 358–394 | 1983–2303; the third session's owner list 2516–2580; 2504–2514; 2050–2052 (369); 2493 (363); 2640–2660 |
| 395–406 | 2305–2444; the fourth session's owner list 2582–2649; the concurrence 2651–2664 |
| 407–419 | 2666–2728; the owner list 2730–2773 (419 at 2738, 415 at 2742–2743) |
| 420–428 | 2776–2841; the owner list 2843–2887 |
| 429–437 | 2889–2980 (the owner's answers to 421–428 recapped at 2891–2896) |
| 438–443 | 2982–3059 |

Opening paragraph: from 1491–1513. Homes changed by the re-plan are given as `plan.md`'s table has them, on the old
text's own rule (423 at 2817: "`plan.md`'s table is the authority").

## Questions 287 to 443 not placed, or with no answer found

**Placement:** every number from 287 to 443 is placed in a row. 290, 291, 296, 297, 300, 301, 305 and 307 appear only
in the digest at 1576–1588 (their texts are in `45d26bc` §8).

**No owner's line, and no owner's concurrence with the advisor's or planner's settlement (treated as open; listed in
the new "Still open" subsection as review outstanding, not a decision):**

- From the third session (owner-facing: item 1 at 2521, item 13 at 2576, "358 to 394, for review"): 358 (1985),
  359 (1990), 360 (1994), 361 (1996), 362 (2000), 364 (2013), 365 (2020), 366 (2025), 367 (2030), 368 (2037),
  370 (2053), 371 (2055), 372 (2063), 375 (2103), 376 (2113), 378 (2129), 387 (2195), 388 (2203), 392 (2244).
  The fourth session's item 9 (2640–2644), which the owner concurred with, names only 374 with 391, 382, 383, 384,
  377, 381, 393 and 394; the concurrence reading at 2658–2660 says the same.
- From the planning of 2026-12-01 (owner-facing: items 2, 4, 7 at 2739–2751): 414 (2701), 416 (2709), 417 (2716),
  418 (2719). That planning's §2 step 3 (`git show 3d325a7b:internal/handoff.md`) asked "Review the planner's
  defaults … 414 … 415 … 416, 417, 418 … and 419"; only 419 (2738) and 415 (2742–2743) got the owner's words.
- From Part W (owner-facing: item 7 at 3057, which has no inline answer although items 1 to 6 have one; §2 step 2 of
  the current handoff still asks for "review the nine questions the advisor settled while you were away (429 to
  437)"): 430 (2916), 431 (2927), 432 (2930), 433 (2936), 434 (2954), 435 (2957), 436 (2965), 437 (2976). 429 is
  covered through 443's "Follow recommendation" (3055).

**Treated as covered, by extension only (uncertain; said so in the new text):**

- 373 (2067), 379 and 380 (2137), 390 (2222): the owner's words name only 369 ("I'll follow your recommendation on
  the issue with 369 for the next session.", 2050–2051); 2145–2146 ("which the owner has agreed to") and the third
  session's item 6 (2551–2552: "already agreed: question 369; it now also covers 373, 379, 380, 390 and the table
  collision") extend it.
- 385 (2179), 386 (2188), 389 (2210): grouped with 374 in the third session's item 3 (2532: "374, with 385, 386, 389
  and 391"); the fourth session's item 9 and 2658 name only "374 with 391".
- 292–299: "for the owner's review" in `45d26bc` §8; here under the heading "**Answered 290–309**" (1576); absent from
  the list "the earlier defaults and rulings still awaiting review" that the owner answered on 2026-11-26 (commit
  `493a9233`, the owner's line "Follow recommendation"). No owner's line for them was found.

## Places the old text marks open, or similar, and what answers them

- 1491–1494 ("the live list is the LAST section …", 395–406): answered by 2651–2652, "I concur with each of the
  answers from last session, and have pushed and fixed the position of main."
- 1496–1497 ("Three things are for the owner": 354, 357, 348): 2469 "Follow recommendation.", 2483 "Follow
  recommendation.", 2493 "Follow recommendation. You also need to fix three dimensions …".
- 1501–1503 ("For the owner's review, none blocking: 348–357"): 2469, 2483, 2493, 2502 ("Follow recommendation.").
- 1532–1535 ("Still the owner's, and the work it blocks waits"): a rule of the standing answer, not a question.
- 1579 ("**301–309 are still the owner's to review.**"), 1611 (313–319), 1667 (321–324, 327–330), 1712 and 1722
  (329, and "leave both forms open for the owner's complete rule", an alternative not taken), 1729 (331–337): 1500–1501
  ("the earlier defaults and rulings (331–337, 321–324, 327–330, 313–319, 301–309) stand ("Follow
  recommendation")").
- 1760 (338–347) and 1799 (342): 1500 ("the owner let the advisor's rulings 338–342 and 344–347 … stand").
- 1806–1809 ("Listed with them, from audit round R (no question; for the owner's eye)": `restrict` in a cast's or a
  compound literal's type): no answer line; unnumbered; an M8 entry by its own text.
- 1811 ("**343, OPEN FOR THE OWNER**"): 1498–1499, "**343 was answered by the owner on 2026-11-26, inline: "Follow
  alternative plan since it sounds like the correct fix."**".
- 1858 (346: "which session lifts them is not decided"): no §8 line; `plan.md`'s table theme (e), "381 with 346",
  sends it to M8 (the re-plan, 2795–2798).
- 1900–1901 (348: "For the owner: which session lifts it"): 2493; then 420 (c) at 2795–2798 ("M8 unless needed").
- 1930 (354 FOR THE OWNER): 2469 "Follow recommendation."
- 1963, 1980 (357 FOR THE OWNER): 2483 "Follow recommendation."; then 408 at 2676 ("Admit, audited (Recommended)").
- 2005 (363 FOR THE OWNER): 2493; 2513–2514 ("I think a short planning session is what is needed to move forward
  correctly."); then 411 (2688) and 420 (a) (2786).
- 2049–2052 (369 for the owner): answered in place, 2050–2051.
- 2072–2073 (373, "For the owner, with 369"): by extension only (above).
- 2074, 2087, 2187, 2242 (374, 391 for the owner): 2651–2652 via item 9 (2640–2644) and 2658.
- 2099 ("Still owed at the time of writing and checked by the third audit round", 374's twins): 385, 386, 389 report
  it; 2535–2536 says round E3b judged the branch and its two later edits "stand".
- 2126 (377), 2158 (381), 2160 (382 to 384) for the owner's review: 2651–2652 via item 9.
- **2136 (378: "Not built at this snapshot: the lowering's sub-step for it is pending")**: no later line says it
  landed; record 0064 item 11 (record line 823) still says the same. A loose end.
- 2305, 2337 (397 "For the owner beside 384"), 2408 (403 (d) for the owner's eye), 2411 (404): 2651–2660.
- 2406 (403 (c): "**still open, listed:** `alloc_struct_*` … and `copy_arr_*`"): item 8 (2635–2639) → 2658–2659,
  "a lint session tightens the three older weaknesses with the regrouping weakness: row S9". Open as S9's work.
- **2371 ("(Question 375 of the last session, which this resembles, is still an unreviewed exception of that session,
  not an answer of the owner's.)")**: no later line answers it.
- 2446–2452 ("Still open from that session"; "The items below are still open."): item 1 at 2454 ("Done"); items 2 to
  5 at 2469, 2483, 2493, 2502.
- 2509–2510 ("Its questions are still open, but for the two the owner's sentence under 348 above answers"): partly
  by 2651–2660 (item 9's list). Items 1, 8, 9 and 13 of 2521–2580 have no answer line.
- **2556 (item 8: "The macOS re-approval of rebuilt binaries (§2, step 6): which of the three ways out, if any.")**:
  no answer line; unnumbered; not in any later §2 (checked `b7e748a0`, `3d325a7b`, `c84e5c12`). A loose end.
- **2557 (item 9: "Four deletions agents were refused by the permission system (§2, step 5): the owner's to
  make.")**: no answer line; unnumbered (`b7e748a0`'s §2 step 5 has a different, single refused deletion "for the
  record only"). A loose end. Its second half (the stash) is answered in brackets at 2559–2560.
- **2576 (item 13: "The advisor's rulings of this session, 358 to 394, for review")**: no answer line.
- 2640 ("The third session's questions were never answered"): 2651–2652 and 2658–2660, for the numbers item 9 names.
- 2668 (414 to 419, planner's defaults for review): 2738 (419: "Follow recommendation for 419"), 2742–2743 (415:
  "-j24 is the total."); **414, 416, 417, 418: no line.**
- 2752 (item 8, "OPEN, and it comes before the execution session"): 2771–2772, "**Answered by the owner on
  2026-12-01: re-plan first** ("Based on our previous conversation we need to replan where we are at since we are
  too many substeps deep right now")".
- 2840, 2880 (428: "§3 and §8 are still owed a full consolidation"): 2882 "Concur"; the consolidation is this
  planning's.
- 2906 (429: "Alternative, for the owner's review", the 88 pins) and 2910–2915 ("One reading for the owner to
  check", the two literals now saying M8): 443 (a) and (b), 3055 "Follow recommendation".
- 2975 (436: "question 438, for the owner"): 3012 "Follow reocmmendation".
- **3057 (item 7: questions 429 to 437)**: no answer line.
- Not marked open but unclosed in §8: 2057–2062 ("The lint's three lifted refusals for global matrices",
  unnumbered, "Provisional until the audit has read the lint's diff"); 2293–2294 (S5 item (1), "first item of the
  three-dimensions step"): no later §8 line says whether either was closed.

## The brief's "known facts" against the text

- **343:** consistent in substance. The owner's words (1498–1499) chose the alternative (1824–1825: "keep the exit 3
  listed until M4.5e2"), so the brief's "the owner: fixed in M4.5e2" paraphrases; `plan.md`'s M4.5e2 row has the row.
- **348:** "six positions" is the text's (1894–1897); the third session's item 12 (2574–2575) adds that it "found a
  seventh route" and extended the rejection to a matrix member. The row says both. "M8 unless needed since the
  re-plan" rests on 420 (c) (2795–2798) and `plan.md`'s theme (e) ("question 348's positions"); no §8 line names 348
  with M8.
- **438 to 442:** the owner's line under 438 (3012) is "Follow reocmmendation" (a typo); under 439 to 443 "Follow
  recommendation" (no period). Quoted exactly in the row.
- **287:** the old entry (1568–1571) says M4.5e2; `plan.md` (theme (d), and the M4.8 row: "moved here from M4.5e2 by
  the re-plan") and the old §3 (its lines 114 and 379: "question 287 is M4.8's") say M4.8. The row says M4.8.
- Homes the old §8 gives as M4.5e2 that `plan.md`'s table now places in M8: 253, 255, 259, 261, 265, 266 (1557–1560;
  theme (d)); 355 (1954; theme (c)); 377, 381 (2125, 2157, 2549–2550; theme (e)); 382, 383, 384 (2165–2177,
  2546–2547; theme (e)); 396 with 410 (2685; theme (e)); 419's Part M forms (2723; theme (e)); 346 (undecided at
  1858; theme (e)). 260, 229, 236, 237, 120, 343 and 354 stay M4.5e2. The verbatim "Other answers" paragraph (old
  1542–1546) still says M4.5e2 for 253, 255, 259, 261, 265, 266 and 287; left byte-identical as instructed.
- **All other known facts agree with the text:** 354 (M4.5e2: 1944, 2464–2469); 357, 408, 409 (S9: 2676–2683); 363,
  397, 402, 411 (M4.5e4: 2785–2788, with 417 at 2716 and `plan.md`'s M4.5e4 row); 412 (M4.5e3: 2789–2794); 393
  (M4.8: 2565, 2659); 394 (M4.5e1f: 2571, 2660); 421 (M4.5e4's planning: 2805–2807); 426 (S10: 2828–2831); 427 (no
  seam: 2878, 2894–2896); 430 (M4.5f1: 2925–2926); 443 (3049–3055).

## Other things found while checking

- 416 (2709–2715) asked that three texts naming "Part F" be re-pointed (the record stands); 429 (2901) says "Part F"
  names were not swept. Read-only grep: `src/vir/check.cpp` 1440 ("the rows of a `pure` function over structures are
  M4.5e1e2 part F"), 4138 ("members and globals under a binder are M4.5e1e2's, Part F") and 6139 ("is a pointer to a
  row (decision 0064 item 14: Part F)") still say so. (`encode.cpp` 1605 and 2084 name Part F for a member of an
  element under a binder, Part F's own form, not one of 416's.) No text names a session for the re-pointing; the
  407–419 row says "no session named".
- The "Still open" intro quotes each list's own soundness sentence (2518, 2732–2733, 2984–2985) instead of a claim of
  its own, and names 436's "unsound in kind".
- Dropped from the old opening as not a pointer: "the ones that steer M4.8 are re-filed in §3" (1510); kept: "Records
  0055–0058 hold what each of 194–223 decided".
