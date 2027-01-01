# Questions log (settled questions, and the open ones as they stood)

Moved verbatim from `internal/handoff.md` (`git show 2bd31a32:internal/handoff.md`) by the re-plan of 2026-12-04: handoff §8 in full, as it stood. New settled questions are appended at the end by each session; open questions for the owner live in `internal/handoff.md` §8 until answered, then move here. Earlier states of the handoff: `git show 9b785a0a:internal/handoff.md` (before the consolidation of 2026-12-02), `git show 840576e6:internal/handoff.md` (before the re-plan of 2026-12-01), `git show 2430529:internal/handoff.md` (questions 65 to 187).

## 8. Questions for the owner

**The live list is the LAST subsection of this section.** An answer is written inline under its question, as
before. Answered questions are recorded in the decision records, the session plans (`.claude/plans/`), `plan.md`
and `internal/status.md`; **the wording of every question as asked and as answered is in earlier versions of this
file:** `git show 2430529:internal/handoff.md` §8 digests questions 65–187, `git show 262edb3:internal/handoff.md`
has 188–193, `git show f57ee43:internal/handoff.md` §8 has 194–223 with the owner's words (224 and 225 only as
asked: their answers are below), `git show bdf3581:internal/handoff.md` §8 has 238–246 as asked, with the owner's
inline answers to 238–242, and `git show 9ab9a1e:internal/handoff.md` §8 has 247–263 as asked. For 224–289, the
questions as asked, and the digests that stood here, are in `git show 68384d1:internal/handoff.md` §8. Questions
264 to 443 as asked and answered are `git show 9b785a0a:internal/handoff.md` §8 (the file before the
consolidation of 2026-12-02), where 264 to 309 stand as digests: 290 to 309 as asked, with the owner's words and
the advisor's rulings, are `git show 45d26bc:internal/handoff.md` §8. Records 0055–0058 hold what each of 194–223
decided.

**Standing answers that later sessions act on:**
- **69:** the upstream EDG merge and the pin move wait for the box session (§4.1).
- **77:** sessions are sized to one context, under about 12 h unless a reason is given.
- **160:** a new test's expect line may be corrected after its first run when it fails for its designed reason at
  another line or a neighbouring category; each correction is listed in the status entry.
- **172:** after the owner's `profiles=all` dispatch, the next session promotes `macos-26` to `nightly` if its job is
  green, or records what differs.
- **176:** the owner handles CI (the nightly timeout, the `profiles=all` dispatch).
- **No test runs while a fix is queued** (owner, 2026-11-10, M4.5d2b2c): "For all of these fix now items you should
  discontinue the testing runs since we know that things are going to change." Stop any suite or timing run on a build
  a queued fix will replace; the implementer's own proof of its fix still runs; one test run after the last fix.
- **Questions go to the Fable advisor first** (owner, 2026-11-25, M4.5e1e's planning: "If you or the subagents
  have questions first consult the Fable advisor, and then if you still need an answer or guidance you may stop
  and ask me"). It replaces 2026-11-24's "stop and ask me" for every question. An agent's question goes to the
  orchestrator, who takes it to the advisor with the facts and a recommended answer; the agent goes on with what
  the question does not block. **The advisor settles** a choice inside the record's stated rules, a choice
  between fail-closed alternatives, test mechanics, message wording and a question-160 correction, a cut on the
  plan's list and a split point under the plan's rules. **Still the owner's, and the work it blocks waits:** an
  `expect:` change outside the plan's Flips and question 160 (invariant 1), any existing program's Viper, map or
  golden changing, a cut the plan protects or does not list, a soundness finding with no fail-closed fix, the
  twelve-hour cap, and what the advisor says is the owner's. (The list of what the advisor settles is the
  planner's reading of the owner's sentence, for review.) **Each answer the advisor settles is logged here**,
  numbered on, the soundness statement first, with the alternative. M4.5e1c's overnight rule (build the
  recommended, fail-closed answer and log it here) applies only when the owner gives it for that session.
- **285, as the standing rule** (question 299): a test that is slow on the box because of what it must refute
  goes to `tests/long/` with a short default-tier twin.

Other answers that steer a later session are in that session's notes (§3, §4) or its plan: 66, 79, 189, 194, 196,
212, 215, 216, 222, 225, 246, 249, 262 and 267 (M4.8), 78 (M4.6), 120, 229, 236, 237, 253, 255, 259, 260, 261,
265, 266 and 287 (M4.5e2, and M4.5f1 and M4.5f2 for 266), 290–309 (M4.5e1e1's plan and record 0063), 304 and 310–337 (M4.5e1e2's two plans and record 0064), 326 and 332 (M8 and M4.6), 226–228 and 233 (M4.5e1's plan), 232, 239, 247–252, 254,
256–258 and 263 (M4.5e1c's plan and record 0061), 238 and 242 (M4.5e1f), 252 and 264–272 (M4.5e1d's plan), 269
(M6), 230, 234 and 241 (M8). (This paragraph is as it stood: the homes it gives for 253, 255, 259, 261, 265, 266 and
287 predate the re-plan of 2026-12-01; the digest below and `plan.md`'s table have the current ones, and 229, 236,
237 and 260 are in M4.5e2's plan.)

### Digest of questions 224 to 443

One row per block of the file before this consolidation. The last column names only answers that a session still to
come acts on, with that session; a home named before the re-plan of 2026-12-01 is given as `plan.md`'s table "Where
each form deferred to M4.5e2 lives now" has it, which is the authority (question 423).

| Questions | Session | Recorded in | What still steers a later session |
|---|---|---|---|
| 224–286 | M4.5e1's planning and sessions e1a to e1d (2026-11-11 to 11-25) | the header of record 0059 (224–235), 0060 (236–246), 0061 (247–263) and 0062 (264–286), with the owner's words; section 1 of each session's plan (`m4-5e1-arrays.md`, `m4-5e1b-ranges-in-contracts.md`, `m4-5e1c-quantifiers.md`, `m4-5e1d-pure-functions.md`); M4.5e1a's to M4.5e1d's listed deviations (their status entries) stand | **238 and 242** (`reads_range`'s amount from the range's first slot, a false alarm and not unsoundness; row order D): both are built in M4.5e1f, from e1c's spike S45 (r) (§3, "M4.5e1f"). **249, 255 and 262** (nested `forall`, `!forall`, `exists`; a `forall` on the left of `\|\|`; a `forall` only as a top-level conjunct in a loop invariant or a `check`): M4.8. **253, 255, 259, 260, 261, 265 and 266** (the multi-class one-term false alarm; a multi-class guard that reads memory; the narrowings in loops and checks; `cerastes_old` in loop invariants; arithmetic over a non-first class's read; a `forall` naming a function with a contract; calls under a binder): 260 is M4.5e2's; the others are M8 unless needed since the re-plan (theme (d)); 266 also sends a `forall` inside a called `pure` body and calls in measures to M4.5f1, and mutual recursion to M4.5f2. **267 and 279** (a caller learns an application's range only from the function's `ensures`; two facts left out of `f__wf`): M4.8. **269** (a `pure` function with no body in the unit): M6. **285 and 286** (two tests over 120 s on the box moved to `tests/long/`; Silicon capped at 16 provers, record 0011 item 11): 285 is the standing rule above. By the paragraph above also: **225** (the lint reads a mode comment beside each block site) and **246** (a marked write row for a write beside an overlapping read range): M4.8; **229** (the bounds row of `*p`), **236** (`owns(p[i])`) and **237** (a range atom written in a loop invariant): M4.5e2; **230** (`int a[static N]`), **234** (array designators) and **241** (VLA parameters): M8 |
| 287–289 | after M4.5e1d (2026-11-25): the owner, inline, each "Follow recommendation" | 287 in `plan.md`'s M4.8 row and table (theme (d)) and §3's M4.8 notes; 288 and 289 in the tests they name | **287** (a `must_init` filler whose invariant applies a function over the part not yet filled: exit 3, fail closed): M4.8 since the re-plan (its entry here said M4.5e2) |
| 290–309 | M4.5e1e's planning (290, 291 and 300 in the question dialog; 292–299 the defaults M4.5e1e1's plan built on) and M4.5e1e1 (301–309, settled with the advisor under the owner's overnight instruction; the owner let them stand on 2026-11-26); 304 the owner's: "Follow the rejection like the compiler warning." | record 0063's header; `.claude/plans/m4-5e1e1-arrays-of-scalars.md` | **295 and 309** (a structure value of more than 7 array elements is not passed or returned by value; `vir::kMaxByValueArrayElements`): M4.5f3. **302** (an unused block-scope array typedef stays rejected) and **308** (a write inside a compound literal used as an object, rejected by position; over-strict): M8. **299**: the standing rule above |
| 310–312 | M4.5e1e2's planning (2026-11-25), the question dialog | `.claude/plans/m4-5e1e2-arrays-of-structures.md`; record 0064 item 16 (312, with 304) | nothing |
| 313–319 | M4.5e1e2's planning: the plan's defaults; the owner let them stand on 2026-11-26 ("Follow recommendation") | `.claude/plans/m4-5e1e2-arrays-of-structures.md`; record 0064 | **313** (an array or range whose element structure has an `owning` or marked member is rejected): M4.8, with arrays of owning pointers. **315** (a pointer to an array as a local, a member, a result or under `&`): M8. **317** (a whole-structure copy whose member is an array of structures, leaf by leaf under the by-value limit of 7): M4.5f3. **318** (a store to `v[i].x` in a loop loses the kept values of `v[k].y`: a listed false alarm): M4.8 |
| 320–330 | M4.5e1e2's first session (2026-11-25): 320, 322's second half, 325 and 326 the owner's at the continuation's planning (question dialog); 321–324 and 327–330 settled with the advisor, the owner let them stand on 2026-11-26 | record 0064 items 5, 6, 16 and 19; `.claude/plans/m4-5e1e2b-arrays-of-structures.md` | **326** (every `restrict` parameter rejected): a model of `restrict` is M8's. **320** (a pointer to an array as a local stays rejected): M8. **328** (several local arrays of structures in one function are slow): M4.8's cost items, with 66 and 189 |
| 331–337 | the continuation's planning (2026-11-25): the planner's defaults; the owner let them stand on 2026-11-26 | `.claude/plans/m4-5e1e2b-arrays-of-structures.md`; record 0064 items 5 and 19 | **332** (`restrict` rejected on a declaration without a body too): M4.6 decides what `memcpy`'s declaration needs. **333** (a structure value stored into an element, `v[i] = f();`, stays rejected): M4.8 |
| 338–347 | the continuation's first session (2026-11-26): the advisor; the owner let 338–342 and 344–347 stand ("Follow recommendation") and answered 343: "Follow alternative plan since it sounds like the correct fix." | record 0064 items 5, 7, 12, 16 and 19 | **343** (the explicit `permission` row for a structure pointer formed by indexing outside what the function's atoms cover, `&p[n]`; exit 3 today, fail closed): M4.5e2. **339** (parenthesized lone zeros such as `(0)` accepted) and **342** (a truth test of an element address written through a macro, rejected: over-strict): M8's warning sweep; with them `restrict` in the type of a cast or of a compound literal: M8, with the model of `restrict`. **346** (`fp(gt.v[1])` in C and `cerastes_old(gt.v[1].x)` rejected): M8 unless needed (theme (e)) |
| 348–357 | the continuation's second session (2026-11-26): the advisor; the owner, 2026-11-27, inline, "Follow recommendation." under 354, 357, 348 and 349–356, adding under 348: "You also need to fix three dimensions such as `int c[2][3][4]` as well as a matrix of structures e.g. `struct P m[2][2]` as they were not handled in the previous session." | record 0064 items 1 and 15; `internal/pending/m4.5e1e2c/` (357's two tests) | **348** (a structure whose array member holds structures or arrays, rejected at the six positions Part D built for scalars; the third session found a seventh route): M8 unless needed since the re-plan (theme (e)); the owner's added sentence is M4.5e4's (420 (a)). **352** (a `const` row parameter rejected as a `const` array): M4.6. **354** (`calloc` of a structure with an array member capped at 24 values): M4.5e2, by one quantified zero line. **355** (written `reads` atoms and written atoms through a loaded pointer stay rejected): M8 since the re-plan (theme (c)). **357** (the partner-sum amount the lint refuses): S9 (408) |
| 358–394 | the continuation's third session (2026-11-26/27, Part E): the advisor, for the owner's review; 363 and 369 the owner's | record 0064's header ("questions 358 to 394") and items 2, 5, 6, 7, 9, 10, 11, 12 and 17 | **363** (a matrix of structures, `struct P m[2][2]`): M4.5e4. **364** (a contract read of a cell of a matrix member of a by-value structure): M4.5f3. **377, 381, 382, 383 and 384** (an invariant reading `p[e].a[e2]` under a range; `cerastes_old(g[e].a[e2])`; an element holding a structure with an array member; a marker over a range of such elements; a guarded atom on Part E's objects): M8 unless needed since the re-plan (theme (e)). **378** (the Sequencer key for `v[0].a[1] = v[0].a[1]++`: its sub-step was never built, the form is reported `unsequenced`): M4.8 (§3). **390** (three accepted shapes whose Viper the lint refuses): S9, with 442. **393** (a by-value structure of about 4,095 cells kills the tool, exit 139): M4.8, a diagnostic above a stated number of cells. **394** (the amount a call lends on a block's liveness cell: a false alarm): M4.5e1f. Most of this block's review is outstanding (the last subsection) |
| 395–406 | the continuation's fourth session (2026-12-01): 395 and 400 the owner's in the session; 396–399 the advisor; 401–406 the advisor under the owner's overnight rule; the owner, 2026-12-01: "I concur with each of the answers from last session, and have pushed and fixed the position of main." | record 0064's header ("questions 395 to 404") and items 13 and 17 | **396** (whole structure values at three dimensions, rejected; asked again as 410): M8 unless needed (theme (e)). **397** (a guarded range atom at three dimensions, rejected and not measured): M4.5e4, with 417's measurement. **402** (three dimensions under a range over structures, in static storage and as members: not built): M4.5e4. **403 (c) and (d)** (the regrouping weakness still open at `alloc_struct_*` and `copy_arr_*`; three older weaknesses at guard and amount sites): S9 (408, 409). **405**: its witness was built in Part W; the residue is 438 to 442 (S9) |
| 407–419 | the planning of 2026-12-01 (`.claude/plans/m4-5e1e2f-arrays-of-structures.md`): 407–413 the owner's in the question dialog, each the recommended option; 414–419 the planner's defaults, of which the owner answered 415 ("-j24 is the total.") and 419 ("Follow recommendation for 419") | that plan's section 1 and "This planning's questions"; record 0064 items 13, 14 and 17; `plan.md`'s M8 entry (414) | **407** (a fourth Sonnet agent, the lint-owner): every execution session's ensemble. **408 and 409** (admit 357's partner-sum amount with refusing twins and an audit read; the lint tightening in a session of its own): S9. **410** (396 again): M8 unless needed; its long-tier test of the whole copy through a pointer was Part G1's, now M4.5e4's. **411** (a matrix of structures in every storage): M4.5e4. **412** (Part F is record 0064 item 14 as written): M4.5e3. **414** (an array compound literal of arrays rejected at every depth): M8. **415** (-j24 is the total across a session's lanes on the box): every session while the box rule holds. **416** (three texts that name Part F for forms the record gives to M4.5f1 and M4.5e2 (M8 since the re-plan, theme (d)): the record stands and the texts are to be re-pointed; Part W did not sweep "Part F", question 429): M4.5e3 (§3's note names the lines). **417** (397 measured: admitted only if the unchanged lint passes its Viper): M4.5e4. **419** (what Part M leaves rejected: M8 unless needed since the re-plan; a global array of structures as a quantifier's argument if S50 (d) passes): M4.5e3 |
| 420–428 | the re-plan of M4 (2026-12-01, `.claude/plans/m4-replan-order-and-homes.md`): 420 the owner's in the question dialog; 421–428 the planner's defaults, answered inline (421, 422, 424, 425, 426, 428: "Concur"; 423: "Follow alternative"; 427: "These both need to be handled so no cutting either.") | `plan.md`: "The order of what is left", the table "Where each form deferred to M4.5e2 lives now", "Against depth", the rows M4.5e2 to M4.5e4 and S10, M8's entry "The tail of M4.5e2"; `internal/pending/m4-replan/` | **420** (a) Parts G and M: M4.5e4; (b) Part F: M4.5e3; (c) the tail: M8 unless a port, vlibc or M4's acceptance needs a form (each planning). **421** (one more leaf type or building on `vir::LeafPath`, by a measurement): M4.5e4's planning. **422** (record 0065 written at M4.5e2's planning): overtaken by the owner's answer 444 (M4.5e2's plan carries its rule text; the first session files it). **424** (pointer arithmetic before predicates) and **425** (new names stop at three levels; the rules against depth): every later planning and session. **426** (the security evaluation, once, before M4.8 closes): S10; M4.8 takes its fixes. **427** (no seam: pointer arithmetic and heap arrays are one row, run as sessions of one plan if needed): M4.5e2, confirmed against the surveyed size by 446. **428** (a full consolidation of §3 and §8 owed): done at M4.5e2's planning, 2026-12-02 |
| 429–437 | Part W (2026-12-01/02): settled with the advisor while the owner was away; 429's two choices answered as 443 | record 0064 item 17 ("The type witness", "What it does not do") | **430** (the type witness on Viper `function` heads; the lint's reading of a `function`'s clauses against the tables): M4.5f1. The residue of **436** and **431** (rows over a bound local in the pointer form; entries on ghost formals): S9, as 438 and 441 (d) and (e). The review of 430 to 437 is outstanding (the last subsection) |
| 438–443 | after Part W (2026-12-02): the owner, inline, "Follow recommendation" under each (under 438: "Follow reocmmendation") | record 0064 item 17 ("What it does not do"); `plan.md`'s S9 row | **439** first, then **438**, **440**, **441** and **442** (a structure global's group in `program_start` restated consistently, compared with its type's table; rows over a bound local tied to a count; a dropped entry beside a row or matrix allocation of scalars at the same member key; 441's residue (a) to (e); verified shapes whose Viper the lint refuses): S9, which is planned again before it runs. **443** (the re-pointed diagnostics stand; the 88 test files' `Pins:` comments that name M4.5e2 are re-pointed by the session that touches each): every later session |

### Reviews still outstanding from before this planning (no decision is waiting)

**No decision is outstanding:** each question below was settled (by the advisor, or as the planner's default) and
what was taken is built or recorded (378's sub-step as pending, record 0064 item 11); the owner has not given the
review each was put up for. On soundness, in each list's words: "none is unsound" (the third session's), "None is
unsound" (the planning of 2026-12-01's), "Nothing found is a wrong program that verifies" (Part W's; its lint
questions say "unsound in kind" where they are, as 436 does). Verbatim below: the items as put to the owner and the
short questions in full. **One departure:** the third session's other rulings without an owner's line are given by
number only (their text: `git show 9b785a0a:internal/handoff.md` §8, lines 1983–2301).

**After the continuation's third session (2026-11-27).** The owner's words since cover 363 and 369, and, through the
fourth session's item 9 (concurred on 2026-12-01), 374 with 391, 377, 381, 382 to 384, 393 and 394; 373, 379, 380
and 390 were the lint step the owner agreed to under 369, and 385, 386 and 389 were put with 374 (item 3). **Without
an owner's line: 358 to 362, 364 to 368, 370 to 372, 375, 376, 378, 387, 388 and 392.** Item 1 of that list:

1. **392, three internal errors found after the first commit** (fail closed: exit 3, "the program was not
   checked"; never a wrong proof). All three are fixed at the branch's tip; the first commit alone has
   three and the second alone has one (§1). The first two were fixed without asking (the plan's stop rule
   settles an exit 3 within its part) and the third with the advisor, in a commit of its own with its own
   audit read. *Nothing to decide;* the handling is for review. *What would have been the alternative:*
   close on the second commit and list the third for the next session.

and its item 13:

13. **The advisor's rulings of this session, 358 to 394, for review**; those that are test mechanics only:
    358, 360, 368, 370, 371, 387, 388. Under invariant 1, for the owner's eye: four `expect:` lines of the
    staging pin `tests/memory/negative/matrix_reject_slice4_staging.c` were removed in Commit 6 when their
    rejections were lifted (the plan's Flips for staging pins), and six staging pin files were deleted in
    Commit 5 for positives (Flips A (E)).

Question 375 in full; the fourth session wrote of it: "(Question 375 of the last session, which this resembles, is
still an unreviewed exception of that session, not an answer of the owner's.)"

- **375** (the Viper lint; fail closed: without it the lint refuses the Viper of accepted programs). The
  kept-flag and kept-value rows of a loop over a local array of structures whose element has an array
  member (`v[i].a[j]`) were refused because the lint did not know the place. **Answer taken (the
  advisor):** the place may be made known, on the terms of the earlier cases (a global matrix's place, a
  matrix member's place): through a rule tied to the pinned allocation's own counts, member index, leaf
  length and field; the kept-flag, amount and guard rule functions stay textually identical (the agent
  shows the empty diff); refusing twins on real text; every kept-row line that stops being refused is
  listed; if the rows do not pass once the place is known, the agent stops. Provisional until the third
  audit round. The alternative: leave the rows refused, and then no loop over such an array passes the
  full check's lint step.

**After the planning of 2026-12-01** (the owner answered 415 and 419 there; the re-plan has since overtaken 417,
whose measurement is M4.5e4's, and 418, whose order is `plan.md`'s). Items 2, 4 and 7 of that list:

2. **414** (fail closed: rejected). An array compound literal of arrays stays rejected at every depth; M8.
   *Alternative:* M4.5e2.
4. **418** (no soundness content). Five sessions are expected, where the question dialog said "about one
   session" for Part M and "a session of its own, perhaps two" for Part F. Nothing to answer unless the
   order or the scope should change.
7. **416 and 417** need no answer unless the record should be read otherwise.

and the questions:

- **414, an array compound literal of arrays** (fail closed: rejected; the planner's default). `(int[2][3]){…}`
  has no model at two dimensions either, so the three-dimensional literal the fourth session listed as "not
  begun" is not a gap of three dimensions; it stays rejected at every depth and is an M8 entry in `plan.md`;
  the encoder's stale text ("M4.5e1e2c Part E") is re-pointed. *Alternative:* a part of M4.5e2.
- **416, three texts that name Part F for forms the record gives to other sessions** (fail closed:
  rejections kept; the planner's default). A `pure` function that reads a structure is M4.5f1's (record
  0064 items 1 and 14; `check.cpp`'s text says "part F"); a second index or a row under a binder is
  M4.5e2's (item 1; one `check.cpp` text, two self-test texts and a pin say "Part F"); a global or a member
  named inside the quantifier's function is M4.5e2's (item 14 lifts the argument position only). The record
  stands and the texts are re-pointed. *Alternative:* widen Part F (the owner declined the neighbouring
  forms in 412).
- **417, question 397 is measured in G1** (fail closed either way; the planner's default). A guarded range
  atom at three dimensions is accepted only if its Viper lints clean under the unchanged lint and its pair
  behaves; otherwise it stays rejected (M4.5e2). *Alternative:* leave it rejected unmeasured.
- **418, the number of sessions** (no soundness content). Five are expected for what is left (W and G1; G2
  and G3; M1 and M2; M3 and F1a; F1b, F2 and F3), four if the slices land low, six if high. The twelve-hour
  rule decides at each commit; nothing is cut for time.

**After Part W (2026-12-02)** (the owner answered items 1 to 6, which take in 429 through 443; 430 to 437 have no
line). Item 7 of that list:

7. **Questions 429 to 437** (above) were settled with the advisor while you were away; each says what was taken and
   its alternative. The ones that changed what was built: 433 (the lint's reading of a unit whose tables collide,
   changed twice after two audit readings), 436 (the bound local), 435 (a slow error twin withdrawn and replaced).

and the questions, each in one line (their full text: record 0064 item 17 and
`git show 9b785a0a:internal/handoff.md` §8, "Part W (2026-12-01/02)"):

- **430** (fail closed; the advisor): no type witness on Viper `function` heads, and a `pure` function's definition
  check takes none either, until M4.5f1 lifts `pure` functions over structures. *Alternative:* write it now.
- **431** (fail closed; the advisor): which roots carry a witness entry (the typed views of `malloc`, `calloc` and
  `free` and a pointer leaf of a by-value structure parameter or result keep theirs; a `__wf` method's ghost formals
  get none).
- **432** (fail closed; the advisor): an entry whose type has no `alloc_struct_` method is refused only where its
  group reads a type table; elsewhere it is checked for form, a declared root and no duplicate.
- **433** (fail closed; the advisor, three times): a witnessed group is cleared when the run of the variant holding
  its root entry's type finds no problem on any line of the group, never weaker than the lint before Part W.
  *Alternative:* a per-line rule, declined as outside Part W.
- **434** (no soundness content; the advisor): the kept Viper of earlier audit rounds has no witness, so "no real
  file newly refused" is shown over the regeneration and the self-test output only.
- **435** (fail closed; the advisor): a slow error twin (`lint_two_types_atoms_call.c`, past 120 s) was withdrawn as
  undecided and replaced by `lint_two_types_atoms_one_call.c`. *Alternative:* `tests/long/` with a short twin.
- **436** (unsound in kind: a lint admission equal to the base lint; the advisor): the bound local's count is read
  from its root entry's type; the real rows are in the pointer form, which no rule ties to a count: question 438
  (S9). *Alternative:* leave it to S9.
- **437** (an admission that clears nothing the base lint refused; the advisor): a witness entry on a formal that
  is not a structure pointer is accepted; on any other head it is refused.

### The planning of M4.5e2 (2026-12-02): the owner's answers (questions 438 to 449, 466 and 467)

The plan is `.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md`, approved by the owner on 2026-12-02.
**No item below is unsound.** Every form named is rejected today with a diagnostic, except question 343's
internal error (exit 3) and question 237's false alarm, both fail closed.

**The owner's inline answers to Part W's questions** (written into the main checkout's handoff under each
question, and committed as written in `9b785a0a` before anything else): **439, 438, 440, 441, 442 and 443, each
"Follow recommendation".** So questions 439, 438, 440, 441 and 442 (the lint's admissions and residue after
Part W, and the verified shapes whose Viper the lint refuses) are S9's, as `plan.md`'s row already had them by
default, 439 first; and 443 stands as done (the 88 test files whose `Pins:` comments name M4.5e2 are re-pointed
by the session that touches each; the two quantifier-argument diagnostics say M8).

**Answered in the planning's question dialogs** (each with the options as they were put):
- **444, who writes record 0065** (no soundness content). Question 422, which the owner had concurred with,
  said the planning writes it; the owner's message asking for the plan said to write only the plan. **The
  owner: "Plan carries it (Recommended)":** the plan's section 7 is the record's rule text with a table per
  probe and spike, and the first session's orchestrator files it before any code. *Alternative:* the planning
  drafts it.
- **445, the team** (no soundness content). The owner's message said "3 sonnet and 1 opus sub agent"; since
  question 407 a fourth Sonnet agent holds the lint. **The owner: "Keep the lint-owner (Recommended)".**
  *Alternative:* three Sonnet agents, the test-mutator holding the lint again.
- **446, the size and the order** (fail closed: every form is rejected today). The surveys size M4.5e2 at five
  to six sessions against `plan.md`'s "2 (3 to 4)", a guess; question 427's "no cutting either" was answered
  against the old figure. **The owner: "One row, consecutive (Recommended)":** pointer arithmetic first, then
  heap arrays, all under the name M4.5e2, predicates after it; `plan.md`'s figure is 5 (6 to 7).
  *Alternatives:* heap arrays later, as a flat row after M4.7; cut breadth to M8.
- **447, question 229, the bounds row of `*p`** (sound either way: a category). **The owner: "Keep
  `permission` (Recommended)":** `*(p + i)` and `p[i]` get the `out-of-bounds` row; a plain `*p` keeps its
  rows, and its message says the pointer may be one past the end (the plan's Flips P: position maps only).
  *Alternative:* a row on every `*p`.
- **448, question 343's row** (fail closed today: exit 3). **The owner: "Uniform, narrow fallback
  (Recommended)":** an explicit `permission` row at every call for each structure-pointer argument and at
  every return of a structure pointer; the narrow form (only in a function that forms a structure pointer by
  indexing or arithmetic) if the trial changes an existing test's outcome or takes one past 120 s. Its own
  commit (Flips X). *Alternatives:* narrow only; leave it listed for M4.8.
- **449, the sized and aligned forms** (fail closed: calls are rejected today). The planner recommended
  `realloc` and `free_sized` now and the aligned pair to M8, since alignment is not modelled. **The owner:
  "All four now":** `realloc`, `free_sized`, `aligned_alloc` and `free_aligned_sized` get contracts, with a
  ghost alignment fact per block in programs that use them. *Alternatives:* the recommendation; `realloc` only.
- **466, the four deferrals at the row's edge** (fail closed: each rejected with a pin). Two atoms on one
  parameter, so `owns(a[i]) && owns(a[j])` and a range split in two wait (M4.8, where record 0060 item 1 sends
  them); element atoms and ranges on a global or member base (M8; a handoff note had kept `&g[e]` in a
  contract and `owns(g[1].x)` in M4.5e2); heap arrays of structures with an array, owning or marked member
  (M4.8); an `owning(n)` count on a member or global that is not a constant (M8). **The owner: "All four as
  planned (Recommended)".** *Alternatives:* two atoms per parameter now; global and member bases now; all four
  now (about three more sessions).
- **467, question 237's fix changes existing programs' Viper** (fail closed today: a false alarm). Every
  function with a range atom on a parameter gets the range place, assigned or not; programs of that shape that
  verify today change their Viper. **The owner: "Pre-approve, narrow fallback (Recommended)":** its own commit
  (Flips D1), proved change-only, every affected test re-run, any changed outcome back to the owner; the
  narrow form (only where a loop reads or writes through the assigned parameter) if the trial changes an
  outcome or takes a test past 120 s. *Alternatives:* narrow only; leave the false alarm pinned for M4.8.

### The planner's defaults 450 to 465, with the owner's inline answers (2026-12-02)

**Answered** inline in the main checkout on 2026-12-02 and committed as written (`b9a35f5c`). How session 1 acted on them: **451** "Decide in M4.5f1": pointer arithmetic, differences and orderings in a `pure` body are rejected with the home M4.5f1 (record 0065 items 1 and 7; `plan.md`'s M4.5f1 row); **453, 454, 460 and 462** are asked again in full, with their options, in the last subsection (the owner's closing note); **458** "Keep for now, but we should address this later": C++'s `null + 0` stays reported (question 481); **455** "Keep": as built, the report of a stepped owner differs from 455's text, which said `permission`: for an owning local, a cell, a global and a local structure's member the first row to fail at the step is the owner's ending row, `leak` (the block it held is lost), and for an owning member reached through a pointer it is the value row, `permission` (record 0065 item 6, one fault one report); what `o = q + 1` (an owner given another pointer's interior value) reports was not run this session (an assignment of an `ElemAddr` of form `Add`, where `o = &q[1]` is one of form `Subscript`; to be pinned with Part H1's owner tests: §3); `owns_block(&p[i])` stays rejected; **17** and **18**: nothing changed; every other default stands as the owner answered. The text below is as it was asked.

Each says first whether the matter is fail closed or unsound. **None is unsound; none blocks the first
execution session.** They are the planner's defaults (450 to 465; the plan's section 15 has the same list);
each stands unless an answer is written inline under it. Questions the advisor settles in the execution
sessions are numbered from 468.

1. **450** (fail closed). In an annotation, pointer arithmetic draws its null and bound rows as obligations of
   the position (the contract's well-formedness method, an invariant's obligation line, a check row). **An
   ordering comparison in an annotation is a statement ("both non-null, in one object, and ordered") and draws
   no row, so `!(p < q)` there does not give `q <= p`**; a must-fail test and the Annotations page say so. In
   code the comparison keeps record 0028's rows. *Alternative:* a row for the ordering in annotations too, and
   a new specification function to say that two pointers point into one object.

Follow recommendation

2. **451** (fail closed: rejected, M8). Pointer arithmetic, differences and ordering inside a `pure`
   function's body stay rejected: one Viper function serves code and annotations, and the two meanings of 450
   differ. *Alternative:* decided in M4.5f1.

Decide in M4.5f1

3. **452** (fail closed; the owner's answer 466 confirms its deferrals). An atom on one element is the range
   of one element at that address, under the rules of a range atom.
4. **453** (fail closed; no existing Viper changes). A structure that `calloc` accepts today (at most 24
   values) keeps its per-element zero clauses; the quantified zero line is written for arrays on the heap and
   for an array member above the cap. *Alternative:* one shape for all, which changes the Viper of the
   existing `calloc` programs (your approval).

I want calloc to be able to represent more than 24 values so if the alternative is that path than take it.

5. **454** (fail closed; no existing Viper changes). A program with no array allocation of a type keeps its
   heap Viper byte for byte; the length-generic `free` rows are written only for a type that is
   array-allocated in the unit. *Alternative:* one length-generic form for every heap program, a change to
   the Viper of all of them.

This is discussed in: https://pm.inf.ethz.ch/publications/EilersSchwerhoffMueller24.pdf. We should make ourselves the most efficient, even if it requires us to go back and rework

6. **455** (fail closed). An owner never holds an interior pointer: a store of `p + 1` into an owning pointer
   and a step of one (`p++`) are `permission`; `owns_block(&p[i])` is rejected at the annotation.

Keep

7. **456** (fail closed; the owner's answer 466 confirms the member and global case). `owning(n)`'s count:
   parameters on a function; a constant on a member and a global; a constant or an unassigned parameter on a
   local. *Alternative:* a ghost count per owner (M8).

Keep as is

8. **457** (fail closed). The accepted allocation sizes are a product of the element size and a count, in
   either order, and `calloc`'s two arguments; a bare constant that is not `sizeof(T)`, a bare variable and a
   bare zero stay rejected; `malloc(n)` for a `char` buffer is M4.6's.

Concur

9. **458** (fail closed). C++'s `null + 0` is accepted as record 0028 item 2 has it if the plan's spike passes;
   otherwise both modes require a non-null pointer, a listed false alarm in C++.

Keep for now, but we should address this later

10. **459** (fail closed: a correct call of vlibc's function is reported). `realloc(p, 0)` is `precondition`
    (C23 makes it undefined), also for `vlibc_realloc`, which defines it, because the two carry one contract
    token for token. *Alternative:* an exception to the pairing rule.

Keep as is

11. **460** (fail closed; no existing Viper changes). What a walking pointer's dereference needs beyond the
    user's invariant is given without changing any existing loop's Viper. *Alternative:* a well-formedness
    conjunct for every pointer a loop assigns, in every program (your approval; M4.8).

We need to disucss this further as I'm not sure what you are asking or presenting here.

12. **461** (no soundness content). The tutorial gains sections in its arrays and heap chapters, as `plan.md`
    says; `tutorial/index.adoc`'s "gets its chapter" is corrected.

Keep

13. **462** (no soundness content). The array insertion sort is written for cerastes (VeriFast has none, so
    there is no line map); `mergesort_and_binarysearch.c`, `quicksort.c` and `array_of_struct.c` of VeriFast's
    examples are listed as candidates for M4.8's differential set, not owed.

If we are able to do sorting by the end of this milestone I would like to pull it here rather than in M4.8

14. **463** (fail closed). `aligned_alloc`'s alignment argument must be a constant power of two not below the
    type's alignment; the alignment fact exists only in programs that use the sized and aligned forms; a block
    received through a user's `owns_block` has no known alignment, so `free_sized` of it is reported (listed;
    an annotation for it is an M8 entry).

Concur

15. **464** (no soundness content). The eight message strings in `src/` that name M4.5e2 and have no row in
    `plan.md`'s table are re-pointed to M8 by the part that touches their function; the 55 test files whose
    `Pins:` comments name M4.5e2 for forms with other homes are re-pointed when touched.

Ok

16. **465** (no soundness content). Question 343's row is the first part of the second session, not of the
    first; the change to the `*p` row's message (Flips P) alters the position maps of existing programs and
    nothing else.

Ok

17. **The size, against "Against depth"** (no soundness content). M4.5e2 is five sessions expected against the
    two `plan.md` had; every status entry reports sessions used against five, and at the close of a tenth the
    next step is a question to you.

5 sessions is fine for now. The problem was we were 3 layers of subsessions deep before

18. **Reviews outstanding from earlier sessions** (no decision is waiting; each item is fail closed or has no
    soundness content, except 436, which is "unsound in kind": a lint admission equal to the lint before Part W,
    S9's). Found by the consolidation: the advisor's rulings 358 to 362, 364 to 368, 370 to 372, 375, 376, 378,
    387, 388 and 392 of the continuation's third session, the planner's defaults 414 and 416 to 418 of
    2026-12-01, and the advisor's rulings 430 to 437 of Part W have no line of yours. They are in the
    subsection "Reviews still outstanding from before this planning" above. Each stands unless you write
    otherwise. Two of them left work behind that §3 now lists: 378 (a sequencing sub-step never built: M4.8)
    and 416 (rejection texts that still name "Part F": M4.5e3).

Keep as is unless it's problematic

These questions are getting way more terse than they have been. Write out the complete question with the options rather than a one sentence statement as some of these are difficult for me to understand what you are asking.

### Settled with the advisor in M4.5e2 session 1 (questions 468 to 486, 2026-12-02/03)

Each says first whether it is fail closed or unsound; **none is unsound**. The taken answer is built (or listed where it says so) and the alternative is given; each stands unless you write otherwise under it. Records 0065, 0059, 0042, 0039 and 0028 carry what each decided; the reports are in `internal/pending/m4.5e2/s1/`.

- **468 (Part A, S51 (b))** Fail closed: until the C++ conditional value is built, C++'s `null + 0` is reported
  (`null-dereference`), a false alarm in C++. S51 (b) verified the conditional value, but its cost was measured
  under a box load of 5 to 67 from another tenant (medians 0.94 to 1.07 of C's, spread ±25%), which does not
  decide the 10% line. **Taken:** the lowering builds the non-null form first in both modes; the conditional form
  for C++ is a sub-step of its own, built only if a re-timing inside the window on interleaved C and C++ pairs
  shows no more than 10%. *Alternative:* build the conditional form now and switch if the re-timing fails.
- **469 (Part A, Flips P)** No soundness content (a message in position maps). The `*p` row's new clause ("…, or
  `p` may be one past the end of its object") goes on the `permission` rows of a place reached by dereferencing a
  pointer value with no bound row before it (`*p`, `p->m`, the last step of `p->q->m`, an unnamed object), at
  `deref`, `store`, `cell_write` and the leaf-store loop: inside A5's named functions, so inside the pre-approved
  flip. Not on `p[i]` (its `out-of-bounds` row comes first) nor on places by name. Keyed on the VIR node, not the
  message text; the clause names the dereferenced pointer as the row spells it ("the pointer" when unnamed).
  Counts over the baseline's maps: about 1,900 programs. *Alternative:* plain `*p` only (about 1,145 programs).
- **470 (Part A, the compiler cells)** Fail closed (each a rejection of a correct-but-warned program, as the
  owner's strict-reading rule has it). Rejected: `p + i`/`a + i` in a truth test or a null comparison, as `&p[i]`
  is (`array_address_null_test`; GCC `-Waddress` at `-Wall`); `return a + 1;` (`return_local_address`, both modes;
  clang in both, GCC in C); `p + 1 == p + 1` and `p < p` (`self_comparison`; after edg-backend lists every caller of
  `same_pure_expr`); `*p++ = *p`, `p = p++`, `*q++ + *q` (`unsequenced_modification`, both modes; GCC
  `-Wsequence-point` at `-Wall`); an ordering against a null constant, by the encoder in both modes (cerastes'
  front end accepts it in C++ too, P86 (e)). Accepted (no compiler warns): `i + p` with `char`/`bool`, `p - p`,
  `(a + 1) + 1`, `&a[1] + 1`, `(p + i)->x`, `p ± u`. *Alternative:* follow clang only.
- **471 (Step 0, staging pins)** Fail closed. `owns_block` of an element's value (`owns_block(a[1])`,
  `owns_block(a[1].q)`) is record 0065 item 1's M4.8 row; `owns_block` of the address of a local object (a local
  array's decay, `&s.q`) is never the start of an allocation and is rejected with no session (record item 18).
- **472 (Part B)** Fail closed: C++'s `bool += p` (P86 (a) R-a2) is rejected by the target's type
  (`unsupported_expression`, M8).
- **473 (Part A)** Fail closed either way: `m + i` of a row parameter is `&m[i]` (P86 (d), the expected branch), so
  the record's conditional M8 row for row pointers is lifted. *Alternative:* keep it rejected (the plan's cut 4).
- **(Part A, soundness, no choice)** Arithmetic and ordering on `void *` and on function pointers reach the encoder
  in C (P86 (a) R-a1: warning #1143-D only); every new case tests the pointee and rejects them, with a check.cpp
  backstop and must-reject pins; audit round A reads it first.
- **474 (Part A, folded forms and row pointers)** Fail closed either way. The gate opens in code and in an address
  constant the front end folds (`const_depth <= addr_const`): `ga + 2` and `&g + 1` are read as `&ga[2]` and
  `&g[1]` (consistency with `&ga[2]`, which is accepted in code today; the reason first given, that Flips A's C++
  `&g + 1 == &h` needs it, was wrong: C++ folds that whole comparison to an integer constant, question 478); a folded
  integer constant over addresses (`&ga[1] < &ga[2]`, `&gs.x < &gs.y`, `&ga[3] - ga`) keeps today's rejection (M8). Of a row
  parameter only `m + i` is built; `m - i`, a difference and an ordering of two row pointers are rejected by the
  encoder at their C line (M8). *Alternative:* keep every folded form rejected (`const_depth == 0`), which would
  have contradicted Flips A.
- **475 (Part B)** Fail closed: a stepped `ref_to_uninit` local, global or member under `--strict-init` is
  `uninit_ref_initialized` at the update (its assignment rule admits no step). *Alternative:* report it only when
  passed on, as for a parameter.
- **476 (Part A, wording and backstops)** No soundness content: "subtracts from `p`, which may be null"; a null
  constant operand of an ordering or a difference refused by `check.cpp` too; a `PtrDiff` result a signed
  non-enumeration integer; an annotation's refusal names record item 7 (Part C).
- **477 (Part A, the end-to-end probe)** Fail closed, each: `*(m ± i)` of a row stays rejected as `*m` is (record 0064
  item 13); C's folded `&a[3] - &a[1]` over a local array keeps today's rejection (C++ does not fold it); C++'s `&*(p +
  i)` stays rejected (as `&*p` is in C++, to be measured); for two pointers into different objects the `overflow` row
  fails beside `pointer-comparison` and the tests expect both; `void *` and function-pointer arithmetic is reachable
  only through casts. *Alternative:* build C++'s `&*e`.
- **478 (Part A, folded comparisons)** Fail closed: C++ folds `&g + 1 == &h` to an integer constant, so it keeps
  today's rejection (no rule opens `padd` inside a folded integer constant: it would reach `case` labels and array
  bounds, where the record has no rule); the plan's Flips A row for `global_address_arith_cpp.cpp` does not happen.
  The widening of 474 is narrowed to `p + i` and `p - i`: a difference and an ordering stay closed inside any folded
  constant. *Alternative:* option B, `padd` and a scalar global's `&g` opened inside a folded integer constant in a
  function body.
- **479 (Part A, row pointers; reverses 473)** Fail closed: all pointer arithmetic on a row pointer (`m + i` too) is
  rejected at its C line (M8). A frozen measurement found that no position takes `&m[1]` as a value today (a call
  argument, an initializer and a comparison are each `unsupported_type`), so `m + i` would have no consumer and no
  positive test (invariant 2). *Alternative:* keep `m + i` accepted with no position that uses it.
- **480 (Part A, audit round A)** Fail closed, each. (1) A structure copy from a pointer formed by arithmetic whose
  structure has an array member is rejected at its C line (M8): its Viper is correct but the lint refuses it, and an
  accepted shape no test may hold cannot meet invariant 2. *Alternative:* a lint rule admitting a minus offset and a
  nested `loc` base in the slot-root reader (beside the amount and kept-flag rows: the owner's). (2) EDG's
  discretionary warning #170-D (`pointer_outside_base_object`) is allowed in a verified or failing test's rows, by a
  sentence in record 0065. (3) Audit finding 1 (a call's message spells `*p + 2`) is fixed for the new forms only, so
  no existing map changes. (4) Audit finding 3 (`return &(p + 3)->x;` and the older `return &p[3].x;` reach an
  `internal` row after the right user error: exit 3) is not taken: it predates Part A and fails closed; listed for
  M4.8.
- **481 (Part A, S51 (b))** Fail closed: the re-timing in the window (medians of C++ against C: 1.127, 1.076, 0.977,
  at a box load of 24 to 45 from another tenant) puts one program over the 10% line on a measurement that is not
  clean, so the non-null form stays in both modes and C++'s `null + 0` and `null - null` are reported, a listed limit
  (M8; the owner's 458); whoever lifts it re-times on a quiet box. *Alternative:* re-time again before deciding.
- **482 (Part B, audit round B finding 4)** Fail closed (strict mode only adds rejections): a marked local stepped
  through an alias under `--strict-init` is not refused (nor was `*qq = &y;` before); listed in record 0042 item 8,
  with refusing `&q` of a marked local under strict mode as M4.8's; question 475's "refused at the update" narrowed
  to a step by name. *Alternative:* refuse `&q` of a marked local under `--strict-init` now.
- **483 (Part B, audit round B finding 3)** Fail closed in straight-line code (every consumer reports the interior
  value), open in loops until probed: a store through an `int **` alias into an owning member or global (the step and
  the older `*pp = &(*pp)[1]`) reaches no value row at the update. Record 0065 item 18 says so and carries it to
  Part H1 as a trap; a loop probe decides before Part B's commit (a missed leak, if one verifies, goes to the owner).
  *Alternative:* add value rows for alias stores into owning leaves and globals (changes existing Viper: the owner's).
- **(Part A/B, test mechanics; for your review under invariant 1)** `ptr_step_owning_loop.c` and
  `ptr_arith_add_null.c` are rewritten to fail once, not given a second row (the advisor). `ptr_step_owning_loop.c`
  was new in Commit 4. **`ptr_arith_add_null.c` was committed in Commit 2 with two rows, `lifetime @ L11` and
  `null-dereference @ L11`** (a parameter with no contract fails both); Commit 4 gives its program the contract
  `CERASTES_REQUIRES(p == NULL || cerastes_owns_range(p, 2))`, so the parameter is live and holds two elements unless
  it is null, and **removes the `lifetime` row**: the one `expect:` line of a committed test that changed this
  session. The test is the session's own, it still pins the row it was written for (`p + 1` on a pointer that may be
  null: "adds to `p`, which may be null"), and the change came with the program change that makes the row go
  (with `cerastes_live(p)` alone the pointer is non-null and the bound row would fail instead). *Alternative:* keep
  Commit 2's program and both rows.
- **483, corrected by 485 (Part B, round B finding 3 and short read B2)** No missed leak (fail closed): the loop probe
  found every interior value in an owner reported where its block would leave. The reason is not "every owner update
  passes a value row" (false: an alias store reaches none) but that each offset-less loop exemption term only carries a
  token its invariant holds, and every exit row carries `offset_of == 0` (record 0065 item 18, record 0059 item 10
  amended). Stale held ghosts add false alarms only. Pins: the cm3 and mn_null pairs (and cg3, md if under 120 s), the
  o_alias pins. A trap for Part H1. *Alternative:* value rows at alias stores into owning leaves and globals (changes
  existing Viper: the owner's).
- **484 (Part A, short read B2 finding 2)** Fail closed (each verifies correctly): the copy guard covers place steps,
  not value roots; a copy through a comma (C23) and through a pointer local is lint-refused (S9, with 442; no test may
  hold it); a copy through `?:` lints clean only because the copy's base is opaque to the lint (an S9 admission;
  pinned). *Alternative:* reject a `?:` or comma root in the guard (a src change before Commit 4).
- **486 (Part B, short read B2 finding 3)** No soundness content: six committed self-test cases' expected message
  text gains "before the start or" with the wording fix; category, line and count unchanged (checked by the inverse
  rewrite): a re-point by name, listed in status.

### Settled with the advisor in M4.5e2 session 2 (questions 487 to 505, 2026-12-03)

Each says first whether it is fail closed or unsound; **none is unsound**. The taken answer is built (or listed
where it says so) and the alternative is given; each stands unless you write otherwise under it. Questions 499 and
501 are yours and are in the last subsection. Record 0065 (items 1, 7 to 11 and 14), records 0064 and 0028 and
`plan.md` carry what each decided; the reports are in `internal/pending/m4.5e2/s2/`.

- **487 (Step 0, mechanics)** No soundness content. The session ran on the Linux workstation (the owner's move of
  2026-12-03): where the plan says "the Mac" for a local compile it is this machine, the build lock is `flock`
  (`lockf` does not exist here), and the one local run of the session's new tests was made here; macOS was not
  exercised. *Alternative:* drop the local run, whose reason (a platform the box cannot show) is gone.
- **488 (Part X, the flip's re-run against the box's window)** No soundness content. The session started at 14:35
  UTC and the window opens at 21:00. Taken: audit round X and the flip proof at once; the baseline retaken on the
  proved X snapshot; the must-fail files whose error is at a call or return carrying a structure pointer re-run
  first, under the cap (only they can change outcome if the row is exactly Silicon's own check); the verified
  bulk held for the window unless it fits earlier; a file over 120 s re-timed alone on both builds before it
  sends X to its narrow form. *Alternative:* the whole re-run at once under the cap.
- **489 (order inside the first il-analyst)** No soundness content. X1 before spike S52 (the plan's Step 0 has the
  spike first): S52 gates only Part C, and X1 heads the flip's chain. S52's rows (a), (b) and (e) first; (c) and
  (d) are item 14's (Part D). *Alternative:* the spike first, as written.
- **490 (Part C, the measure)** Fail closed. Record item 7 lists a measure among the positions; the plan gives a
  measure's lowering and test to Part D (sub-step D5). Taken: Part C opens a `requires`, an `ensures`, a loop
  invariant and a `check`; in a loop measure and a function's `decreases` the new forms stay refused with a text
  naming Part D, behind a backstop keyed on the new forms only (`p[e]` and `*p` in a measure do not change).
  *Alternative:* open the measure in Part C.
- **491 (Part C, bases of the value form in a contract)** Fail closed. `p ± i` and `&p[e]` as a value in a contract
  take a pointer parameter as their base; a global or `static` array, an array member, a row and the result are
  rejected (M8, with theme (c)'s rest). In a `check` and an invariant the bases are the code's. *Alternative:* every
  base the contract's element reads take.
- **492 (Part C, a row pointer at an offset)** Fail closed: refused by record item 1's row-pointer row before any
  annotation form is read.
- **493 (Part C, a `pure` function's own contract)** Fail closed: it stays closed to pointer arithmetic,
  differences and orderings, with the pure body (M4.5f1, your answer 451): a pure function's contract is the pre-
  and postcondition of the one Viper function. *Alternative:* accept it as any contract.
- **494 (Part C, a base below the pointer)** Fail closed: `owns_range(p - k, n)`, `owns(*(p - i))` and
  `reads(*(p - i))` are rejected (M8); item 8 names `p + k` and `&p[k]` and states `0 <= k`.
- **495 (Part C, what an offset may name)** Fail closed: the offset `k` of a range atom and the index of an element
  atom are held to the count's rule (parameters and constants; no result, `old` or call), since partners need the
  same `k`. *Alternative:* also `result` in an `ensures`.
- **496 (Part C, `live` of an element)** Fail closed: `live(p + i)`, `live(&p[i])` and `live(p[i])` are rejected
  (M8); the record has no rule for them.
- **Checkpoint 3 (the split; no soundness content).** The session closed on Part X and Part C moved whole to
  session 3: at 16:48 UTC, 2 h 13 min were used, Part X's commit was estimated about two hours away (its re-run and audit
  fixes; it came at 18:07 UTC, from where the same sum is about 12.0 h, at the line), and 4.2 h + Part C's 5 h (a third added for its hours outside the box's window) + the close-out's 3 h is
  about 12.7 h. *Alternative, the owner's:* begin Part C's item 7 half and commit it alone (it divides a part).
- **497 (Part X, audit round X issue 2)** Fail closed. Where the argument (or the result) is not provably
  well-formed AND the callee holds an atom on that parameter (or is `free`, or the `ensures` has an atom on the
  result), the line now reports two errors where it reported one: the new row, then the atom's own row. Both are
  true reports; no existing test has the shape. Taken: as built (the placement the plan gives: the row before the
  callee's rows), said in record 0065 item 11 and on the Memory page. *Alternative, for your review:* no row where
  the callee's own unguarded atom row already asserts the same formula for that parameter (it needs its own
  argument for guarded atoms and for `free`, and it narrows "Uniform").
- **498 (Part X, test mechanics)** `range_struct_past_end_live.c` (new this session) registers both rows at its
  call line, since the shape of 497 draws two by design; its `Pins:` comment is corrected.
- **500 (Part X, audit round X should-fix 5)** Fail closed (exit 3, older than Part X): `gw(&v[c ? 1 : 0])` over a
  structure with a matrix member stops with "'if' cannot be used in patterns". Its cure (pass the row's bound local
  as the call's argument) is not taken: the lint does not read the binding, which is harmless only while nothing
  but the row reads it. Listed for M4.8. *Alternative:* take the cure with a lint rule for the binding.
- **502 (Part C, a read at an offset over a non-parameter base)** Fail closed: `*(g + 1)` in a contract over a
  global or member base stays refused with the value forms (M8), although `g[1]` is accepted.
- **503 (Part X, the binding)** No soundness content: the binding (`var b__<n>: Ref`, `b__<n> := <argument>`) the
  row needs where the pointee's shape quantifies is part of Flips X; the flip is additions only (rows, their map
  entries, bindings), proved by the exact inverse rule.
- **504 (Part X, round X's small items)** Taken: the self-test's exclusion of Part X rows keyed tighter; C tests
  of the binding, of a `?:` argument and of NULL; the row stays a plain conjunction (the lint pins the quantified
  row's formula); the older exit 3s the round found are listed (M4.8, and Part D's facts).
- **505 (Part C's lint, for session 3)** Fail closed either way (it decides whether a lint rule may be written, not
  what verifies). The lint refuses every range row that starts at `offset_of(p) + k` at one test ("the range does
  not start at `offset_of(X)`"). The plan sends to you "any edit that would loosen an amount, guard, kept-flag or
  offset-zero rule of the lint". Taken: a second, separately pinned production for `offset_of(X) + K`, with the
  upper bound tied to the lower, is record 0065 item 25's planned shape ("an offset in a range atom's bounds") and
  not a loosening, on three conditions: the zero form's branch stays byte for byte as it is and `lintcmp` shows no
  existing file newly clean; the lint-owner first compares the ten sites that hard-code the zero form with the
  plan's list of offset-zero rules (the rules about a block's owner: `owner_assignment_ok`, `has_offset_zero`,
  `forperm_exemption_problem`, `carried_term_family`, any test of `offset_of(..) == 0`); those stay untouched, and
  a rule that could only be written by touching one stops and comes to you. *Alternative:* your question before
  any lint work of Part C.

### Settled with the advisor in M4.5e2 session 3 (questions 506 to 544, 2026-12-03/04)

Each says first whether it is fail closed or unsound. **One is not "no soundness content" and is yours: 529**, in
the last subsection with 506 (whether the session-length rule stands). The taken answer is built (or listed where
it says so) and the alternative is given; each stands unless you write otherwise under it. Record 0065 (items 1
and 7 to 11) carries what each decided; the reports are in `internal/pending/m4.5e2/s3/`. The advisor was the
`advisor` tool in every call.

- **506 (session length)** No soundness content. Your first message lifted the twelve-hour cap and left the length
  to the planner and the orchestrator. Taken: the decision is made only at a split point; a part that has begun
  runs to its commit; the next part starts only if the orchestrator's context has not compacted, or has compacted
  once with the state log current and re-read; never after a second compaction; no hour limit. *Alternative:* a
  fixed hour limit. Asked of you in the last subsection.
- **507** Question 501 was not the advisor's to settle; it was asked of you with 499 (your answers: "Retire with
  Part C" and "This session, as Flips X2").
- **508** Fail closed: `owns_range(k + p, n)` (the offset written first) stays rejected, M8, with a pin.
  *Alternative:* accept both spellings.
- **509** Fail closed: an atom at an offset in a `pure` function's own contract stays rejected (M4.5f1); `p - c` as
  a quantifier's or an application's pointer argument stays rejected (M8); C++'s `&*(p + 1)` as such an
  argument stays rejected (M8) while C23, whose front end folds it, accepts it. Pins per mode.
- **510** Fail closed: a global or `static` array plus a constant (`g + 1`, `&g[1]`) as a value in a `check` or a
  loop invariant is built, in the folded and in the written spelling with one verdict (the front end's original
  expression is peeled and the unchanged argument-form test applied); an integer constant the front end folds
  from two addresses stays rejected; `check(g + 1 != NULL)` stays rejected. *Alternative:* refuse both and amend
  items 7 and 10.
- **511** Fail closed: `owns(p[0])` in one clause against `owns_range(p, 1)` in the other stays rejected, with a
  text of its own ("the same range spelled differently"); `owns(p[i])` pairs with `owns(p[i])` and with
  `owns(*(p + i))`.
- **512** Fail closed: a constant negative offset is rejected at its C line in an atom's base and in a
  quantifier's or an application's argument; a symbolic `k` is guarded by the shape line's `0 <= k`, and a caller
  that passes a `k` that may be negative fails at the call's shape row.
- **513 (the offset's shape in VIR)** Unsound if a consumer of a range atom misses the offset (Silicon is no
  backstop). Taken: the offset is an operand of the range atom beside the count and the base stays the bare
  parameter; the consumers are found with the compiler (the type or name of what they read changes), each first
  fails loudly on a non-zero offset and is then built with one dropped-offset mutation that fails a named case;
  the table goes to audit round C-b. *Alternative:* a derived base expression, which every rule keyed by the
  parameter would have to see through.
- **514** No soundness content: the order of the session's first steps; the encoder half re-proved closed on the
  new baseline before any composed tree.
- **515** Fail closed: in a contract's count, offset, index and trailing quantifier argument the new value forms
  are rejected (M8, with pins); in the index of a `check` or an invariant they are rejected too (the case pair
  that would have shown the one-object obligation firing there became one pin row).
- **516 (the marker experiment)** A check on 513, outside the test budget: on a copy of the tree every range atom
  the Builder makes gets a marker offset and the whole self-test corpus is lowered without Silicon. At the first
  sub-step: 866 cases with a range atom, none lowered silently. It is rerun when the last consumer is built, and
  its result blocks audit round C-b.
- **517** Test mechanics: the second run of the two new pin files; `p + 0` as a function in an existing positive;
  two files restored on top of the cap for invariant 2; the Builder drops a constant-zero offset, so the zero
  form's text never changes.
- **518 (the lint's scope for Part C)** Fail closed (it decides which emitted text the lint refuses, not what
  verifies): rules P1 (a range's bounds at `offset_of(X) + K`), P2 (the shape group), P3 (partners) and P5 (the
  tie of a quantifier's two read classes); what the lint leaves unread is pinned by name for S9.
- **519** The audit rounds' lists: C-a reads the partner guards first and the encoder's item 7 sites; C-b items 8
  to 10; a third round if the lowering's diff for the offset alone passes 700 lines.
- **520** Mechanics: go on under another tenant's load; a timeout under load is neither a pass nor a failure.
- **521** Flips X2 (your answer to 499) runs after Part C's commit, on a baseline retaken at that commit; item
  11's "leaves at any depth" is re-surveyed first and the record amended before code.
- **522, withdrawn, and 528 (the overflow row of a pointer difference in an annotation)** 522 dropped the row
  everywhere; the auditor's revised report showed that this opens an internal error (a `pure` application's
  parameter-range row rests on the argument's own rows) and lets values outside the type through conversions and
  operators. Fail closed as taken (528): the row is dropped only where the difference is itself the operand of a
  comparison with a signed operand of its type or wider (`p <= q && q - p == k` verifies under `live`); everywhere
  else the user sees an `overflow` row (`(q - p) + 1 == k` reports it). The auditor's five-function probe passes.
  *Alternative, yours:* the model states that an object has at most `PTRDIFF_MAX` elements, which changes every
  program's Viper (the last subsection).
- **523 (the box went down at about 23:18 UTC)** Mechanics, then overtaken by your two messages: the advisor
  settled a narrow local fallback; your messages made every run of the session local.
- **524** `ptr_arith_reject_pure_arg.c` has one row, not several as question 501's text said: all four staging
  pins are deleted with Part C (the last subsection says so).
- **525** Fail closed: `check.cpp` refuses a range over rows at an offset, with a rejection case; the lowering's
  internal error stays behind it.
- **526** The self-test's hook on the production Builder (`set_test_range_offset`) is not in Part C's committed
  tree (audit round C-a, finding 9).
- **527** Fail closed: the element read `*(p ± i)` in a `requires` and an `ensures` is record 0060 item 5's read
  with the form carried; `*(p - i)` is never a negated index.
- **529 (audit round C-a, finding 2)** NOT "no soundness content": an annotation that C makes false is reported
  verified, and no code is affected. Kept as built for this session; yours, first in the last subsection.
- **530 (finding 6)** Fail closed: the value form (`result == p + i`, `&p[i]`) over a pointer to structures in a
  contract and a loop invariant is built (it was only record 0064's rule to lift); `(p + i)->x` in a contract
  stays rejected (M8: write `p[i].x`).
- **531 (finding 8)** Fail closed: a pointer difference across qualifiers in a contract is rejected with a pin
  (record 0040 item 2's guard against handing back a writable pointer to a `const` object).

- **532 (the lint's amount rule and a range at an offset)** Fail closed either way. Not the advisor's: yours, in
  the last subsection. Part C's commit waits on it.
- **533 (sites settled as guards by reading)** Fail closed (each stays an internal error on a non-zero offset).
  About two dozen readers of a range atom in the lowering were settled as "no program reaches this with an
  offset" from the code, with the excluding test named in a comment and no case that reaches them. Accepted for
  building as "guard, read not shown"; the marker rerun names the site of every case that still stops, and the
  second audit round reads each reason. *Alternative:* a hook case per site.
- **534 (the audit rounds of Part C)** Round C-b runs on a composed snapshot when the offset's consumers are
  complete, while the quantifier's base is built; a third round reads everything between C-b's snapshot and the
  joined tree; the lint's diff gets a read of its own before the commit.
- **535 and the orchestrator's answers to the lowering agent's two questions (test mechanics)** Fail closed. The
  lowering chain took the callers' leftovers before loops, and one attempt at a caller that holds a kept
  fraction (the one program that would give four needle-only mutations a Silicon verdict). What stays caught
  only by a text check, or by nothing, goes to round C-b by name as "reason read, not run".

- **536 (a quantifier's or an application's pointer argument at an offset)** Fail closed. The offset is an integer
  constant (`forall(f, p + 1, n)`, `g(&p[2], n)`); `p + k` with a variable is rejected (M8). Record item 10's
  "`c` reading no memory" could be read either way; every example and test uses a constant, and the same fact
  is stated over a second pointer parameter placed with `q == p + k`. The record's amendment followed the code
  by minutes (a deviation, in the status entry). *Alternative:* expression-valued offsets in the quantifier's
  read classes and in the tie between two classes.
- **537 (audit round C-b, W1: a negative constant offset written with an operator)** Not unsound (an
  unsatisfiable `requires`: the function verifies whatever its body does and no caller can call it, as with
  `requires(1 <= 0)`). The front end does not fold operators over constants inside an attribute's argument,
  so `owns_range(p + (0 - 1), n)` passes the encoder's test of question 512. The advisor declined to refuse
  every operator expression over constants (it would also refuse `owns(p[N - 1])`) and declined an evaluator
  in the encoder. Taken: the checker refuses it if VIR already has a constant evaluator; if not, question
  512's rule is narrowed to "a constant as the front end delivers it" and the form is a recorded limit, pinned
  by a caller failing its shape row. `(unsigned)-1` and `-1u` are refused as a negative constant offset (the
  encoder agent's fail-closed choice, kept, with a record sentence and a pin).
- **538 (what happens if question 532 is unanswered when the rest of Part C is ready)** Refusing callers of a
  `reads` range at an offset in order to commit is a cut outside the plan's list: yours, never built without
  you. The full check is not run before your answer, since either answer changes the tree.

- **539 (`1 + p` as a quantifier's or an application's pointer argument)** Not unsound: the third audit round showed
  the emitted Viper is byte for byte that of `p + 1`. Accepted, although an atom's base keeps rejecting `k + p`
  (508): refusing it would have meant new encoder code after the last audit. Recorded after the code (a
  deviation, listed). *Alternative:* refuse it for consistency.
- **540 (what the Viper lint refused of Part C's real text)** Fail closed. Two refusals came from rules the lint
  agent wrote this session (a compound offset at a call; a false alarm of the loop rule) and were fixed; one
  from an unreachable self-test case, removed; one from an older rule that reads the slot of a scalar ghost
  tie and accepted only `offset_of(p) + e` (the lowering writes a slot below the pointer as `offset_of(p) -
  e`): not a reserved rule, admitted with twins. The amount line and the two kept-fact intervals are reserved
  rules: yours, question 532.
- **541 (a constants-only offset the checker cannot compute)** Fail closed, and it changes outcomes: such an
  offset is rejected (audit round C-c's V1: a negative one made the function verify vacuously). In C++20 this
  takes away the last spelling of an enumerator as an atom's offset (`p + (int)N` verified before the rule: a
  probe); shifts and 128-bit operands are rejected in both modes; five spellings that drew an error row are
  rejections now. Record 0065 item 8 lists them. *Alternative:* extend the checker's evaluator to enumerators
  and shifts.
- **542** Mechanics: question 532 restated to you as a class question while agents ran; the question dialog when
  nothing else moves.
- **543 (a `pure` application at an offset whose callee's contract holds a quantifier)** Fail closed, and a
  narrowing of record item 10 for your review. The third audit round found an internal error there that was a
  regression; its repair was re-read and two more shapes still ended in an internal error. After two findings
  in one rule the plan's default was taken: the construct is rejected at the application's line (M8), and for
  such a callee Part C changes nothing. The workaround is a second pointer (`q == p + 1 && g(q, n)`).
  *Alternative:* accept it when every quantified clause of the callee is in the plain form a written
  quantifier at an offset must have; that is a predicate whose completeness only probes can show.
- **544 (the last re-read's finding on 543's rule, and whether to change code again in this session)** Fail closed.
  Round C-f found the rule still rejects one form the base verified (an array under a written pointer cast
  for a parameter the callee's quantifier does not touch). Taken: NO more code in this session (about
  seventeen hours, one compaction); the finding blocks Part C's commit and is the next session's first step,
  with option (2) (accept every element address for such a parameter) as the recommended default and a
  re-read of its own; option (3) (keep the rejection, M8) is yours. *Alternative:* fix it now.

### Questions for the owner (after M4.5e2 session 3, 2026-12-04)

Each says first whether it is fail closed or unsound, and gives a recommended default.

**1. Question 532: ANSWERED.** **THE OWNER ANSWERED QUESTION 532 IN THE SESSION'S LAST DIALOG (2026-12-04, between 13:41 and 13:42 UTC): "Admit (Recommended)".** It is kept here in full for the record; nothing more is asked. The next
session applies the three patch pairs and has an auditor read the lint's whole diff before Part C's commit.
**The question as it was put (fail closed either way: it decides which emitted Viper the lint refuses, not
what `cerastes verify` reports):**
The Viper lint is an allow-list over the text cerastes emits; the full check runs it over every test's Viper
and over the VIR self-test's output. Three of its OLDER rules, of the kinds the plan reserves for you ("any
edit that would loosen an amount, guard, kept-flag or offset-zero rule of the lint"), refuse text that Part C
emits for programs that verify:
- **the amount line** (the amount rule, record 0060 item 6): when code CALLS a function whose `requires` holds
  `reads_range(p + k, n)`, `reads(p[i])` or `reads(*(p + k))`, the share lent to the callee is computed from the
  range's first element, which is now at `offset_of(p) + k`; the rule knows that element only at
  `offset_of(p)`. Refused today: six C programs (the Memory page's example `element_atom.c`,
  `ptr_spec_elem_atom_get_set.c`, `ptr_spec_range_offset_var.c`, `ptr_spec_range_offset_loop.c`,
  `ptr_spec_second_pointer_value.c` and its twin) and 13 self-test cases;
- **the kept-fact intervals** (two guard-interval rules, records 0061 and 0062): a function whose own contract
  holds a `reads` range at an offset beside a `pure` application or a quantifier over that range: the fact
  kept from `requires` to `ensures` is guarded by the range's interval, which now starts at an offset. Refused
  today: 7 self-test cases; no C test has the shape;
- **the application guard** (`app_guard_quantifier_problem`, record 0062): a quantified clause read through a
  second pointer placed with `q == p + 1`, where the elements are held by `p`'s range. Refused today: the test
  of the very workaround the checker's message recommends
  (`ptr_spec_apply_quantified_callee_second_pointer.c`) and its twin.
No `owns` form at an offset produces any of these lines.
*Options.* **(a) Admit a range at an offset in those three rules (recommended).** Each production exists as a
patch pair on a copy, never applied: the old form's branch byte for byte; reachable only for the call or the
function that holds that range at that offset; a mutation class that adds an offset to ordinary lines leaves
no mutant clean, and a deliberately ungated variant admits them; with all six patch files the full check's
two lint commands give 0 refused over the final tree's tests and self-test output, the lint's own suites
pass, and the old corpus (7,832 files) is unchanged. Two things you should know before saying yes: the
application-guard patch's call-site gate is not shown by the old corpus to decide anything (no old line where
only that gate decides), and it reads the atoms of the next method call anywhere later in the body, not of
the call the row belongs to; and no auditor has read the lint's diff yet (it is the next session's first
audit, after your answer). **(b) Keep the rules.** Part C then commits without: a `reads` range or element at
an offset in a function that code calls; a `reads` range at an offset beside a `pure` application or a
quantifier in a function's own contract; a quantifier or an application through a second pointer over
another pointer's range. Each needs a rejection with a diagnostic (new code, a new audit read), the six
programs and the workaround's test leave the set, and the Memory page loses `element_atom.c`. **(c)** another
emitted shape for those lines: a lowering change and a new proof.

**1a. Round C-f's finding F1, option (3) only (fail closed; the commit also waits on this finding's fix).** The
rule taken for question 543 (a `pure` function whose contract holds a quantifier is not applied to a pointer
at an offset) is built so that it also rejects an array or an element address under a written pointer cast
for a parameter the function's quantifier does not touch (`mu(a, (const int *)b, 3)` in a `check` or an
invariant), which the tree before this milestone verified; no test has the form; a pointer variable works.
The next session fixes it by accepting such arguments (option (2), the recommended default: the rule becomes
the base's own) or by moving the refusal into the encoder (option (1)); both are fail closed and the advisor's
to choose. **Yours only if you prefer option (3): keep the rejection and list the cast form in M8.**
*Recommended:* do not take (3).

**2. Question 529 (audit round C-a, finding 2). NOT "no soundness content": an annotation that C makes false is
reported verified; no code is affected.** An ordering in an annotation is a statement, "both point into one
object and are ordered", and "one object" is one BLOCK of the memory model. Two members of one structure are
two blocks, so `check(!(&s.x < &s.y))` (through pointer variables) verifies, although C says `&s.x < &s.y` is
true. Code is not affected: an ordering in code is a checked operation and is reported. *Recommended:* keep as
built for M4, list it in M8 with the record's wording corrected (done), and decide with M4.8's differential
set whether "one object" should become "one outermost object"; the il-analyst's cost paragraph is in its
report 8. *Alternative:* build the outermost-object meaning now (a change to every ordering statement's
Viper).

Follow recommendation.

**3. Question 506: does the session-length rule stand?** No soundness content. You lifted the twelve-hour cap.
The rule taken: decide only at split points; a part begun runs to its commit; the next part starts only if
the orchestrator's context has not compacted, or once with the state log re-read; never after a second
compaction. This session ran about seventeen hours on one part; the orchestrator's context compacted once. *Recommended:* keep the rule, and add "a part that has had three audit rounds is closed at the next
clean snapshot even if its commit is blocked" (this session's situation).

Follow recommendation, you can decide what your cap needs to be based on how you operate. Be able to explain why for example this session took 17 hours.

**4. The model bound of an object's length (question 528's alternative).** Fail closed today: a pointer
difference used other than as the direct operand of a comparison must fit its type, and cerastes can show
that only where a range bounds both pointers (`return q - p;` under an ordering alone is reported as
`overflow`). *Alternative:* state in the model that no object has more than `PTRDIFF_MAX` elements; it
changes every program's Viper (a flip of its own). *Recommended:* leave it; revisit with H1 (heap arrays),
where the allocation's size gives the bound.

Follow recommendation.

**5. Narrowings of record 0065 taken with the advisor, for your review** (each fail closed; §8's session 3
subsection has them in full): 536 (a quantifier's or application's argument offset is a constant); 541 (a
constants-only offset the checker cannot compute is rejected: **in C++20 no spelling of an enumerator is an
atom's offset any more; `p + (int)N` verified before the rule**); 543 (a `pure` function whose contract holds a
quantifier cannot be applied to a pointer at an offset: rejected after two internal-error findings in one
rule); 539 (`1 + p` accepted as such an argument though an atom's `k + p` is rejected).

**6. Question 501's text was wrong.** It said `ptr_arith_reject_pure_arg.c` kept other rows; the file has one
row. By your answer ("Retire with Part C") all four staging pins are removed with Part C.

**7. Older than this session, found by its audits, each fail closed; recommended home M4.8** (`plan.md`'s M4.8
row has them): (a) a `pure` function whose quantified clause has an unindexed read, applied to a bare
argument in a `check`: an internal error (round C-c's N1); (b) a call from code of a function whose `requires`
applies a quantified-clause callee to a pointer parameter that no written quantifier of that `requires`
subscripts, with an argument that is not a variable: an internal error ("the pointer a quantified read
subscripts is not a variable"); (c) a loop invariant with two `pure` applications over one local array does
not finish in 300 s, at offset zero too (N2), and a failing `check` over a `pure` function with a quantified
clause is as slow (one of this session's own tests hit the limit under load and was cut down).

**8. Older than this session, in the lint and the pages** (recommended: S9 for the first, the next docs commit
for the second): the zero-form amount rule accepts the liveness term of ANOTHER variable (48 mutants over the
old corpus; the lint agent's reading, not verified: only a false alarm can follow); the pages render `<=` and
`->` inside a plain code span as arrows (`i ⇐ n`, `p→q`) in older text (this session's new text avoids it);
the lint's application-guard rule refuses the Viper of a `pure` function with a quantified clause applied in
a loop invariant over a LOCAL array, which verifies (no test can have the form; S9's list).

**9. The cleanup: NOT done, and no script was written** (the session closed on a blocked commit; everything it
made may still be needed by the session that finishes Part C). When Part C is committed, these can go, each by
its exact path: in the worktree `.claude/worktrees/m4.5e2-s3`: `build/m4.5e2/lint/{m5,m6,m7,m8,m9,m10}`,
`build/m4.5e2/lint/{vir-il64,vir-il68,vir-il72,probe56k,prev-lint46,cur47a,cur47b}`, the directories `regen` and
`vir` under `build/m4.5e2/audit-C-{b,c,d,e,f}` (about 1.2 GB), `build/e2s*`; the scratchpad's `root`, `hits`,
`hits2`, `pr`; the worktrees `.claude/worktrees/m4.5e2-s3-local` (the local lane: it holds the local baseline
`build/e2s3-base/`, which the next session's proofs still read) and `.claude/worktrees/m4.5e2-audit`; the refs
`refs/tmp/e2-*40` and up. **The box** (`matt@clang4.cpp.al`) was down from about 23:18 to 07:45 UTC and was
rebooted; its containers are stopped (the six `cerastes-e1e2-*` and `cerastes-fullcheck-ubuntu-26.04` are
the project's; nothing was started); its lanes hold only this session's first snapshots. Every run of this
session after 23:18 was made on this workstation, by your two messages; slow-test times in this entry are
local times under load.

**Still open from earlier sessions, written out in full in the next subsection:** 453 and 454 (before Part H1), 462. Answered there: 499 ("This session, as Flips X2": NOT built yet: it follows Part C's commit), 501 ("Retire with Part C": done in the uncommitted tree), 460 ("Follow recommendation").

### Questions for the owner (after M4.5e2 session 2, 2026-12-03; 499, 501 and 460 are answered: see above)

You asked on 2026-12-02 that questions be written out in full with their options. Each below says first whether it is fail closed or unsound and which session needs the answer. **None is unsound.** Two are new from session 2 (499 and 501, first below); 501 is needed before Part C's tests are final (session 3), and 499 is needed by no session. Four are open from session 1 and are repeated as they were asked, with the session each is needed by moved one later (453 and 454: Part H1, now session 5; 460: Part D, now session 4; 462). Three items at the end are for your review only. Write an answer inline under the question, as before; a recommended default is marked and is what a session builds if no answer is written by the time it needs one.

#### 499 — the internal error that remains when a structure passed or returned BY VALUE holds an out-of-range structure pointer (fail closed; no session waits on it)

**What this is about.** Part X (session 2) built the explicit check you asked for in question 448: when a function passes a pointer to a structure to another function, or returns one, cerastes now checks at that line that the pointer points at a structure the function holds (or is null), and reports `permission` if it may not. Before, such a program stopped with an internal error (exit 3), which is never "verified" but is not a diagnostic either.

**What the audit found.** One route still ends in the internal error: the out-of-range pointer is not the argument itself but a MEMBER of a structure that is passed or returned by value, written in place:

```c
struct holder { struct point *q; int k; };
void takes(struct holder h);
void f(struct point *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n)) …
{
  takes((struct holder){&p[n], 0});      /* internal error, exit 3, in C and C++ */
}
struct holder g(struct point *p, int n) … { return (struct holder){&p[n], 0}; }   /* the same */
```

Through a local variable (`struct holder h = {&p[n], 0}; takes(h);`) there is no internal error (the store is reported, as before). **Nothing is reported as verified in any of these**: this is fail closed. No test, port or vlibc function has the shape.

**Why the session did not just fix it.** The fix is the same row for each structure-pointer member of a by-value structure argument and result. Written uniformly, it adds rows to the Viper of every existing program that passes or returns such a structure, and your pre-approval of Flips X covered "each structure-pointer argument" and "a return of a structure pointer", not members. A change to existing programs' Viper beyond a pre-approved flip is yours to approve.

**Options.**
1. **M4.8 takes it with the other internal errors (recommended default; this is what `plan.md` says now).** The Memory page keeps one sentence for this narrower form. Cost: none now; the internal error stays until M4.8.
2. **Session 3 builds it first, as a flip of its own ("Flips X2"), with its own commit.** About an hour: one lowering sub-step, the proof that the change is additions only, a re-run of every test whose Viper changes, a short audit read. It adds to a session that already holds all of Part C.
3. Leave it listed with no home. Not recommended: M4's acceptance asks for diagnostics in source terms.

Follow option 2. I think we are defering too much to M4.8.

#### 501 — four pins from session 1 that Part C will lift are not on the plan's pre-approved list (invariant 1; no soundness content; session 3 needs the answer before Part C's tests are final)

**What this is about.** A "pin" is a test that expects a rejection, so that the rejection cannot go away unnoticed. Session 1 wrote four "staging pins" for forms that had no pin at all, each with the comment "staging pin, retired by Part C": `tests/memory/negative/reject_contract_pointer_add.c` (`p + 1` in a contract), `reject_range_at_offset.c` and `reject_range_at_element_address.c` (`owns_range(p + 1, …)`, `owns_range(&p[1], …)`), and `ptr_arith_reject_pure_arg.c` (its row for `pick(p + 1, 0)` in a `check`). Part C makes exactly these forms work, so each must then lose its `expect: rejected` row. The plan's list of pre-approved expectation changes for Part C (section 11, "Flips C") names the older pins of these forms but not these four, because they were written after the plan. Invariant 1 says no `expect:` line is edited to make a test pass without your word.

**Options.**
1. **Retire them with Part C (recommended default):** each file is deleted when its form is built (the three whose rows are all lifted), and `ptr_arith_reject_pure_arg.c` loses that one row and keeps its others, exactly as the plan's Flips C treats the older pins; each lifted form gets a positive test with a failing twin. Session 1 retired its two staging pins for Part B the same way, by name in the plan.
2. Keep them rejected: not possible together with Part C; it would mean leaving those four forms unbuilt.

Follow recommendation.

#### 453 — the shape of `calloc`'s zero facts for the programs that work today (fail closed either way; Part H1, now session 5)

**What it is about.** When a program calls `calloc`, cerastes gives the new block a fact that every value in it is
zero. Today it writes that fact as one line per value ("cell 0 is zero, cell 1 is zero, …"), and because each line
costs Silicon work, it caps it at 24 values: `calloc` of a structure holding more than 24 values (for example a
structure with a 100-element array member) is rejected today (question 354; `struct_array_heap_calloc_over_cap.c`).

**What M4.5e2 builds regardless of your answer.** Heap arrays (`calloc(n, sizeof(int))` with any `n`) and
structures above the cap get a single *quantified* zero line instead: "for every slot k from 0 to n, the value is
zero". So after M4.5e2, `calloc` can represent more than 24 values in every case you can write. Your answer
("if the alternative is that path, take it") was conditional on that, and the condition is already met by the
default.

**The actual choice** is only about the `calloc` calls that work today (one scalar, or a structure of at most 24
values):
1. **Keep their one-line-per-value form** (the planner's default). Their emitted Viper does not change; the lint
   pins two shapes (per-value and quantified).
2. **Use the quantified line for every `calloc`.** One shape everywhere (simpler code and lint), but the Viper of
   every existing `calloc` program changes: a flip of its own (its own commit, every affected test re-run, any
   changed outcome back to you). Quantified permissions are the harder case for Silicon's default algorithm (see
   454), so small structures may get slower.
3. **Decide by measurement (recommended):** spike S53 (c), which already runs before H1, also times both shapes on
   the existing `calloc` tests; take (2) if no test is more than 10% slower with it, otherwise (1). The result and
   the choice are reported to you; a flip under (2) is its own commit as above.

Follow recommendation

#### 454 — one form of `free` for every heap program, or only where a type is allocated as an array (fail closed either way; Part H1, now session 5)

**What it is about.** Today every heap block holds exactly one object, so `free(p)` checks and gives up exactly one
cell, written as plain (unquantified) permission rows. Once `malloc(n * sizeof(T))` exists, `free(p)` must check
and give up all `n` cells of the block, which needs *quantified* rows ("for every slot k below the block's
length …"), and a one-object block is just the case `n == 1`.

**The two forms.**
1. **Per type (the planner's default).** Only a type that the translation unit allocates as an array somewhere
   (a counted `malloc`/`calloc`, a `realloc`, an aligned allocation, or a counted `owns_block`) gets the quantified
   `free` rows and quantified loop places; every other heap program keeps its Viper byte for byte.
2. **Uniform.** Every heap program uses the quantified form for every type; the Viper of every existing heap
   program changes (a flip of its own: own commit, every affected test re-run, any changed outcome back to you).
   One shape: less code in the lowering and the lint.

**What the paper says** (Eilers, Schwerhoff, Müller, "Verification Algorithms for Automated Separation Logic
Verifiers", CAV 2024; read from the PDF you linked). It compares five verification algorithms implemented in
Viper. Silicon's default (symbolic execution over a partial heap, "SE-PS") "shows the best completeness and
performance" overall. Two findings bear on this choice: "the heavy use of heap-dependent functions framed by
quantified resources is problematic for partial heap algorithms" (Silicon's default was incomplete on 15 of 16
examples of that group), and for programs with "comparably few quantifiers, no quantified resources … SE-PS
performs the best in terms of both completeness and performance". Quantified permissions such as `forall k ::
acc(loc(b, k).v_int)` are exactly those "quantified resources". The paper also recommends running a *portfolio*
of algorithms (for example Silicon and Viper's other back end, Carbon) in parallel; that is a much larger change
(a second back end and its pins) and is not proposed here.

**What the paper does and does not settle.** Its negative finding is about heap-dependent *functions framed by*
quantified permissions, on an older Viper (23.07) and Z3 (4.8.7); cerastes pins Z3 4.16.0 and a newer Silicon, and
the `free` rows in question are not functions. So the paper suggests form (1) would be the faster, but it cannot
stand in for a measurement on cerastes' own Viper. Your answer asks for the most efficient encoding even at the cost
of rework.

**Options.**
1. Per type, as the default (expected to be the faster by the paper).
2. Uniform, accepting the flip.
3. **Decide by measurement (recommended):** spike S53 (a), before H1, times both forms on the existing heap tests
   and on new heap-array programs; the faster form is built (if that is (2), the flip is its own commit as above),
   and the numbers are reported to you. A portfolio of back ends is recorded as an M8/M9 entry for you to schedule,
   not built.

Follow recommendation

#### 462 — pulling the sorting ports into M4.5e2 (no soundness content)

**What it is about.** You asked to pull sorting into M4.5e2 if it can be done by the end of the milestone. The
plan has one sort in M4.5e2 (an array insertion sort written for cerastes, Part D) and lists VeriFast's
`examples/quicksort.c` and `examples/mergesort_and_binarysearch.c` as candidates for M4.8's comparison with
VeriFast.

**What those VeriFast examples prove, and what they need** (read in `~/Documents/verifast` at `0fb63506`): both
prove that the result is sorted AND that it is a permutation of the input, using ghost lists (`list<int>`), multiset
counting (`count_eq`, `mplus`) and about twenty lemmas; `quicksort.c`'s `partition` returns its range split into
three parts of one array (`a[lo..result]`, `a[result]`, `a[result + 1..hi + 1]`). In cerastes terms that needs
ghost sequences and lemmas (M4.5f3) and two or more range atoms on one parameter (M4.8, your answer to question
466). Neither is in M4.5e2.

**What M4.5e2 can do by its end (a sketch, not yet tried):** sorts that prove *sortedness* (and, for quicksort, that every element stays
within the bounds it started in, which is what the recursion needs without a permutation proof), written for
cerastes with `cerastes_forall`, ranges based at an offset (`owns_range(a + lo, n)`, Part C) and, for merge sort,
a temporary array on the heap (Part H1).

**Options.**
1. **(Recommended)** M4.5e2's close adds a sortedness-only quicksort and merge sort written for cerastes (tests,
   each with a wrong twin), beside the insertion sort; the full VeriFast ports with the permutation proof stay in
   M4.8's comparison set, after M4.5f3.
2. As planned: the insertion sort only in M4.5e2; both ports in M4.8.
3. Pull the split of one range into several (question 466's M4.8 deferral) into M4.5e2 too, so `partition`'s
   contract reads like VeriFast's; about one more session, and the permutation proof still waits for M4.5f3.

Follow recommendation

#### 460 — the fact a "walking pointer" needs in a loop, and whether existing loops change (fail closed either way; Part D, now session 4)

**What it is about.** A common C loop walks a pointer instead of an index:

```c
void zero(int *a, int n)            // requires owns_range(a, n)
{
    int *q = a;
    // invariant: a <= q && q <= a + n
    while (q < a + n) { *q = 0; q++; }
}
```

To verify `*q = 0`, Silicon must find the permission for the cell `q` points to among the loop's permissions,
which are held as "every slot k of `a`'s block from `a` to `a + n`". Spike S51 (c) (this session, files
`tests/viper-smoke/memory/s51_c_*.vpr`) measured what that takes. Silicon needs two facts about `q`: (1) `q` is a
well-formed pointer, that is `q` *is* the slot `loc(block_of(q), offset_of(q))` of its block (in the model every
pointer value is such a slot or null, but Silicon does not know that about an arbitrary `Ref` unless told), and
(2) `q` is in `a`'s block within `[a, a + n)`. The user's invariant `a <= q && q <= a + n` together with the loop
condition gives (2). Nothing in the program gives (1).

**What gives fact (1).** Two places verified the loop in S51 (c), each in about 8 seconds:
- an **automatic loop invariant** `WF(q)` (the well-formedness fact) that cerastes adds for a pointer the loop
  assigns; or
- making a pointer ordering in an annotation (`a <= q`) also *mean* "both are well-formed slots" (record 0065
  item 7 would then say so).
Without either, `*q` is reported (`permission`) although the program is correct: a false alarm, never a wrong
"verified".

**Where cerastes stands today.** Heap programs already get an automatic `WF` invariant for every pointer a loop
assigns (record 0047 item 10); programs without heap blocks get none, because until now no loop could move a
pointer inside an array (there was no `q++` or `q = q + 1`). Existing loops that assign pointers (for example
`q = p` or `q = &x`) verify today without it.

**The choice.**
1. **(Recommended)** Add the automatic `WF(q)` invariant only for a pointer that the loop assigns with the new
   forms (`q++`, `q += i`, `q = q + 1`, `q = &q[1]`, ...). No existing program's Viper changes. Two kinds of loop
   then differ in what they carry (heap loops: every assigned pointer; other loops: only stepped ones), which the
   lint and the record have to state.
2. **Add it for every pointer every loop assigns, in every program.** One rule, simpler to state and audit, but
   the Viper of every existing program with such a loop changes (a flip of its own: own commit, every affected
   test re-run, any changed outcome back to you), and each such loop carries one more invariant (a small cost per
   loop). The planner had sent this to M4.8.
3. **Put the fact in the meaning of an ordering in annotations** (`a <= q` also says both are well-formed). No
   automatic invariant at all. A loop whose invariant places `q` by an equality with an arithmetic term (`q == a +
   i`) gets the fact anyway, from the model's axiom that a slot's block and offset name it (`loc_inv`, record 0028
   item 2); a loop that places `q` only by a difference (`q - a == i`) would need the difference's meaning to say
   it too. The cost: the meaning of an ordering in annotations grows, and every annotation ordering carries it.

Fail closed either way: each option only decides which correct loops verify without help from the user, and
none can make a wrong program verify (the `WF` fact is true of every pointer the encoder forms).

**A related fact from session 2** (audit round X, probes `x24` and `x25` in `internal/pending/m4.5e2/s2/audit-X/`;
not measured against the three options): today a pointer to `int` that a loop assigns and that is then passed to
a function, or returned, in a correct program, is reported with a false `lifetime` error followed by an internal
error (exit 3). It is fail closed and older than M4.5e2. An automatic `WF` fact for loop-assigned pointers
(options 1 and 2) is the kind of fact the callee's check then needs; Part D measures whether the option taken
removes it.

Follow recommendation

#### 497 — for your review: where a line now carries two reports (fail closed; no decision is waiting)

You chose "Uniform" for question 448: the new check is written at every call that passes a structure pointer. Where the callee ALSO asks for what the pointer points to (`requires(cerastes_owns(*q))`, `cerastes_live(q)`, a range; or the callee is `free`), a pointer that may be out of range was already reported at that line by the callee's own requirement ("calls `own`, which needs to own `*q`, without owning it"). It is now reported twice at that line: first the new check ("passes `&p[n]`, which may point outside the structures this function holds"), then the callee's requirement as before. Both reports are true and the program fails either way; before there was one. No existing test has the shape (all 425 changed tests were re-run with unchanged outcomes); two new tests pin it, and the Memory page says so. Where the older report at that line had the same category, its text can change to the new check's (the audit saw this in one probe, a callee that takes a range of count 0; among the existing tests no printed message changed: all 216 must-fail tests whose Viper the flip changed were run once more and their output compared).

**Options.** (1) Keep as built (recommended; the advisor settled it so, as the placement the plan gives). (2) Write no new check where the callee's own unguarded requirement already asserts the same thing for that parameter. This narrows "Uniform", needs an argument of its own for requirements under a condition and for `free`, and changes which programs' Viper Flips X touched (a new proof and re-run). Say if you want (2); otherwise (1) stands.

Follow recommendation

#### 498 — for your review: the one `expect:` correction of session 2 (invariant 1; no decision is waiting)

`tests/memory/negative/range_struct_past_end_live.c` is new in session 2. It was registered before its first run with one row, `error permission` at its call line; the run printed two errors at that line (question 497's shape: the new check, and the callee's own `cerastes_live` requirement), and the file now registers both (`// expect: error permission @ L26` twice; the second row moved the call from line 25 to 26). The standing answer 160 lets a new test's row be corrected after its first run "when it fails for its designed reason at another line or a neighbouring category"; a second row at the same line is a count, which that wording does not name, so the advisor settled it (question 498) and it is listed here. It adds a report on a wrong program and weakens nothing. No `expect:` line of a test committed before session 2 changed.

#### 455 — for your review: what a stepped owner reports, against your "Keep" (fail closed either way; no decision is waiting)

Question 455 said that an owner never holds an interior pointer, and that a store of `p + 1` into an owning pointer and a step of one (`p++`) are reported as `permission`. You answered "Keep". **As built, the category differs for most owners.** For an owning local, a cell, a global and a local structure's member, the first row to fail at the step is the owner's *ending* row, `leak`, because the block the owner held is lost by the step. That row comes before the value row, so the program gets one report, at the step's line. For an owning member reached through a pointer (`p->q++`) there is no ending row, and the report is the value row, `permission`. Either way the wrong program is reported at the line of the step; only the category's name differs from what 455 said (record 0065 item 6). **Options:** (1) keep as built (recommended: the report names the real loss, a block nobody owns); (2) make every stepped owner report `permission` first, which needs the order of the owner rows the lowering writes at an assignment changed, and so, likely, the Viper of existing owner programs (to be measured; a flip of its own commit).

#### 485 — for your review: why an owner moved through an alias cannot hide a leak in a loop (fail closed: no missed leak was found; no decision is waiting; it matters again in Part H1, now session 5)

**What it is about.** An owning pointer (`owning` on a local, a global or a structure member) must hold the start of its block or null; cerastes checks that with a *value row* where an owner is assigned. Part B lets a program step a pointer (`q++`), so an owner can now be moved into the inside of its block. Stepped by its own name, the owner is reported at the step (`leak` or `permission`). Stepped through another pointer to it (`int **pp = &s.q; (*pp)++;`, and the older `*pp = &(*pp)[1]`), an owning member or global reaches no value row at that line (audit round B, finding 3); in straight-line code the next use of the owner reports it (a hand-back, `free`, the end of the scope or of `main`).

**The doubt.** Loops carry what an owner holds with *exemption terms* that leave out the offset (record 0059 item 10), and the records justified them by "every owner update passes a value row", which the alias route shows is false. If a loop could then carry an interior pointer out unseen, a leak could verify: unsound.

**What was found.** Short read B2 probed exactly that (177 verify runs, both modes: owners as globals and as members reached through a pointer, alias stores and steps, loops that touch memory, with and without `free`, a fresh `malloc` on every iteration with and without freeing the old block). **Every wrong program was reported.** The reason is another one: each exemption term only carries a permission token that the loop invariant already holds (it neither creates nor drops one), and every exit row carries `offset_of == 0`, so an interior pointer in an owner is caught where the block would leave. The advisor settled it (question 485): both records restate the argument, the probe's programs are pinned as tests (`tests/memory/ptr_step_*alias_loop*.c`, `ptr_step_owner_alias*.c`, `ptr_step_main_null_loop*.c`), and it is a trap for Part H1, where an owner first holds a block of n slots.

**Options.**
1. **Keep as built (recommended).** The argument holds and the pins guard it; the alias route is reported at the owner's next use rather than at the store.
2. **Add value rows at alias stores into owning members and globals now,** so the store itself is reported. This changes the Viper of existing programs that store through an alias into an owner (your approval; a flip of its own commit, every affected test re-run). It is listed in M4.8's row today.

Keep as built

## The re-plan of 2026-12-04: R1 to R3, answered by the owner on 2026-12-04 ("Follow recommendation for R1, R2 and R3")

**R1. The strict reading of the consumer rule for three narrowed parts** (fail closed either way: a form not built is
rejected at its C line). Decision 1 as approved counts tutorial examples and the owner's named examples as consumers.
Under it the re-plan KEEPS, narrowed: a walking pointer local (D2, for the tutorial's "Pointer arithmetic"),
`cerastes_old` in a loop invariant in one form (D3, for the tutorial's `inc_all`), and `malloc(n * sizeof(int))` with
`free` and loops (H1, for the tutorial's "An array on the heap" and your merge sort of question 462). No owed VeriFast
port needs any of the three (the consumer audit, `internal/notes/consumer-audit-2026-12-04.md`). *Options:*
(1, recommended, and what session 4 builds unless you answer otherwise before its Part D starts) keep them as approved: about one session (most of it H1, whose soundness obligations come with any
n-slot block); (2) the strict reading (ports, acceptance and vlibc only): all three to M8, the tutorial's sections
and the merge sort dropped, M4.5e2 ends after session 4.

**R2. BRiCk's license.** `plan.md` says BRiCk "has a compatible license". The research of 2026-12-04
(`internal/notes/references.md`) read it: most files are under the "BedRock Open-Source License" (LGPL-2.1 with an
AGPL-style network clause), two are AGPL-3.0-or-later, and its C++ semantics is mostly axioms. *Recommended:* treat it
as ideas only for M7's records, like VerCors; the plan's note now carries the assessment beside your sentence. No
soundness content.

**R3. `CLAUDE.md` loads `plan.md` into every session and every agent** (`Plan: @plan.md`). After the re-plan it is
37.8 KB (about 9,500 tokens per agent; it was 80 KB), and the Sonnet implementers never use the roadmap. *Options:*
(1, recommended) replace `@plan.md` with the plain path `plan.md`, so planners and orchestrators read it when their
protocol says and agents do not load it (one character to revert); (2) keep the import. No soundness content.

All three: Follow recommendation (owner, 2026-12-04). R1: option (1), D2, D3 and H1 kept narrowed. R2: BRiCk is
ideas only. R3: `CLAUDE.md` names `plan.md` without the `@` import; planners and orchestrators read it.

## M4.5e2 session 4 (2026-12-04): questions settled in the session (with the advisor, or by the orchestrator where the plan allows), for the owner's review

None reached the owner; none was unsound. Each is fail closed unless said.

- **Q-s4-1. Audit A1L's issue 2: the application guard's call-site gate takes the next method call anywhere later in
  the body** (question 532's third patch pair). An R backstop gap (a guarded `pf_` application in a body row whose guard
  is made stronger can pass vacuously), never an assumed fact; Silicon checks the callee's `requires` at the call.
  Admitted with Part C; recorded in record 0065 item 25. (Advisor.)
- **Q-s4-2. Audit A1L's issue 3: the scalar tie `hvq_p_st(offset_of(p) - e) == hv_k_st` of an `f__wf` method.** A G
  admission of an old class (the lint never read `+ e` against the C read either); from session 3's own Part C lint,
  not one of question 532's pairs; correctness rests on the encoder and `ptr_spec_wf_ties_wrong.c`. Recorded in record
  0065 item 25. (Advisor.)
- **Q-s4-3. D3's three pins** `old_loop_invariant_reject_{cell,elem,scalar}.c` keep their two diagnostics and `expect:`
  lines; only their `Pins:` comments name M8 (the plan's "a message naming M8" would have meant new categories). (Advisor.)
- **Q-s4-4. D3's order of work:** the lowering (the `old(...)` wrap) and the VIR check land together, before the
  encoder's gate; only the macro spelling `cerastes_old` is built. (Advisor.)
- **Q-s4-5. D3's framing obligation line:** built; audit A4 then found the first build's reuse of the loop's framing
  wrong (fail closed) and record 0065 item 14 was amended to entry places only. (Advisor; A4.)
- **Q-s4-6. D2: no code** (the probe: the counter form verifies with no new rule); item 13's automatic `WF(q)` conjunct
  is not built. (Plan's branch; advisor.)
- **Q-s4-7. Audit A1's note 3 (a test of the cast form's workaround) and the matrix row in a loop invariant:** not in
  Commit 1 (the lint's application guard refuses such Viper); left for after the freeze (handoff). (Advisor.)
- **Q-s4-8. Record 0067 item 10's "row shape":** the whole folded row (fail closed), with generated names folded; then
  the newness key was found unusable as a commit gate (item 16) and replaced by "each added row exercised". (Orchestrator;
  advisor.)
- **Q-s4-9. Spike S55's branch:** ADOPT, resting on the tool's JVM flags (checked on 24 mutants); the survivor sentence
  of item 2 corrected to its gloss; `lint_scope_exits` stays G. (Advisor.)
- **Q-s4-10. The freeze's rulings:** `struct_wf_prior_problem` G; existing tests pinned by their (warnings, refusals)
  split; `loop_prior_verdict` G (so the quicksort's first spelling stays refused); findings at call lines stay refusals;
  after audit A5: the G rule against inhale-exhale assertions, `exhale` never a warning position, G helpers' texts
  unmarked through R callers, A3's U4 functions G (record 0067 item 15). (Orchestrator, from the audits.)
- **Q-s4-11. Commit order:** 1, 4, 3, 2, 5, with Commit 3 the mutation tool alone and the freeze last as its own commit,
  because no pending part's Viper needed the freeze (advisor). A listed deviation.
- **Q-s4-12. The entry row's text** for the listed false alarms: "... which no range of the function's `requires`
  owns" (re-read A4r's note 2). (Orchestrator.)
- **Q-s4-13. The lint's gates found by the freeze's re-reads** (A5, A5r, A5r2, A5r3): six routes to an unchecked
  assumption that the committed lint did not read (an inhale-exhale `[A, B]`, a string or annotation, a block comment, a
  lone carriage return, a number glued to a keyword, a `define` macro) are refused, in four commits on HEAD's lint,
  independent of the freeze (record 0067 item 15 (a), (h), (i), (j)); the encoder writes none. (Orchestrator, from the
  audits.)
- **Q-s4-14. The freeze is parked, not landed** (advisor; record 0067 item 14): its re-reads were never clean, and in
  three of four the unfrozen lint still refused the repro through a row rule; kept as `refs/tmp/e2-s4-frz4`.
- **Q-s4-15. The last round of gates ((i), (j)) was committed without a further re-read** (advisor): both rules only
  add refusals (fail closed).

## M4.5e2 session 5 (2026-12-05): questions settled in the session (with the advisor, or by the orchestrator where the plan allows), for the owner's review

None reached the owner; none was unsound. Each is fail closed unless said. The owner's answers to session 4's Q1 to Q4
(the handoff's §8, 2026-12-04: Q1, Q2 and Q4 "Follow default", Q3 "ADOPT") stood throughout.

- **Q-s5-1. Question 454, the form of `free`'s rows** (the owner: decide by measurement). Spike S53 under a rule written
  before any number (the uniform form only if at least 15 % faster in total and no program 1.25 times slower): per
  type, 212.9 CPU-s against 237.1 to 255.6; the uniform loop place gave three false alarms. Per type built. (Advisor.)
- **Q-s5-2. The VIR shape of the counted view.** The two design notes differed (a new `Function` field, or a counted
  `OwnsBlock` atom whose `Expr::b` is the count); the counted atom with an explicit `requires 0 <= n` was taken, so the
  checker validates it and the lowering reads atoms. (Orchestrator; advisor: a table of every reader of the atom first.)
- **Q-s5-3. The element types of H1:** the eight standard integer types (not characters, `bool`, enumerations,
  floating types, wide characters (M8's text), pointers, structures). (Advisor.)
- **Q-s5-4. A count that is a product** (`n * m * sizeof(int)`): refused (record 0065 item 16, "a count of more than one
  factor"); `vlibc_malloc` of a count refused (M8); a `volatile` count is refused where it is declared. (Orchestrator.)
- **Q-s5-5. Owners never hold an array; a borrow of the block needs no new rule.** `owning(n)` is M8, so an n-slot block
  stored in an owner is reported; lending the elements to a callee that takes a range is record 0060's rows. (Advisor.)
- **Q-s5-6. `flag_follows` off for an array-allocated pointee** (trap T7): it can only drop a conjunct. (Orchestrator.)
- **Q-s5-7. The texts of the new `permission` rows** (a return under a one-object contract; an owner receiving an
  array names M8, not `owning(n)`). (Orchestrator.)
- **Q-s5-8. The merge sort's form:** recursive helpers that borrow the temporary (every loop form over 120 s), the
  temporary zero-filled first (record 0042's `ref_to_uninit` read rule refuses a contract that reads through a marked
  range); the positive in `tests/long/` (78 s alone), its three twins in the regular tier (session 4's precedent).
  (Orchestrator; question 285.)
- **Q-s5-9. Audit H1: commit H1 as audited, then the fixes with a 30-minute re-read; issue 2 pinned, not fixed** (a
  second place kind for pointers without a token is new semantics; M8). (Advisor.) The owner is asked in the handoff
  (§8, default: pinned).
- **Q-s5-10. A loop's entry owner rows are reported at the statement's first line** (in C++ the first attribute): one
  new test laid out on one line instead of moving the rows (which could move existing tests' lines). (Orchestrator.)

**Session 4's questions, answered by the owner on 2026-12-04 (inline in the handoff, commit `13720dfe`):** Q1 (the lint
freeze: `requires` rows of a method with a body) "Follow default": every `requires` finding stays a refusal; Q2 (record
0067's premise, measured) "Follow default": keep the freeze and the mutation check as built, S9 unplanned; Q4 (how the
row freeze lands) "Follow default": a token-level check on Silicon's own parser before the freeze lands, planned by the
next planning session; session 5 kept the lint a gate with a lint-owner lane; Q3 (spike S55's JVM flags) "ADOPT".

## The planning of M4.5f1 (2026-12-05): the owner's answers to session 5's two questions, and questions 545 to 548

**Session 5's questions, answered by the owner on 2026-12-05 (inline in the handoff, commit `7024e016`).** Both were
fail closed (none could make a wrong program verify). As asked:

- **Q1. A false alarm pinned in H1: a pointer into a heap structure's `int` member, in a unit that allocates `int`
  arrays.** (Audit round H1, issue 2; record 0065's "As built (session 5, the audit's fix batch)".) In a translation
  unit that allocates an array of `int` anywhere, a loop over a pointer to an `int` that is not the start of an
  allocation the function holds (`int *r = &s->count;` with `s` a structure on the heap) loses the object `r` points
  to unless the loop also names `s`, so a correct program is reported (`permission`). The same function verifies in a
  unit without an `int` array. Pinned by `tests/memory/negative/heap_array_loop_struct_member_ptr_unit.c`; the
  workaround is on the memory page. *Options:* (1, default) keep it pinned with M8 as its home; (2) fix it in a short
  session before M4.8 (a second place for such pointers, today's one-cell place under the negated token guard: new
  semantics, a full audit round). **The owner: "Fix this before M4.8."** It is the row **S11** of `plan.md`.
- **Q2. Silicon's time on the merge sort's twins moved by a factor of five on whitespace alone** (the leak twin: 81 s
  to 431 s in C23 on the same program with one blank line moved; `tests/memory/negative/merge_sort_array_{wrong,flip,leak}.c`
  take 70 to 86 s alone in C23 and stayed in the regular tier, as session 4's insertion-sort twin does; all three
  passed in both modes in session 5's full check). *Options:* (1, default) keep them in the regular tier; a full check
  that times them out moves them to `tests/long/` under the timeout rule; (2) move all three to `tests/long/` now
  (they then run only nightly and with `CERASTES_LONG=1`). **The owner: "Move them to long tests."** It is flip F3 of
  M4.5f1's plan (session 1, Commit 0); no twin stays in the default tier, since their positive is itself a long test
  (record 0057 item 4).

**Asked at the planning of M4.5f1 (the question dialog, 2026-12-05).** None is a soundness matter: every option of
every question was fail closed. The plan is `.claude/plans/m4-5f1-predicates.md`.

- **545. How a contract names the value stored inside a predicate** (VeriFast's `cell(c, ?v)`; the binder has no
  C++-grammar form, since a name cannot be declared inside an attribute, so it was not offered). *Options:* (1,
  recommended) a getter: the predicate takes only the pointer, a `pure` function over the predicate reads the value
  under a new `cerastes_unfolding(P, e)`, and an `ensures` names the entry value with a new `cerastes_old_value(e)`
  (today's `cerastes_old` takes a place and cannot take a call); (2) the direct form: the contract itself writes
  `cerastes_unfolding(cell(c), c->x)`, with today's `cerastes_old` over it; (3) both, the getter as the documented
  idiom (about two more hours). **The owner: "Both forms."** *As planned and approved with the plan:* one
  `cerastes_unfolding` that also takes values (the macro shape U2 of probe P87, which M4.5f2's list getters need) is
  a comma expression, and a C comma is not a place, so the direct form's entry value is
  `cerastes_old_value(cerastes_unfolding(P, e))`, not the previewed `cerastes_old(cerastes_unfolding(P, e))`; the
  shape U1 would keep the previewed spelling but take places only.
- **546. Where the lint's token-level check runs** (session 4's Q4: a check on Silicon's own parser before record
  0067's row freeze lands; the lint is still a full allow-list gate, so every new Viper shape of predicates is
  refused until a rule admits it). *Options:* (1, recommended) a lane of M4.5f1's session 1 (the lint-owner is idle
  until the predicate code emits Viper); the check is its own commit and the freeze lands only if one audit re-read
  is clean, else it stays parked and the lint-owner writes row rules for predicates; (2) its own short session S9
  first; (3) after M4.5f1, which then keeps the full gate and a lint-owner lane (3 sessions, likely 4). **The owner:
  option 1.** The sizing was stated in the question: M4.5f1 is 2 sessions, likely 3, against the row's 1 (2),
  calibrated on M4.5e1d (+3,224 lines in the encoder, checker and lowering, +1,009 in the lint, 236 test files).
- **547. Which optional parts go into M4.5f1** (each rejected at its C line today; `cell.c` needs none). *Options
  (several could be chosen):* none (recommended); predicate bodies over borrowed memory (`owns(*p)`, `owns(p->m)`,
  ranges: a liveness amount as a hidden parameter of every instance, about one more session); predicates in loops
  now (M4.5f2's `popn.c` needs them; half a session); record 0062's leftovers "for M4.5f1" with question 451's
  pointer arithmetic in a `pure` body (one more session). **The owner: "None of them."** So **question 451 is
  settled: pointer arithmetic, a difference or an ordering in a `pure` function's body or its own contract stays
  rejected, home M8** (no port needs it; `internal/notes/m4.6.md` has a line for M4.6's planning). The homes of
  everything left out are in the plan's §1 and in `internal/notes/m4.5f.md` and `m8.md`.
- **548. Value clauses in a predicate** (asked after an independent cold read of the plan's draft: I had told the
  owner in 547 that bodies hold `owns_block(p)` atoms and value clauses over the parameters; no port, acceptance
  item, later session or tutorial needs a value clause, and they forced a new error category `fold`, a definition
  check for every predicate and several parameters per predicate). *Options:* (1, recommended) cut them: a read
  predicate has exactly one pointer parameter and its body is exactly `cerastes_owns_block(p)`; a predicate over
  values (`in_range`) is rejected naming M4.5f2, which decides value clauses together with conditions; (2) keep them
  (about three more hours in session 1). **The owner: "Cut them."**

**Narrowings found by the cold read and approved by the owner with the plan** (each fail closed; the first two close
a way a wrong program could verify vacuously, since the liveness cell kept beside an instance would be held twice):
an instance stands only in the contract of a function that has a body in the unit; in a contract that holds an
instance every atom is an instance; a getter is not applied in a `check`; a call of a function whose contract holds
an instance is a statement of its own. Their homes: M4.5f2, and M8 for the bodiless contract (M6's manifest).

**Settled by the planner with the advisor** (for the owner's review): the liveness cell of a block stays beside the
instance, not inside the predicate (record 0069 item 5 in the plan: 0028 item 3a checks liveness before every use of
a pointer value, so a folded cell could not even be passed on); getters get a name family of their own (`pg_`), so
that the one accepted Silicon warning of 0062 item 11, whose argument excludes `unfolding`, is not accepted for them
until an audit traces it; fact (ii) of 0062 item 8 is not written for a getter; the three merge-sort twins move
with no default-tier twin (record 0057 item 4).

## M4.5f1 session 1 (2026-12-05): settled without the owner, for review

No question went to the owner; none was a soundness matter that the plan's rules did not settle. **With the advisor:**
- **Before record 0069 was filed** (after P87 and S56): (1) item 1 gained a precedence paragraph, so that no pin of
  today changes its tag or line (a predicate named where no instance may stand keeps today's refusal there; the
  declaration refusals stand first); (2) item 4's call rows stand after the arguments' own obligations and before
  0028 item 3a's liveness use rows, the order a block callee's rows have today (S56's fixture order; a use after
  `cell_dispose` reports `permission` at the instance row); (3) the record does not adopt "Silicon ends a path at the
  first failed row" (record 0062 measured two errors on one path).
- **Before Commit 1** (after audits A12 and A12r found blocking routes on hand-written Viper through the new lint
  rules, which the encoder never writes): fix the class, not the spellings (every captured name looked up in the
  method head, canonical integers, no binder on a line naming `P_`), globally where the corpus allows (the token
  check's rules (d) and (g)); a round-3 stop rule (a route blocks only through `P_` lines that old shapes do not
  share; anything else to the lint's backlog, `internal/notes/s9.md`; a survivor would have gone to the owner as
  neither a wrong C program nor a fail-closed finding); the freeze parked at once (it could not be audited before the
  full check), its work kept as `refs/tmp/f1-s1-freeze`. Round 3 (A12r2) was clean under that rule.
**By the orchestrator under the plan's rules** (each fail closed or audited; deviations D1 to D8 of the status entry):
homes for forms the plan's §1 does not place (D1 to D3: M8, or M4.5f2 where §1's neighbours point); the merge sort's
twins' timeout 900 s (2 x the leak twin's 431 s); item 4's contract refusals tagged `unsupported_annotation` at the
instance (0047 item 4's tag); four written forms of an instance-holding call beyond item 4's letter refused, home M8
(D7: a comma operand, a `void` `?:` arm, a `for` step, an explicit `(void)` cast); the `for` loop's first clause
admitted (D8: audited sound, a test pair); the predicate's head without a `cerastes:struct-types` witness (no rule
reads one); `scripts/ci-linux.sh` left without the `javac` asserts `ci.sh` gained (a missing JDK fails at bootstrap).

## M4.5f1 session 2 (2026-12-05/06): settled without the owner, for review

No question went to the owner during the session; one is left open for the owner at the close (549, C1's listed
limit: neither unsound nor fail closed, so not the orchestrator's to pin; the handoff's §8). The owner's one instruction (after the workstation's OOM kill at 23:20Z): at most 12 concurrent verifier runs
across all agents, no bare `&` loops, no audit probe batch beside a `run_tests.py` or `viper_mutate.py` run.
**With the advisor** (two calls; the first before the briefings): take the baseline before any edit; write C1's rule into record
0069 before code; prove the header step alone (F1's reach found by search: no golden changed); keep both readers of the
accepted Silicon warning `pf_`-only, the trace being audit B's deliverable; a table of every `pf_`-keyed site from each
agent; five more twins (a default-valued wrong claim, an instance only in the other list, a leaf of another object,
`cerastes_old_value` over `bool` and enumeration getters, a direct-form error at the contract line); the lint's `pg_`
rules audited on their own, in parallel with audit B; `cell.c` drafted beside Part B; a time tripwire.
**By the orchestrator under the plan's and the orchestrator's rules** (each fail closed or audited; deviations D1 to
D10 of the status entry):
- The guard `G` sees only the instances written before the application (Viper's inhale order); an application before
  its instance is a pinned `permission` false alarm. A getter's Viper function has no `ensures` range line (0062 item
  6; S56's fixture had one).
- The call's and the return's framing rows of an application stay, though redundant by construction (record 0069 item
  8 writes them; the instance rows or the `__wf` row fail first): `viper_mutate`'s survivors explained under 0067
  item 16; their being unconditional is a listed false alarm (audit B's N2, pinned).
- New homes (fail closed, pinned): a getter's `ensures` and a getter value that applies any function (M4.5f2); a
  direct form over the result, or whose value names a call, a variable or another parameter (M8).
- The readers of 0062 item 11's warning stay `pf_`-only although audit B's trace extends the argument to M4.5f1's
  getters: no consumer here; M4.5f2 widens them after tracing the recursive-unfolding arm.
- C1 (the `typeof` copy) took four audit reads (audit B, re-reads Br, Br2, Br3, each finding a narrower silent
  acceptance of a `typeof` written outside a contract, never a wrong verdict) and a fifth, unaudited change, a pure
  narrowing (checked by the orchestrator against the diff: it only adds a stopping condition), proved by the probes and
  the must-verify files; the one route left (a hand-written expansion inside one contract with `-D` macros) is question
  549, for the owner.
- Audit BL's routes shared with the `pf_` shape (a trusted `f__wf` row prior, an unchecked result tag, undemanded
  definition-check rows, an enumeration range not looked up) went to the lint's open list (`internal/notes/s9.md`)
  under session 1's stop rule; its one gap new to this session (the widened predicate-body rule admitting unknown
  leaf types) was narrowed without a re-read (a narrowing; its twin and both lint commands prove it).
- After the 5.5-hour outage the session's ~10-hour clock was counted in working time (the context was not compacted).
- The freeze was not tried again (not on the row's critical path; no time was spare after the outage).
- **The second advisor call** (before the close): question 549 goes to the owner (neither unsound nor fail closed);
  re-run the auditor's own `-D` values (b15 refused; b16 verifies with `X` another call than `Y`: the record says so);
  the last C1 change and the lint's change after audit BL checked to be narrowings; the M8 homes into
  `internal/notes/m8.md`; the counts made exact; C1's EDG facts added to `internal/il-inventory.md`.

## The planning of M4.5f2 (2026-12-06): the owner's answer to question 549, and questions 550 to 554

**549, answered by the owner on 2026-12-06 (inline in the handoff: "Follow recommendation").** As asked (M4.5f1
session 2's close; neither unsound nor fail closed, no wrong verdict): a hand-written `*(__typeof__(X)
*)cerastes_old_value_((Y))` inside one contract, with `X` and `Y` given as `-D` macros, is not reported by
`spec_call_in_code` even when `X` names another call than `Y`, because every token of a `-D` macro has one source
position (record 0069 item 11). *Options:* (1, recommended) keep it as a listed limit, home M8; (2) close it now
(compare the two copies structurally, or refuse a hand-written `cerastes_old_value_` in a contract); (3) give the
harness a `-D` option first, so that the limit gets a pinned test. **The owner: option 1.** It is in
`internal/notes/m8.md` ("Added by M4.5f1 session 2").

**Asked at the planning of M4.5f2 (the question dialog, 2026-12-06).** None is a soundness matter: every option of
every question was fail closed. The plan is `.claude/plans/m4-5f2-recursive-predicates.md`.

- **550. Where the bound of a list's length lives.** VeriFast's `stack.c`, `sum.c` and `popn.c` state the length as
  a ghost parameter `count`, a mathematical integer. In cerastes the length is a recursive getter, `int
  nodes_count(n)` = `n == NULL ? 0 : 1 + nodes_count(n->next)`, and cerastes checks that `1 +` for overflow (record
  0022); nothing bounds how long a list is, so the getter is refused as written. (Question 548 cut value clauses
  from M4.5f1 because nothing needed one.) *Options:* (1, recommended) the bound in the predicate, as a value
  clause: `nodes(n)` is `n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX)`;
  a `fold` checks the clause under a new error category `fold`; `stack_push` requires `stack_count(s) < INT_MAX`;
  value clauses are built in their narrowest form only (a comparison of constants and getter applications over the
  nested instance); (2) a saturating getter (`… nodes_count(n->next) < INT_MAX ? 1 + nodes_count(n->next) :
  INT_MAX`): no value clause and no new category, but `stack_pop` and `stack_popn` then also need `stack_count(s) <
  INT_MAX`, and the tutorial teaches a length that is not the length of a huge list. **The owner: "Bound in the
  predicate".**
- **551. How the measure of a recursive getter is written.** A recursive getter must terminate, or its definition is
  unsound; Silicon checks it against Viper's order on predicate instances (the nested instance is smaller), which
  the pinned Silicon does for our shapes with no new Viper syntax (`internal/pending/m4.5f2/planning/silicon.md`).
  *Options:* (1, recommended) written: `CERASTES_DECREASES(nodes(n))` on the getter, uniform with record 0013, a
  missing one `missing_decreases`; (2) implied: a getter that applies itself to the nested instance needs none.
  **The owner (in the owner's own words, after declining the dialog): "I want it to be allowed to be both explicit or
  implied".** As planned: a getter that applies itself carries `CERASTES_DECREASES(P(p))`, exactly the instance its
  body unfolds, or no measure; either way the Viper function has `decreases P_…(p)` and `missing_decreases` never
  fires for a getter (record 0070 item 8).
- **552. Recursive `owning` fields**, named in `plan.md`'s row for M4.5f2 (`struct node { CERASTES_OWNING struct node
  *next; int value; };`, which record 0055 item 2 rejects with this row as its home); none of the three ports, M4's
  acceptance item (a linked list "with a recursive predicate") or the tutorial needs it. *Options:* (1, recommended)
  to M8; (2) build it in this row, "about one more session". **The owner: "Build it in this row".** Superseded by
  554.
- **553. The row's size.** `plan.md` gave M4.5f2 1 (2) sessions, "re-sized at its planning"; M4.5f1 took 2 sessions
  for about 3,900 lines in the encoder, checker, lowering and lint and 159 test files; M4.5f2 is that much again
  plus predicates in loops. Estimate given: 3 sessions, likely 4. *Options:* (1, recommended) one row, three
  sessions, every Silicon spike at the start of session 1; (2) cut loops into a flat sibling row M4.5f4 (`popn.c`,
  `sum.c`), planned after on the code as built; (3) as (2), with `sum.c` to M4.5f3. **The owner: "One row, three
  sessions".** *As planned and approved with the plan:* **four sessions**: the cold read of the draft sized the
  loops part (Part D) at a whole session, as M4.5f1's Commit 2 was, so the pages, the tutorial and the close are
  session 4; the owner was told at the plan's approval, first thing.
- **554. A correction to 552's estimate** (asked the moment the planner had read record 0055; "Against depth", rule
  3). The facts given: (1) the flat closure `L == NULL || owns_block(L)` per level never ends on a cyclic field, so
  the rest of the list must be one folded instance of a predicate cerastes writes, which reuses exactly what
  M4.5f2 builds first; (2) the function needs that instance unfolded to touch the nodes behind `n->next` and folded
  again to hand the list on: written in a new spelling, or inserted (unfolding at an access is easy and sound,
  folding back only to a fixed depth); (3) every loop and recursion needs a `decreases`, and a list owned through
  fields has no length to name; (4) records 0054 to 0056 each meet the new instance. Estimate: 2 more sessions,
  likely 3, not 1. *Options:* (1, recommended) its own flat row right after M4.5f2 and before M4.5f3, planned on the
  predicate code as built; (2) in this row as sessions 4 and 5, designed now; (3) to M8 after all. **The owner:
  "Its own row, right after".** It is the row **M4.5f4** of `plan.md`; its notes are `internal/notes/m4.5f.md`.

**Given by the owner during the planning** (not a question): the reference DiVincenzo, "Gradual Verification of
Recursive Heap Data Structures" (2023), assessed in `internal/notes/references.md`, section 7 (about 25 of its 143
pages read, the rest searched).

**Settled by the planner with the advisor** (four advisor reviews, the last after the close, and one cold read by a fresh agent; for the
owner's review; each fail closed):
- **The loop rule** (record 0070 item 11 in the plan): a loop whose invariant holds an instance, or that holds a
  `fold` or `unfold`, makes the instance's pointer variable a holder (no entry snapshot of its liveness) and refuses
  every other carrier of heap memory (other outside pointers, parameter atoms' places, loop owners): today's
  snapshots would count the instance's liveness cell twice, and a loop that frees its entry block could never pass
  its back-edge row.
- **Narrowest forms, each with its home in the plan's §1:** one nested instance per body (trees: M8); the guard in
  exactly the spelling `p == NULL || (…)` (`?:`: M8); a value clause without a member read or arithmetic (M8), so a
  predicate needs no definition check; a null constant for `fold` only; a getter application alone as a measure
  component; no getter in a `check`, no atom beside an instance, no fact (ii) for getters (M8); a predicate's
  further parameters to M4.5f3, whose ports need a segment and ghost sequences.
- **The ports' Adaptations:** `sum.c`'s sums are `long long` with a bound in the `ensures` (cerastes checks `result
  += nodes->value` for overflow; what VeriFast does on it is to be stated in the port's header, as `cell.c`'s
  records for `c->x += v`); parameters named like their predicate are renamed (in C the parameter hides the
  predicate inside the contract); an argument that is not a variable goes through a local; `(void)head;` where only
  annotations read a local.
- **Lifted pins are retired and replaced, never re-expected in place** (the cold read's B1: the two files a survey
  said "would verify" end holding their instance, a `leak`; a positive needs `native-ok` and an `error` twin).
- **The accepted Silicon warning** (0062 item 11) is widened to getters only if spike S57 (g) shows it on a correct
  fixture; the survey of the pinned sources expects none for the ports' getters and found the recursive-unfolding
  arm unreachable for the shapes emitted.

## M4.5f2 session 1 (2026-12-06): settled with the advisor, for the owner's review

No question went to the owner. Each point below is fail closed; record 0070 states the rule.
- **D1, the bound of a getter's value in a loop invariant** (spike S57 (d)). `popn.c`'s invariant
  `stack_count(s) == cerastes_old_value(stack_count(s)) - i` has a subtraction whose overflow row needs an upper bound
  of the getter's value, and a method knows a getter's value only through its `ensures` (as a `pf_` function's: record
  0062 item 6). In the emitted style the port as written fails at the invariant's entry (a false alarm, never a
  proof). *Options:* (1, taken) the getter states its bound, `CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)`, which
  Silicon proves from the predicate's value clause (S57: verified); the ports' getters do so and the tutorial explains
  it; (2) cerastes writes the result's type range as an `ensures` line of every getter (0062 item 6 refused this for
  `pf_` functions: a body that overflows would fail it beside its own overflow row); (3) a range fact assumed at each
  application in a method (an `inhale` resting on the definition check, fact (i)'s argument; invariant 4's tag).
  Consequence of (1): users write one more `ensures` conjunct on a getter used in an invariant's arithmetic; a
  measure over a getter likewise needs its `0 <= r` (S57 (d), item 12).
- **Where a cycle of predicates is reported:** each predicate on a cycle other than a self-loop is refused at its own
  definition, once (as record 0062 item 10 does for `pure` functions); a predicate whose body nests a refused
  predicate is refused at its own definition too.
- **A null `fold` over a predicate that is not nullable** is not rejected: its block atom's null row (`permission`)
  fails at the `fold`.
- **The ports' `(void)head;`** (the planning's Adaptation) is replaced by a real read: P88 (f) found that EDG's warning
  #550-D treats `(void)head;` as no use in C++20, and the harness runs warning-free. A parameter named like its
  predicate is EDG error #109 in C and in C++ (the planning said "in C").
- **S57's twins "push without the bound" and "pop without `0 < count`"** report two genuine errors each (the second in
  the contract's definition check, which has no fact (ii) for getters): both forms are kept as fixtures, and the ports'
  twins carry two `expect:` lines (an expectation correction of the plan's "one error each").
- **Settled by the orchestrator during the session** (record 0070 is silent; each is fail closed; listed for the
  owner's review). The lowering's questions Q1 to Q8: a nullable `fold` writes no null row; the nested `fold` rows'
  texts follow the call rows', a null constant is spelled `NULL`; row order held, non-null, liveness, pairs; the pair
  row covers every instance of a list (two null instances stay the M8 false alarm); a predicate met only as a nested
  callee is read; a link leaf is written as a block atom's pointer leaf today. The first run of Part A's tests: the
  strict pair row stands at a function's own return, so a function taking two instances that means two lists states
  `a != b`; twins must not use `cerastes_live(p)` while `*p` is folded (a listed false alarm); an unset link at a
  `fold` reports two genuine errors (no flag guard on the nested rows); a guard over a global is refused first by the
  rule that a predicate reads no global. After audit A: a second instance of `P(null)` beside a handed-back one is a
  `leak` (a new row `perm(P(a)) <= write` at the return), and a pointer leaf read as a value under
  `cerastes_unfolding` is refused at the read (M8). After the advisor's review before Commit 1: the direct form over a
  predicate that nests an instance is homed M8 (no consumer in the row), not Part B.
- **Question-160 corrections of Part A's new tests** (each after its first run): `pred_rec_call_liveness_not_whole_nodes`
  L83 → L88, `_stack` L114 → L119, `pred_rec_fold_nested_liveness_nodes` L47 → L66 (redesigned without
  `cerastes_live`); `pred_rec_box_link_unset` and `pred_rec_push_link_unset` gained a second line (`permission` and
  `uninitialized` at the `fold`); `pred_rec_reject_guard_global` `predicate` @ L16 → `unsupported_expression` @ L18;
  `pred_rec_leak_second_null_fold` L33 → L34 and `_result` L48 → L49 (a leak is reported at the closing brace).
- **Q-B1, answered by the owner during session 1 (2026-12-06): "Retire in place (Recommended)".** The session's own
  interim pin `tests/memory/negative/pred_rec_reject_getter_over_nested.c`, written in Commit 1 after audit A, pinned
  a getter over a nullable predicate (L34) and over a predicate that nests an instance (L40) as refused, naming Part
  B; Part B (record 0070 item 8) builds both, so Commit 2 turns those two cases into comment lines of the same count
  (no other line moves; L53 and L58 keep their expectations). The plan's Flips did not list the file (invariant 1).
  Fail closed either way. Lesson: a pin for a form a later part of the same row builds is not written (the plan's
  rule for value clauses), or it is listed as a Flip when written.
- **Correction (audit C, session 1):** of the two second errors of S57's twins above, only `old + 1`'s is genuine;
  `old - 1`'s is the listed false alarm of a getter without fact (ii) (record 0070's facts row S57 (a)).
- **Settled by the orchestrator in Part B and Part C** (record 0070 silent or the audits' findings; each fail closed;
  for the owner's review): an enumerator as a value clause's constant is refused (M8: no consumer; C read it as an
  `int`, C++ refused it in the checker); a clause constant compared through a conversion with an obligation (`u < -1`
  on an `unsigned` getter) is refused (M8); Silicon's axiomatisation warning on a `pg_` function stays exit 3 (S57 (g)
  found it on no correct fixture, so Part W did not run; audit B, 3); the lint's Part B fix keeps the owner's "H'"
  (question 273): a rule that would have refused top-level functions by name was withdrawn, and the routes it aimed at
  are closed by the getter `__wf` rules instead; a leak row moved to a loop's back edge lints clean exactly as its
  deletion does (record 0067's row presence, a listed limit); the `stack.c` port checks VeriFast's emptiness proof in
  `stack_dispose` with `CERASTES_CHECK(head == NULL)` (audit C) and keeps `if (head != NULL) abort();` as the native
  read of `head`.

## M4.5f2 session 2 (2026-12-07): answered by the owner, and settled by the orchestrator for the owner's review

- **The vlibc pin (answered by the owner at the session's start: "Move pin to 1636715 (Recommended)").** The owner's
  `f98bfaab` "Update VLIBC" had moved `third_party/vlibc` back from 1636715 to 6e41fbe while `0a5e8bf0`'s
  `scripts/test_run_tests.py` case, its `trusted_contracts.txt` provenance line and its removed CI exclusions assume
  1636715's `extern "C"` declarations; 1636715 is on cerastes-verifier/vlibc's `main`. Commit `690e0012` moves the pin
  back (`vlibc_contracts.py check` clean). Not a soundness matter.
- **The leak-row presence rule (handoff §8's default, answered by the owner: "Build it in Part D (Recommended)").**
  The lint (record 0067) now requires, in a file that declares `field tok` or a predicate, exactly one top-level `label
  l_end` in every bodied method other than a `__wf`, after it the end rows once each, and at a predicate loop's back
  edge that loop's rows; built as a separable hunk (`lint_leak_row_presence`, `LeakRowPresenceTests`) and read by
  audit DL. Outside record 0070 item 13's list (a deviation the owner approved).
- **Settled by the orchestrator** (each fail closed; record 0070's Part D "As built" has the detail):
  - a `do ... while (cond)` loop of predicate shape is refused (M8: item 10 names `while` and `for`; no consumer);
  - `cerastes_old_value`'s arguments in an invariant are written as the formals (Viper's `old` freezes the heap, not
    locals), each a parameter the function never assigns;
  - a predicate loop is refused when the function's `requires` holds any permission or block atom (stricter than "a
    place the loop would carry"; no consumer), and, after audit D, when the function has an owner, any address-taken,
    structure or array local, wherever declared, or, in the entry function, when the program has any global (record
    0070 item 11's "the places left are cells of open scopes" amended: no consumer needs a cell or a global in a
    predicate loop);
  - an instance in a `do ... while (0)` invariant keeps today's tag (`call_in_annotation`, home M8);
  - the lint's label rule is literal (every such method has its `label l_end`), not the lint-owner's variant that
    skipped a method without `goto l_end` (which left a deletion of the label and every end row lint-clean);
  - audit D item 2 is a listed limit, not fixed: with two or more instances of one predicate held, a failing unit row
    of a loop (a user error) also draws an `internal` report (exit 3); an ending assert does not help (the surviving
    path assumes the same disjunction). The same class at a call's and a `fold`'s held row (session 1's rows) is left
    unchanged, since changing them changes committed Viper (the plan's stop rule): **a question for the owner** at the
    close.
- **Question-160 corrections of Part D's new tests** (after their first runs): `pred_loop_hold.c` (`main` frees with a
  `nodes_free_all` loop instead of a count in `spin`'s contract), `pred_loop_hold_entry_not_held.c` (`(void)n;`
  removed: a second `lifetime` error), `pred_loop_reject_instance_do_while.c` (`unsupported_annotation` →
  `call_in_annotation` @ L74), `pred_loop_popn_drop_in_body.c` (L118 → L123) and `pred_loop_pair_back_edge.c` (L71 → L76:
  the back-edge row stands at the loop body's closing brace; the first correction of each, to the invariant clause,
  came from a run on an older build), `pred_loop_pair_back_edge.c` rewritten (a local `c = b`) and
  `pred_loop_back_edge_two_chunks_dropped.c` (`ensures` gained `nodes(b)`: a second `leak` error); withdrawn before any
  run: `pred_loop_entry_two_chunks_not_held.c` (it pinned the reverted ending-assert fix) and
  `pred_loop_popn_invariant_count_before_bound.c` (it verified: its clause was a true invariant). Part E's tests
  passed as pre-registered. Part F's: `list_push_pop_length_pop_may_be_empty.c` and `lists_pop_empty_error.c` (`0 <=
  nodes_count(n)` instead of dropping the bound: dropping it also gave an `overflow` at the `ensures`' `old - 1`, the
  listed false alarm of a getter without fact (ii)) and `list_push_pop_length_recursion_on_self.c` (`result = rest`).
- **After the audits** (settled by the orchestrator): audit D's item 1 refused in all three layers (no consumer);
  item 2 listed (above); the reader's two late rules judged in its settle steps (audit D's re-read); audit DL's
  finding built as the lint's follow-up commit, its own re-read; audit E's should-fix items taken (popn.c's invariant
  is VeriFast's own), no re-read; audit F's wording fixes taken, no re-read.
- **A fact corrected:** `tests/memory/verifast/stack.c`'s header said VeriFast verifies `stack.c` "with its default
  options"; VeriFast's `testsuite.mysh` (lines 438 to 446 at 0fb63506) verifies `stack.c`, `sum.c` and `popn.c` with
  `-disable_overflow_check`.

## The planning of M4.5f4 (2026-12-07): the owner's answers to M4.5f2 session 2's two questions, and questions 555 to 561

**Q-S2-1, answered by the owner on 2026-12-07 (inline in the handoff: "M4.5f4 and if it's too large a row of its
own.").** As asked (M4.5f2 session 2's close): *The two-chunk limit: where should its fix live?* Not a soundness
matter: fail closed, never a wrong "verified". *Facts:* when a function holds two or more instances of one predicate
(say `nodes(a)` and `nodes(b)`) and a held row fails because of a user error (a loop invariant names `nodes(c)` for a
`c` the function does not hold; or the same at a call or a `fold`, session 1's rows), Silicon goes on under the
failed row's assumption, "the function holds `nodes(c)`", which with two candidates is a disjunction it cannot use;
the run then reports the user's `permission` error and also an `internal` error, and exits 3 instead of 1. An ending
assert (`if (!row) { assert false }`) does not help (tried in session 2 and reverted: the surviving path assumes the
same). A correct program with that aliasing (`n = c ? a : b` before a loop over `nodes(n)`) may exit 3 too (not
probed). A fix needs case splits over which held instance a pointer names, at loop entries, back edges, calls and
folds, and it changes the Viper of the row's committed tests. *Options:* (a) keep it a listed limit with home M8;
(b) give it to M4.5f4, which reworks the same rows for its synthesized predicate; (c) a row of its own now.
**Recommended: (b)**, or (a) if its planning finds the cost out of proportion. *As planned:* the planning sized it
as small. The pinned Silicon has `--exhaleMode=2` (greedy first; a consume that fails is tried again with its more
complete exhale), which resolves the disjunction with no case split and no change of emitted Viper; M4.5f4's Part T
passes it for Viper files that declare a predicate, from the driver, the harness and the mutation tool alike. That
it fixes the exit 3 is from reading Silicon's source: spike S58 (e) tests it, and if it fails, or if any existing
outcome changes, the fix is not built there and becomes a row of its own (S12).

**Q-S2-2, answered by the owner on 2026-12-07 (inline: "Follow recommendation").** As asked: *The lint's two
remaining admissions (audit DL's re-read): build them now or with the lint's freeze?* Not a soundness matter for
`cerastes verify`: the lint guards against encoder bugs, and cerastes's own output never has either form. (B) a loop
whose invariant carries a written block site's token and that calls no allocating method is not required to hold
its back-edge leak rows; (A) the token row's exemption may name any pointer at a method's end and at a back edge.
*Options:* (a) build both in the lint's freeze row S9; (b) a short lint session before M4.5f4's planning; (c) list
them as accepted admissions. **Recommended and chosen: (a).** They are in `internal/notes/s9.md` with the auditor's
closing recipes and the four mutants under `internal/pending/m4.5f2/s2/dl-mutants/`.

**Asked at the planning of M4.5f4 (the question dialog, 2026-12-07).** None is a soundness matter: every option of
every question was fail closed. The plan is `.claude/plans/m4-5f4-recursive-owning-fields.md`.

- **555. The consumer, and where its loop may live.** M4.5f4's consumer is a stack whose ownership is stated on the
  fields (`struct node { CERASTES_OWNING struct node *next; int value; }; struct stack { CERASTES_OWNING struct node
  *head; };` with create, push, pop, dispose, main). Record 0070 item 11 as built refuses a predicate loop in a
  function whose `requires` holds any atom, and `stack_dispose`'s `requires` holds the block of `s`. *Options:* (1,
  recommended) the loop lives in a helper `nodes_dispose(struct node *n)`, M4.5f2's loop rule unchanged; (2) the
  loop inside `stack_dispose` too: the loop rule relaxed so that a block the function's `requires` gives, and the
  loop never names, stays outside the loop (about 3 more hours and one more audit item); (3) no header structure,
  only functions over `struct node *`. **The owner: "Loop inside stack_dispose too".**
- **556. Who writes the folds.** With an `owning` field that points back to its own structure, the rest of the list
  is one instance of a predicate cerastes writes itself; a function needs it unfolded to touch a node and folded to
  hand the list on. An inserted fold or unfold is always sound; the options differ in which correct programs are
  rejected. *Options:* (1, recommended) inserted only: an `unfold` before a statement that dereferences a node
  pointer variable, a `fold` at a hand-over (call, return, loop entry, back edge) one node deep, deeper a
  `permission` error (M8), no new spelling; (2) written only, in a new spelling such as
  `CERASTES_UNFOLD(cerastes_owns_block(n))`; (3) both, the written spelling being the way past the one-node limit
  (about half a session more). **The owner: "Both".**
- **557. The measure of a loop over such a list.** Every loop needs a `decreases` (record 0013) and a list owned
  through fields has no length to name; either way Silicon checks that the list behind `n` gets shorter. *Options:*
  (1, recommended, following the owner's answer to question 551) implied or written: with no `decreases`, a loop
  whose invariant holds one such list takes it as its measure, and it may be written as the invariant's own clause,
  `CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))`; (2) implied only; (3) written only. **The owner:
  "Implied or written".**
- **558. Which cycles of `owning` fields are accepted.** *Options:* (1, recommended) the self-cycle only (a list;
  the node's other members integers), with two structures that own each other, a node with two such fields (a
  tree) and a node with another owning field (an owned payload) staying rejected, home M8; (2) also an owned payload
  (about half a session more); (3) also mutual cycles and trees (needs mutual recursion among predicates and two
  nested instances, both M8 today: at least two more sessions, "I would make it a row of its own"). **The owner:
  "Also mutual cycles and trees".**
- **559. Where trees and mutual cycles go** (asked at once, on 558's answer; "Against depth", rule 3: the list part
  alone was by then 3 sessions, likely 3 to 4). *Options:* (1, recommended) a new flat row M4.5f5 "Owning trees and
  mutual cycles" between M4.5f4 and M4.5f3, planned at its own planning on the code M4.5f4 lands; (2) the same row
  after the critical path, any time before M4.8 (the owner's rule of 2026-12-01 that breadth runs after it); (3)
  inside M4.5f4, designed now (five or more sessions, the plan over its 40 KB budget). **The owner: "New row right
  after M4.5f4".**
- **560. The owned payload** (`struct node { CERASTES_OWNING struct node *next; CERASTES_OWNING char *name; int
  value; }`: the synthesized predicate needs an ordinary closure clause in its body). *Options:* (1, recommended)
  with trees and mutual cycles, in M4.5f5; (2) in M4.5f4 (about half a session more); (3) M8. **The owner: "With
  trees and mutual cycles".**
- **561. Two narrowings the cold read proposed, asked again rather than dropped.** The cold read of the plan's draft
  found no consumer for (1) the fold on demand at a loop's entry and back edge (question 556 had listed "call,
  return, loop entry, back edge"; every dispose loop already holds its list folded there, and a fold at an inner
  loop's entry could run inside an enclosing ordinary loop, which needs one more rule) and (2) question 555's
  relaxed loop rule for loops over a predicate the user wrote (`stack_dispose` needs it only for a list owned
  through fields). *Options:* narrow both (recommended); also fold at a loop's entry and back edge (about 2 more
  hours, one more audit item); also relax for user predicates (about 1 more hour, one self-test expectation
  changes); build both as first approved (about 3 more hours in Part C, two more audit items). **The owner: "Build
  both as first approved".** As planned: a loop whose invariants hold a list instance counts as holding a `fold`,
  so every enclosing loop is a predicate loop (record 0071 item 8 in the plan); the relaxed rule covers any
  predicate loop (item 11; the self-test case `pl_carrier_requires_block_atom` is split: Flip F6).

**Told to the owner, not asked:** the two-chunk fix is in this row as Part T, with the spike's fallback (above); the
estimate is three sessions (the row said 2 (3)); the loop measure is the highest risk and its spike has no fallback.

**Settled by the planner with the advisor** (three advisor reviews, the last after the commit; a first call timed
out) **and after one cold read by a fresh agent** (`internal/pending/m4.5f4/planning/cold-read.md`), for the owner's review; each fail closed:
- **The design** (the plan's §2, record 0071's rule text): the list predicate is a `PredicateBody` the reader fills
  with no C definition (nullable, self-nested, no value clause); record 0055's closure clause for a list leaf is one
  instance over the loaded member beside an unguarded `owns_block` site over a parameter or the result (0069 item
  4's "every atom is an instance" amended for it only, with a separation row against every block site of the clause
  list); `v == NULL || cerastes_owns_block(v)` over a node variable is the folded instance in an invariant and in a
  parameter's `requires` or `ensures`; the inserted `unfold` is a VIR statement, so every rule keyed on a `fold`
  statement sees it; a null instance is folded wherever a hand-over needs one and is exempt from the leak rows.
- **Narrowest forms, each with its home in the plan's §1:** a named object of a structure that holds a list, an
  `owning` variable, parameter or function over one, and a copy of one are refused (M8), which keeps every
  owner-walking traversal away from a list leaf; a list leaf covered by anything but the one site form is refused
  (M8); the instance over the result and a function's measure over a list go to M4.5f5; no getter or length over
  such a list (M8); the written `fold`/`unfold` spelling is `cerastes_owns_block(v)` over a variable, the written
  measure the invariant's own clause.
- **Listed limits, not rejections:** a dereference through a loaded pointer, in a `switch`'s condition or as
  `&v->m` gets no `unfold` (an ordinary `permission` error; a local or a written `unfold` mends it); more than one
  node open at a hand-over needs a written `fold`; a loop that walks a list and keeps it reports `leak` (segments:
  M4.5f3); two empty lists at one call (the pair row's false alarm, as for record 0070).
- **Part T's reach:** `--exhaleMode=2` only for Viper files that declare a predicate (not for every unit, which
  would put all 21,000 tests at risk of a changed outcome; that wider experiment is a note for M4.8), in the driver,
  `run_tests.py`'s `silicon_command` and `viper_mutate.py` alike (the cold read's blocking item: the harness and the
  mutation tool start Silicon themselves).
- **Inside the row:** a form that a later part builds is refused, without a pin, until that part lands (M4.5f2's
  Q-B1); Part A lifts the field's refusal last, so any prefix of it can be committed.
- **A suspected defect, not fixed:** `close_source` returns when it merges a written clause (`encode.cpp:7476-7494`),
  which would drop the closure clauses of the same atom's other owning members (inferred by a survey, fail closed);
  Part A probes it and pins what it finds for M4.8 (`internal/notes/standing.md`).

## Side session: Windows through WSL 2 (record 0072, 2026-12-07)

- **Q-W1, the cadence of `windows-wsl2`** (CI only, fail closed): committed at `dispatch`, the toolchain file's rule
  for a new profile, so PR #43's run skipped the job. The owner: "The WSL doesn't even run:
  https://github.com/cerastes-verifier/cerastes/pull/43". Answer: `every`, as 0068's job was from PR #42; the pull
  request's own run is its first (record 0072 item 8).

## M4.5f4 session 1 (2026-12-07): answered by the owner, and settled by the orchestrator (with the advisor) for the owner's review

**562, answered by the owner (12:26 ET, the question dialog after a push notification): "Whole session 1".** As
asked: the orchestrator's context was compacted 1.3 hours into the session, during Step 0; the standing rule
(`.claude/agents/orchestrator.md`, "Stopping") closes at the first split point after a compaction and starts no new
part. Fail closed either way. Options: Part T then close; close now; waive the rule for this session. The owner
waived it: session 1 ran Part T and Part A as planned, to stop at a split point at about 10 hours or at a second
compaction.

**563, answered by the owner (same dialog): "Build it".** S58 found that a node whose owning member was stored NULL
cannot be handed over as a list: the fold on demand's nested row needs the empty list's instance `PL(null)`, which
nothing made. Fail closed (a `permission` error, never a wrong "verified"). Built in Part A: the fold on demand
folds the null instance below the node first (record 0071 item 8; fixtures `s58_a_null_leaf*.vpr`).

**Settled by the orchestrator with the advisor (17:20Z), for the owner's review:**
- F3's list is empty: no VIR self-test case pins the two-chunk `internal` entry (cases52 pins `fail_only
  permission`), and `tests/long` holds no predicate; Part T went ahead.
- Record 0071 item 1: a structure whose one owning member points to itself but which is not a list node because of
  another member (a pointer that is not a pointer to a structure, an array, a structure by value) is refused at that
  owning member naming M8, record 0070's home for such a member of a predicate's pointee.
- The test-mutator's eleven readings of the record for `expect:` lines (tags of item 3's refusals; the field
  reported; the marker rule at the clause; a written instance beside a site refused; item 11 admits a site over
  `int *p`, its Part C test owed) and the lint-owner's seven (the `PL_` prefix; a depth-1 pointer; member `k` a listed
  lint limit; fixtures from the emitter; loop rules with Commit 3).

**Settled by the orchestrator, for the owner's review (no advisor call; each fail closed):**
- **Deviation D8:** a written clause on a non-list owning member beside a site that also covers a list made the
  reader drop the list instance silently (the defect the planning suspected). It is now refused at the atom,
  `unsupported_annotation`, naming M4.8, and `check.cpp` refuses any site over a list-holding pointee without its
  instance; the plan had said "pin what it does".
- First-run corrections of the new tests (question 160), each in the status entry; the eight files the record did not
  decide: a contract read below the first node keeps `permission` at the read plus a `postcondition`; an unset
  `next` gives `uninitialized`, `permission` and `leak` at one line; a cycle through a by-value member is reported at
  the owning field the reader meets first; `NULL == n` is not the written instance (record 0070's spelling rule; the
  code was changed to refuse it); `n + 1` stored into a list leaf is 0064 item 2's rejection; a store of an unheld
  pointer keeps its `lifetime` error beside the value rule's (no single-reason C twin there; Audit A found one);
  the node-rooted reader's contract gained its frame (`n->next == cerastes_old(n->next)`).
- Audit A's and Audit AL's should-fix items were all taken (the status entry lists them); none was left.

## M4.5f4 session 2 (2026-12-08): settled by the orchestrator (O2, D3, SF2, SF4 and the proof's reading with the advisor, before Commit 2) for the owner's review

Each is fail closed (an over-rejection or an ordinary error, never a wrong "verified").
- **O1 (Part B):** the encoder's refusal of a loop that holds an `unfold` cerastes inserted was an internal
  inconsistency (exit 3) naming Part B; it is now an ordinary rejection (`unsupported_statement`, exit 2) naming Part
  C, with no pin before Part C lands (record 0071, "Inside the row"). Session 1's handoff said the branch "gets its pin
  from Part B's first loop test"; read under the "Inside the row" rule, no pin.
- **O2 / deviation D1 (Part B):** a dereference through a pointer expression that is not a bare variable
  (`(c ? n : m)->value`, `free(c ? h : h)`, a comma expression) gets no inserted `unfold` and fails with the ordinary
  error (`permission`, `invalid-free`). Taken as record 0071's listed limit "a dereference that item 6 does not name"
  (home M8), pinned as it behaves; refusing it was the other option.
- **Deviation D3 (Audit B, SF3):** a node variable assigned in the statement that dereferences it (`if ((m = n->next)
  != NULL && m->value > 0)`) is unfolded before the statement over its old value, so the read reports `permission`
  (the message speaks of an object that "may have ended"). A listed limit, pinned, home M8: the assignment in a
  statement of its own mends it. A refusal was the other option.
- **Audit B, SF2:** a `do { } while (0)` that holds an inserted `unfold` is the do-once form (record 0014 item 5), not
  a loop: lowered straight-line, sound (Audit B's probes), now stated in record 0071 item 6 and tested.
- **Audit B, SF4:** `&v->m` over a folded node reports `null-dereference` at the `&` ("may be null" of a pointer known
  non-null: the node's block is folded) and `permission` at the access; the record's listed limit said
  `permission` alone and is corrected. The wording of that existing message was not changed.
- **Item 6's exclusions pinned (the test-mutator's report 1):** a node variable whose address is taken gets no
  `unfold` (the ordinary `permission`, home M8); a marked node parameter is refused by record 0069 item 4's rule (no
  local can be marked).
- **The plan's proof "no existing file changes"** was read as record 0071's Consequence ("programs accepted before
  M4.5f4 keep their Viper and maps byte for byte"): every file without a list predicate is byte-identical; session
  1's own_list tests gain only inserted guarded `unfold` blocks (224) and the reworded fold-on-demand message.
- **Part C (before Commit 3), settled by the orchestrator, each fail closed:** D2 (a written list measure whose
  instance no invariant of the loop holds: refused at the clause, M8); Q2 (the written list measure on a `do ... while`:
  record 0070's refusal of that loop); Q-C3 (item 8's loop trigger counts a LIST instance only, so record 0070's
  programs keep their Viper); D4 widened (a `return` inside a loop that does not carry what the `ensures` hands back
  reports `permission`; pre-existing, not particular to lists; a listed limit, M8); D5 (a loop body that writes a value
  into a node and folds it back reports `termination`: Silicon's termination plugin; a listed limit, M4.5f3); D6 (an
  ordinary loop that loads a list leaf reports `lifetime`: record 0071 item 11's last bullet corrected; a listed limit,
  M4.5f5; building it now is an owner question at the session's close); the pair row's false alarm between a list
  instance and a user's instance in one invariant (the record's existing listed limit). `invariant_holds_instance` was
  not taught the converted spelling (its only caller is a getter's measure; getters over lists are refused).
- **Deviation D7 (the re-read of Audit CL, SF1), settled by the orchestrator, fail closed:** the encoder verified a
  loop that allocates a `struct stack` and hands it to `stack_dispose` on every iteration (a fold on demand over the
  loaded leaf `s->head` inside the loop), which the lint refused; no consumer of the plan's §1 needs it, so the checker
  refuses it at the call (M8), pinned; the same for a node handed over by its block site in a loop. Admitting it in the lint was the other option.

## M4.5f4 session 3 (2026-12-08): settled by the orchestrator (the first two with the advisor) for the owner's review

Each is fail closed (an ordinary error or a refusal, never a wrong "verified").
- **The handoff's questions Q-1 to Q-4 were not answered at the session's start**, so their defaults stood (the
  orchestrator said so to the owner at once): D6, D7, O2/D3 and D4 stay listed limits or refusals, documented on
  the Memory page; the four questions stay open in the handoff's §8 for the planning of M4.5f5.
- **The fold on demand's call row keeps its wording** ("calls `f`, which needs the list `x` owns, and folding one node
  back needs this function to own the whole allocation `x` points to, without owning it"): it stands in the maps of
  53 committed tests, and the plan's §8 makes any change to an existing map a stop. The error-messages page describes
  the row without quoting it; the reword is carried to M4.5f5 (`internal/notes/m4.5f.md`).
- **Five doc examples were reshaped** after their first run met refusals record 0071 already states (a node
  constructor `node_push` whose `requires` writes `rest == NULL || cerastes_owns_block(rest)` beside `ensures(r,
  cerastes_owns_block(r))`: record 0069 item 4 and 0071 item 5; a `cerastes_live` beside a site that covers a list:
  0071 item 4) or a wrong `main` (a precondition); each was rebuilt from a shape the tests exercise, and the Memory
  page now states both refusals. Noted for M4.5f5: a tree's insert wants the first shape.
- **Audit D's findings, all taken** (no blocking one): SF1 (the Memory page's `--strict-owner` sentence was wrong:
  the mode refuses a node kept in a plain local and accepts one stored straight into an owning member; record 0071's
  "Not built" amended, pins added), SF2 (a marked owning member to a list holder defined later is accepted when
  nothing covers it: on the page), SF3 (a contract or invariant read of the FIRST node of a written list is reported
  too, with `postcondition` at an `ensures`: on the page, the record's listed limit amended, two pins), SF4 (a
  permission atom beside a block site that covers a list: a reject pin), SF5 (the M4.8 refusal of a non-list owning
  sibling of a list leaf: on the page), N1, N2 (wording), N4 (three pins: a comma pointer expression, a global node
  pointer, `restrict` beside a list). N3 (the cycle twin also drops the old list) needed no change: the auditor showed
  the cycle error stands without the drop.
- **A positive test's `twin-exempt:` line** (`own_list_strict_owner_direct.c`, added by the test-mutator to satisfy
  the harness) was replaced by a real must-fail twin (`negative/own_list_strict_owner_direct_leak.c`, `leak`).
- **`verifying.adoc` was edited** (the implied list measure in "Loops and termination"), though the plan names four
  pages: its sentence "a loop ... without [a measure] is rejected" had become wrong for a list loop.
- **A new rejection test's rows, corrected after its first run** (the re-read of Audit D, SF2; question 498's
  precedent): `tests/memory/negative/own_list_reject_restrict.c` was registered with two rejections (one per function
  at its head); its first run printed four more, at the `requires` and `ensures` clauses of both functions, from the
  same cause (`restrict` beside a list: records 0064 item 19, 0069 item 4, 0071 items 4 and 5), and the file now
  registers all six. Question 160 names a corrected line or a neighbouring category, not added rows; as for question
  498 the orchestrator settled it: a new test, more reports of one refused form, nothing weakened.

## The planning of M4.5f5 (2026-12-08): the owner's answers to M4.5f4 session 3's four questions, and questions 564 to 569

**Asked in three question dialogs on 2026-12-08.** None is a soundness matter: every option of every question was
fail closed. The plan is `.claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md`.

**The handoff's Q-1 to Q-4 (M4.5f4 session 3's close; asked in full in the first dialog, each with its default):**
- **Q-1 (D6), an ordinary loop that loads a list leaf.** `while (i < k) { if (s->head == NULL) ...; i++; }` in a
  function that holds `s` by its `requires` site reports `lifetime` at `s->head` (the loop carries the cells of `s`,
  the head node's liveness stays beside the list). *Options:* build it in M4.5f5 (recommended: a liveness-only loop
  place, about 80 to 150 lines in the generic loop place code, one audit item, 2 to 3 hours); leave it to M8. **The
  owner: "Build in M4.5f5".** As planned: record 0073 item 13, Part L; only for a `requires` site whose structure has
  exactly one link leaf, never in a predicate loop.
- **Q-2 (D7), a holder handed to a callee by its block site inside a loop.** Refused at the call today
  (`unsupported_expression`, M8): the lint has no rule for the fold on demand over the loaded leaf in a loop. *Options:*
  keep the refusal (recommended, no consumer); admit it in M4.5f5 (one lint rule, an audit re-read, tests, about 2
  hours; with trees it also covers a loop that builds and disposes a tree per iteration). **The owner: "Admit it in
  M4.5f5".** As planned: item 14, Part L; for a variable the innermost loop holds or its body declares.
- **Q-3 (O2, D3), dereferences that get no inserted `unfold`** (`(c ? n : m)->value`, `free(c ? h : h)`, a comma
  expression, `&v->m`, an address-taken or global node pointer, a variable assigned in the statement that
  dereferences it). *Options:* keep them listed limits (recommended); refuse each as "unsupported" with a message
  naming the mend. **The owner: "Keep them as listed limits".** They now hold for every node.
- **Q-4 (D4), a `return` inside a loop** reports `permission` when the loop does not carry what the `ensures` hands
  back; not particular to lists. *Options:* keep it a listed limit, home M8 (recommended); a new flat row before M4.8
  (about 1 to 2 sessions: the `ensures` sites carried through ordinary loops, a behaviour change for every program
  with a loop). **The owner: "A new flat row before M4.8".** As planned: the row **S12** in `plan.md`, its notes
  `internal/notes/s12.md`; not part of M4.5f5.

**Questions 564 to 567 (the second dialog, after the three surveys and the advisor's review of the design):**
- **564. The consumers.** The owner named the forms, not a program, and no owed VeriFast port has one. Proposed: a
  binary search tree (insert, contains, dispose by recursion); a folder tree by mutual ownership (`struct folder`
  owns its list of `struct item`, an item owns the next item and a sub-folder; two disposers that call each other); a
  list of entries that each own a record, disposed in a loop. One narrowing is forced and was told: the owner's
  payload example `CERASTES_OWNING char *name` as a string needs a counted `char` block, which is M4.6; a payload here
  is one object. *Options:* three programs (recommended; a node that owns a list or tree of another type stays
  refused, M8); three, plus nested lists (a link into another cycle, about 2 more hours); two programs (the payload
  shown inside the folder tree). **The owner: "Three, plus nested lists".** As planned: the third program gains
  `struct shelf`, a list of shelves that each own a list of entries (`internal/pending/m4.5f5/planning/port.md`).
- **565. Do users get the new predicate shapes** (two nested instances, mutual recursion, a second block) in
  predicates they write? *Options:* cerastes's predicates only (recommended, the consumer rule; a tree owned through
  fields then has no getter); also two nested instances for users (about one more session); also mutual recursion
  (about one and a half). **The owner: "cerastes's predicates only".**
- **566. The natural call forms.** Record 0069 item 4 makes a call whose contract holds an instance stand alone
  with variables or constants as arguments, so `tree_dispose(t->left);` and `t->left = tree_insert(t->left, v);` are
  refused today. Both can be read as the rewriting with a local the reader makes itself. *Options:* build both
  (recommended, about 3 hours, a reader change, one 30-minute audit item); only the argument form; neither (locals
  in the programs and the tutorial). **The owner: "Build both".** As planned: item 11, Part B.
- **567. The row's size.** `plan.md` said 2 sessions, likely 3; sized on M4.5f4's code with Q-1 and Q-2 built here it
  came to four, twice the row's estimate ("Against depth", rule 3). *Options:* one row, four sessions (recommended:
  the shared plumbing is designed once for all three forms); cut after trees (mutual cycles and payloads as a new
  flat row M4.5f6 right after); the same cut with M4.5f6 after the critical path. **The owner: "One row, four
  sessions".**

**Questions 568 and 569 (the third dialog, after the cold read of the plan's draft):**
- **568. The pair rule.** The cold read found that one rule of the draft had no consumer: none of the three programs
  holds two lists or trees of one type in one contract. Today two instances in one clause list must be over
  different pointers, so two EMPTY lists at one call are a false alarm (listed since M4.5f4), and for a tree a block
  site over a tree NODE, `cerastes_owns_block(t)`, would fail on every leaf. The draft relaxed the row to `a == NULL
  || a != b` with each empty instance made separately. *Options:* not built (recommended, the consumer rule: a block
  site over a node with two links of one type refused, M8; every M4.5f4 program keeps its Viper byte for byte);
  build it (about 3 hours in session 1 and one more audit item; it changes the Viper of existing programs with two
  lists in one contract, flips three pinned false alarms to verified and regenerates one committed lint fixture).
  **The owner: "Build it".** As planned: item 6, Part A; the plan's Flip F1.
- **569. The estimate, after the cold read.** A fresh agent's attack on the draft judged five sessions more likely
  than four (M4.5f4's parts landed about twice their planned test files; session 3 held mutual cycles and payloads).
  *Options:* one row, 4 (likely 5), with the rule stated now (recommended: if the mutual-cycle commit lands after
  hour 6 of session 3, payloads open session 4 and the programs, pages and tutorial a fifth); cut payloads to a new
  row M4.5f6; cut mutual cycles and payloads. **The owner: "One row, 4 (likely 5)".**

**Told to the owner, not asked:** a string payload waits for M4.6 (in question 564's text); the estimate's history
(in questions 567 and 569).

**Settled by the planner with the advisor** (four advisor reviews: before the surveys, on the design outline, on
the draft, and after the commit) **and after one cold read by a fresh agent**
(`internal/pending/m4.5f5/planning/cold-read.md`), for the owner's review; each fail closed:
- **The design** (the plan's §2, record 0073's rule text, written as changes to record 0071's items): a **node** is
  a structure on a cycle of `owning` members; one predicate per node, with a unit per link (of the link's pointee
  predicate) and a guarded block clause per payload; every guard and refusal of record 0071 item 3 re-keyed on one
  definition of "node" before any commit accepts a node that is not a list node (a mutual cycle passes today's
  guards, which ask for a member that points to its own structure, and the closure would recurse without end:
  survey `cycles.md`); the folds run their rows over every link, with a sibling row per pair of links, and of
  payloads, of one type; a function's measure is Viper's `decreases P(p)` on the method, checked by Silicon's
  termination plugin at each call into the recursion cycle.
- **Narrowest forms, each with its home in the plan's §1:** a site that covers a payload beside a link leaf stays
  refused (M4.8, record 0071's rule), so a node with a payload is handed over folded; record 0069 item 4's "no atom
  beside an instance" stays per contract (a function that takes a list and returns a node writes its result as an
  instance, with `r != NULL` beside it); the function measure is implied or written (questions 551 and 557
  applied); a recursion cycle that mixes instance measures with integer ones is refused (M8); the loop place (Q-1)
  only for a `requires` site with one link leaf; the hand-over in a loop (Q-2) only for a variable the loop holds
  or declares; the call forms (566) only over a link of a node variable; a payload whose structure has an owning
  member is refused (M8).
- **Texts:** "the list `a` owns" stays for a node whose one link points to its own type, "the tree `a` owns" for
  one whose two or more links all do, "the nodes `a` owns" for any other.
- **Spikes with a fallback:** if S59 (m) fails, mutual cycles become a flat row M4.5f6 and the owner is told at
  once; if the payload's dispose loop fails, that program disposes by recursion; if S59 (l) fails, Q-1's or Q-2's
  item stays as pinned today and is reported at the close. S59 (r), a function's measure over a tree, has none: a
  tree has no walker without recursion.

## The advisor meeting (2026-12-08): the owner's answers to the meeting list (items 1 and 7 to 11)

**How it was asked.** Before meeting their advisor (taken to be the owner's academic advisor, which the owner did not
confirm; elsewhere in this log "the advisor" is the Fable reviewer), the owner asked which questions to bring for the
week's sessions; a list of eleven items was drawn up in the conversation (not committed), keyed by the session that
needs each answer. Items 2 to 6 (whether users get the new predicate shapes, a tree's insert and its claims, a
function's measure over an instance, the consumers, the handoff's Q-1 to Q-4) were settled the same day at the
planning of M4.5f5 (above). The owner's answers to the rest, given after the meeting, are quoted verbatim, each under
its item as asked (condensed). The references are assessed in `internal/notes/references.md` §8. The item numbers are
the meeting list's, not this log's question numbers.

- **Item 1. How the inserted `unfold` and the fold on demand extend to trees.** As asked: today cerastes inserts an
  `unfold` before a statement that dereferences a node variable and a `fold` one node deep at a hand-over (a call, a
  return, a loop's entry and back edge); deeper, the user writes `CERASTES_FOLD(...)`. A tree's fold needs both
  subtrees held, and a leaf has two empty instances (inferred, not probed at the time). DiVincenzo's thesis says
  other tools place these steps by heuristics and that inference can reject well-behaved code: is there a principled
  placement when ownership follows the field types, as Rust's `Box` does? Every option fails closed. **The owner:**
  "Check the tooling and research in these new papers as well as how verifast and other Viper based front ends
  handle it: https://dl.acm.org/doi/epdf/10.1145/3839488 and https://dl.acm.org/doi/pdf/10.1145/3837729.3840481".
  *Where it applies:* the answer came after M4.5f5's plan was approved, while its session 1 was running with record
  0073 filed (M4.5f4's design of the folds, generalized to every node). The survey is an input wherever the folds'
  placement is next decided: M4.5f3's planning at the latest (wands need their `package` and `apply` placed too, the
  first paper's subject); whether the running M4.5f5 takes it earlier is the owner's call. *Done the same day*
  at the owner's word ("Yes, run the survey now"): `internal/notes/references.md` §8. Checked against record 0073
  items 8 and 9 (branch `m4.5f5` at `678cfbe8`), nothing found calls for a change; one option was put to the owner
  (a deeper fold on demand after Klose & Müller's recursive fold rule).
- **Item 7. Segments or magic wands.** As asked: a traversal that keeps its list (insert at the end) needs either
  VeriFast's `lseg(first, last)` with inductive lemmas (the plan; the port `push_all.c` uses `lseg`) or Viper's magic
  wands, which no record or note had discussed. **The owner:** "Use the magic wands from Viper
  https://viper.ethz.ch/tutorial/magic-wands.html . The docs discuss how they are better than lseg." *Where it
  applies:* M4.5f3: a traversal that keeps its structure is written with Viper's wands (`package`, `apply`), not
  with list segments and their inductive lemmas. This replaces the segment route in `internal/notes/m4.5f.md`
  (M4.5f3's block: the ports' `lseg`, the owner's reference Fig. 1.2, and M4.5f4's D5 and the kept list's `leak`,
  which "want segments or another measure"). How the ports that VeriFast writes with `lseg` map onto wands is the
  planning's to show.
- **Item 8. Lemmas: what makes one sound, and whether a statement kept separable from its proof is worth a thesis
  section.** **The owner:** "Dont worry about what needs to be in the thesis right now. Make a functioning tool and
  the thesis falls out." *Where it applies:* the thesis is not a criterion of any plan. The soundness conditions of a
  lemma (it terminates, has no side effects, is ghost only) were not answered and stay M4.5f3's record's to decide;
  the separable statement stays a design note (the re-plan of 2026-12-04), not a thesis requirement.
- **Item 9. Ghost values in C++ syntax** (sequences, a predicate's value parameters, VeriFast's pattern binders
  `nodes(n, ?vs)`, for which C++ has no form; Appendix A of `internal/upstream/attribute-registration.md`), and
  whether M4.5f3 needs EDG fork work (ghost variables and fields need spec-only entities, requirement R7, which the
  series does not implement). **The owner:** "We need to explore the space. If we need to implement additions to EDG
  fork that's completely fine." *Where it applies:* M4.5f3's planning surveys the design space before choosing a
  form, and may plan fork commits (under invariant 5 and records 0009 and 0066: small commits with tests on the
  fork's `cerastes` branch, kept upstreamable). Its size (`plan.md`: 1, likely 2) is set at its planning on that
  scope.
- **Item 10. Zero-terminated strings of unknown length** (M4.5f3's record decides; the notes' alternatives were a
  recursive predicate or a built-in notion such as a ghost length with permission over the range). **The owner:**
  "Magic wands handle data structures of unknown size." *Where it applies:* M4.5f3's record and M4.6: wands are the
  owner's direction for a buffer of unknown length; the planning shows the encoding by a spike before the record
  fixes it. The survey of the same day found no tool that uses a wand for a contiguous buffer (`references.md` §8,
  item 3); told to the owner.
- **Item 11. How much functional correctness M4 should claim for the prelim** (the consumer rule limits content
  specifications to `strlen`, `memcpy`, `memcmp` and three ports). **The owner:** "Again dont worry about the thesis
  or prelim." *Where it applies:* no planning question weighs the thesis or the prelim; scope follows a functioning
  tool, under the consumer rule as it stands.

**After the survey (asked in the conversation, 2026-12-08; `internal/notes/references.md` §8):**
- **Strings: wands only, or wands and a quantified-permission range?** As asked: the survey found no tool that uses a
  wand for a contiguous buffer; VerCors and Gobra use quantified permissions over `[0, n)` with a length term, as
  cerastes's own range atoms do; recommended: spike both. **The owner:** "If wands for strings of unknown length
  don't work then we can follow what other viper front ends do. If it does offer benefits we should pursue that
  route." *Where it applies:* M4.5f3's planning spikes wands for a buffer of unknown length first; if they work and
  offer benefits, that is the route; if not, the record follows the other front ends (quantified permissions over a
  range with a length notion).
- **A deeper fold on demand** (Klose & Müller's recursive fold rule): in the running M4.5f5 or later? Recommended:
  later. **The owner:** "We should not disturb the running session." Then, asked whether it is worth doing in
  M4.5f5's later sessions: "I just meant don't want to distrub the currently running session? I think this is a
  performance enhancement and should go in its own row." Answered: not in M4.5f5 at all (its approved size, record
  0073 item 8's rows under every later audit, and wands adding folds inside `package` scripts in M4.5f3), and it
  is a change to the annotation burden and to which programs are refused, not a speed-up. *Where it applies:* a new
  flat row **S13 Deeper automatic folds**, after M4.5f3 (recommended; the owner may move it), its notes
  `internal/notes/s13.md`; `plan.md` gains the row at the next planning session.

**Not answered (no decision waiting):** the list's lines on M4.7 (whether the check that a pointer satisfies a
function type is built as M6's per-instantiation obligation's forerunner) and on S10 (what evidence of soundness to
seek), and its thesis-level questions, which items 8 and 11 answer in kind.

## M4.5f5 session 1 (2026-12-08): settled by the orchestrator (with the advisor) for the owner's review

Each is fail closed (an ordinary error, a refusal or an internal error, never a wrong "verified"), unless it says so.
- **S59 (r)'s unheld-argument twin was outside its table** (three errors where the table said the `permission` row
  alone). The advisor read the fixture as mis-designed (nothing excluded `q == t` or `q == NULL`); the rerun with
  `requires(q != NULL && q != t)` gave the row alone: (r) took its Expected branch with a corrected twin; no owner
  question. Record 0073 item 10 gained one sentence: a second call on a subtree a first call consumed reports the fold
  on demand's row and `termination` at the one call (one cause, two errors at one line, as 0071 item 4's precedent).
- **No lint text rule for the pair, sibling, liveness and payload rows** (record 0073 items 6 and 16 amended after
  Audit AL): they are `assert` rows, which record 0067 item 3 keeps out of the lint's text rules; their presence is
  `viper_mutate.py`'s on the twins (Part A: each row killed in its twin but the per-link liveness row, which no C
  program can fail alone), and Viper's own fold and exhale stand behind each (Audit AL reproduced: the report becomes
  Viper's own fold or precondition failure, `internal`). The plan's §2 item 6 had "the lint's pair rule" in the same
  commit; it is not built. The later instance's null fold IS a lint rule (positive identification).
- **Part A's mutation lane was sampled** (`--max-per-class 2`; 216 + 406 + 374 targeted mutants of 2216): the full
  lane is about 6 hours on this workstation (about 60 s per tree mutant under `--exhaleMode=2`). The 11 unkilled new
  groups each have a reason (`internal/pending/m4.5f5/s1/mutation/`).
- **An `owning` pointer to an integer beside a link names Part P** (Audit A note 4; the record's "Inside the row"
  rule), not M8.
- **Test-strength fixes after re-read A-2 got no further auditor round** (a self-test case's text check, two twins
  isolated, header comments): verified by their runs and the final proofs.
- **Session 1 closed on Commit 1** with hours left (the advisor: Commit 2 waits on the owner's answer to the Flips
  question, the box's uncapped window ends 05:00 UTC, and the orchestrator's context showed strain). The plan's
  "a part not started by hour 10 opens the next session" was not needed.
- **Answered by the owner at the close (2026-12-09, 00:38 UTC, the question dialog):**
  - **Test cases the Flips did not name** (fail closed): "Rule for the row (Recommended)": a VIR self-test case or a
    lint test case whose asserted refusal a record 0073 item lifts is retired with the commit that lifts it and
    replaced by a positive case plus a twin that stays refused, each listed in that session's status entry; rejection
    pins in `tests/` stay as before (only the Flips the plan names). This covers the four found at Step 0: the VIR
    self-test case `listpc_loop_handover_of_a_block_site_whose_closure_holds_a_list_leaf_refused` (Commit 3), the lint
    cases D5 and A1 (Commit 2) and L6 (Commit 3, if Part L's emitted form matches it).
  - **The Viper lint's plain-contract permission hole** (not fail closed; older than M4.5f5): "Home it in S9
    (Recommended)" (`internal/notes/s9.md`, the block "Added by M4.5f5 session 1").

## M4.5f5 session 2 (2026-12-09): settled by the orchestrator (with the advisor) for the owner's review

Each is fail closed (an ordinary error, a refusal or an internal error, never a wrong "verified"), unless it says so.
- **Record 0073 item 11 built at every position where such a call may stand alone** (edg-backend's question Q1 at
  Part B): its first sentence ("an argument `v->m` ... is read as a local the reader makes") does not restrict the
  call's position and question 566's answer was "both built", while its last sentence said "any other argument or
  position is refused as today". The orchestrator read the first sentence as the rule: `f(t->left)` is rewritten as an
  expression statement, a local's initializer, an assignment to a local and a returned value, besides the store
  `t->left = f(...)`; the record is amended (Audit B issue 3). Cost: one test family per position (done).
- **A written instance measure on a function in no recursion cycle is refused** (deviation D-1; M8, pinned:
  `negative/own_tree_reject_measure_not_in_cycle.c`): no consumer; the record speaks only of functions in a cycle.
- **Item 11's store whose call comes from a macro expansion (`t->left = ID(t->left)`) and an argument spelled through
  an accessor macro (`id(LEFT(t))`) stay refused** (deviations D-2, D-3; M8, pinned:
  `negative/own_tree_reject_store_from_macro.c`, `own_tree_reject_callarg_from_macro.c`; the second is older than
  this session). The re-read of Audit B noted that a user will meet both: an owner question at the close.
- **Added expect rows after a new test's first run** (question 498's precedent, as question 160 covers a corrected
  line or a neighbouring category only): `negative/own_tree_callarg_clear_unowned.c` and
  `own_tree_callarg_store_loop_unowned.c` each register a `lifetime` beside the `permission` at the store (one cause,
  as `own_list_store_unheld.c`); `negative/own_tree_result_nonnull_right_unset.c` registers `uninitialized` and
  `permission` at the return (one cause: the unset link). Nothing weakened.
- **`viper_mutate.py` gains the class `measure-dropped`** (the test-mutator's harness): the plan's proof "each new
  check row killed" could not cover item 10's `decreases PL(p)`, which is no `assert` row; the class drops the
  caller's head clause in each termination twin (30 of 30 killed); Audit BL read it twice.
- **The lint admits a fold on demand over the literal `null` inside a loop**: the encoder writes it for `f(NULL)` in a
  loop (a Part B twin met it); the base lint refused it for a list too (an old fail-closed gap); a fold of `P(null)`
  holds nothing; Audit BL's third pass read it (`internal/notes/s9.md`, the block "Added by M4.5f5 session 2").
- **Part L's two mis-predicted pins** (Audit L, the advisor; neither file was ever committed, so no approved
  expectation changed): `negative/own_list_loop_ordinary_local_holder.c` claimed the listed `lifetime` of a holder the
  function holds otherwise than by a `requires` site; true, but its NULL head made the load's row trivially true and
  it verified (on Commit 2's binary too): its program now loads a non-null head (the auditor's `lh_nonnull_load.c`),
  `error lifetime` kept. `own_list_loop_ordinary_local_copy.c` claimed that a local copy of the head used in a loop
  stays `lifetime` (spike S59 (l)'s fixture); the tool frames the copy as an ordinary heap place and verifies it,
  soundly (Audit L: every variant that frees, stores, hands over or reads a freed node through it fails, on both
  binaries): the file is withdrawn, not re-expected; `own_list_loop_ordinary_loads_head_alias.c` gets a twin from the
  auditor's `p13_copy_read_freed.c`. Filing a `verified` version of the local copy is left for the owner's review
  (default: leave it unfiled). Record 0073 amended ("Not built" for D6, the S59 (l) facts row, item 16).
- **Part L's first-run corrections beyond question 160** (new tests; one cause each; fail closed, reproduced by Audit
  L): `negative/own_list_loop_ordinary_frees_head.c` and `own_tree_loop_ordinary_frees_root.c` register six rows (three
  `invalid-free` at the free, two `permission` at the return, a `leak`) where one was pre-registered;
  `own_list_loop_ordinary_stores_head.c` registers two `permission` at the return and a `leak` (no row at the store);
  `own_tree_loop_ordinary_two_link_leaves.c` went from `error lifetime` to `rejected cerastes-unsupported_statement` at
  the loop (a tree node's own link makes the loop a predicate loop; the reader refuses it), and the listed `lifetime`
  of two link leaves is pinned by the new `own_list_loop_ordinary_two_link_leaves_pair.c`.
- **Item 15 rewords the call row only**: the two stale probes `scripts/testdata/predicates/probes/audit_cl_r08` and
  `_r10`, which the plan's F3 named, hold only record 0071's old LOOP row text and stay byte-identical.
- **Record 0073 item 13 narrowed to an ordinary loop not nested in another loop** (Audit LL; this narrows the owner's
  answer Q-1, so it is also an owner question in the handoff): Part L gave an inner loop its own leaf place with its
  snapshot inside the enclosing loop's body, a form no audit, test or lint rule covered (the lint refuses it: decision
  0045 item 14); gated off, a nested loop keeps Commit 2's `lifetime` (pinned:
  `negative/own_list_loop_ordinary_nested_loads_head.c`; the outer loop keeps its place:
  `own_list_loop_ordinary_nested_outer_keeps_place.c`). Widening is about two hours (a lint rule, tests, an audit).

## M4.5f5 session 2's close (2026-12-09): the owner's answers to the session's five questions

**Asked in two question dialogs at about 5:40 AM ET on 2026-12-09**, after the close-out commit `219c7e33` (the
questions as asked are its handoff §8). Every option of every question was fail closed (a refusal or a false
`lifetime`, never a wrong "verified").
- **1. A link argument through a holder** (record 0073 item 11). `tree_dispose(s->root);` for a holder
  `struct set { CERASTES_OWNING struct tree *root; }` is refused (`unsupported_expression`, M8, older than the
  session); the workaround is a local. *Options:* build it in session 3 beside Part C (recommended: the reader reads the
  holder's member into a local as it does a node's link, about an hour with tests and a scoped re-read); leave it in M8.
  **The owner: "Build in session 3".** Record 0073 item 11 is amended before the code.
- **2. Item 11 through a macro.** `t->left = ID(t->left);` (a call from a function-like macro) and `tree_dispose(LEFT(t));`
  (an accessor macro, older) are refused and pinned. *Options:* build both in session 3 (about an hour); leave them in M8
  (recommended: no consumer). **The owner: "Leave in M8".** The pins stay.
- **3. A void function called through a function-like macro** (outside this row, older): `#define NOP(x) nop(x)` then
  `NOP(1);` is refused in any program with two errors; no test pins it. *Options:* a small fix in session 3 as its own
  commit (recommended: the reader's expression statement peels the macro wrapper around a void call; a test pair; a
  scoped re-read; under an hour); a row of its own; leave it. **The owner: "Small fix in session 3".**
- **4. Nested loops that read a structure's first node** (narrowed Q-1; record 0073 item 13 as narrowed at Audit LL: an
  inner loop reports `lifetime`, pinned by `negative/own_list_loop_ordinary_nested_loads_head.c`). *Options:* build it in
  session 3 (a lint rule for a snapshot inside the enclosing loop's body, which decision 0045 item 14 refuses today; a
  test family; an audit round: about two hours); leave it in M8 (recommended: no consumer). **The owner: "Build it in
  session 3"** (against the recommendation). Record 0073 item 13 (and decision 0045 item 14 for the snapshot) is amended
  before the code; the pin is retired and replaced by a positive case and a twin (the owner's rule for the row).
- **5. The verifying local copy** (`struct node *n = s->head;` before an ordinary loop that only reads `n`; it verifies,
  soundly). *Options:* leave it unfiled (recommended); file a `verified` test. **The owner: "Leave it unfiled".**

## M4.5f5 session 3 (2026-12-09)

- **Q-s3-1. The store through a holder** (record 0073 item 11; asked in the question dialog at 13:26 UTC, 8:26 AM ET,
  with a push notification first). Fail closed either way. The owner's item 2 at session 2's close was the argument
  `tree_dispose(s->root)` through a holder `struct set { CERASTES_OWNING struct tree *root; }`; its twin, the store
  `s->root = tree_insert(s->root, v);` (and `s->root = tree_new(v);`), is refused at the call today ("a call ... that
  is not a statement of its own", M8; the workaround a local). *Options:* build both (recommended: the same
  rewriting, about 20 minutes more, audited in Audit C; `set_add` on the Memory page meets it); the argument only, the
  store pinned (M8). **The owner: "Build both".** Record 0073 item 11 amended before the code.
- **Q-s3-2. Payload structures with an array member or a structure member held by value** (record 0073 item 1; asked in
  the question dialog at about 17:34 UTC, 12:34 PM ET, with a push notification first; it blocked Commit 5). Fail
  closed either way. The encoder admitted both shapes (Silicon verifies them) by item 1's "a structure ... that a block
  site can cover today"; the Viper lint refused both, a self-test case had the array shape (check.sh would go red); no
  consumer of the row has either. *Options:* refuse both at the member, M8 (recommended: about 40 minutes; a record
  with a fixed buffer such as `char name[16]` cannot be a payload until M8); build both in the lint (about 1.5 hours).
  **The owner: "Refuse both, M8".** Record 0073 item 1 amended before the code.
- **The owner's standing rule (2026-12-09, 18:09 UTC):** "In the future if it's more than 15 minutes waiting on me for
  an answer just proceed with the recommended one and log it" (a question unanswered after 15 minutes gets its
  fail-closed recommendation, built and logged here for review).
- **Settled without the owner in session 3** (with the advisor where noted; each fail closed):
  - Item 1's peel narrowed to the calls the base wrapped (re-read I1: a same-line macro argument and a `-D` macro keep
    the base's behaviour; no regression); object-like macros and a call written as a later-line macro argument are
    peeled too (the same IL shape; the base wrapped them).
  - Part C: the marked-member refusal over a mutual cycle restricted to cycles through another structure (the plain
    node test would flip the verified `own_list_marked_holder_uncovered.c`, a listed limit); `check.cpp`'s unreachable
    by-value site kept as defence in depth; Audit C's payload-beside-links test moved to Part P (no pin before its part).
  - Item 3: a vacuous self-test pin tightened to the name an inner place has (Audit I3 issue 2; Viper unchanged).
  - Part P: a `char` payload is one object (strings stay M4.6 at the allocation); a marked payload reported once, at
    the link; `cerastes_owns` and `cerastes_reads` of a payload member refused, M8 (the consumer rule; Audit P issue
    5); `cerastes_owns(*e->val)` in a contract pinned as a listed limit (fails closed with `permission`), not fixed;
    `cerastes_owns_block`/`cerastes_live` of a payload member in a loop invariant left accepted and pinned (sound;
    handoff §8); the lint admits the exact `__int128`/`unsigned __int128` ranges.

## M4.5f5 session 4 (2026-12-09/10)

- **Q-s4-1. `cerastes_owns_block` and `cerastes_live` of a node's payload member in a loop invariant** (handoff §8 of
  session 3, asked again in the question dialog at 22:50 UTC, 5:50 PM ET, with a push notification first). Not a
  soundness question: the form is accepted through older rules (decision 0055's block site, record 0045's places);
  session 3's re-read found it sound in four probes and pinned it (`tests/memory/own_payload_loop_invariant_block_site.c`
  and its twin); `cerastes_owns` and `cerastes_reads` of the same member are refused (M8), with a text that said "no
  atom names it". *Options:* (a) keep it accepted (recommended; the refusal text reworded to name `cerastes_owns` and
  `cerastes_reads` only); (b) refuse it too (M8), about 30 minutes. **The owner: "(a) Keep it accepted".** The two
  refusal texts now end "`cerastes_owns` and `cerastes_reads` do not name it"; the Memory page names the accepted form.
- **Settled without the owner in session 4** (each fail closed; with the advisor where noted):
  - The consumers (F) and (E) stay under session 3's names, `own_nodes_folders.c` and `own_payload_records.c` (their
    bodies are port.md's verbatim), not the plan's `own_tree_folders.c` and `own_list_records.c`: no duplicate filed.
  - The literal NULL argument's map text ("the whole allocation `NULL->rec` points to", re-read P note 7) not reworded:
    it would change 72 lines of existing maps, a stop rule of the plan, for a row that cannot fire (advisor).
  - The 36 refusal texts reworded only as string literals (no `node_phrase` call), the wording approved by the
    orchestrator: "a list, a tree or other nodes", "a node", "over the same nodes", "points to no node, beside a link
    to a node" (advisor: classify first; all 36 were reachable by any node).
  - The M4.8 refusal text of a site over a node with a payload left off the Error messages page, whose scope is
    verification errors (refusals are on the Memory page and Verifying's "What is not supported yet").
  - `own_nodes_folders_wrap_inner_reused.c` reshaped after its first run (the reuse moved after `folder_dispose(b)`;
    `expect:` L95 to L97, the reason in its header; question 160): the first shape gave a second, consequential error.
  - Audit D's should-fix 1 (a test pair for `cerastes_live` of a payload member in a loop invariant) taken without a
    re-read: the two files are the auditor's own probes V7 and V8 with headers added (the bodies compared: identical,
    but for a comment `// <- here` at the twin's error line). Its
    should-fix 2 (an unmapped Silicon error beside the right `termination`, pre-existing, fail closed) left to M4.5f3
    and asked at the close (handoff §8). Its notes 3 (no rejection case for a `void` payload member, unreachable from C)
    and 4 (no `_fixed` example for a shared payload; the page's fix verifies) not taken.


## The planning of M4.5f3 (2026-12-10): the handoff's question and questions 570 to 579

**How it was asked.** A planning session in plan mode (Fable), in five question dialogs; every option of every
question was fail closed and said so. The owner's opening direction for the row: "I believe that this milestone
will need to make changes to EDG to support our ghost sequence syntax. Your goal for the ghost sequence syntax is
that is as close to idiomatic C++ as possible, and that it is ignorable my non-cerastes compilers like we have the
the attributes. Otherwise if someone adds these ghost sequences to their code for verification, they will then have
to remove them to work with a normal compiler which is not good". The facts behind each question are in
`internal/pending/m4.5f3/planning/` (`spike-seq.md`, `spike-wand.md`, `spike-str.md`, `syntax.md`, the surveys and
the two cold reads). The owner's answers are the options he chose, quoted by their labels.

- **The spikes, during planning.** Asked whether the planning may run its spikes at once, writing scratch files only
  in the session scratchpad (plan mode allows edits to the plan file only), or plan them as session 1's Step 0.
  **The owner:** "Run them now (Recommended)". *What happened:* the three spike agents would not write under plan
  mode on a relayed approval (one did, after a second message); the planning session ran the wand and sequence
  spikes itself. Nothing in the repository changed before the plan's approval.
- **570. The unmapped Silicon error at an instance measure** (the handoff's §8 question of M4.5f5 session 4; fail
  closed: exit status 3 beside the right `termination`). **The owner:** "M4.5f3 takes it (Recommended)". *Where it
  applies:* record 0074 item 20, Part M.
- **571. The row's cut.** As asked: sequences (2 sessions, likely 3), magic wands for a walk that keeps its
  structure (2, likely 3, after a planning of their own; spiked: they work, an un-applied wand hides a leak from
  today's rows, a value on the wand needs a user form not yet designed), lemmas; 4 to 6 sessions against the row's
  1 (2). **The owner:** "Sequences now, wands a new flat row (Recommended)". *Where it applies:* the new row S14
  (`internal/notes/s14.md`); `push_all.c` and the kept walk's pin go there.
- **572. Ghost locals and ghost statements: the syntax, and whether they are built.** As asked: a sequence needs no
  new syntax and no EDG change (a type of `<cerastes.h>` in `pure` functions and contracts; compiled natively and in
  today's EDG); no port needs a ghost local, a value parameter or a binder; the one construct that needs an EDG
  change is a ghost declaration in a body, `[[cerastes::ghost(…)]];`. **The owner:** "Fix the syntax now, build with
  its first consumer (Recommended)". **Superseded by 577.**
- **573. The spelling of the sequence type.** As asked: the C spelling `cerastes_seq(T)` with function-style
  operations is needed in any case (every `.c` test runs in both languages); the idiomatic C++ spelling is a class
  template `cerastes::seq<T>` (`size()`, `s[i]`, `s + t`, `first(n)`, …), which M4's back end cannot read (classes
  are M7): one more session and audit round. Recommended: the C spelling now, the class in M7. **The owner:** "Both
  now". *Where it applies:* record 0074 item 12, Part X.
- **574. Lemma functions, and the termination limits.** As asked: no port needs a lemma (`reverse.c`'s two follow
  from Viper's sequence axioms; `push_all.c`'s four are segment lemmas the wand rule replaces); an inductive fact
  can be a recursive `pure` function with the fact as its `ensures`; the three termination limits and D5 are not
  kept walks. Recommended: no lemma construct, the limits to M8. **The owner:** "Build `[[cerastes::lemma]]`
  functions now" (the option said: the limits go to M8). *Where it applies:* record 0074 items 16 to 18, Part L; the
  marker became the attribute `ghost` under 577.
- **575. The lint and sequences** (record 0067: a new token is a decision; the bracket gate is never weakened
  without the owner). As asked: every sequence operator in one fixed prelude block of wrapper functions, a sequence
  elsewhere only as the type name `Seq[Int]` and applications of those. **The owner:** "Admit the type name and the
  fixed prelude block (Recommended)". *Changed by the planner after the first cold read, within this answer:* the
  question said three wrappers carry their bound checks as preconditions; they are total instead, as every prelude
  function is, and the bound checks are explicit rows (record 0074 item 5): the user sees the same error, and
  Silicon's own check never fires.
- **576. A predicate's value parameter and binders.** As asked: `plan.md`'s row said the ports need them; a
  sequence-valued getter with `cerastes_old_value` states every contract instead. **The owner:** "Not built: getters
  instead; M8 (Recommended)".
- **577. How a lemma is written, after the native check failed.** As asked: a lemma as an ordinary function fails
  gcc's and clang's `-Wextra` (an unused parameter once the annotations vanish); the whole lemma as a macro's
  argument leaves nothing natively and needs no fork change, but its raw attribute form is not ignorable; a
  definition inside the attribute at file scope is, and needs fork work (the same as the deferred ghost
  declarations plus the file-scope part: about two sessions). Recommended: the wrapping macro now. **The owner:**
  "Do the fork work in this row". *Where it applies:* record 0074 items 13 to 15, the fork lane, Parts E and G;
  ghost locals are built with it.
- **578. The prelude's eighth function** (`sq_in`, the element range, a quantifier inside the fixed block). **The
  owner:** "Yes, eight functions in the one fixed block (Recommended)".
- **579. Which EDG commit the row pins.** As asked: the fork's `cerastes` holds an unpushed merge of 150 upstream
  commits that flips three `expect:` lines (`#pragma GCC diagnostic`), touches record 0017, the walker goldens and
  three suite cases, and was assigned to M5b; the series can instead be built on today's pin, merged into `cerastes`
  and pinned at its own tip. **The owner:** "Series on today's pin; the upstream move stays M5b's (Recommended)".
  *Where it applies:* the plan's §0 and Part E; `internal/notes/m5.md`; a recorded departure from `CLAUDE.md`'s
  "bring the fork up to date at session start".

**Settled by the planner and shown to the owner with the plan (approved with it; for review):** the two macros
`CERASTES_LEMMA( … )` (file scope, it carries the `;`) and `CERASTES_GHOST( … );` (a body), both the attribute
`ghost`; a ghost statement stands directly in a block (unbraced under an `if`, gcc sees an empty body); a lemma
calls itself and lemmas defined before it (mutual recursion: M8); a ghost local is an integer or a sequence (no
pointer, array or qualified one); the fork makes any use of a ghost name from real code an error, `sizeof` included
(without it a ghost local that shadows a variable changes what erased code means: the second cold read's blocking
item 1); the port's `seq_sum` is written total, because a getter's facts are not known where a contract's
well-formedness is checked (probed: `syntax.md` §4); the plan's size (48 KB against 40 KB) with the alternative on
offer, not taken up at the approval. **The plan was approved** by the owner on 2026-12-10.

## M4.5f3 session 1 (2026-12-10)

- **Q-s1-1. The `decreases` line of a LOOP with an instance measure and record 0074 item 20** (probe P91 (c) outside its
  table; fail closed either way; narrows the owner's 570). Open: handoff §8, default (a) a method's line only.
- **Settled without the owner in session 1** (each fail closed; with the advisor where noted; for review):
  - The element type of a sequence is an integer type that is not `bool` and not an enumeration (no consumer: refused,
    `sequence`, M8); the element's own qualifiers are not part of the sequence (record 0074 item 1).
  - The VIR forms: eight `Expr` kinds; `SeqLen` of type `size_t` with an exact flag the reader sets only for a direct
    comparison operand, a whole measure component, or the index or count of `_at`, `_take`, `_drop`, identified
    positively by `check.cpp`; every other length gets the `conversion` row at the node (items 6, 11).
  - The prelude's `sq_in` quantifies over membership, not over an index (S60 (a): the index form made a matching loop).
  - The `typeof` copies of the macros' operands (P91's finding after the advisor's question): item 2's narrow excusal by
    shape and position, also in a `pure` body (advisor); R4a knows the four `cerastes_seq_*_` routines by their reserved
    names (Audits A and A2r); the same older gap for `cerastes_forall` and `cerastes_old_value_` stays (M8, notes).
  - A lookalike of the sequence type (a `const` tag, a C++ `noexcept` or `warn_unused_result` routine type) is refused
    as any function pointer (Audits A, A2r, A4r); `extern "C"` is the header's own type in Clang emulation mode.
  - The implied element-range rows: `precondition` at an application, `postcondition` at the function's `return`; an
    `_of` element whose conversion fails gives both `conversion` and `postcondition` at one line (Audit A, note 6).
  - A2's header additions stand at the end of `<cerastes.h>`, so no existing line of the header moves (Audit A1, N11).
  - The rejection text of `reject_pure_returns_pointer.c` now names a sequence among a `pure` function's results (tag,
    line and `expect:` unchanged).
  - The Flips' lists: F3's rule found two more files (`pred_loop_reject_instance_loaded.c`, `_twice.c`) whose refusals
    stay (not a stop); F2 covers methods and loops only (a getter's own measure is held under its unfolding).
  - The fork: `ghost` is registered as `(D)` with the targets `r|v|s` (the target `0` is invalid); `[GH #?]` stays until
    the owner files issues; the series' refusal of a ghost local of a class type that is not trivial is measured against
    `cerastes::seq<T>` in session 2, before the merge.
  - **Timing (advisor):** the fork lane built item 14's clean series in session 1 (planned for session 2), locally, with
    no box suites, merge or push (deviation D1); session 1 closed after Commit 1 rather than starting Part B (Part B
    shares the worktree and moves the full check out of the box's uncapped window).

## M4.5f3 session 2 (2026-12-11): settled without the owner, for review

Every one of these is fail closed; none changed an existing `expect:` line or golden file. The record is
`internal/decisions/0074-ghost-sequences-and-ghost-code.md`; the details are in `internal/pending/m4.5f3/s2/`.

- **Q-s2-1. The fork series refused every ghost local of `cerastes::seq<T>`** (its class refusal required a trivial
  class; the class has declared constructors), and a block-scope `static` ghost local with a dynamic initializer
  crashed EDG's C generator (freed memory). *Settled by the advisor:* record 0074 item 14 (vii) a class type is
  accepted exactly when its destructor is trivial (constructors of any kind; a construction lies in the variable's
  own initialization statement, which no generator emits), and (viii) a block-scope spec-only variable that is not
  automatic is an error; two commits on `cerastes-ghost` (`a3c80c9391`, `01eea56abd`), both checked under a
  freed-memory detector. The narrower rule (an empty class only) was not taken: it might not survive P92.
- **Q-s2-2. Item 10's two instances of one user predicate, as built.** The session's runs found (a) the back edge's
  leak rows still bounding each instance at `write`, a false `leak` on two empty lists, and (b) the pair row and the
  counted row reporting one cause twice on two paths (`tests/memory/negative/pred_loop_pair_back_edge.c` gave two
  `permission` errors where its `expect:` line names one). *Settled by the orchestrator, inside item 10, keeping
  every F3 outcome:* the leak rows count the pair as the held row does, and the pair is checked by one assertion with
  one text (Silicon then reports one error per line; the driver removes a repeated rendered error). Record 0074 item
  10 amended twice.
- **Q-s2-3. A value clause's sequence equality, narrowed.** The plan let a clause hold `==`/`!=` of any sequence
  expression without `_at`, `_take`, `_drop`; the checker built only a getter application on the link against another
  or against `cerastes_seq_empty(T)`. *Settled by the orchestrator (consumer rule: the ports' clauses are a length or
  none):* record 0074 item 3 narrowed; `_of`, `_concat`, `?:` and every other operation in a clause refused by the
  reader (`sequence`, M8), pinned.
- **Q-s2-4. A correct sequence getter can end in exit status 3** (Audit B's issue 2: Silicon's "Could not resolve
  expression sq_empty()" warning on a `pg_` function, accepted by both readers for `pf_` only). *Settled by the
  advisor:* a listed limit (record 0074 item 8; `internal/notes/m8.md`), not a driver change: widening needs the
  recursive arm of record 0062 item 11's argument traced (record 0069 item 8 left it open), and a default that is no
  function application needs a lint shape beyond your answers 575 and 578. No port meets it; an exit 3 cannot be a
  test's expected outcome, so it is pinned by record and note only.
- **Q-s2-5. Audit F's six blocking findings in the fork series** (none reaches `cerastes verify` today). *Settled by
  the advisor:* not a stop (none goes beyond item 14: B1, B2, B3, B5, S3 and S5 are the series falling short of 14 (i)
  and (iv) as written; B4, B6 and S1 are new refusals that fail closed, as (viii) was); record 0074 items 14, 15, 16
  and 18 amended before any fork code; a fresh fork agent fixes them in order, B5's shape reported before it is
  built (fallback: narrow 14 (iv), close it on the cerastes side, M5); the pin move waits for a clean re-read.
- **Q-s2-6. `sum_full.c`'s length bound** (Audit P's S3: a bound on the two sum functions alone also verifies and is
  closer to VeriFast). *Settled by the orchestrator:* the bound stays in the predicate and on `stack_push`, as the
  plan's S60 (b) chose and your answer 550 chose for `sum.c`; the port's header says the alternative exists.
- **Q-s2-7. Audit F's B5, hiding by lookup** (a set of ghost overloads that real code's lookup finds and overload
  resolution rejects changes a SFINAE or requires-expression result silently). *Settled by the orchestrator, inside
  the record's planned fallback, after the fork agent's measurement:* the fork's small fix (an overload set whose
  routines are all spec-only is refused outside spec-only code, as a single ghost name is) is built; a set that mixes
  ghost and real routines is closed on the cerastes side by item 16's rule (a lemma's name is declared by nothing
  else), and the fork's general rule inside overload resolution goes to M5. Also accepted from the fork agent: (xi)
  refuses statement expressions in spec-only code proper only (cerastes's readers refuse them in contracts with their
  own messages), and (x) refuses ghost code in a lambda's body too.
- **Q-s2-8. Audit F2's N1 and N2** (the re-read of the fork fixes: a ghost operator function in a namespace still hid
  the real operators of the enclosing scopes from real code; B1's check compared source positions, which one macro
  expansion made equal). *Settled by the orchestrator, the same class as Q-s2-5:* record 0074 item 14 gains (xii) no
  spec-only operator function, and B1: a `using`-declaration in ghost code refused by what it is, a redeclaration by
  EDG's redeclaration check, the position comparison kept as a second net (Audit F3, note n4); built in the series and
  re-read (Audits F3, F4); the pin moves only to a tip whose re-read is clean.

## M4.5f3 session 3 (2026-12-11)

Answered by the owner at once, in the session (the owner had asked that the Fable advisor be kept for the audit at
the session's end, so no question went to the advisor first):
- **Q-s3-1. The audits with Fable at 3% of the week.** *The owner:* Audits E and G (and their re-reads) run on the
  soundness-auditor with an Opus override; the commits go in after each; Fable is spent once, at the end, on the
  advisor reviewing the session's audits and diffs.
- **Q-s3-2. Four in-row pins Part G lifts** (`tests/memory/negative/pred_seq_reject_check_getter.c`, session 2's pin of
  a getter in a `check`, whose header named Part G; Part E's `ghost_e_local_macro.c`, `ghost_e_local_raw.c`,
  `ghost_e_assign.c`). *The owner:* retire all four in Commit 5, each replaced by tests of the built form. (The
  orchestrator applied the same reasoning to the two VIR self-test cases `get_apply_in_a_check` and
  `get_apply_in_a_check_reaches_lowering`, replaced by loop-condition cases: for review.)
- **Q-s3-3. A fifth pin item 17 lifts** (`tests/memory/negative/pred_get_reject_application_positions.c`, M4.5f1's,
  home M8: its `@ L30`, a getter in a `check`). *The owner:* delete that `expect:` line and say so in the header; its
  `L38` and `L51` (a loop invariant, a `decreases`) stay.
- **Q-s3-4. The preprocessor channel (UNSOUND; Audit G).** Every annotation macro expands its argument under cerastes
  and is empty for another compiler, so `__COUNTER__` or a `_Pragma("push_macro")` in an annotation changes the
  program cerastes reads and not the one compiled (the `check` form since M2; Part G's ghost macro one more route).
  *The owner:* refuse `__COUNTER__` and `_Pragma` in the program's own files now (record 0074 item 18, "The
  preprocessor channel"), rather than a fork rule or a later row. Built over six rounds: Audits G2 to G6 each found one
  more route (a `-D` macro, a system header by an absolute path, pasting through glibc macros, a pasted macro name, an
  invalid paste that EDG re-lexes, a `## __VA_OPT__` paste re-lexing a raw string, an empty paste operand re-lexing a
  character literal), each closed by a fail-closed change; the sixth round's change (Audit G6's F1) and the lint's and
  harness's last changes were re-read after Commit 5 (Audit G7). What is still open is record 0074 item 18's "Open".
- **Q-s3-8. After a fifth route** (Audit G5: a `## __VA_OPT__` paste that re-lexes a C++ raw string, with no #1665
  from EDG; every round had found one more route through the token scan). *The owner:* one more round, then Commit 5;
  what a later re-read finds is recorded open and unsound (the class is on `main` for every annotation macro since M2,
  so Part G as fixed leaves `main` strictly safer), and the precise rule (EDG reporting `__COUNTER__` expansion and
  `_Pragma` execution to the back end, a fork change) becomes fork work for M5b.
- **Q-s1-1 (handoff §8, from session 1). Item 20's row on a loop's `decreases` line.** *The owner, against the
  recommendation:* the loop's line too, with a hand-made `.vpr` pin and no must-fail C test (record 0074 item 20
  amended); built with Part M.

Settled by the orchestrator without the owner, for review (each in the status entry's deviations):
- **Q-s3-5. A lint-owner in Part G** (the plan's Part G names none): record 0074 item 19 makes a ghost local and its
  assignment an ordinary local's and assignment's, and the lint refused a `Seq[Int]` local; the lint-owner widened it
  by positive identification (Audits GL, GL2).
- **Q-s3-6. Narrowings, fail closed, home M8:** a ghost local of `bool` or an enumeration type (item 15 says "an
  integer type"); `decreases` naming a ghost local; a ghost local inside `cerastes_forall`; ghost code in the
  selected branch of `if constexpr`. None has a consumer.
- **Q-s3-7. The preprocessor rule's widenings beyond the owner's wording** (all fail closed): pasting (a fixpoint over
  the identifiers the preprocessor can form, numbers the front end makes included), the names of tainted macros of any
  origin, skipped groups, unterminated literals read both ways, a leading BOM; EDG's invalid-paste diagnostic #1665 an
  error in `cerastes verify`; identifier runs inside pp-numbers, raw string literals and character literals read as
  identifiers; a `##` onto `__VA_OPT__`, `__VA_ARGS__` or a named variadic parameter refused (the GNU `, ## __VA_ARGS__`
  kept); two tags (`preprocessor_state_change`, `preprocessor_scan_incomplete`); the harness's `// verify-options:`
  accepts `-D`, function-like macros included; a stdin source, already refused, also gets the scan's tag (a harness
  self-test's expected list).
## M4.5f3 session 4 (2026-12-14)

Answered by the owner in the session (each after a push notification, within minutes):
- **Handoff §8 question 1 (from session 3). When is the lone-quote route of the preprocessor channel closed?** *The
  owner:* option (a), a short round at the start of session 4, before Part L. **Handoff §8 question 2. How is a string
  of unknown length encoded?** *The owner:* option (a), the range with the encoder-supplied length (M4.6's planning).
- **Q-s4-1. The round-7 rule and its cost** (UNSOUND before it: Audit G7's lone quote re-split an ordinary string
  through an unchecked paste; probes showed `'ab`, `u8'`, a lone `"` and a quote formed by an earlier unchecked paste do
  too). *The owner:* refuse `## p ##` (a parameter between two pastes) in own files and reachable macros unless both
  outer operands are identifiers written in the list; re-expect `tests/annotations/pp_char_sep_harmless.c` (verified to
  rejected) and the three negative pins' lines; one fix and one re-read, a later route recorded open under Q-s3-8.
  Built as Commit `3e70c9cc` (record 0074 item 18, "The unchecked paste"); Audit G8 (Fable) clean.
- **Q-s4-2. Part E's two lemma pins** (`ghost_e_lemma.c`, `ghost_e_lemma_call.c`, which Part L lifts). *The owner:*
  retire both in Commit 6, as Q-s3-2 did for Part G's.
- **Q-s4-3. Audit L's blocking finding** (UNSOUND in the uncommitted Part L tree only: a prefix before
  `CERASTES_LEMMA(...)` bound to the next real declaration natively). *The owner:* the header anchor now: the macro is a
  file-scope static assertion in both readings, then the ghost attribute under cerastes; the precise fork rule for
  M5b (record 0074 item 13).

Settled without the owner, for review (the advisor's reading where marked):
- **The Part L design** (record 0074 item 16 "Settled before Part L's code", (a) to (g); the advisor): a lemma is not a
  specification function in the encoder's sense, with the reverse sweep's new net (a plan deviation: the plan said
  "`is_spec_routine` without the exemption in contracts"); the name unique over the IL (implicit declarations
  included), but a local or parameter of that name is not refused; lemma locals ordinary declarations (one declarator;
  pointer initializers a variable, a member read or null); no ghost statement in a lemma; every pointer argument a
  variable or null (VIR: `Null` only), integer and sequence arguments free annotation expressions (the il-analyst's
  table of `instance_call_rules`, read by Audit L); `auto` locals accepted (struck from the owed list: the IL keeps the
  deduced type); refused beyond the list: `extern "C"` blocks, GNU attributes on a lemma, multi-declarator locals,
  unnamed parameters, markers, cerastes-written node predicates; the method prefix `f_` with the marker comment
  `// C/C++ lemma`.
- **Accepted beyond the lists, pinned** (the advisor for the first): a lemma whose contract holds the member atom
  `cerastes_owns(n->value)` of an owning-field node (Audit L note 8); `x ?: y` and a compound literal in a lemma-call
  argument; the raw `[[cerastes::ghost(G)]];` and a file-scope `CERASTES_GHOST(G);` as lemma spellings (no anchor; the
  `;` stands in both readings: Audit L2 should-fix 1, recorded in item 13).
- **Listed limits, fail closed or cosmetic:** EDG's warning #550-D on a lemma local read only in a `check`; refused
  forms that print their error two or three times at one line; a sequence operation's row in a lemma's contract
  reported at the lemma's first line (the mutation lane); R9 reached by no program.
- **The lint's two widenings** (the guard copy over any `pf_` argument text; a framing row whose prior holds guarded
  units), proposed by the lint-owner, approved by the orchestrator, read by Audit LL.
- **Pre-existing, noted for M5b:** a file-scope attribute-declaration the IL does not keep (`[[omp::directive(...)]];`
  verifies; Audit L2 finding 2); EDG's paste rescan accepts `0x1'a'` (Audit G8 note 1); the fork's spec-only name rule
  is order-dependent in C (implicit declarations).
- **Part M** (record 0074 item 20; Commit 7): the lint's committed maps of `scripts/testdata/predicates` gain item
  20's rows by splice (the encoder's new rows added to the committed rows), not by whole regeneration (a whole map
  would rename absolute vlibc paths to the regenerating worktree's and reword older rows of the `payload_*` fixtures);
  the lint admits the second row and does not require it (a dropped row leaves Silicon's error unmapped: the driver's
  exit 3, fail closed); the lint refuses a line that already holds one of its own placeholders (`__C<k>`, `__D<k>`:
  Audit M's second finding; `__U<k>` as a precaution).
- **Outside the plan:** the GCC 15 build fix (`eced8001`: the nightly CI's GCC profile had failed to build since
  session 3's merge; its fail-fast cancelled the macOS profile, so the preprocessor rule has not yet run on Apple's
  headers).

## M4.5f3 session 5 (2026-12-15)

Answered by the owner in the session (after a push notification, within minutes):
- **Handoff §8 question 1 (from session 4). May a lemma be written without the macro's anchor?** (not shown unsound;
  the acceptance rested on measured prefixes). *The owner:* option (a), refuse a lemma not spelled `CERASTES_LEMMA(...)`,
  the four affected tests re-expected. Built as `fe215dc8` (rule R10: the ghost attribute's token originates in the
  header's `CERASTES_LEMMA` replacement text and the anchor's static assertion stands at its position; record 0074 item
  13, "Superseded in session 5"); Audit R10 (Fable) sound.

Settled without the owner, for review (the advisor's reading where marked):
- **A program's own macro that wraps `CERASTES_LEMMA` is accepted** (the edg-backend's design, the orchestrator's
  decision): the header's replacement list is the anchor then the attribute with nothing between, so a prefix in or
  before the wrapper binds to the anchor in both readings; Audit R10 attacked nested wrappers, a wrapper holding a
  harmful prefix (a native error: fail safe) and a header boundary: sound. `#define true 1` before the macro is
  accepted too (the same tokens in both readings); a redefined `static_assert` is refused.
- **No must-verify test of a prefix that EDG accepts and every native compiler refuses** (`[[deprecated]]
  CERASTES_LEMMA(...)`): it cannot be `native-ok`; the refused hand-written form is pinned.
- **Six `twin:` lines retargeted** to the new wrapped-lemma tests (a twin target must verify; the two lemma spellings
  they named are rejections now); expect lines untouched.
- **The lint's comparison of the rows above a lemma call (Audit MR note 7) set aside for S9** (the advisor): rule G6
  was built and audited (Audit LC: false refusals of the encoder's output for verifying programs in three shapes no test
  held, holes in four classes); not committed; the gap stays fail closed as before (`internal/notes/s9.md`).
- **Audit D's should-fix findings taken on the pages without a re-read** (text corrections taken from the audit's own
  probes: other attribute spellings are refused, the front end's error numbers, four tags, the preprocessor rule's
  residue, the file-scope attribute-declaration not checked).
- **The fix of a sequence row's position in a lemma's contract deferred to the owner** (the advisor: it moves the
  pin `lemma_ensures_at_end.c`, outside the Flips): handoff §8.

## M4.5f3 session 6 (2026-12-15)

Answered by the owner in the session (the question dialog, each within minutes):
- **Handoff §8 question 1 (from session 5). May session 6 move the pin of a sequence row's position in a lemma's
  contract?** (fail closed either way). *The owner:* (a), fix it before Part X. Built as `a79d01a1`; the pin
  `lemma_ensures_at_end.c` re-expected from line 11 to line 13.
- **The same fault in a lemma's body: widen the fix?** (fail closed; 13 more existing tests' maps move, no `expect:`
  line). *The owner:* widen it to the body (`a79d01a1`, with item 6's conversion rows too, which the answer's "every
  sequence row" covered).
- **Part X: add a one-argument `s.subseq(i)` (from index `i` to the end)?** (fail closed either way: without it, the
  class's tail needs a stated bound on the size). *The owner:* add it (record 0074 item 12).

Settled without the owner, for review (the advisor's reading where marked):
- **P92's outcome taken only after a follow-up probe** (the advisor): P92 found every use positively identifiable but a
  copy, which EDG folds into an aggregate constant whose source lies only in a field documented as the front end's
  own; P92b showed that declaring the copy constructor and copy assignment (never defined) makes every copy a call of
  the header's routine (0 folded constants against 76): row 1 of the plan's table literally, record 0074 item 12 (a).
- **P92's header choices** (all between fail-closed alternatives; the advisor's condition: a literal row 1): member
  templates over the integer types for the index and count parameters (no conversion the C spelling lacks); an
  element constructor over exactly the integer types (`bool` included, accepted as 0 or 1, where `cerastes_seq_of`
  refuses a `bool`); a constrained conversion in (no null constant converts); no class-level constraint on `T` (the
  reader refuses `seq<bool>`, `seq<int*>`, an enumeration, and `seq<const int>` too: no consumer); `{}` the empty
  sequence; messages in the C spelling; the by-place refusals tagged `sequence`; `s.c_seq()` inside the macros'
  `typeof` copies excused by item 2's positional rule.
- **`cerastes::old` of a sequence is `sequence`** (the reader's tag kept, its own text), not `unsupported_expression`.
- **A ghost local and a lemma local of the class need an initializer**, as the C spelling's do (Audit X: the class
  form was accepted as the empty sequence).
- **An address constant in a lemma's code beside a class variable stays refused** (Audit X2's third round, a walk-only
  over-refusal; the plan's rule: a fail-closed finding still open after three rounds is pinned with a home): record
  0074 item 12 (f)'s listed limit, M8.
- **The header's template parameters renamed and its new function parameters left unnamed** (the advisor's probe: a
  program that `#define`s `N`, `I`, `J`, `P`, `U`, `A` or `B` before the header compiled at base and failed with the
  class); `count` still fails, in the older `owns_range` declaration, as at base.
- **The macOS CI failure** (`lemma_reject_call_malloc.c`, `warn_unused_result`): the call discarded as `(void)!malloc(4)`
  (EDG warns through a plain `(void)` cast), and a Linux-only sibling keeps the bare call pinned.
- **The mutation lane's 83 new unkilled groups** (well-formedness sub-rows of the class tests, new only by their guards'
  text): twins for the length and count conversions, the `last`/`back` subtraction rows and the `subseq` rows; stated
  reasons for the element-range, index and lemma `take` groups (the C spelling's own rows, pinned by Part A's tests):
  `internal/pending/m4.5f3/s6/mutation/owed-1.md` and `owed-2.md` (5 twins; 51 of the 83 covered at the row's consequent, 32 with a reason each: the tool keys a group by the test's whole guarded row, so no twin can close another test's group).

## The planning of M4.6 (2026-12-15): questions 580 to 594

The plan: `.claude/plans/m4-6-chars-and-strings.md`. Every option of every question was fail closed (a form that is
not built stays refused at its C line). Carried in from M4.5f3 session 4 (2026-12-14, above): a string of unknown
length is the range with the encoder-supplied length; no wand; a string inside a structure stays refused.

**Answered by the owner in the planning (the question dialog):**
- **580. `const` objects (question 78): how much does M4.6 build?** Told: the core of M4.6 is about five sessions,
  not the row's 1 (2); `const` scalars and `const T *` parameters with `reads` are accepted today; refused today,
  naming M4.6: `const` arrays in any storage, `static const` locals, `const` structure objects and members, `&K`
  of a `const` global, `owns`/`owning` of a `const` place, pointer conversions that change qualifiers; no port,
  acceptance item or vlibc function needs them; a literal's own read-only storage is built regardless. *Options:*
  arrays here and the rest a new flat row S15 (recommended; about one session more); everything to S15; all of
  question 78 here (two to three sessions more). **The owner: arrays here, the rest S15.** *Where it applies:*
  record 0075 item 11; `plan.md`'s new row S15; `internal/notes/s15.md`.
- **581. `main(int argc, char **argv)`: what does M4.6 build?** Told: today it is an ordinary function without the
  globals' initial state; `argv[i]` is a string behind a pointer in memory, which the chosen encoding cannot
  describe, so the argument strings are not on offer; no port uses it. *Options:* the entry only (recommended); the
  entry and the pointer array (`argv[0..argc]` readable, `argv[argc] == NULL`, the strings unreadable; about half
  a session); not in this row. **The owner: the entry and the pointer array.** *Where it applies:* record 0075 item
  17, Part M.
- **582. A `char` buffer on the heap?** Told: `malloc(n * sizeof(char))` is refused naming M4.6, `malloc(n)` and
  `calloc(n, 1)` naming M8; no port or vlibc function allocates; the row's scope sentence names it. *Options:*
  build `malloc(n)`, `malloc(n * sizeof(char))` and `calloc(n, 1)` (recommended; about half a session); `malloc`
  only; not in this row. **The owner: build it.** *Where it applies:* record 0075 item 16, Part H.
- **583. Can a function write through a string it is given (`void upcase(char *s)`)?** Told: the answer of
  2026-12-14 was taken from a text that said an in-place writer verifies with two more loop invariants; with a
  read-only atom such a function cannot be specified without a count parameter; a function that makes a string
  is specified with range clauses in every option. *Options:* an owned atom whose length is kept (recommended;
  about half a session); the read-only atom only; an owned atom whose length may change (a ghost result; about
  one session). **The owner: the owned atom, length kept.** *Where it applies:* record 0075 items 3 and 5
  (`cerastes_owns_string`); a length that changes is M8.
- **584. Which `<string.h>` functions get a contract and a verified body?** Told: the row names four; `strcpy` and
  `memset` can be written with the forms the row builds anyway; `memmove`, `strchr` and its kind, `strcat`,
  `strncpy`, `strncmp`, `strdup` cannot in this row. *Options:* the four (recommended, by the consumer rule); the
  four plus `strcpy` and `memset` (about a third of a session). **The owner: the four plus `strcpy` and `memset`.**
  *Where it applies:* record 0075 items 14 and 15.

**Size, told with the questions:** the row is eight sessions, likely nine, against the 1 (2) of `plan.md` (five for
the core; the answers above add the rest). "Against depth", rule 3: the overrun is the owner's choice of scope,
made at the planning.

**Settled by the planner (with the advisor's two reads of the plan), for the owner's review. Each is fail closed:**
- **585. The ports are renamed.** VeriFast's files define `strlen`, `memcpy` and `memcmp` themselves; once vlibc
  declares those names with contracts a definition outside a library file is `annotation_reserved_library`, and a
  native compiler objects to a redefined builtin. The ports define `vf_strlen`, `vf_memcpy`, `vf_memcpy1`,
  `vf_memcmp`, said in each Adaptation paragraph.
- **586. Content clauses use `pure` helper functions with bodies in vlibc's header**, under reserved names
  (`__vlibc_byte_same`, `__vlibc_byte_is`, `__vlibc_bytes_equal`): vlibc's contract text may name only reserved
  identifiers, and a quantifier as an operand of `==` stays refused (record 0061; M4.8), so `memcmp` and `strcmp`
  state `(r == 0) == <a recursive pure function>`. Not taken: new built-in `cerastes_` spec functions (on offer if
  probe P93 (e) refuses a body in the shim).
- **587. A `void *` byte range is read as plain `char`,** and an argument that points to anything else is refused at
  the call (M8). Not taken: a view per character type, or per element type (effective types).
- **588. `restrict` is accepted on a trusted library declaration when every `restrict` parameter is named by an
  atom** (question 332's case): the atoms then give what `restrict` demands. A user's `restrict` stays refused.
  Audit V attacks the argument.
- **589. The length bound is a row of the string atom (`n + 1 <= SIZE_MAX`),** which every caller can prove from
  what it holds; no fact about a block's length and no new axiom (`spike-str.md` had used a `requires` on the
  block's length).
- **590. vlibc's bodies are verified by cerastes's own check** (tests that include the source, at the pinned
  commit), **not by vlibc's CI: a departure from record 0048**, whose text says "verified in vlibc's CI". vlibc's
  CI checks out only cerastes's `include/` and builds no verifier (noted in `internal/notes/side-sessions.md`; no
  session is scheduled to change that). *Corrected the same day:* the first text here said vlibc's `CERASTES_COMMIT`
  must move to a pushed cerastes commit with the new `<cerastes.h>`, which would have fixed a push order
  (cerastes after session 2, then vlibc, then cerastes). That was wrong: to an ordinary compiler every contract
  macro expands to nothing, so vlibc builds against the `<cerastes.h>` its CI already names; the commit moves only
  if a vlibc file uses a newer macro (`CERASTES_LEMMA`). The order that remains: vlibc's `main` before a cerastes
  commit that pins it.
- **591. The string atoms stand on parameters only,** and in an `ensures` only to give the same parameter back.
- **592. `sizeof("abc")`, `static const` scalars and results that point into an argument go to S15; wide and UTF
  literals to M8.**
- **593. A `main` with any parameter list but `(int, char **)` is refused** (today it is verified as an ordinary
  function, which a hosted program's `main` is not).
- **594. The must-fail twins of vlibc's bodies run through a test-only self-test option of the driver** that reads
  the test's directory as a vlibc source directory (invariant 2 needs a failing twin, and a faulty copy under
  `tests/` is otherwise refused as a reserved name before it is verified); the record argues that the option
  cannot weaken a proof.

**Not decided, left to Step 0's tables** (the plan's §2): the form of a literal's value rows and whether a length
limit is needed (S61 (b)); `_FORTIFY_SOURCE` (P93 (b)); what macOS's headers do (CI after session 3).

**After the approval, the same day:**
- **595. Can the vlibc parts run beside the cerastes sessions?** (the owner asked, and asked for that part sliced
  out for a different agent.) Fail closed either way. *Answered by the planner:* the vlibc repository's half can,
  from now: the six bodies in `src/string.c`, their run tests, the header with draft contracts, checked by vlibc's
  own `scripts/check.sh`; it needs no cerastes session because an ordinary compiler sees none of the contract
  text. What cannot: the final contract text (record 0075, after Step 0), the loop annotations and the
  verification (cerastes with Parts B and V), every cerastes-repository file and the pin. The slice is
  `.claude/plans/m4-6-vlibc-string.md`; it works on the clone's branch `m4.6-string`, not on vlibc's `main` (the
  contracts are drafts until cerastes audits them), and Part V's vlibc-owner takes the branch over. The main plan's
  §0, Step 0 and Part V say so.

## M4.6 session 1 (2026-12-16): questions 596 and 597 (answered by the owner)

Both came from S61 outcomes outside the plan's tables (`internal/pending/m4.6/s1/il-analyst-s61-report-1.md`); the
advisor sent both to the owner (stop rules of the plan's §9); asked with a push notification and the question dialog
at about 00:07 UTC; both answered at once. Record 0075 items 14 and 17 hold the rules.

- **596. How is a load of `argv[i]` treated?** (every option sound; the first relaxes a check.) As item 17 was
  written, `p = argv[i]` fails the load row of a loaded pointer (`(t != null) ==> perm(lvloc(block_of(t)).lv) >
  none`): nothing holds the liveness of `argv[i]`'s block, so the planned loop counting non-null `argv[i]` could not
  verify, against question 581. Options: (1) an uninterpreted `ARGV_LIVE(block)` with no axiom, ensured by
  `program_start` for each `argv[k]`'s block, and a disjunct of the load row in programs with this entry only
  (verified in S61, 2.9 s; `argv[i][j]` still `permission`), built only after its soundness argument is written in
  the record and read by the auditor; (2) item 17 as written (fail closed; the loop a must-fail pin); (3) refuse a
  load of `argv[i]` at its C line (fail closed, M8). A quantified liveness share per `argv[i]` is not injective in
  Silicon. **Answer (owner): (1), `ARGV_LIVE`.** The argument is in record 0075 item 17; the auditor reads it before
  Part M's code (session 6).
- **597. Which form for the contracts of vlibc's `memcmp` and `strcmp`?** (no option makes a wrong program verify.)
  Their bodies verify (13.5 s, 17.2 s) only when the recursive helper `__vlibc_bytes_equal` carries two `ensures` of
  its own: `!r || cerastes_forall(...)` (accepted today, verifies in 4.9 s: `internal/pending/m4.6/s1/edg-backend-report-5.md`)
  and the converse, which needs a `cerastes_forall` under `!` or `==` (refused today, 0061 item 1, M4.8, question
  249). 0074 item 16's lemma route did not finish in 590 s (the plan's 120 s rule). Options: (1) lift that one form
  for a read `pure` function's `ensures`, with its own record text, tests and audit round in Part V (an estimated
  half session); (2) weaker contracts in today's forms (fail closed: `strcmp(s, s) == 0` would not verify); (3) a
  second lemma spike at Part V's start. **Answer (owner): (1).** Record 0075 item 14: a `cerastes_forall` under `!`,
  as the right operand of `||`, in a read `pure` function's `ensures` and nowhere else; `r == cerastes_forall(...)`
  stays refused.

**Settled by the orchestrator in M4.6 session 1, for the owner's review** (record 0075 holds each; none is a
choice between a sound and an unsound option):
- **598. A value-preserving integer conversion of a later class's read is not a computation** for 0061 item 3 (F1,
  P93 (f)): in a loop invariant or a `check`, a two-class `cerastes_forall` that compares a `char`, `signed char`,
  `unsigned char`, `short` or `unsigned short` element through C's promotion is accepted. This relaxes the clause of
  question 261 that refused "a `char` element compared through C's promotion". Settled by P93 (f)'s own table row ("a
  form item 1 says is accepted: a finding, fixed in Part A"); sound because the conversion has no obligation and lowers
  to the plain read; the il-analyst confirms that premise before the code, and Audit A reads it (record 0075 item 1).
- **599. A C string initializer too long for its array** (`char s[2] = "abc"`, EDG warning #1828, the constant
  already cut) is refused through the driver's `--diag_error=1828` in C mode: gcc warns at no flag (record 0020
  item 5's union rule; record 0075 item 2).
- **600. `char s[3] = "abc"` (no room for the terminator) is accepted in C:** gcc 16 and clang 21 are silent at no flag
  and at `-Wall`, so the union rule does not refuse it; the array holds no terminator, so every string use of it
  fails at the call's "some element is 0" row; it is covered by a must-fail twin only (no must-verify positive can
  exist).
- **601. `str_fz` is one fixed block per cell field,** `str_fz_schar` (plain `char` and `signed char`) and
  `str_fz_uchar`, each printed only with a case (iii) call on its field (record 0075 item 7; S61's texts name
  `str_fz`).
- **602. The call's "some element is 0" row is `str_fz`'s precondition at its application,** reported through the
  map id `application.precondition` on the ghost-binding line, not S61's separate `assert exists`: `exists` then stands
  only in the fixed blocks, which the lint can pin (record 0075 items 6 (iii) and 18; the proof obligation is the
  same).
- **603. Question 597's position is `!` as the right operand of `||` only;** `r == cerastes_forall(...)` stays
  refused (your option named either; one spelling serves the helper; record 0075 item 14).
- **604. `__vlibc_byte_same` takes a lower bound,** `__vlibc_byte_same(k, a, b, i, n)`: one helper for the contracts
  (`memcpy`, `strcpy` pass 0) and for `__vlibc_bytes_equal`'s own `ensures` over `[i, n)` (a shifted base `a + i` is
  refused under the binder until M4.5e2; record 0075 item 14).

## M4.6 session 2 (2026-12-16): questions 605 to 614 (settled by the orchestrator, for the owner's review)

Neither is a choice between a sound and an unsound option; record 0075 item 2 holds both.

- **605. A string's byte of 128 or more, and record 0024 item 5.** Item 2 reads byte `0xff` of a written literal into
  a plain `char` or `signed char` array element as -1 (the array's object representation on a target whose plain
  `char` is signed: the native value). Record 0024 item 5 makes the character constant `'\xff'` a `conversion` error
  (C defines its value through a conversion of the code into `char`, which cerastes checks: record 0022). Audit A
  (should-fix 2) found the two readings side by side without a word in the record. Options: (1) keep both, the
  departure stated in the record (sound; `char s[] = "\xff";` verifies with `s[0] == -1`, `char c = '\xff';` stays a
  `conversion` error); (2) refuse a byte of 128 or more into plain `char` and `signed char` in a string initializer
  too (fail closed, consistent with 0024 item 5; `unsigned char` keeps 255). **Settled: (1)**, written into record
  0075 item 2; both give gcc's and clang's value, and the string form has tests on both readings
  (`tests/memory/char_strinit_high_byte.c` and its twin).
- **606. A string initializer that a macro produces.** Audit A's blocking B1: `__DATE__`, `__TIME__`,
  `__TIMESTAMP__`, `__FILE__`, `__BASE_FILE__`, `__FILE_NAME__` and `__VERSION__` are ordinary literals in EDG's IL
  with bytes of cerastes's own translation, so `char t[] = __TIME__;` verified facts false in the compiled program.
  EDG's IL does not tell a predefined macro from a user macro. **Settled (fail closed):** only a literal written in
  the source is read (the initializer's source text must be quoted literals); every macro-produced literal,
  predefined or user (`#define S "abc"` / `char a[] = S;`), is refused at its line naming M8, a listed deviation. A
  later widening to user macros needs a way to tell them apart (a macro defined in a user file); that is M8's.
- **607. What `cerastes_strlen(p)` may stand in** (record 0075 item 4 said "any other operand is refused"). Read as:
  the term is an ordinary `size_t` value wherever an annotation expression stands in item 4's clauses (a comparison,
  arithmetic, an element index such as `s[cerastes_strlen(s)] == 0`, a `pure` application's argument), and "any other
  operand" is the term's own argument, which must be a parameter whose string atom the `requires` holds. The narrower
  reading (a count and a comparison only) would have left Part V's `strcmp` and `strcpy` contracts (item 14) without
  their forms. As a range atom's offset and in `owning(n)`'s count it is refused (M8). Sound: the term is the ghost
  formal, fixed by the atom's rows.
- **608. Row P** (Part B design): a marked wildcard read row of the object before each `str_fz_<field>` binding, so a
  string argument whose array was handed away fails with a mapped `permission` error instead of an unmapped Silicon
  failure. An added check; nothing assumed.
- **609. Case (ii)'s ghost** is computed from the bound pointer, `(offset_of(p) + sl_p) - offset_of(t)`, under the row
  that `t` lies in `p[0 .. sl_p]`: the same number and fact as the record's `sl_p - i` with `0 <= i <= sl_p`, without
  lowering the index twice.
- **610. The walking copy is built** (record 0075 item 6 (iv), 0065 item 13's tie): a pointer local whose chain of
  locals reaches a root through locals never written may itself step (`q++`, `q += i`, ...); any other write in the
  chain, an address taken, an assigned range parameter, is refused at the call (Audit B note 4, re-read B2). Sound by
  G1: the call exhales every row of the callee's atom with the ghost of the bound argument, so a wrong root can only
  fail.
- **611. A character type is decided on EDG's type** (Audit B should-fix 1): plain `char`, `signed char`, `unsigned
  char` through typedefs (`uint8_t`, `int8_t`); `char8_t`, `wchar_t`, `char16_t`, `char32_t`, `bool` and enumerations
  are refused (M8), for a string parameter, `cerastes_strlen`'s operand, a pointer local's root and Part A's string
  initializer alike. The test by the VIR type's name had depended on declaration order.
- **612. Placement of a string atom:** a top-level, unguarded conjunct only; a guarded or nested atom, an atom beside
  another atom or marker on its parameter, an atom in a loop invariant or `check`, are refused (M8); a `requires` atom
  with no `ensures` partner is accepted, as a range atom is.
- **613. Question-160 corrections of Part B's new tests** (each with its reason in the file's header; listed in
  `internal/pending/m4.6/s2/test-mutator-b2-report-1.md`), among them `negative/str_ghost_alias_between.c`, whose program
  and `expect:` line changed together: the planned `two(buf, zap(buf))` verifies, rightly (passing `buf` reads no cell;
  the ghost is taken after `zap` returns: Audit B should-fix 3); the must-fail the list meant is a stale length claimed
  after the write (`check @ L37`), with the positive `str_ghost_arg_write.c` beside it. `str_strlen_walk.c` states a
  bound (`cerastes_strlen(s) <= 1000`): the pointer-difference idiom needs one under question 589's bound row.
- **614. A performance limit is pinned, not fixed** (fail closed: a timeout never verifies). A caller with two or three
  calls whose arguments are two strings over the same arrays takes minutes; the tests split such callers. A verified
  prelude method for the ghost cut 496 s to 54 s but changes record 0075 item 7, the map id and the lint, so it was not
  built in Part B; its home is Part V's Step 0 (handoff §8 asks you).

## M4.6 session 3 (2026-12-16): questions from 615 (the default of session 2's open question; settled by the orchestrator, for the owner's review)

- **615. Handoff §8 of session 2 (a caller with several two-string calls is slow): the default (a) taken.** The owner
  started session 3 without an answer in the session, and the handoff's owner steps said the default stands if none
  is given (correction after the session's restart: the owner had written "Follow recommendation." under the question
  in the main checkout's `internal/handoff.md`, so the owner's own answer is the same default). So
  Part V's Step 0 spikes the verified prelude method for the ghost on `strcmp`'s callers (Silicon one run at a time,
  the function and method forms back to back, the load recorded); a result that brings two-call callers under about
  30 s goes to the owner at once before anything is built (it changes the Viper and map id of Part B's case (iii)
  programs, record 0075 item 7 and the lint's fixed block, and may cost a tenth session); otherwise the limit stays
  pinned and the tutorial says to split callers. Fail closed either way.
- **616. `strcpy`'s `ensures` restates the terminator as a ground row** (record 0075 item 6 (iii) left it to Part V):
  `__dest[cerastes_strlen(__src)] == 0` beside the quantifier over `cerastes_strlen(__src) + 1` bytes. It is entailed
  by the contract's other clauses (the copied bytes and the source's terminator), so it adds no trust, and the body
  proves it (item 15); without it a caller's `strlen(dst)` after `strcpy` needs the user's `check` (S61 (c): 46 s and
  a failure without the check, 16.8 s with it). Consumer: the test "`strlen` after `strcpy`" and the tutorial.
- **617. `strcmp` over local arrays is very slow to verify** (answered by the owner, 2026-12-16, at once; asked after
  the advisor, with a push notification, under the plan's §9 stop rule "a test over 120 s that no narrowing brings
  down"). Fail closed: a timeout never verifies, and Audit V1 found no wrong program. One `strcmp` of two 4-byte local
  arrays through vlibc's `<string.h>` verified in 474 s and its must-fail twin failed in 825 s (load about 20); a clean
  user-code analogue took over 200 s (load 3); `strcmp` of two string parameters 15 s, of range parameters 146 s
  (loaded). The cost is Silicon's quantified-permission machinery (79 % of 6.8 million quantifier instances), growing
  with the quantified permission rows over one array (the callee's string atoms, `__vlibc_bytes_equal`'s read
  precondition, `str_fz`'s); the verified prelude method does not fix it (question 615's spike: no-go). Options: pin
  the limit and spike next; pin it and home the fix in M8; spike before V1's commit. **Answer (owner): pin it, spike
  next.** V1 is committed with `strcmp`'s tests over string or range parameters; the array tests go to `tests/long/`
  with a timeout line where they finish, or are left out (listed deviations); the tutorial says to call `strcmp` from a
  function that takes the strings as parameters; a time-boxed design spike on the quantified-permission cost comes
  next (this session after Commit 4 if time remains, else the next session's first part); a tenth session is likely
  and is reported when foreseen.
- **623. Two existing C++ tests' Viper changes because libc++'s `<array>` reaches vlibc's `<string.h>`** (answered by
  the owner, 2026-12-16, at once; the plan's §9 stop rule "an existing program's Viper or map that changes"). Fail
  closed: no verdict changes and nothing new is trusted. `tests/vlibc/array_shim.cpp` and
  `tests/vlibc/negative/array_shim_post.cpp` (C++20): libc++'s `<array>` includes `<cstring>`, so the unit declares
  the string routines whose contract holds a quantifier (`memcpy`, `strcpy`, `memset` and their `vlibc_` twins), and
  the encoder emits each such declared routine with its well-formedness method in every unit that declares it, called
  or not (inferred from the emitted methods, not read in the design), and the helper with a body `__vlibc_bytes_equal`, verified there. The unit's Viper grows from 933 to 111,395
  bytes; Silicon on a quiet machine 2.2 s before, 6.7 s after. Only these two of 11,073 existing files change on
  Linux (macOS's libc++ is seen in CI). Options: accept; emit a library routine only when the unit calls or names it
  (a `src` change after the audit, one to two hours); stop. **Answer (owner): accept.** Listed as a deviation in
  Commit 3's message, the status entry and record 0075's As built; emitting library routines on reference only is a
  later performance item. The owner also confirmed that he fast-forwarded vlibc's `main` to `3e4d20f` and pushed it
  (19:29Z), so Commit 3 pins `3e4d20f`.
- **624. A program's macro can rewrite what cerastes reads at a system-file position, and a wrong program verifies**
  (answered by the owner, 2026-12-16, at once; asked after the advisor, with a push notification, under the plan's §9
  stop rule "a wrong program that verifies and has no fix inside the item"). **Unsound, on pushed `main`.** Found by
  the re-read V1b (`internal/pending/m4.6/s3/auditor-v1b-report.md`, I1), reproduced by the orchestrator on the build
  of `main` (`31ca9b27`) and on V1's: (1) `#define putchar(c) putchar(c); int lie(int x) CERASTES_ENSURES(r, r == 1)
  { return 0; } extern int putchar(c)` before `#include <stdio.h>` puts `lie`'s body at a system-file position, so its
  body is never verified and its contract is trusted (record 0011 item 5); `int f(void)` with `ensures r == 1` and
  `return lie(0);` verifies; the same with the contract in the program's own file and only the body injected. (2) New
  with V1: `#define return return true ? false :` before `<string.h>` rewrites the shim's helper bodies, so the trusted
  `memcpy` contract claims something false and `CERASTES_CHECK(0)` after a `memcpy` verifies. Both programs are
  undefined in C23 (a macro named like a keyword or reserved identifier before its header). Options: fix first and
  hold V1 and V2; commit V1 and V2 locally and fix next, the push held; commit all and fix later. **Answer (owner): fix
  first, hold V1 and V2.** The 597 lift is committed now (unaffected); the fix is designed at once (how the back end
  tells a program macro's tokens inside a system file; every rule that reads a position as authorship), record 0011
  amended before code, tests, a full audit round and its own commit, then V1 and V2 on top; an EDG change is a stop
  and goes to the owner.
- **625. Two more lint gaps on the 597 lift's framing row: fix now or list** (answered by the owner, 2026-12-17, at once;
  the advisor had said that a framing row not pinned exactly blocks the lift's commit). Fail closed today: no wrong
  program verifies with today's encoder; the lint guards against a lowering bug. Re-read QL3 found that the lint admitted
  a `?:` one level inside an `&&` of a prior or an antecedent, and a framing place whose count is tied to nothing (either
  would let the lift's must-fail test verify if the lowering printed it). Both fixes refuse nothing in the corpora. Options:
  fix now with a short scoped re-read, then commit; list them and commit now; stop. **Answer (owner): fix now, then
  commit.** Still listed for a later session: an `&& false` conjunct in a guarded row's antecedent or a framing row, and
  the framing places checked against the function's `requires`.

**Settled by the orchestrator in M4.6 session 3, for the owner's review** (none is a choice between a sound and an
unsound option; record 0075 holds each):
- **618. Question 597's position is the whole `ensures` clause `L || !cerastes_forall(...)`**, `L` any expression with
  no quantifier (the owner's wording and the positive position's rule); the same `||` as a `&&` conjunct of a clause
  is refused (the consumer writes two `ensures`; narrowest); no refusal message changes. The lint admits `!(forall`
  only there; three self-test cases that printed text no encoder produces were rewritten rather than the lint widened.
- **619. vlibc's contracts write the quantifier's lower bound as `(size_t)0`**: `cerastes_forall`'s arguments take the
  parameter's type exactly (record 0061 item 3), so the literal `0` is `forall_argument_mismatch`; no new rule was
  added for constants, and `vlibc_contracts.py` admits exactly that spelling. `tests/vlibc/trusted_contracts.txt` lists
  the three helpers beside the twelve declarations (a changed helper body changes what the contracts claim).
- **620. A program's own redeclaration that adds `restrict` to a vlibc routine's parameter is refused** (Audit V1 B1:
  V1 accepted it, against record 0075 item 13's last sentence; sound C either way, since a qualifier on a parameter of
  a declaration that is no definition changes nothing): `restrict` counts only from a declaration in a system header
  or a library file. And in a contract written in a library file, every routine named must be a cerastes
  specification routine or a library routine by identity (Audit V1 S1; no exposure found in pushed `main`, whose
  allocation contracts already match by identity).
- **621. vlibc's own sources (item 15, as designed):** a `void *` parameter converts once (the record's words) and the
  body may add `const` at that conversion; a test includes `src/string.c` through the existing system include
  directory, and `scripts/check_vlibc_headers.sh` compiles it as an ordinary file to cover the front end's relaxations
  there; a unit that verifies the six bodies together over 120 s goes to the owner with `tests/long/` recommended.
- **622. The lint's string-call rule admits other calls of the same full expression** between a string call's rows
  and the call (they name neither its ghost nor its pointer); a program-local write there stays refused (no consumer).

- **626. The macro channel's fix (question 624), three rulings.** (1) Setting EDG's configuration option
  `MACRO_INVOCATION_TREE_IN_IL` in `cmake/EdgFrontEnd.cmake` (our `edg_config`, decision 0002) is not the plan's "EDG
  change" stop: no EDG source edit and no pin move, as M2 set `FULLY_RESOLVED_MACRO_POSITIONS`; its probe showed no
  side effect (walker goldens, the oracle, the VIR self-test and every program's Viper unchanged; the front end's
  memory +7%). (2) The check is the last gate before the Viper is written and reports only when nothing else was
  reported, so existing rejection pins keep their one error. (3) The rule is wider than C's undefined cases: a
  customisation macro that a third-party header installed under a system directory documents is refused too (the
  strict reading the owner chose in 624).
## M4.6 session 4 (2026-12-17): questions from 627 (session 3's open questions, answered (a) by the owner)

- **627. Handoff §8 question 1 of session 3 (the row's session count): (a), a tenth session accepted.** Not a
  soundness matter. The owner answered "a" in the main checkout's `internal/handoff.md` (uncommitted, 2026-12-17 07:31
  EST), found by the orchestrator at 15:50Z; until then the session had taken the default (a). So session
  4 is V2 (Commit 4) and question 617's spike, and the plan's sessions 4 to 7 move one later (Part C opens session 5
  unless it can start early enough in session 4 to reach a split point).
- **628. Handoff §8 question 2 of session 3 (verified text read with the front end's system-header leniency): (a),
  answered by the owner** (as 627). Not shown unsound: no wrong verdict was found, but four constructs the driver promotes to errors
  because "verifying would silently prove another program" (#1162, #1422, #138, #1828) reach the encoder when a file of
  the program's own is included through a system include directory (`#include <../../<path>/user.h>`), because the
  front end then treats it as a system file and drops those errors (Audit V2 S3, `internal/pending/m4.6/s3/auditor-v2-report.md`
  section 10). Session 4 refuses a file that cerastes verifies as the program's own and that the front end reached as
  a system file (fail closed), with record text in decision 0011 before code, tests and a bounded audit round, in its
  own commit; vlibc's own source files keep their checked route (`scripts/check_vlibc_headers.sh` compiles them as
  ordinary files and requires no diagnostic).
- **629. Question 628's refusal: what it does with `/usr/local/include` and `-I` of a system directory** (settled by the
  orchestrator for the owner's review; fail closed). The design (`internal/pending/m4.6/s4/part-sys-encoder.md` §7) found
  two more routes with the same disagreement: the driver gives `/usr/local/include` to the front end as a system
  directory while decision 0011 item 4 calls it a user directory, and `-I` of a directory that is also a system
  directory stays a system directory for the front end (EDG #1819) while the path rule calls its files the program's.
  Settled: both are refused by the same rule now (a user whose header lives there includes it with a quoted path); the
  rule reports once per `#include` line and ends the run; the exempt classes are system files, library files and
  vlibc's own sources, each by path. Offered to the owner as a later item (the handoff): the driver passes
  `/usr/local/include` as an ordinary directory so that the front end and the path rule agree there (it changes every
  run's command line: a corpus probe of identical Viper, about ten minutes; not a soundness matter).
- **630. Port question 628's refusal in session 4 after the orchestrator's context was compacted** (owner, 2026-12-17
  about 15:55Z, the question dialog). Not a soundness matter. The session's rule closes at the first split point after
  a compaction (Commit 4); the refusal was already designed, built in a side worktree and audited (PASS, nothing
  blocking). The orchestrator recommended closing at Commit 4 with the refusal parked; **the owner chose to port it in
  session 4** (its two audit fixes in `src/`, a scoped re-read, the tests, the page, its own commit), then the full
  check.
- **631. The macOS CI job's lint failure (shellcheck 0.12.0's SC2337)** (owner, 2026-12-17 about 15:55Z, the question
  dialog). Not a soundness matter. CI run 50053083070's `check (macos-27)` died at `check.sh`'s lint stage: GitHub's
  runner installs shellcheck 0.12.0 (0.11.0 on the workstation), whose SC2337 flags a piped `grep -q` under `pipefail`
  at eight lines of `scripts/bootstrap.sh` and `scripts/format.sh`. An agent's spawn for the fix had been refused by
  the auto-mode check; **the owner approved** an agent rewriting the eight lines (`grep -q` reads a here-string; the
  same checks and messages) and downloading shellcheck 0.12.0 into the session's scratch to check them, in a small
  commit before the full check.
- **632. Which Rocq add-in to pursue** (owner, 2026-12-17 about 19:12Z by the state log, in chat, after the orchestrator's assessment of
  the references the owner gave that day: Crane, OxCaml's Lean back end and Ramananandro's thesis;
  `internal/notes/references.md` section 9). Not a soundness matter; nothing in M4 changes. The assessment offered three
  readings: (1) Rocq semantics (BRiCk, CH2O, Ramananandro) as the reference that records argue against, with no
  toolchain; (2) Rocq instead of Lean as the back end for facts Z3 cannot prove (section 2's route B, with Flocq in
  place of FloatLib), at the cost of a Rocq pin; (3) Crane with cerastes (Rocq theorems turned into contracts on the
  extracted C++). **The owner: (1) now; (2) "could be worth pursuing once we've reached the point of needing to handle
  floating point semantics"**, so it is weighed against Lean when M8's floats are planned. **Settled on 2026-12-27**
  (the owner, in chat, in the research that opened the lane MF, after a comparison of Flocq with FloatLib,
  `internal/pending/formalizations/research/06-rocq-or-lean.md`): first "I would do it in Rocq", then **"Let's
  switch to lean then"**: Lean 4, with FloatLib, for the facts Z3 cannot prove and for every formalization of the
  lane; reading (1) stands. Not a soundness matter. `internal/notes/formalizations.md`. (3) was not chosen; it stays
  in section 9 as a candidate for M9's evaluation.
## M4.6 session 5 (2026-12-17): questions from 633 (session 4's open questions, answered (a) by the owner)

- **633. Handoff §8 question 1 of session 4 (headers in `/usr/local/include`): (a), answered by the owner.** Not a
  soundness matter (fail closed either way). The owner wrote "a" under the question in the main checkout's
  `internal/handoff.md` (uncommitted, 2026-12-17 16:35 EST), found by the orchestrator at the start of session 5. So
  session 5, before Part C, makes the driver give `/usr/local/include` to the front end as an ordinary include
  directory in its place in the list, so that the front end and decision 0011 item 4's path rule agree that its
  headers are the program's (question 629's refusal then no longer fires on them): every program's Viper unchanged by
  a corpus regeneration, a test pair, a short audit.
- **634. Handoff §8 question 2 of session 4 (a linemarker on the last line of a quoted program header): (a), answered
  by the owner** (as 633). Not shown unsound, fail-open against decision 0011 item 4 (re-read SYS3's note N2,
  `internal/pending/m4.6/s4/auditor-sys3-report.md`). Session 5, before Part C, makes `line_directive_in_verify` walk
  the source-file records, so such a directive is refused wherever it stands: a must-fail test, a scoped audit.
- **635. Part B's two interim pins that Part C1 lifts** (owner, 2026-12-17 about 21:48Z, the question dialog). Not a
  soundness matter (fail closed either way). `tests/memory/negative/str_reject_arg_literal.c` and
  `str_reject_arg_literal_offset.c` expect the refusal of a literal (or a pointer into one at a constant offset) as a
  string argument "naming Part C" (record 0075 item 6 (i)); C1 builds the form, and the plan's F3 does not list them.
  **The owner: retire both with C1** (deleted in Commit 5; C1's positives of the same forms each get a must-fail twin), as
  questions 501 and Q-B1.
- **636. A third interim pin that Part C1 lifts** (owner, 2026-12-17 about 22:15Z, the question dialog). Not a soundness
  matter. `tests/vlibc/negative/string_reject_string_literal_argument.c` (`memcpy(d, "abc", 4)` refused with `string`
  until Part C, written in session 3's Part V) was on no list; edg-backend-c's design (D7) found it. **The owner: retire
  it with C1** (deleted in Commit 5; C1's positive gets a must-fail twin).
- **637. A string literal that a program's own macro produces** (owner, 2026-12-17 about 22:15Z, the question dialog). Not
  a soundness matter (fail closed either way). Session 2's Audit A B1 refused every literal a macro produces (array
  initializers; M8), because the encoder could not tell `__FILE__`, `__DATE__`, `__TIME__`, `__VERSION__` or a `-D` macro
  (facts of cerastes's own run) from a user's macro. Part C's design (`internal/pending/m4.6/s5/part-c-encoder.md` D2, 1.3) found
  that the macro positions Commit M turned on tell them apart positively (a predefined or `-D` macro has no written
  position). **The owner: accept a literal whose whole spelling is quoted text in a verified file of the program**,
  decoding to exactly the front end's bytes, wherever a written literal is accepted: C1's value sites and Part A's array
  initializers (`char_reject_macro_user.c` retires). Predefined and `-D` macros, a macro in a system or library header,
  stringizing and concatenation across macros stay refused, each pinned.
- **638. The places of record 0075 item 10's "as any other pointer value" that C1 does not build** (owner, 2026-12-17
  about 22:22Z, the question dialog). Not a soundness matter. C1 builds two such places (a `return` of a literal; a
  literal for a pointer parameter with no atom); **the owner: refuse the other four (M8)**: a conditional's arm, a
  file-scope or `static` pointer's initializer (`char_reject_global_string_pointer.c` keeps its `expect:` line, its text
  names M8), a member or array-of-pointers initializer, a cast of a literal. In each the program would hold a pointer it
  cannot read through.
- **639. One literal block per occurrence, not per byte content** (settled by the orchestrator with the advisor before
  C1's code; soundness). Record 0075 item 8 said "each distinct byte content is one literal block"; then two equal
  literals are one pointer and `check(p == q)` verifies (`internal/pending/m4.6/s5/` design probe `c1_same_oneblock_eq.vpr`),
  which C23 6.4.5p7 leaves unspecified (test-mutator-c's finding; both designs agree). Settled: one block per literal
  read at a value site (record 0075, "Amended before C1's code" (a)).
- **640. C1's design decisions** (settled by the orchestrator with the advisor, each fail closed; record 0075 item 10's
  amendment): the holders are computed from the VIR's call nodes, not written by the encoder (a missed edge cannot
  happen); a holder's rows are a fixed share `write / (L + 1)`, not an atom; a literal returned by a callee or read back
  from memory fails `lifetime` (the liveness row every pointer no atom covers fails), not the record's `permission`;
  "writes to a string literal" only where the store's root is the literal; built: a `return` of a literal and a literal
  for a pointer parameter with no atom (the record's "constant `Ref`"); refused (M8): a literal in an annotation, C++'s
  folded `strlen("literal")`, a literal tested directly against null (`array_address_null_test`, as an array), a literal
  for a parameter with a single-cell atom (`cerastes_reads(*p)`); `\u` escapes decoded as UTF-8 in the written-literal
  test; no size limit on a literal (a timeout is fail closed).
- **641. Questions 633 and 634 as built** (settled by the orchestrator from the design `fix-design.md`, fail closed): a
  closing linemarker that resumes a real file is not reported on its own (its pair's opener is: one error per pair, every
  pin kept); a `#line` in a library file keeps its line (the line after it) and the pragma's message. Question 633 gives
  only the first half of what question 629 described: a header in `/usr/local/include` that the program's own text
  includes is read strictly and verified, but one a system file reaches (vlibc's shim's `#include_next`, a platform header)
  is still refused, because the front end marks every file a marked file includes; no repository test can hold a file
  there, so the evidence is a root-container probe.
- **642. May a verdict depend on which files exist on the verifying machine?** (owner, 2026-12-18 about 01:15Z, the question
  dialog after a push notification). **Not fail-closed before this answer, and older than this session** (on pushed
  `main`): `#if __has_include("x.bin")` in a program's own text picks a branch by whether a file exists where cerastes runs,
  and so does a `__has_embed` that a macro builds by pasting tokens (re-read C1b's blocking 2,
  `internal/pending/m4.6/s5/auditor-c1b-report.md`). Cerastes verifies its own translation, which already differs from the
  compiler's on purpose (`__CERASTES__`; vlibc's shim directories first). **The owner: (b), refuse the written forms**:
  `__has_include` and `__has_include_next` written in the program's own verified files are refused, as `#embed` and a
  written `__has_embed` are (record 0075 item 10 (h)); a form a macro builds by pasting tokens stays open, listed, its fix a
  front-end hook in the EDG fork where the operator is evaluated (a later session). Options not taken: (a) accept and
  document; (c) the hook now (an EDG change, the plan's stop).
- **643. C1's rulings after its audits** (settled by the orchestrator, each fail closed, logged for review): Part A's file-scope
  array initializer reads a program macro's `#define` through its invocation record (the definition in force, a verified
  file, quoted literals only, the bytes equal), as answer 637 asked of every site; a predicate loop in a function that holds a
  literal is refused (record 0070 item 11's positive list of carriers; M8); record 0075 "Amended after Audit C1" (g) to (k);
  `reject_string_constant.c`'s new text kept (tag and line unchanged); the 256-byte literal test cut and the 64-byte pair moved
  to `tests/long/` (Silicon time grows with each held literal's bytes in every holder: a listed performance limit, a timeout
  being fail closed); a correct recursive holder (`lit_recursion_own_literal.c`) a positive under question 160.
- **644. C2's defaults** (settled by the orchestrator before C2's code, each fail closed; record 0075 item 11 "Amended before
  C2's code"): `bool` and enumeration elements refused (S15); a C++ `constexpr` array is a `const` one (probed first);
  a `const` array as `memcpy`'s source not built; no size limit; every form the VIR's backstops K1 to K13 cover is refused by
  the encoder first with a user diagnostic (a backstop that fires is an internal error); `old(K[i])` refused (the record, not
  the encoder design); where the two designs differ, the VIR design's text wins (no `__wf` group: the contract read's framing).
- **645. Close at Commit 5 or finish C2 after the orchestrator's context was compacted** (asked of the owner in text,
  2026-12-18 05:04Z (00:04 New York time); **unanswered after 15 minutes, so the recommended answer was taken at
  05:19Z**, the owner's rule of 2026-12-09). A push notification at about 05:00Z said the question would come "at Commit
  5 (~1 h)" with the default "close"; it came four minutes later, before Commit 5, and no second notification was
  sent. It was asked in text with a 15-minute background timer, not in the question dialog, so that the rule could run
  while the owner was away (a deviation from the orchestrator file, for the owner to confirm: handoff §6). Not a soundness matter: both options fail closed. The compaction came at
  04:54Z; the session's rule closes at the first split point after a compaction, and handoff §6 says to ask (question
  630). C2's code was built and audited (Audit C2 and re-read C2c PASS) with its 463 test runs passing and its mutation
  lane done; its lint rules, their audit and Commit 6 remained. (a) **Taken:** close at Commit 5 (`e51c70e7`), the full
  check on Commit 5, C2 parked as the snapshot `refs/tmp/m4.6-s5-c2park` for session 6. (b) Finish C2 in session 5
  (about 15.5 hours of session).
- **646. The fix commit's full check red only on time limits** (asked of the owner in text at 11:41Z on 2026-12-18,
  with a push; no answer by 11:56Z, the recommended answer taken under the 15-minute rule). Not a soundness matter: a
  timeout fails closed and no verdict changed. The plan (§3, "The full check and the close") allows one targeted fix and
  one more run, then the owner at once. `check.sh` at `dc7d606b` exited 1 at its tests step (28,665 passed, 5 failed,
  12 skipped): five tool failures, "Silicon did not finish within 300 s" (one long test, 900 s), while about 27 of the
  Boost project's CI containers loaded the box (load 191 on 172 cores); the steps after the tests did not run. All five
  passed in the first full check at `e51c70e7`, their Viper is the base's, and all five passed when re-run on the same
  build (763 s of 900; 52, 179, 160 and 76 s of 300 on the quiet box). (a) **Taken:** a third full check with no code
  change while the box is quiet; if it fails again only on timeouts, close with the check reported red, no fourth run.
  (b) Close now with the check reported red. (c) Move the two slow `forall_not` tests (160 to 180 s of 300 on a quiet
  box) to the long tier first, a test change and a new commit; by default that is a note for session 6. **Correction at
  the close:** the load 191 and the 27 CI containers were seen five minutes after the second run ended, not during it;
  the box's recorded load (`sar -q`, 10-minute samples) reached 262 during its tests step and 232 during the green
  third run's, so the cause of the five timeouts is not confirmed (handoff §3).

## Side session (2026-12-18): handoff §8 after M4.6 session 5 (answered (a) by the owner)

- **647. When should the pasted form of `__has_include` be closed?** (handoff §8 question 2 after M4.6 session 5; the
  owner's "a", written in the main checkout's `internal/handoff.md`: a side session at any time). **Not fail closed
  before this answer** (older than session 5's Commit 5; answer 642 refused the written forms only). **Built, in a
  different way from the option's text, settled with the advisor:** the option planned a hook in the EDG fork, a pin
  move and the tests' expectations. The side session found that the front end's macro invocation records, in the IL
  since M4.6 session 3 (record 0011 item 4), already hold every evaluation of the three operators, a pasted one
  included (`internal/pending/side-has-include/`), so the fix is cerastes's alone: record 0075 item 10 (l). The EDG fork,
  the pin and every existing `expect:` line are unchanged. **Wider than the question, by the same rule:** a command-line
  macro that holds an operator (`-DHAVE=__has_include(<x.h>)`, which verified before), a system macro that the
  program's text invokes, a macro of the program that forms an operator inside a system header's condition, and a
  macro of the program in the operand of a system header's own operator are refused too (each accepted on the base:
  `ctr/probe-base.out`); a system header's own evaluations stay accepted. Reported at the program's line that
  evaluates the operator; an operator written where (h) already refused it is not reported twice. **Audit 1** (the
  soundness-auditor) found two operand routes of the first cut open (a macro of the program that supplies the `)`; an
  operand read after a system macro that names the operator); both repaired and pinned before the commit; its re-read 2
  found the operand written as text across a system header's end (closed by the record's end, pinned). **Settled with
  the advisor, fail closed, for your review:** a test-only option, `--cerastes_verify_selftest=system_fixture`, makes the
  one compiled-in directory `scripts/testdata/system_fixture/include` a system directory, so that the repository's tests
  hold the system-header routes (no header cerastes reads has those shapes); it gives system trust to that fixed directory
  of cerastes's own tree only, never to a path a user supplies. A library file's operator is refused (written or not), so
  record 0075 item 10 (h)'s "system and library files keep theirs" holds for system files only (the behaviour kept, the
  record's text corrected in (l)).
- **648. The nightly full check cancelled at GitHub's six-hour limit** (handoff §8 question 1 after M4.6 session 5).
  Not a soundness matter. **The owner's "a":** split the nightly's test stage into jobs under the limit (for example
  `tests/long` and the tree's halves by directory), a workflow change of about an hour in a side session or at the start
  of session 6. **Not done by the side session of question 647** (not asked of it): still owed. **Built in M4.6 session 6** (question
  650, commit `b0c98f71`: decision 0016 item 15).

## M4.6 session 6 (2026-12-18/19): questions 649 to 653

Numbering after the merge of `main` (the side session of 2026-12-18 had logged its own 647 and 648 on `main`): this
session's 647 and 648 are 651 and 652 here; the session's commit `b0c98f71`, Commit 8's message, the comments of
`src/backend/encode.cpp` and `src/viper/selftest_cases70.inc`, and the headers of
`tests/memory/negative/own_payload_reject_string.c` and `tests/memory/heap_char_literal_fill.c` cite them as 647 and
648.

- **651. The pin `tests/memory/negative/own_payload_reject_string.c` after Part H** (the owner's answer (a), 2026-12-18
  16:34Z, asked in text after a push notification). Fail closed either way. The test (C23, C++20) stores
  `(char *)malloc((unsigned long)n * sizeof(char))` into a structure's `CERASTES_OWNING char *name`; its line is
  `rejected cerastes-unsupported_expression @ L23`, the allocation, which Part H builds (record 0075 item 16), so the
  plan's "keeps its `expect:` line" cannot hold. After Part H the program fails at the store with the owner rows'
  `permission` ("receives the start of an array: an owner holds one object (an owner of an array: M8)"), predicted from
  the `int` twin on the C2 build. **Answer (a):** re-expect it as `error permission` at the store's line, set from its
  first run on Part H's build, with the reason in its header. Not taken: (b) retire and replace; (c) a lookahead rule
  refusing at the allocation a character block later stored into an owner (larger than Part H; `char` and `int` would
  differ for no soundness reason).
- **652. Literal counts of a character block** (the owner's answer (a), the same message). Fail closed either way.
  Record 0075 item 16 builds `malloc(n)`, `malloc(n * sizeof(char))`, `calloc(n, 1)`, `calloc(n, sizeof(char))`; a
  literal count (`malloc(16)`, `calloc(16, 1)`, `malloc(16 * sizeof(char))`, all folded to a constant by the front end)
  stayed refused ("a constant allocation size other than sizeof(T)", M8, as for `int`). **Answer (a):** build literal
  counts of 2 or more for a character target in Part H (about 30 lines of the encoder and 6 tests, read in Audit H);
  `malloc(1)` and `calloc(1, 1)` keep the one-object path. Not taken: (b) refused, pinned, M8.
- **649. Question 640's refusal and the element atoms** (settled by the orchestrator with the advisor, for the owner's
  review; fail closed and sound either way). The re-read FIX5 (`internal/pending/m4.6/s5/auditor-fix5-report.md`, issue
  1) found that a literal written as the argument for a parameter whose atom is spelled `s[0]`, `s[1]` or `*(s + 1)`
  is not refused by question 640's single-cell refusal: `owns(s[k])` fails `permission` at the call, and
  `reads(s[1])` with `f("abc")` verifies (a read share of an existing cell). The design (`design-640.md`) showed why:
  those spellings are record 0065 item 9's range of one element, the same VIR atom as `reads_range(s + 1, 1)`, so the
  literal meets item 10 (c)'s read-range site, a route the record already accepts. **Settled:** no encoder change;
  record 0075 item 10 (l) says so (only `*p` written as a cell atom is refused, so the two spellings of the first cell
  differ, fail closed); the offset forms and the written range at an offset are pinned (positives with a `check`;
  twins past the literal's extent, a wrong value, an owned atom), and a scoped audit reads the lend of a literal to a
  range at a nonzero offset, which Part C1's tests never exercised (they lend at offset 0). Not taken: widening the
  refusal to every atom rooted at the parameter (it would refuse a spelling while its written-range twin stays
  accepted, and narrow what pushed `main` accepts: the owner's call if wanted).
- **650. The nightly full check cancelled at GitHub's six-hour job limit** (the same question as 648, which the side
  session logged; handoff §8 question 1 of session 5's close;
  the owner's answer, 2026-12-18 ~17:45Z: "Yes, take the nightly split into this session", option (a)). Not a soundness
  matter: a cancelled job reports no result. Every scheduled run since 49037158884 (2026-12-12) had its Linux and macOS
  jobs cancelled at `timeout-minutes: 360`. **Answer (a):** split the nightly's full check into parts per platform,
  each under the limit, `scripts/check.sh` with its default unchanged; built in M4.6 session 6 as its own commit before
  the session's full check. Not taken: (b) drop the long tier from the nightly; (c) leave it.
- **653. The session's full check red only on three long-tier timeouts** (asked of the owner in text after a push
  notification, 2026-12-19 01:17Z; the owner's answer at about 01:20Z). Fail closed: a timeout fails the test whatever
  it expects. The full check at `54621782` on the box with `CERASTES_JOBS=80` (the owner had asked for as many jobs as
  made sense): 29,631 passed, 3 failed, 12 skipped; the three were Silicon timeouts at 900 s of Part V's `strcmp`-heavy
  long-tier twins (`tests/long/vlibc/negative/string_cxx_strcmp_wrong.cpp` [c++20], `string_strcmp_equal_wrong.c` [c23,
  c++20]), unchanged this session (their Viper the base's) and green in session 5's full check at 48 jobs; `check.sh`
  stopped after its tests step, so its later steps did not run in that check. Options asked: (a) rerun the whole check
  at 48 jobs (recommended), (b) at 64, (c) the long and static parts only. **The owner's answer:** "Just increase the
  timeout for those 3 and the commit and finish. Theres no reason to rerun the entire test suite for this." Built: the
  two files' `// timeout:` raised from 900 to 1800; no rerun of the suite.

## M4.6 session 7 (2026-12-19): questions from 654 (session 6's open questions, answered (a) by the owner)

The owner answered (a) to each of the handoff's §8 questions after session 6, written as "a" under each in the main
checkout's `internal/handoff.md` (uncommitted there; the owner, 2026-12-19 about 03:23Z: "I did answer a to all of the
questions anyway. They were on main instead of in your worktree").

- **654. The lint's grouping hole in the rule families it still has** (handoff §8 question 1 after session 6; the
  owner's answer (a)). Not fail closed at the lint layer, no wrong verdict: the encoder writes the right rows; the lint, which is there
  to catch an encoder that does not, would accept a row whose grouping parentheses moved. Commit 8 fixed every counted
  heap view; `lint-owner-h2-report-1.md` (`internal/pending/m4.6/s6/h/`) found 204 regrouped mutants accepted in the
  `alloc_struct` views' two-binder rows, 169 in `copy_arr_<t>` and the one-cell views' first clause, with about 55
  other `norm_viper` comparisons not probed. **Answer (a):** a lint-owner closes them at the start of session 7, before
  Part M's lint rows, with the exact comparison Commit 8 uses, the 373 mutants regenerated with
  `scripts/lint_mutate.py`'s `clause-regrouped` class, and a 30-minute audit read; its own commit. Not taken: (b) M4.8
  with the lint's other listed limits; (c) leave it.
- **655. A nightly of about 56 jobs** (handoff §8 question 2; the owner's answer (a)). Not a soundness matter. **Answer (a):** keep
  the split of `b0c98f71` and read the first nightly; lower or raise N in `scripts/ci_toolchains.toml`'s `[parts]` from
  what it shows. Not taken: (b) split only the reference profiles.
- **656. The push tier nearly fills GitHub's six-hour job limit on Linux** (handoff §8 question 3; the owner's answer (a)).
  Not a soundness matter: a cancelled job reports nothing. **Answer (a):** give the push and pull-request jobs the same parts
  (`tests-K-of-N` of the PR tier beside `static`), a small change to `scripts/ci_profile.py` and the workflow, early in
  session 7, read by the auditor before its commit; `tests/memory/negative/forall_not_loop_allsame_inverted.c` moves to
  the long tier only if it times out again. Not taken: (b) a 1-in-16 PR sample; (c) dispatch by hand after a push.
- **657. A loop over `argv` in `main` ends in an internal error in any program with a string literal** (asked with
  the question dialog after a push notification, 2026-12-19 05:43Z; the owner's answer (a) at about 13:00Z: the dialog
  blocked the session until then). Fail closed either way. On `frozen/m3` (Part M's final build), a loop over `argv` in
  `main(int argc, char **argv)` is exit 3, "internal check: an automatic permission invariant of this loop (decision
  0038 item 3) ... `acc(lvloc(block_of(p_argv__1)).lv, kl_p_argv__1__0)` might not hold on entry", whenever the program
  has a string literal anywhere (in `main`, in a function `main` calls, in one it never calls: the entry holds every
  literal); the same limit predates Part M for a function with a `reads_range` place over pointer cells, a literal and a
  loop (`build/m4.6/s7/il-analyst-m2/c/litloop.c` on the tip's binary). **Answer (a):** fix it in session 7 as its own
  item after Commit 9 (a design, the auditor's read, its own commit before the full check). Not taken: (b) in session 8
  before Part D; (c) M8, a listed limit.
- **658. How to finish session 7 after the dialog's seven-hour block and a red macOS job** (asked in text after a push
  notification, 13:07Z; the owner's answer (b) at about 13:10Z, with "If the box has low load you can use more than 24
  jobs as well since it's the weekend"). Not a soundness matter. CI run 50435915072's macOS job: 31 C23 `<string.h>` tests
  call `__builtin___memset_chk`-style fortify calls under the driver (refused: `call_without_contract`; Linux never
  showed it) and one native GCC build fails on Homebrew's `<cstdlib>`. **Answer (b):** finish Part M (question 654's
  commit and Commit 9) and question 657's fix in this session, then the full check; session 8 starts with the macOS
  fix. Not taken: (a) without 657's fix; (c) stop and park Part M; (d) the macOS fix now.
- **659. Close the rest of the lint's grouping hole** (asked in text at the close of session 7, 2026-12-20; the owner's
  answer (a), "A, a, a" for the first three). Not fail closed at the lint layer, no wrong verdict (the encoder writes
  the right rows). Commit G (`2b679a72`) closed the three families of session 6 and the views; its wider pass
  (`lint_grouping_forms`) counts written forms, and Audit G's rotation mutants over 32 real declared-function files
  were 44 of 315 accepted (the tip 246), one turning a guarded row into "the result is never null". **Answer (a):** read
  each clause by its parsed tree (`canon_viper`), probed with the rotation classes over the base corpora, in the
  parallel-lint side session or early in session 8, with a full audit round. Not taken: (b) M4.8; (c) leave it.
- **660. The two C++ `restrict` pins that verify on macOS** (the same message; answer (a)). Not a soundness matter: xnu's
  `<sys/cdefs.h>` defines `__restrict` as nothing in C++, so on macOS the program has no `restrict`.
  `tests/vlibc/negative/string_cxx_reject_user_restrict.cpp` and `..._definition.cpp` expect `unsupported_type` at L9.
  **Answer (a):** spell it `__restrict__` in both bodies (no `expect:` change), in session 8's macOS fix. Not taken: (b)
  `; platform: linux` twins.
- **661. The native GCC build of `tests/annotations/macro_channel_feature_posix.c` on macOS** (the same message; answer
  (a)). Not a soundness matter: `_POSIX_C_SOURCE` hides `quick_exit` in the macOS SDK and Homebrew GCC's `<cstdlib>`
  fails in C++. **Answer (a):** `#define _DARWIN_C_SOURCE 1` in the body (if the macro channel refuses it, keep the
  `_POSIX_C_SOURCE` define out of C++ builds on `__APPLE__`), in session 8's macOS fix. Not taken: (b) `; platform:
  linux`.
- **662. A trusted contract that states a pointer identity** (the same close, the owner's "a a a a": answer (a)).
  **Unsound, independent of Part M** (no wrong verdict found in the suite). A user's bodiless declaration such as `bool
  same(char *a, char *b) CERASTES_ENSURES(r, r == (a == b));` is trusted as written (decision 0012 item 1) and its `==`
  is the model's identity with no comparison row (decision 0037 item 12), so it hands the caller equalities the model
  decides and C does not (`&a + 1 == &b`), and with Part M the equality from which `ARGV_LIVE` of another block follows
  (Audit M0's note 1; `internal/notes/m8.md`). **Answer (a):** refuse a pointer `==`/`!=` in a trusted (bodiless)
  contract's `ensures` unless the comparison row's condition is also stated: a small encoder rule with pins and its
  audit, in session 8 after the macOS fix; fail closed. Not taken: (b) M4.8; (c) the user's obligation, documented.

## M4.6 session 8 (2026-12-20): questions from 663 (asked in text after a push notification at 02:33Z)

Five questions were asked together, each with a 15-minute default where a fail-closed one exists (the owner's rule of
2026-12-09). Questions 663 (question 662's rule, redesigned), 664 (the push of `main`) and 667 (a program's own text
that reads `_FORTIFY_SOURCE`: its default built nothing, so it settled nothing) stay open in `internal/handoff.md` §8
until answered; 668 was added at the close.

- **665. Two Silicon timeouts in CI** (no answer after 15 minutes: the default (a), built in `8099ef4c`). Fail closed (a
  timeout fails the test). `tests/memory/negative/heap_loop_param_atoms_write_under_reads.c` timed out at 300 s in 7 of
  10 nightly runs of 50490091122 and `tests/vlibc/negative/string_strcmp_string_wrong.c` in 3 (106 s and 84 s per mode
  here under load; GitHub's runners about three times slower). **Answer (a), the default:** both to `tests/long/` with
  `timeout: 900` (CI runs no long tier; the box's full check does); `insertion_sort_array_wrong.c` (one timeout) stays.
  Not taken: (b) leave them. (`forall_not_loop_allsame_inverted.c` moved under answer 656, in `9a298425`.)
- **666. ubuntu-24.04's two differences** (the default (a), built in `8099ef4c`). Fail closed: both still rejections.
  Under glibc 2.39, `string_reject_fortified.c` gets a third `annotation_reserved_library` (the shim's `strcpy`, line 72)
  and `matrix_row_truth_const_assert_c_linux.c` gets `array_address_null_test` for `unsupported_expression` (2.39's
  `assert`). **Answer (a), the default:** profile exclusions with these reasons, as the profile has for three others.
  Not taken: (b) leave the profile red.

## M4.6 session 9 (2026-12-20): session 8's open questions (answered by the owner), and questions from 669

The owner answered session 8's §8 questions in the main checkout's `internal/handoff.md` (uncommitted there): "a" to
663, 668 and 667, and "I have already done so" to 664.

- **663. Question 662's rule, redesigned** (the owner's answer (a)). Unsound before (older than M4.6). **Answer (a):**
  rule P, the two `old_loop_entry` tests rewritten, and the trusted `requires` mirror, in session 9 (decision 0037 item
  12, amended). Not taken: (b) the literal rule (about 40 flips; `r == a` inexpressible without a body); (c) M4.8.
- **664. Fast-forward `main` and push** (the owner: "I have already done so"): `main` = `origin/main` = `e27bfed6`.
- **667. A program's own text that reads `_FORTIFY_SOURCE`** (the owner's answer (a)). Unsound in principle. **Answer
  (a):** refuse a verified file's own text that reads a configuration macro the two builds define differently, after a
  design, "in session 9 or a side session"; session 9's first message named 663 and 668 only, so it is carried (the
  handoff). Not taken: (b) document only.
- **668. Question 657's limit is wider than recorded** (the owner's answer (a)). Fail closed. **Answer (a):** extend
  657's fix to a parameter's place lent to a callee beside a held group, a design, an audit, its own commit (record
  0075 item 9, amended). Not taken: (b) a listed limit, M8.
- **669. The two `old_loop_entry` tests cannot be rewritten with a designation** (asked in text after a push
  notification, 13:50Z; the owner's "Option a" at about 14:00Z). Fail closed (tests only). No trusted route can hand a
  loop an owned cell at `a + n` (a designated result's atom is refused by record 0052 item 2a; an equality of two
  inputs by rule P). **Answer (a):** rewrite both with the equality in the `requires` of the function under test
  (`requires(owns_range(a, n) && owns(*b) && b == a + n)`), verdict and cause unchanged (the negative fails on the same
  Viper row; its `expect:` line moves from line 27 to 20). Not taken: (b) delete both; (c) re-expect them as refusals.
- **670. Question 668's fix for a pointer local that copies a parameter** (asked in text after a push notification at
  about 14:07Z; the owner's "Option a." at about 14:08Z). Fail closed (an internal check, exit 3). **Answer (a):** a
  pointer local whose one initializer is a parameter's own place and which is never assigned (`int *r = p; set(r);`)
  gets the same own amount, in session 9. Not taken: (b) a listed limit, M8.
- **Settled by the orchestrator with the advisor, for the owner's review (all within answer 663's rule; none changes an
  `expect:` line):**
  - *The frame tie.* The first build of rule P refused `a->b->x == old(a->b->x)` (an owning chain on a bodiless
    declaration, and the equalities the `not_invalidating` marker splices: `owning_field_bodiless_chain.c`,
    `not_invalidating_bodiless_chain.c` and its vacuity twin). **Settled:** `P == old(P)` (the same place on both
    sides, one under `old`, no result) is accepted at STRONG polarity whatever `P`'s ownership: a cell the function does
    not write holds the same pointer in both readings; one it writes falls under obligation H. Not taken: accepting
    any load through an owning chain as an output (it would also accept `a->b->x == q`, which no test needs).
  - *Same-root comparisons.* The mirror refused `requires(owns_range(p, n) && &p[1] != p)`
    (`ptr_spec_result_add_bound_wrong.c`). **Settled:** two operands that are one bare parameter with element offsets
    only lie in one array or one past it, where C's answer is the model's: accepted anywhere.
  - *Orderings.* The tests found that a pointer ordering in a trusted contract carries the same hole
    (`ensures(a <= b && b <= a)` verified a wrong claim: an ordering in a contract is a statement that includes "the
    same object", and C++ leaves the order of unrelated pointers unspecified). **Settled:** orderings are occurrences
    of the rule (positive STRONG, negated WEAK, else VALUE; never stated by atoms; same-root anywhere; a STRONG
    ordering of an output against an input designates; the chain rule allows two designations whose inputs are
    same-root, `p <= r && r < p + n`). One suite file has a trusted ordering (`ptr_spec_result_order.c`): unchanged.
  - *Audit P's narrowing* (the first full audit round blocked two of the classes above: the frame tie, through another
    spelling `pp[0]`, an alias root `**ppp` or a re-pointed link; and an ordering where both pointers are null, true in
    C++ and false in the model). **Settled (with the advisor), except the global root, which the orchestrator added alone
    when the regeneration showed the flip (Audit P2 read it afterwards):** a tie only of a canonical place (no subscript) whose
    root cell the `requires` owns (a parameter's `*p`, or a global's own cell under `owns(g)`, which the session's
    regeneration showed `owns_block_global_bodiless_pathpartner.c` needs), reached only through owning members, every
    loaded link tied by an enclosing positive `&&` conjunct, the tie always a designation for the chain rule;
    same-root comparisons for `==`/`!=` only; an ordering designates only where the input's parameter has an atom in
    the `requires` (none admits null). No `expect:` line changes; the classes' consumers (`owning_field_bodiless_chain.c`,
    `not_invalidating_bodiless_chain.c`, `ptr_spec_result_order.c`) stay byte-identical. Not taken: dropping the tie or
    the ordering designation (flips those tests: the owner's).
  - *Audit P2's narrowing* (the re-read blocked again: one cell named under two place keys through a loaded pointer the
    contract re-points, `**ppp` after `*ppp = pp`, older than the session's fix; and a tie spelled `!(P != old(P))`,
    which skipped the tie rule). **Settled (with the advisor; not the earlier fallback of dropping a class, since the
    hole was in the definition of an output):** the invariant "every designated or tied cell has an address fixed
    before the call and an owning atom of the `requires`"; an output's place holds no loaded pointer; only a frame tie
    passes through a load; every occurrence classified by its operands and polarity, never by its operator. As a
    consequence `!(a->b != old(a->b))` is a tie like `a->b == old(a->b)` (Audit P2's probe `e3_not.c`, refused on the
    second build, now accepted: sound under the invariant; the orchestrator's call alone, read by Audit P3 afterwards).
    Audit P3 passed; no `expect:` line changed.
  - *The self-test harness's reason override* (`Kit::fail_reason`): three new cases of question 668 failed only on the
    Silicon reason the harness writes for a call-precondition row; **settled by the orchestrator alone (no auditor read
    it):** an optional reason per case, default unchanged (the self-test output differs only in those three `.vpr`),
    rather than dropping the three cases.
  - *Settled by the orchestrator alone, for the owner's review:* two new tests parked (`trusted_ptr_cmp_ni_guard*`, an
    older lint gap); Audit QL2's D1, D2 and N1 carried (lint layer only) instead of a third lint round; Audit Q's S1 to
    S3 taken as listed limits (fail closed), S1's narrowing left to question 671.

## M4.6 session 10 (2026-12-21): session 9's open questions (answered by the owner), and questions from 673

The owner answered session 9's §8 questions in the main checkout's `internal/handoff.md` (uncommitted there) and in the
session's first message: "M4.6 Session 10 using a as the answer to questions 671 and 672".

- **671. Some wrong programs outside the suite end in the internal check instead of `permission`** (question 668's
  fix; Audit Q's S1). Fail closed. **Answer (a):** accepted as the listed limit it is (record 0075 item 9); nothing is
  built. Not taken: (b) a later session restores the old text in those shapes.
- **672. Question 667's build** (the design `internal/pending/m4.6/s9/667/design-667.md`). Unsound in principle before.
  **Answer (a):** in M4.6 session 10, with the design's three defaults: (i) groups D (compiler identity) and E
  (capability probes) in the first build; (ii) groups F (`__cpp_*`, `__cpp_lib_*`) and G (instruction-set macros)
  later, as stated residuals; (iii) a listed name in a skipped group or an unused macro body refused too. Not taken:
  (b) a side session; (c) after M4.7. Built as decision 0011 item 4's sub-item "No configuration macro read in a
  verified file" (`config_macro_read`).
- **Settled by the orchestrator with the advisor, for the owner's review (all fail closed; within answer 672):**
  - *Reached names (route (a)).* The design's expansion records see every use of a system macro that expands a
    defined listed macro, but not one that expands a listed macro cerastes leaves undefined (no record exists).
    **Settled:** the taint closure of decision 0074 item 18 (a) over the listed names, for macros defined outside the
    verified files; a verified file's read of a tainted name is refused (also `#ifdef __GNUC_PREREQ`, which makes no
    record). Fail-closed insurance: the session's evidence found no system macro on Linux that names an undefined
    listed macro (macOS is not measured). Wider than the design the owner answered; the suite holds no read of a
    tainted name that is not refused earlier.
  - *What the record states besides the design:* one error per line (a fixed order of the routes); the reads the
    scan counts though they are not reads (a listed run in a raw string, a character literal, a pp-number, a macro
    parameter's name), as fail-closed limits; a record with no positioned root refused with no position; the residual
    of a native build given a `-D` the verifier refuses (the reserved feature macros are written in the program's own
    text, not given as `-D`, item 2); routes (a) and (c) measured on Linux only.
- **673. Two existing tests flip under question 667's rule** (asked in text after a push notification at about 19:37Z;
  the owner's "A" at about 19:40Z). Fail closed (both become rejections). `tests/memory/lit_has_paste_not_a_file_query.c`
  (`verified`, question 647's neighbour: a pasted `__has_*` that is not a file query) pastes `__has_c_attribute` /
  `__has_cpp_attribute` and evaluates it in `#if`: a group E capability probe, refused by the new rule; its twin
  `negative/lit_has_paste_not_a_file_query_wrong.c` (`error postcondition`) is refused before Silicon. **Answer (a):**
  both re-expected as `rejected cerastes-config_macro_read`; every `__has_*` the front end knows is now a file query
  (647) or a capability probe (667). Not taken: (b) rewrite both to a paste no rule refuses; (c) delete both.
- **674. Two standard macros refused through the list's additions** (asked in text after a push notification at about
  19:53Z; the owner's "Follow recommendation" at about 19:53Z). Fail closed. The regenerated evidence added 20 names to
  the list under the design's own membership rule (a difference at the default flags or under an ordinary flag:
  `__FLT_EVAL_METHOD__` and its kin, `__GCC_IEC_559`, the `<stdc-predef.h>` names, `__STDC_HOSTED__`, `__STDC_UTF_16__`,
  `__STDC_UTF_32__`, `__LITTLE_ENDIAN__`, `__BITINT_MAXWIDTH__`, five compiler-identity names), and two standard macros
  expand to them: `FLT_EVAL_METHOD` (`<float.h>`) and `BITINT_MAXWIDTH` (`<limits.h>`, 8388608 under cerastes and clang,
  65535 under gcc 16); no test, example or vlibc file reads either. **Answer (a):** keep both names; a program that
  reads either macro is refused. Not taken: (b) leave the two names off, a stated residual.
- **Settled by the orchestrator with the advisor (fail closed):** the 20 additions themselves (the design's §1.3 rule
  applied to the regenerated evidence; the suite holds no read of any); `CHAR_MIN`, `CHAR_MAX` and `math_errhandling`
  (indirect macros a flag changes) left off and stated as a residual, an open question for the owner at the close.
- **675. 107 public macros that gcc and cerastes define differently** (Audit A's B3; asked in text after a push
  notification at 20:56Z; the owner's "A" at about 20:57Z). Unsound in principle while unlisted. cerastes reads clang's
  `<float.h>` and `<tgmath.h>` and glibc, a gcc build reads gcc's own: in C 79 names only gcc defines (`<float.h>`'s
  C23 `FLT_SNAN`, `DBL_SNAN`, `LDBL_SNAN`, `*_IS_IEC_60559`, `DEC_EVAL_METHOD`, `DEC32/64/128_*`, `DEC_INFINITY`,
  `DEC_NAN`, and 46 C23 `<tgmath.h>` macros `acospi` to `ufromfpx`); in C++ 28 glibc macros that one C++ library
  suppresses (`timeradd`, `ITIMER_*`, `isascii`, `toascii`, `NL_SETD`, the `is*_l` family). No test reads any; no new
  taint. **Answer (a):** listed now, a sixth group (H, "the build's own headers"); `static_assert` and `thread_local`
  (defined as macros by cerastes's headers for the keywords) stay off, which would refuse ordinary code. Not taken:
  (b) stated as a residual for a later session.
- **676. An older unsound hole in the source scan of record 0074 item 18** (Audit A2's B2; asked in text after a push
  notification at about 21:33Z; the owner's "A" at about 21:35Z). Unsound, at the pushed tip: the scan's reader took a
  `'` in a number for a digit separator before `$` or a byte from 0x80, paired the quotes one off and read live
  tokens as a string, so a hidden `__COUNTER__` (and, in session 10's rule, a hidden `#if __OPTIMIZE__` or `##`)
  reached Viper. **Answer (a):** fix the shared reader in session 10, fail closed (record 0074 item 18 amended): a `'`
  continues a number exactly where EDG's lexer says; next to `$`, a high byte or a UCN both readings or a refusal; the
  audit's shapes pinned; generated shapes checked against gcc and clang; every existing verdict unchanged. Not taken:
  (b) state it and fix it later.
- **Settled by the orchestrator with the advisor (Audit A2's B1 and B3 remainder; fail closed):** the paste gate
  reads raw bytes (`##`, `%:%:` anywhere in a verified file's spliced text, a command-line body or a reached macro's
  text), the reach rooted also in raw identifier runs; `CERASTES_ATTRIBUTES_`, `VLIBC_STRING_H`, `VLIBC_STDLIB_H`
  stated beside `__CERASTES__` (vlibc's verified shim headers read their own guards, so they cannot be listed).
  - *The gate and the pieces split* (the test-mutator's prediction: raw comment runs as pieces would flip
    `tests/annotations/pp_paste_ident_outer_harmless.c`): the gate reads raw bytes and raw identifier runs, comments
    and literals included; the pieces, the targets they form and the reported line rest on the reader's identifiers,
    as the direct reads do. No existing test changes.
- **677. The third audit re-read blocks: commit with the remaining holes stated, or hold** (Audit A3; asked in text
  after a push notification at about 22:28Z; the owner's "A" at about 22:38Z). Unsound residuals either way (holding
  leaves the tip without the rule). Audit A3 found two items this session caused (a macro text the reader cannot read
  was read only up to the failure, a regression of the `__COUNTER__` channel against the tip; the paste gate's raw
  runs did not split at a non-identifier UTF-8 character) and older or exotic reader disagreements (a non-identifier
  UTF-8 character glued to a name in a computed `#include`; header names followed by a comment opener; `#warning ...
  /*`, where clang alone differs; a digit separator in a skipped group; a lone carriage return). **Answer (a):** c7
  fixes the two, a scoped re-read, the commit and the full check tonight; the rest stated as unsound residuals in
  records 0011 and 0074, for a later session that scans the front end's own tokens. If the scoped re-read finds
  another item this session caused, nothing commits. Not taken: (b) hold for an eleventh session; (c) commit c6 as it is.
- **Settled by the orchestrator alone under answer 677, for review:** Audit A4's N1 (a non-identifier UTF-8 character
  glued to a piece of a formed name, `i5_piece_glued.c`, verified on c7; its `__COUNTER__` twin reaches Viper at the
  base) is the stated B2 residual, its wording widened in records 0011 and 0074, not a new item the session caused.
- **The full check's second run** (the owner, about 03:46Z on 2026-12-22, asked why it ran: "Stop, cleanup and make
  your last commit so we can move to the next session"). The first full check was red on one Silicon timeout under the
  box's load (the test passes alone; question 681); the plan's one more run was started at 03:42Z and stopped at 03:47Z
  by the owner's word; the session closed on the first run, its later stages run on their own, and the solo rerun.

## M4.6 session 10's close (2026-12-22): questions 678 to 681 (the owner: "Follow recommendation for all 4", about 03:52Z)

- **678. Standard macros that a language-changing flag redefines through a system header** (`CHAR_MIN`, `CHAR_MAX`
  under `-funsigned-char`, `math_errhandling`, `__WCHAR_MAX__`, `FP_FAST_FMA`). Unsound in principle, older than M4.6.
  **Answer (a):** keep the stated residual (decision 0011 item 4); such a flag makes another program, which the page
  says. Not taken: (b) list three of them.
- **679. The source scan's open shapes** (decision 0074 item 18; Audit A3). Unsound. **Answer (a):** a short session
  soon (a side session, or the first part of the next row): refusals for a lone carriage return in a verified file, for
  `/*` after a header name or on a `#warning`/`#error` line, for a digit separator in a skipped group; the upstream EDG
  check of X1 and X2. The token-stream scan goes with M8's preprocessor work. Not taken: (b) the token scan now; (c) M8.
- **680. The paste limit's cost** (decision 0011 item 4, the formed-name route). Fail closed. **Answer (a):** accept the
  listed limit; the precision (which tokens a paste can join) with M8's preprocessor work. Not taken: (c) the driver's
  `-Ulinux -Uunix`.
- **681. A Silicon timeout in the full check** (`heldgroup_lend_strcpy_into_range_param_wrong.c`, C++20, 300 s on a
  loaded box; 35 s alone). Fail closed. **Answer (a):** move it to `tests/long/memory/negative/` with `timeout: 900`; the
  owner added the move to M4.6 session 11 ("Just add it to the next session"). Not taken: (b) leave it.
- **An eleventh M4.6 session** (the owner, 2026-12-22, after the close: "Actually lets just do one more session since it
  seems it ... which will be the final"): M4.6 session 11 builds question 679 (a)'s refusals, the last of M4.6.


## M4.6 session 11 (2026-12-22): questions from 682 (asked in text after a push notification, each with a 15-minute default)

- **682. Two older failures of the nightly CI** (asked at 04:09Z). Fail closed (failing tests, no wrong proof). macOS's
  `<stdlib.h>` appears to declare another `mergesort`, so the three merge sort tests of `tests/long` were refused there in
  C23 (the static part red in the last three nightlies); `insertion_sort_array_wrong.c` ran past the 300 s limit on two Ubuntu
  jobs and once before. **Answer (a), the default:** the function renamed `merge_sort`; the insertion sort twin to
  `tests/long/` with `timeout: 900` (`e11f7819`). Not taken: (b) only the rename; (c) neither.
- **683. Five texts that the front end's preprocessor evaluates otherwise than gcc and clang** (asked at 04:37Z; found by
  session 11's comparison of the three preprocessors; built after 15 minutes; **answered by the owner at 16:34Z the same day: (a), keep all the refusals as built**). **Unsound**, older than the session: `, ##__VA_ARGS__`
  with an empty argument (ordinary code), `__LINE__` in a call over several lines, a `u'a'` constant and a constant above
  2^64 - 1 on an `#if` line, `push_macro` with another argument than one string. The recommended (a) was to refuse all five,
  and it would have turned two existing expectations (`tests/annotations/pp_gnu_comma_paste.c`, `verified`, and its twin) into
  rejections. **Built instead, without any changed expectation:** all five refused (decision 0011 item 4, "No text that the front
  end's preprocessor evaluates otherwise than the compilers"), the comma only at a use whose variadic argument can be empty, so
  that both tests stay as they are. An `expect:` line changes on the owner's word only (invariant 1); his 15-minute rule was not
  taken to cover it. Not taken: (b) only the comma; (c) state all five for M8. The audits added to the same sub-item computed
  includes, pastes, strings and a `defined` inside a macro's argument in conditions, and macro names outside ASCII (each verified a
  wrong program); `2e0ad030`. The owner's choice, with the over-refusals of `2e0ad030` in front of him: **(a) keep them all**. Not taken then: (b) let `__LINE__` through in ordinary text on
  one line (its own change, audit and full check; a missed case unsound); (c) remove some and state them open. M8's token-based scan can give most over-refusals back.
- **684. One existing test refused for another reason** (asked at 05:05Z; not answered; **withdrawn**: no longer needed). Question
  679's first builds refused a character outside ASCII in a `-D` value (the front end reads the value's bytes one by one:
  `-DX=ê` verified a wrong program) before the configuration-macro rule ran, so
  `tests/scalar/negative/config_read_command_line_paste_gate_utf8.c` changed its tag. The refusal is now reported last and the test
  keeps its error.
- **Settled by the advisor** (`internal/pending/m4.6/s11/audits/advisor-report-1.md`; each fail closed): the form of question 679's
  rule: five readings of a line compared, with the owner's own wording kept as a floor on `#include`, `#warning`, `#error` and
  `#pragma mark` lines that rests on no table (**for the owner's review:** the floor refuses `#include <stddef.h> /* a comment
  over two lines */`; the comparison accepts a digit separator in a skipped group, or a comment closed on a `#warning` line,
  which the answer's words refuse); the shapes outside his list refused in the same rule (a null character, a backslash in a
  header name, characters outside ASCII that are no letters, raw-string prefixes, a `#` after a comment's end, `#elifdef` in
  C++20, gcc assertions); the new tag `ambiguous_source_text`.
- **Settled by the orchestrator** (each fail closed): the byte in `heldgroup_lend_strcpy_into_range_param_wrong.c` is read into a local
  before the failing check (question 681's move alone did not stop the C++20 timeout; same `expect:` line); Audit C's N1, outside
  question 683's list, taken as blocking; Audit E's over-refusal (`#if LEVEL > 0 && !defined(LOG_FILE)` with a string macro
  `LOG_FILE`) pinned with home M8 after more than three rounds on the item.

## The planning of S11 (2026-12-21): questions 750 to 757

**Answered by the owner in the planning's dialog (2026-12-21):**

- **750. Spikes at planning.** Plan mode forbids writing files; the planning wanted three small spikes (the frozen
  base binary on scratch programs; emitted Viper edited by hand; the same edit timed on the merge sort), scratch
  files only in the session scratchpad, one verifier run at a time. **Answer: "Run them now"** (as at M4.5f3's
  planning). Run: four spikes (the fourth, on the residuals, after answer 751);
  `internal/pending/s11/planning/spikes.md`. Not taken: no spikes, each unknown a Step 0 table.
- **751. The three guard residuals of the same loop place** (`internal/notes/m8.md`, "Added by M4.5e2 session 5";
  all fail closed). **Answer: "Take all three"** (the widest of three options): S11 is two sessions against its row's
  "1 (short)". Not taken: leave them in M8 (the planner's recommendation); take residual 3 only if shown. *A
  correction of the question's text:* it said residuals 1 and 2 change "hundreds of programs"; the base
  regeneration gives at most 134. Spike 4 then showed residuals 1 and 2 with three correct programs that fail
  today, and no program for residual 3.

**Settled by the planner, for the owner's review (each fail closed):**

- **752. Where the cell place is emitted.** Every pointer local of an array-allocated type gets it, under `B != null
  && !tk`; not only those whose assignments show they may need it. Spike 3 saw no cost; the plan's §5 fixes the
  time rule before the session's numbers, with the narrowing by assignments as its pre-approved fallback.
- **753. The types.** Every array-allocated element type: the eight integer types and the three character types
  (M4.6 made character buffers array allocations, and spike 1 shows the limit for a `char` member). Tests pin
  `int` and `char`.
- **754. An explicit apart conjunct** between the cell place and another root's range place, although the token
  ghost implies it: a reader of the Viper (and the lint) sees a conjunct, and the audit checks the implication
  instead of resting on it.
- **755. Part U, the unit-switch sweep.** A proof of the row's claim on the corpus: to each of the 681 heap programs
  with a loop an unrelated function that allocates arrays of every element type is appended in a scratch checkout,
  and every program must keep its `expect:` lines. What it finds in a loop's places is fixed in the row; what it
  finds through record 0065 item 17's rows outside a loop (the per-type `free` rows, the `len == 1` user rows) is
  listed in `internal/notes/m4.8.md` and told to the owner at the close; a must-fail program that verifies stops
  the session unless its pin says it is a false alarm on a correct program.
- **756. Residual 3 and a fourth sibling.** Residual 3 is closed by an argument and a pair of tests if the session
  finds no program for it (table T-C); its fix is built only if a program shows it and the audit agrees with the
  premise. The cold read found one more guard of the family that `m8.md` does not name (a cell place against an
  array part whose root may be null, `lower.cpp` 28268): it is given the null test only if a program shows it in 30
  minutes (table T-B), else it is a line in `m8.md`.
- **757. Nothing of the planning on `main`.** M4.6 session 10 is live on `main`'s handoff and M4.7 on its own
  branch; the planning's one commit is on the branch `s11`, and `plan.md`'s rows and the status entry are folded in
  at S11's close (`plan-md-rows.md`, `status-entry.md`).

## S11 session 1 (2026-12-21/22): settled without the owner, for review (questions 758 to 772)

None lets a wrong program verify; an item has no soundness content unless it says it is fail closed. Reports:
`internal/pending/s11/s1/` (`advisor-report-1.md`, `advisor-report-2.md`, the audits).

**With the advisor:**
- **758. The owner's flag clause in a unit with an array** (`flag_follows`, fail closed): its early return for an
  array-allocated pointee is removed. Not taken: keep it (the sweep would then report `owning_loop_handoff_read.c`).
- **759. A fifth kind of changed Viper line** (the separation rows of a written `owns_block` site against the new cell place)
  is one the plan's table T-A may list, not a stop. No program of the suite shows it.
- **760. The new place's conjunct `!tk` also guards the arms of a user invariant's read chains** (fail closed).
- **761. The split of two pointers of different types stays** where it stood, by a condition that keeps the old case.
- **762. Two defects of the base found by the probes are not fixed in S11** (both fail closed: a crash, an exit 3 on a correct
  program): `internal/notes/m4.8.md`, "From S11", with reproducers.
- **764. The self-test's pin of `h1c_free_in_the_loop`** (the number of mapped rows at one position, 3 to 4: the cell place's
  own back-edge row) follows from the pre-approved V-A and is no `expect:` line: corrected.
- **765. The null test's fourth site** (a value place against a heap array part) was taken by table T-B's third row, since two
  correct programs fail for it; three of its programs lie outside the planning's count of 134.
- **766. A place beside an array part of its own root** keeps the conjunct without the null test (equivalent there).
- **767. Part B's 52 programs ran through Silicon on this workstation**, one run at a time, not on the box as the plan says for
  batches over 40 runs: the box held M4.6 session 10's full check.
- **768. The Memory page names the receiver limit** (question 763) with a workaround that a committed test shows.
- **769. A gap of the lint older than S11** (a user clause whose read chain lost a range arm, or is gone, on one line lints
  clean; not a gap of the verifier) is not closed in S11: `internal/notes/m4.8.md`, "From S11", with the mutants and two
  rules to weigh. The auditor had marked it blocking by the letter of its briefing.
- **770. The plan's gate "Part B in session 1 only if Commit 1 has landed by hour 5.5"**: the advisor allowed 04:30Z for
  Commit 1 (and 06:00Z for Commit 2) in case the lint's re-reads passed it; Commit 1 landed at 03:46Z, two minutes inside the
  plan's own gate, so the allowance was not used.

**At the close, with the advisor** (`advisor-report-3.md`):
- **771. The sweep's 15 differences are not fixed** (fail closed; no verdict changes): "As built" corrects the record's claim
  to verdicts; `internal/notes/m4.8.md` and `m8.md` have the lines.
- **772. The row closes with session 1**, with one shape of residual 3 not run (the base crashes on it).

**By the orchestrator:** the sweep's tool keeps each copy's `native-ok` line (the harness refuses a positive without it), and its
appended function returns early after each failed `malloc` (without that it did not verify in 200 s); a mutation battery of the
lint bounded by class and line kind; the new lint rule for the read chains' arms (table T-L's third row left no choice: a mutant
verified a must-fail program); the lint's exact admission of a guarded range atom's test (a correct new test was refused); four
new tests reshaped around older limits of the lint, the originals kept (`lint-limits/`); a gap of the lint found by Audit LB
(the `offset_of == 0` terms) sent to `internal/notes/m4.8.md` by analogy with 769; "the row cannot fail" accepted as the reason
for five surviving mutant groups (the same condition is the loop's proved invariant); a false alarm of another cause pinned with
home M8 (`heap_array_loop_share_given_false_alarm.c`: after a callee keeps a share of an array's first element, a loop may not
write the other elements).

**Open, for the owner:** question 763 (`internal/handoff.md` §8).

## The planning of S16 (2026-12-22): questions 780 to 785, and the owner's answers to 671, 672, 727 and 763

S16 numbers its questions from 780 (clear of M4.6's on the branch `m4.6`, M4.7's to 732 on the branch `m4.7`, and
S11's 750 to 772); its sessions go on from 786. **M4.7 goes on from 800 once it passes 749** (the owner tells that
session: it reads nothing of `main` before its Merge M).

**The owner's answers of 2026-12-22, written in `main`'s handoff §8 after S11's close** (`git show
119d3d93:internal/handoff.md`) **and in the M4.7 worktree's handoff:**
- **763** (S11: a loop beside a structure pointer that may be null reports a false `permission`; fail closed).
  **Answer (a):** a short session of its own before M4.8 (the rule, its proofs, an audit). It is S16's lane B. Not
  taken: (b) M4.8; (c) M8, as pinned.
- **727** (M4.7 session 2: a leak that is not reported beside an `owning` parameter of a function without a body;
  unsound today). **Answer:** "Side session that can be combined with the side session that S11 asked for. I will
  handle this." It is S16's lane A; its form is answer 781.
- **671 and 672** were M4.6 session 9's questions. M4.6 session 10 had settled both on its branch on 2026-12-21
  (the owner's first message: "M4.6 Session 10 using a as the answer to questions 671 and 672": 671 (a), nothing
  built; 672 (a), question 667 built as `0d353fb0`); `main`'s handoff still listed them because S11 branched before
  session 10 closed. On 2026-12-22 the owner wrote under them in `main`'s handoff: 671 "b"; 672 "b, can be done in
  the same side session as the questions above and below". **672 is moot** (built on the branch `m4.6`; no work in
  S16). **671:** question 780.

**Answered by the owner in the planning's dialog (2026-12-22):**
- **780. Which answer to question 671 stands.** Fail closed either way (no wrong program verifies): outside the
  suite, some wrong programs whose callee keeps a lent read cell end in the internal check (exit 3) instead of
  `permission` (Audit Q's S1). The question gave what (b) would be: (i) in a file that declares a predicate the lend
  gets its text of before question 668 back (the lowering can know the file has a predicate; probe `p3` returns to
  exit 1, probe `p4` returns from one error to two); (ii) for a call whose alias the caller can prove (`if (p == q)
  keepr(p);`) no static test is known. **Answer: "(b) Build both halves"**: a third lane; the predicate half built,
  the provable-alias half designed with the advisor and built only if a sound static test is found, else parked with
  its probe. It replaces (a) of 2026-12-21. Not taken: (a) keep it listed (the planner's recommendation); (b) the
  predicate half only.
- **781. The form of lane A's fix (question 727).** **Unsound as first worded.** The plan's cold read found, by
  reading (nothing was run), that keeping the dropped clause only for a function without a body would let a second
  file free a block that the defining file never proved: today cerastes drops `owns_block(*r)` on both sides when the
  result could be the `owning` parameter's object (`src/vir/lower.cpp` 9517, 24002 to 24007, 24385 to 24390), and a
  body is reported only if it still holds a block at its return. M4.7 closed the same mechanism for `static` locals
  with a refusal (record 0076 item 8 (B)). **Answer: "Both sides"**: the clause is kept for a function without a
  body, and a function with a body proves it at each return where the result is not the covered object; the Viper
  of the functions that hand out a `static` structure with an owning field changes too (counted in Step 0; no
  verdict expected to change; the time rule applies); if the time rule fails or an `expect:` line would change, the
  session stops and asks, with the refusal as the fallback. Not taken: the refusal at the declaration (sound, the
  smallest change; a correct program of the shape rejected until M6 or M8); the clause for a declaration only, with
  the two-file gap stated beside question 726's (not recommended: it opens a hole where the tool fails closed today).

**Settled by the planner, for the owner's review:**
- **782. Lane B's null test is uniform at the receiver sites** (fail closed either way; sound by the same argument:
  where the other root is null every value place of it is off). It changes the Viper of the about 122 programs that
  question 763 named to the owner, 9 of them in the form where an outcome could change; the 113 are text only by
  the axioms `member_inv` and `loc_nonnull` (inferred by S11's edg-backend, not run). Not taken: the test only where
  the other place is a member of its root (about 9 programs): a rule with a case split that leaves the forms the
  count could not see to the axioms.
- **783. Three lanes at once** (no soundness content): the three fixes touch disjoint functions of `lower.cpp`, so
  each lane has a worktree, an il-analyst and a test-mutator of its own, with one edg-backend and one lint-owner
  (the owner: "you may use additional agents beyond our normal 3-4 but using the existing agents definitions");
  one build at a time on the machine; lane A lands first; lane C's code only behind a gate at hour 4.5.
- **784. The base is `main`** (no soundness content): nothing waits for M4.6's or M4.7's merge; S16 merges `main`
  before its full check if it moved, and its close writes what M4.7's Merge M must know (lane A's `closure_cover`
  and M4.7's `may_cover` and `cov_of` are one mechanism; lane A's tests are the tripwire).
- **785. Lane C's alias half has one candidate** (fail closed): a call dominated by a test that equates the lent
  parameter with a pointer rooted in a held group keeps the text of before 668. A mapped row at the return for the
  aliased model, which would also close the listed keeping-callee limit of record 0075 item 9, is not built without
  the owner (it changes the Viper of every function that holds a group and returns a parameter's atom): counted by
  a scan, a question at S16's close.
- **The planning ran no spike** (nothing was built or run): each unknown is a Step 0 table of the plan. One cold
  read (a read-only agent): `internal/pending/s16/planning/cold-read.md`.

## The planning of M4.7 (2026-12-21): questions 700 to 716

The plan: `.claude/plans/m4-7-function-pointers.md`. Every option of 700 to 703, 715 and 716 was fail closed (a form
that is not built stays refused at its C line); 714 says where it is not. The planning ran no spike or probe: the
facts told with each question were read, not run.

**Answered by the owner in the planning (the question dialog; two rounds):**
- **700. Where may a function pointer stand?** Told: the two owed ports need one only as a parameter, an argument
  and the callee of a call; the base plan was 4 sessions (likely 5) against the row's 1. *Options:* parameters,
  arguments, locals, comparisons and calls (recommended, by the consumer rule); also structure members and globals
  (the hole a user meets first; +1 session); also arrays of function pointers and function results (+2 sessions).
  **The owner: arrays and results too.** *Where it applies:* the plan's §1, record 0076 items 9 to 11, Parts C and
  R.
- **701. What does M4.7 owe for `byref.c`?** Told: `nodes_filter(struct node **n, int_predicate *p)` requires
  `*n |-> ?node &*& nodes(node, _)` and recurses on `&(*n)->next`; cerastes refuses a predicate instance over a
  loaded place (record 0070 item 2), which concerns predicates, not function pointers; VeriFast's `filter.c` is
  the same program one tutorial step earlier, with `nodes_filter` returning the new head. *Options:* `filter.c`'s
  shape with the by-reference form pinned for M8 (recommended; no extra session); build the by-reference form
  here (+1 session, likely 2); `filter.c`'s shape now and a flat row before M4.8. **The owner: build the
  by-reference form.** *Where it applies:* items 13 to 16, Part N1; the port is `byref.c` whole.
- **702. How does a contract say that a function pointer may be called?** Told: a function type is a typedef with
  `requires` and `ensures`; the conversion of a function to that pointer type is where cerastes proves the
  function meets the type's contract; the text also said that nothing is assumed, which 714 corrects. *Options:*
  by type, nothing to write but `p != NULL` (recommended); a written atom `cerastes_callable(p)`, as VeriFast's
  `is_int_predicate(p) == true`. **The owner: by type.** *Where it applies:* items 2 and 3.
- **703. Where do the planning's documents go, and when does M4.7 start,** M4.6 session 10 running in
  `.claude/worktrees/m4.6` and about to rewrite the handoff, `plan.md`, the status log and this file? *Options:* a
  branch `m4.7` holding only new files, M4.7 starting after session 10 (recommended); the same branch, M4.7
  session 1 starting beside session 10; the cleanup on `main` now. **The owner: the branch `m4.7`, session 1
  beside session 10.** *Where it applies:* the plan's §0 (the shared machine limit, Merge M, the planning's
  texts in `internal/pending/m4.7/planning/`).
- **714. What is trusted about a pointer this file did not make?** (A correction of 702's text, after the
  advisor's read.) Told: every function this file converts to a pointer type is proved by a dispatcher Silicon
  verifies; a pointer can also come from another file; a closed list with no trust verifies a function that
  takes a callback vacuously in a file that converts nothing to its type (unsound); another file can hand back a
  pointer to one of this file's own exported functions, whose `static` locals the call would then miss (unsound
  as first drafted). *Options:* one trusted method per function type, the exported functions with the type's
  signature as possible targets whose `static` locals pass through the call, and a recursion through a possible
  target refused (recommended; sound and fail closed); the same, but that recursion a stated limit (unsound in
  principle for termination only, as record 0013 item 5's limit is; fewer refusals); a closed world with no
  trusted method (unsound in principle for any file linked with others; a library file cannot be verified).
  **The owner: the trusted method, the cycle a stated limit.** *Where it applies:* items 5 and 8; record 0013
  item 5 widened; the Verifying page.
- **715. A function that is only declared and takes or returns a function pointer** (the user's own callback API
  split over files). Told: the draft refused it without having asked; it can be accepted by treating it as a
  function that calls through the pointer type; `atexit`, `signal`, `qsort` and `bsearch` stay refused either way.
  *Options:* refuse, home M6 (recommended); accept it here (+0.5 session). **The owner: accept it in M4.7.**
  *Where it applies:* item 8, Part X.
- **716. `&x` of a pointer local as the by-reference argument** (`push(&head, 1)`). Told: `byref.c` passes only
  the address of a member; a list variable whose address is taken gets none of the predicate machinery today.
  *Options:* build it as a second commit after the port (recommended; +0.5 to 1 session); pin it, home M8.
  **The owner: build it, after the port.** *Where it applies:* item 17, Part N2.

**Settled by the planner (704 to 713; one advisor read of the draft), for the owner's review.** Each is fail
closed.
- **704. The contract is written on a typedef of a function type**
  (`typedef bool int_predicate(int x) CERASTES_REQUIRES(…) CERASTES_ENSURES(r, …);`), VeriFast's own form in
  cerastes's grammar, by a fork series on today's pin merged into the fork's `cerastes` (as question 579 chose for
  the ghost series; the upstream merge stays M5b's). The fork refuses it today (#1835). No form without a fork
  change exists: a macro cannot make one declaration a typedef to an ordinary compiler and a contract carrier to
  cerastes. *The owner's step:* one push of the fork, asked for in session 3.
- **705. A function type without a contract** (a plain typedef, `bool (*)(int)`) has the empty contract and is
  identified by its parameter and result types; a typedef with a contract is its own type. A function converted
  to a plain type must need nothing. Follows record 0011 item 5 (a function with a body and no contract is
  callable).
- **706. The encoding.** A value is a number (0 null, a positive number per function the unit converts); the
  proofs are the branches of a dispatcher the encoder writes and Silicon verifies; no Viper domain, axiom or
  `inhale`. The dispatcher, not a bodiless method, because it is a function among the others: the implicit atoms
  of `static` locals, the read-only groups and the cycle check see through it.
- **707. A recursion through a pointer that this unit can see is refused** (a cycle through a dispatcher and an
  implementer, or through a declared-only function and an implementer): the dispatcher has no measure and a
  function type takes none. Home M8 (a measure on a function type).
- **708. Categories.** A call through a pointer that may be null is `null-dereference`; a function that does not
  satisfy the type it is converted to is the one new category, `function-type`, reported at the conversion with
  the underlying row's text.
- **709. `functions.c` without its predicate families** (the row's scope sentence): `fmap` has the empty contract,
  `map` and `maprec` keep the length, the two value checks of `main` are in the port's "Left out"; a test written
  for cerastes (`fnptr_map_plus_one.c`) keeps them with a contract type. **Not asked:** a pure application of the
  pointer in a contract, which would replace the families, is M8.
- **710. What is not built** (the plan's §1). Narrowings the owner was told of at the approval and may reopen: a
  function type whose parameter or result is a function pointer; a predicate instance in a contract type's
  contract (713); a `const` structure of function pointers (S15); a contract on a typedef of a pointer to a
  function; markers and `owning` in a function type's parameter list.
- **711. A `const` array of function pointers** is built on record 0075 item 11's read-only storage (answer 700's
  dispatch tables are usually `const`); every other `const` function-pointer object is S15's.
- **712. The port counts by `cerastes_seq_len`** of the value sequence, as `reverse.c`'s port does, so `nodes`
  carries no bound clause and `nodes_filter` states no count.
- **713. A contract type's contract follows the rules of a contract on a function without a body** (no predicate
  instance: record 0069 item 4; rule P: record 0037 item 12; record 0052 item 2a), because the trusted method
  assumes it (the advisor's read).

**The advisor's read of the draft** (`internal/pending/m4.7/planning/advisor-read.md`): twelve findings; the two
unsound ones (a function of this unit handed back by another; the rule set of a type's contract) are 714 and 713;
the others changed the plan's P94 and S62 tables, its session 1, its §0 and its audits.

## M4.7 session 1 (2026-12-21): questions 717 to 722

*(Numbered on from the planning's 700 to 716. The advisor's call 1: `internal/pending/m4.7/s1/advisor-report-1.md`; the
points as the orchestrator raised them: `record-open-points.md` beside it.)*

**Open, the owner's** (in full in `internal/handoff.md` §8):
- **717. A `static` local that a function called back by name can change** (unsound in principle today, older than this
  row). *Recommendation:* close it in Part X, for every unit; unanswered when Part X starts, that is built (fail closed), but a test's `expect:` line waits for the owner.
- **718. One `expect:` line outside the plan's Flips** (Part C; fail closed). *Recommendation:* F4 gains `forall_reject_form_pointer_global.c`. No timer default: it is the owner's (invariant 1), needed before Part C's commit.
- **722. Two forms nobody asked about** (fail closed): a `const` local or parameter that is a function pointer, and a
  user predicate over a structure with a function-pointer member. *Default:* both stay refused, as record 0076 is filed (S15, M8). *Recommendation:* accept the first in Part A, on the owner's answer.

**Settled with the advisor at record 0076's filing, for the owner's review:**
- **719. Which `static` locals a call through a pointer may change** (record 0076 item 8). The owner's answer 714 named
  "an exported function of this unit with the type's signature". Two programs verified wrongly under that rule although
  every unit was verified and no assumption was broken: a callback of ANOTHER type registered earlier (`set_hook(cb)`,
  then a call through a different pointer whose foreign target calls the hook), and an exported function of another
  signature that the foreign target calls by name. **Settled:** the escaped functions, that is every function the unit
  converts to a pointer and every exported function with a body (`main` apart), pass their `static` locals through
  every call of a pointer; every declared-only function (vlibc's apart) passes those of the converted ones. Fail
  closed; it widens 714 and narrows nothing; no program without a function pointer changes. *Alternative:* the narrower
  rule with the two flows as stated limits (a wrong program verifies).
- **720. The message of a function that does not satisfy a type** (item 5): "`f` does not satisfy `K`: [<the row's
  category>] <the row's own message>", one note (the clause that fails). The lint reads the category back from the
  bracket, and a test may state it: `expect: error function-type:<row category> @ L<n>` (a new spelling of the
  harness's grammar, built in Part A). No soundness content. *Alternative:* the bare category, which leaves the lint's
  category rules blind inside a dispatcher and 31 different errors with one name.
- **721. What the readers take** (items 1 and 4). A function's name may be an operand of `==` and `!=` in contracts,
  `check`s and loop invariants (it makes the function an implementer); the type is read from each declaration's own
  spelling and compared across a function's parameters and result and a variable's declarations (the front end's
  composite type loses a typedef and its contract); `K p` as a parameter is `K *p`; a contract on a typedef that has
  `cerastes_seq`'s shape is refused; C's compatible enumeration types are not taken as equal. Fail closed.
- The fork's redeclaration rule is stricter than a function's (record 0076 item 12): a later declaration of the typedef without the list is an error too. Accepted by the orchestrator alone; fail closed.
- `range_reject_function_pointer.c` (F5) changes in Part A, not Part R (its parameter's type is what refuses it today):
  inside the Flips' pre-approval; the orchestrator, with the advisor.

## M4.7 session 2 (2026-12-21): session 1's open questions (answered by the owner in the handoff's §8)

- **717: (a).** The hole of a `static` local that a function called back by name can change is closed in Part X
  (session 3): a function that is only declared (vlibc's apart) carries the `static` locals of every escaped function,
  exported ones included (record 0076 item 8, amended). The programs whose Viper changes are listed by rule before the
  code; an `expect:` line among them is the owner's.
- **718: (a).** F4 gains `tests/memory/negative/forall_reject_form_pointer_global.c`: its `unsupported_type @ L17` goes
  when Part C lands, `forall_function @ L20` stays.
- **722, a `const` local or parameter that is a function pointer: (a).** Accepted in Part A (record 0076 item 2,
  amended; every other `const` object that is not an array stays S15's).
- **722, a user predicate over a structure with a function-pointer member: (b).** Built in Part C (session 5; record
  0076 item 9, amended); session 2 sizes it and tells the owner.

**Settled with the advisor in session 2** (`internal/pending/m4.7/s2/advisor-report-1.md`), for the owner's review:
- **723. Record 0076 item 8's first two bullets in Commit 1** (fail closed; a deviation from the plan's split, no change
  of the record). The escaped functions, and their `static` locals' atoms on the trusted method, the dispatcher and every
  caller through a function type, are built in Part A, not Part X. Without them Commit 1 would verify a wrong program (an
  exported function sets its `static` local, calls through a pointer and checks the local), and items 5 and 7 of the
  record could not both hold. Part X keeps the declared-only functions (717's half; a function pointer in the signature
  of one). *Alternative:* the plan's split, a committed state that verifies a wrong program.
- **724. Part X may follow Commit 1 in the same session**, under gates read at the split point: Commit 1 landed by about
  hour 6; no compaction; the existing programs that Part X changes listed by rule before its code, an `expect:` line
  among them being the owner's; a fresh auditor; if Part X cannot land, the session closes on Commit 1. No soundness
  content.
- **725. The one `expect:` line that 717's fix changes: (a), the owner, 2026-12-21** (asked in the session at 22:24 New York
  time, answered the same evening). A `static` local that owns heap memory and whose address a contract of this file hands
  out (`return &s;` under `ensures(r, owns(*r))`) is refused at its declaration when a function without a body, or the
  trusted method of a function type, carries its atom: a caller in another file may write it while it holds the atom, and
  nothing here proves what it owns afterwards. `tests/memory/negative/owning_field_cover_fresh_leak.c` becomes `rejected
  cerastes-unsupported_declaration @ L20`; a new test, the same program with `pick` declared `static`, keeps the leak the
  old line pinned. **The refusal goes by type, wider than the question's text said** (told to the owner the same evening;
  his answer: "Ill follow your recommendation on how to proceed"): any function of the file, a declared-only one too,
  whose contract hands out a structure of the local's type makes the local refused, whether or not its own address is
  handed out; without it the lowering would drop the block of such a structure's field and a caller's leak would go
  unreported. The twin also renames `user` to `main` (an exported `user` reaches `pick`). *Not taken:* (b) accept it and state the trust on the page (two files that each verify can free one
  block twice); (c) leave the shape as it is today (717's hole stays for it). The rest of the question was settled with
  the advisor (`internal/pending/m4.7/s2/advisor-report-2.md`): for every other `static` local record 0054's rows for
  contracts without a body are not drawn (record 0076 item 8).
- **726. Two files can hold one `static` structure: (b) now, with (c) as the fix's home** (the owner, 2026-12-22, written in the
  handoff: "b now with c as the fix home"). Unsound today, older than this row: a function hands out the address of its `static` local (`return &v;` under
  `ensures(r, owns(*r))`), and a file that only declares it proves that two calls return two objects; in the defining file a
  parameter under `owns` is taken to be another object than the one the function returns. The page "Verifying a program"
  (the single-unit assumption) states the gap and the ways around it (M4.7 session 3); the fix is M6's contract manifest, in which
  the contract says "the same object each time". *Not taken:* (a) refuse such a function when its name has external linkage
  (about 18 `expect:` lines).
- **727. A leak that is not reported beside an `owning` parameter of a function without a body: a side session** (the owner,
  2026-12-22, written in the handoff: "Side session that can be combined with the side session that S11 asked for. I will handle
  this"). Unsound today, older than this row; the proposed fix is (a) of the question: the lowering keeps the clause that
  hands over `*r`'s block when a function without a body does not cover it (program and control:
  `internal/pending/m4.7/s2/probes/q727_p2.c`, `q727_p2_control.c`; `git show d38b89dc:internal/handoff.md` §8 has the full text).
- **728. Which `static` locals cover the output of a function without a body** (settled with the advisor after Audit X;
  `internal/pending/m4.7/s2/advisor-report-4.md`, `auditor-report-3.md`). Audit X found a wrong program that verifies, on
  Commit 1 too: a declared-only function returns a pointer to a part of a `static` structure whose address an exported
  function hands out. **Settled:** only a local that a function with a body **hands out** (by the lowering's own test) covers
  an output of a method without a body, and such a local is refused at its declaration unless every output that could be it
  or a part of it is covered in full (record 0076 item 8, (A) to (C)). It closes the found program, a second form reached
  through a load and a read-only form, and takes back most of what the first form of Part X rejected (`p = get(); put(p);`
  beside any `static int` counter). Sound by argument (a permission on a carried `static` local leaves the unit only through
  a covered output of a verified body), with a second audit round as its gate. *Alternative:* the first form with one more
  refusal: as sound, and it rejects many ordinary programs.
- **729. `static struct state st; init_state(&st);`** with `init_state` only declared: an error at the call after 717's
  fix, needed for soundness (the other unit may call back while it holds `*p`; no contract can tell it that the call writes
  `*p`). The way out is a file-scope variable. The owner was told on 2026-12-21, after his answer to 717, since the price he
  was given then did not name it.
- **730. Audit X's two other findings** (fail closed). Two `static` locals of one type that both cover one output ended in an
  internal error, for a function with a body before this row too: fixed (`lower.cpp`; no existing test's Viper has the
  shape). No answer in minutes for two `owning` `static` locals over two declared-only calls that each hand back an owned
  object: stated (the same with the ownership written by hand).
- **731. Integer types of one width in rule (C)** (settled with the advisor for enumerations before Commit 2; widened by the
  orchestrator on Audit X's fourth round). C converts `enum color *` to `int *` without a cast, and gcc's default flags take
  `return where();` from `int *` to `unsigned *` without a diagnostic, so a function of another file may return a handed-out
  local under the other type; a wrong `check` verified, before this row too. **Settled:** the rule's type test reads any two
  integer types of the same width as one type, and refuses the local. Fail closed; refusal only.
- **732. Two changes made after Audit X's second round by the orchestrator, read by its third** (nothing blocking): record 0045
  item 5's pairwise assert is not drawn for a contract without a body where one site is rooted at a `static` local (else a
  declared contract that was accepted before became an error beside any `static` local of the type); and the amount lent at a
  call that takes an object for good leaves out the caller's own share of the `static` locals it holds (else every
  `obj_delete(p)` beside a `static` counter was a false error). Sound: the first by the argument of 728, the second because
  every row of an amount is asserted.

**M4.7 session 3** (2026-12-22), for the owner's review. 733 and 734: settled with the advisor
(`internal/pending/m4.7/s3/advisor-report-1.md`); 735, 737, 739: by the record or the orchestrator, confirmed by the advisor
(`advisor-report-2.md`); 736: by the record and two audit rounds; 742 and 743: settled with the advisor (`advisor-report-3.md`); 738 and 740:
the owner's, open. 741 is not used. The next numbers are 744 to 749, then 800 (750 to 785 are S11's and S16's).

- **733. Part B (contract types, the plan's session 4) may open in session 3** once Commit 3 (the pin) has landed, under gates:
  Merge M first if `main` holds M4.6's close; Commit 3 by about hour 5; no compaction; Audit F and P94 (d) without an open
  blocking item; nothing of Part B in Commit 3; the advisor before Commit 4; one full check, after the last code change; if Part
  B cannot land by about hour 10, the session closes on Commit 3. No soundness content.
- **734. P94 (d) runs before the fork series is merged**, not as Part B's first step: a finding after the merge would cost the
  suites, a second merge and a second pin. No soundness content.
- **735. Two function typedefs of one name, one of them with a contract, in C++** (fail closed; the branch record 0076 item 12
  already named, so not put to anybody). A using-declaration or a using-directive can make two typedefs of one name and one
  function type a single name, and the declaration then shows one of them: a written `requires` would be dropped without a word.
  cerastes refuses such a pair at the second declaration, used or not. *Price:* two unrelated namespaces that give one name to one
  signature, one with a contract, are refused though nothing merges them; rename one. *Alternative:* the front end compares the
  lists where lookup merges: exact, one more fork commit with its suites and audit.
- **736. Two structures without a tag in rule (C)** (a wrong program verified, before this row too; found by Audit F's point 5,
  which record 0076 item 8 had left open for it; settled by the record and the audit's proposal, refusal only). `typedef struct {
  int v; } A;` and `typedef struct { int v; } B;` are two types in one file, and C calls both compatible with one structure without
  a tag in another file, so a function defined there may return this file's `static A` as a `B *` with no cast and no diagnostic from
  gcc or clang; a `check` that the two objects are apart verified and is false when the program runs. **Settled:** the type test of
  rule (C) reads two structures as one when neither has a tag, or both have the same tag, and their members correspond, in C++
  too (a C++ file with `extern "C"` functions beside a C file verified the same wrong program); the
  `static` local is then refused at its declaration (`cerastes-unsupported_declaration`: declare it at file scope). *Alternative:* any
  two structures without a tag count as one: simpler, and it refuses more.
- **737. Which `static` locals cover what a call through a contract type returns** (fail closed before and after; what can be proved
  changes, not what is assumed). The dispatcher has a body, so 728's rule ("only a handed-out local covers") did not reach it: a
  call through `typedef int *make_fn(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));` beside any `static int` counter left open whether the result
  is the counter, and `p = make(); put(p);` was a false error, the shape that 728 took back for declared functions. **Settled:** the
  dispatcher's outputs are covered by handed-out locals only; Silicon proves the dispatcher's body against the wider promise. Read by Audit B.
- **738. The type a function defined elsewhere returns** (unsound where the trust is broken, as before this row; stated). Rule (C)
  goes by the types C calls compatible across files. A function of another file can also return this file's `static A` as another
  structure through a `void *`, with no cast and no diagnostic; clang (not gcc) then lets the two alias. **The owner's, open** (`internal/handoff.md` §8). Built meanwhile, as before the row: the page says that such a
  function is trusted to return an object of the type it declares; cerastes refuses the function where it verifies that file.
  *The other option:* refuse every handed-out `static` local beside any output of a function without a body that the
  cover does not list exactly, whatever its type: closed; it refuses most files that hand one out and changes existing `expect:` lines.
- **739. After Commit 4, session 3 runs only Part C's preparation** (settled with the advisor): the spike S62 (b), Part C's tests written outside
  the tree, F4's list by rule, while the full check runs on Commit 4; no code; Part C opens session 4. No soundness content.
- **740. Small forms of function pointers that are refused today** (fail closed). **The owner's, open** (`internal/handoff.md` §8): strings in a contract type's
  contract (half a session), a C++ `auto` function-pointer local (about 20 lines), and more than `p->cb != NULL` in a user predicate. Default: refused.
- **742. The spike S62 (b) is inside the plan's table** (fail closed: time, no verdict). The index of a `const` table splits, and neither the new cell kind nor the dispatcher
  adds time over the same program with integers; items 9 and 10 are built. The table's 10 s bound was read on a loaded machine only: session 4 first runs six of the spike's
  programs on a quiet one, and a function-pointer shape over 10 s that its integer twin does not match goes to the owner. A local `const` table of 16 takes 37 s with
  integers too (record 0075's cost, found here).
- **743. Defaults for Part C** (fail closed, each): (a) the row's own pins `fnptr_fence_global.c` and `fnptr_fence_pointer_to_pointer.c` become `error` tests with their
  pre-registered lines; (b) a `const` function-pointer object whose address is taken stays refused, by a refusal of its own, at every `const` cell Part C opens (S15's); (c) rule
  (C) of record 0076 item 8 reads **two function types as one when their result types are one by the test, whatever their parameter lists**, in C++ too: `int (*)(void)` and
  `int (*)(int)` are each compatible with a C17 file's `int (*)()`, which returns one as the other without a cast. *Alternative:* C17's exact rule: closed too, more code; (d) a
  predicate's value clause over a function-pointer member is `p->cb != NULL` only (the rest is 740's third line).

**M4.7 session 4** (2026-12-22/23), for the owner's review. 740: the owner's. 744: by the orchestrator, fail closed as far as this file goes.

- **740. Small forms of function pointers** (fail closed; the three forms are in session 3's entry). **The owner, 2026-12-23: "Follow recommendation"**, that is
  (a): `auto` in C++ with Part C; strings in a contract type's contract in a commit of their own after it (half a session); `p->cb == NULL`, `p->cb == f` and a getter that returns the
  callback, in a user predicate, sized with 722 (b) and asked again.
- **744. A typedef of a function *pointer* declared twice, once over a contract type** (`typedef int (*FP)(int); typedef first_fn *FP;`). **Fail closed inside one file; between two files the same trust as any
  declaration they share** (M6's manifest): C calls the two one type, the front end keeps the first declaration, and nothing in the IL shows the second. With the plain type first, `first_fn`'s contract is asked of nobody who uses `FP` in this file (a call `p(-5)` against `requires(x > 0)` verifies); every use in the file
  reads the one type, so nothing false about the file is proved, but a file that meets the two declarations in the other order reads the contract. Older than Part C (Commit 4 carries it). A *function* typedef declared twice with and without the contract is an error of the front end since the fork series
  (`build/m4.7/s4/orch/al1.c` to `al3.c`: #3607); two contract types behind one pointer typedef are the same case. **The owner, 2026-12-23: (b)**, a diagnostic in the EDG fork refuses the second declaration (handed to M5b's fork session, which was live). Built meanwhile: a stated limit (record 0076 item 9; the page), with two must-fail tests, one per order.
- **745. A contract type cannot own the structure it is a member of** (`struct w; typedef void cb_fn(struct w *self) CERASTES_REQUIRES(cerastes_owns(*self)); struct w { cb_fn *cb; };`; fail closed: "incomplete type", a front-end error, older than this row for declared functions). **The owner, 2026-12-23: (b)**, the fork
  lets such a place stand in a contract when its structure is completed later (handed to M5b's fork session). Built meanwhile: stated on the page with the way around (the state in a structure of its own) and a pin, `tests/annotations/negative/fn_type_contract_owns_incomplete.c`, which flips when the pin of EDG moves to that commit.
- **746. Fences for one commit** (no soundness content; the advisor, call 1): three refusals that the predicate commit lifts (a node that holds a callback, a node's `owning` payload, a user predicate over such a structure) are pinned in Commit 5 as the row's own fences and retired by the next
  commit, so that no committed state has a refusal nothing tests.
- **747. A call of a function without a contract that takes a structure** (**unsound before the fix, on `main` too, since November 2026**, decision 0043; found by the audit of the grants rule). `void touch(struct pt *p);` with no contract could be called, and the caller kept what it knew:
  `a.x = 1; touch(&a); CERASTES_CHECK(a.x == 1);` verified. The same with a structure passed by value (the caller kept its globals' values) and with a parameter marked `not_invalidating` alone. Records 0006 item 6 and 0011 item 5 refuse every such call (`call_without_contract`), and so does the page; functions that cerastes reads early
  (a structure in the signature, a marker) skipped the test. **The owner's, asked on 2026-12-23** (05:06Z, with 13 tests); no answer within 15 minutes; built as recommended: (a) the test at every call, a commit of its own that also applies to `main` alone. What
  counts as a contract: a `requires`, an `ensures`, a declaration not to return, an `owning` parameter (0040 item 3) or an `owning` function (0047 item 5: it is an `ensures`); a marker on a parameter is none by itself (0042 item 4: it needs its `owns(*p)` clause). The helpers of 11 existing tests get the contract `CERASTES_ENSURES(true)`; no `expect:` line and no line number changes. *Not taken:* (b) an
  empty contract for such a declaration, with everything the call could reach forgotten (new machinery; the pages say the call is refused); (c) stating the hole.
- **742, the condition of its answer read** (no soundness content): the six programs, `pred` and `list` ran again on the new workstation, beside another session's provers (the machine was never quiet): no function-pointer shape takes over 10 s
  that its integer twin does not match (`internal/pending/m4.7/s4/test-mutator-report-2.md`). Nothing for the owner.
- **748. What a foreign function can call back goes by its contract** (termination only; no memory fact changes: the emitted Viper is the same). Audit C found a recursion that closes through another function type's trusted method and was reported verified; the fix counted every function type that a signature
  leads to, and then refused ordinary C: an operation of a table that calls a sibling (`return o->status(d);`), though the sibling's contract does not let it read the table. **Settled** by the orchestrator, confirmed by the advisor (call 2): a function pointer counts when it lies in an object that the contract
  lets the callee read, or is passed by value (record 0076 item 8). **The trust it rests on:** a function of another file reads nothing its contract does not name, the trust every contract without a body has (747's default uses it too); the page "Verifying a program" says it. *Not taken:* leave the refusal
  pinned (home M8): it narrows your answer 700 for tables of operations.

## S16 session 1 (2026-12-22): settled during the session, for the owner's review

**Settled by the advisor** (reports in `internal/pending/s16/s1/`):
- **786. Lane A's rule was narrowed before any code. Unsound as the plan and answer 781 worded it.** Keeping the dropped
  clause "where the result is not the covered object" still let a wrong program verify: in question 727's own shape (an
  `owning int **`) nobody holds the block where the result IS the argument, so a caller that frees it only on the other
  path was reported as verified (probe `p2`, on hand-edited Viper). **Settled:** the clause is dropped only where the
  covering argument or `static` carries the block itself; everywhere else it is an ordinary block clause on both sides.
  Both sides of 781 are kept and no `expect:` line changes. What goes past 781's words: a function **with** a body whose
  cover carries nothing now hands the block to its callers (the plan had listed that for M8); three false alarms outside
  the suite went with it. The owner was told in the session's text at once.
- **787, 790, 791. Lane C's rule was narrowed twice after it was filed, each time before its code was committed** (fail closed throughout: correct programs
  that verify today would have been reported or ended in the internal check). As built, the text of before question 668
  returns only where the function gives the cell back itself, nothing runs between the lending call and the return, the
  callee holds no literal or constant array, and either the program declares a predicate (787: and the function holds the
  cell by `reads`) or the alias was tested. The ruling allowed one more build after the second narrowing, else lane C was
  not to be landed; that build passed Audit C.
- **788. The provable-alias half of answer 780 is built** (with the rest of lane C in Commit 3, landed by session 2), for the then-branch of `if (p == q)` only; the plan's
  `CERASTES_CHECK` arm is left out (it would change only the category of a wrong program's verdict).
- **793. A body's return rows of a covered block have no lint rule** (lint layer only; Silicon proves the rows). One condition of
  the ruling is still open: lane A's mutation run stopped at 255 of 645 mutants when the session ended. The plan's
  table asked for "a rule, or a stop". A must-fail test for each kind of carrier notices a wrong guard there; a rule is
  weighed in `internal/notes/m4.8.md`.

**Settled by the orchestrator** (inside the tables; the audits read it):
- **792. An older unsound verdict was found and fixed.** Since 2026-11-09 (record 0054 item 7) `main` stated a value fact of
  `*r` in the contract of a function **without a body** about the wrong variable, where the result may be one of several
  `owning` arguments (`int *make(owning int *p, owning struct two *s)` with `*r == 5`): a caller's false check verified, in C
  and C++. A function with a body failed closed. Found by Audit A and the il-analyst; fixed with lane A's rule in Commit 1,
  with six tests. **`main` (with M4.6) and `m4.7` have it until they take S16.**

**Taken by the 15-minute rule, not answered by the owner; his to change:**
- **789. A program over lane A's time rule** (no soundness content). Answer 781 said to stop and ask if the time rule fails;
  the plan gives a caller with two or three calls 60 s. Three calls on the addresses of real cells take 121 s on the real
  build (two calls 34 s; three with `NULL` 12 s; three where nothing can cover, accepted today, 40 s). Asked by a push and
  in the text at 17:36Z; no answer within 15 minutes. **Taken: (a)** the fix stays; the tests use two calls on real cells and
  three with `NULL`; the slow program is parked with its time and listed for M8. Not taken: (b) 781's fallback, refusing such
  declarations: sound, but it rejects every correct program of the shape.

## S16 session 2 (2026-12-23, UTC): 794 and 795 the owner's, 796 to 798 settled by the advisor

- **794. Do you want the two unsound fixes on `main` before session 2?** *Soundness:* `main` reports some wrong programs as verified (727 and 792: contracts of
  functions without a body, with an `owning` argument the result may be) until it takes `s16`. Asked at session 1's close; its default, (a) wait for session 2's
  full check, was taken **because no answer came**, not by an answer. Not taken: (b) the merge at once, without a full check.
- **795. May the lint accept a legal read of a structure's member in the `ensures` of a function without a body?** Lint layer only: no verdict a user sees depends
  on it. Commit 1's rule for the routed read of a covered place (question 792) refuses every such read beside a covered result, `ensures(r, (c ? s->a : *r) == 5)`;
  no test has the form, the first one that does turns `check.sh` red. A narrower rule accepts it (built with its tests; Audit L5 blocked its first form and read the
  final one at function level only), but then one wrong text cannot be told from a legal one by any rule: the read of `*r` replaced by a member's complete read.
  Measured on hand-edited Viper: with `s->b`'s the must-fail test `cover_read_nobody_cell_wrong` verifies, so that test catches it, and after the narrowing only
  such tests would. **The owner: "A"**, to the option "Keep the strict lint for now ... The narrower rule is saved with its tests and lands once you say so." So the
  session that needs the form asks him, then lands `internal/pending/s16/s2/lint-admission.patch` after a read of its own. Not taken: (b) the narrower rule now.
- **796. Commit 3 is cleared after the fact.** No soundness content. The advisor's report 3 of session 1 had ended "Commit 3: not yet" with three open items; session 2
  landed it on the handoff's reading that they had closed and asked afterwards. All three had: the 26 tests and the sweep of 294 pairs, the lint's two hunks (Audit
  L3), the assembled proof. The sweep ran on lane C's own build, not on the joined one; no `heldgroup_*` program is in the other lanes' lists, so it stands by inference.
- **797. 793's condition (3) is met,** by record 0067 items 10 and 16 (test and lint layer). Lane A's mutation run ended. Of 159 kinds of row that Commit 1 changed, 65 are
  killed by a must-fail test, and the 94 others are closed by six new tests (Commit 1m) or a stated reason; the reasons marked inferred are listed in
  `internal/pending/s16/s2/test-mutator-a-report-11.md` §4. The mutants ran in C23 only.
- **798. What of the lint could land without the owner, and a gap taken as a note.** Lint layer, in an ASSUMED position. Settled: only a change that accepts nothing HEAD's
  lint refuses (Commit 1m's lint; about 150,000 generated texts compared, none lost). The gap: a promised, routed block clause whose null test is replaced by `true`
  lints clean, and two wrong callers verified with it; it is a note (`internal/notes/m4.8.md`, "From S16's lint rounds", (b)), carried by two new tests, because the rule tried
  for it refused a legal contract.
- **The full check at 64 jobs past 05:00 UTC** (the 24-job rule): the owner, for this one run: "the 64-job check is fine. It's a holiday week so there should be extra
  bandwidth".

## The planning of M5b (2026-12-22/23): questions 1000 to 1009

M5b numbers its questions from 1000 (clear of S16's 780 to 799 and of M4.7's, which go on from 800); its sessions
go on from 1010, to 1049.

**Answered by the owner in the planning's dialog (2026-12-22):**
- **1000. What M5b builds beyond its row** (the row: the upstream merge, the three `GH-postfunc-subst-error`
  mismatches, fork commits Q and R, the suites). The notes assign more fork work to M5b. By the owner's earlier
  answers: (i) EDG reports each `__COUNTER__` expansion and `_Pragma` execution to the back end (Q-s3-8; today's
  token scan is an approximation: **unsound in principle, no known case**); (ii) the precise fork rule for a lemma's
  prefix (Q-s4-3; closed today by the header anchor). Noted without an answer: (iii) attribute-declarations the IL
  does not keep (`[[omp::directive(threadprivate(g))]];` verifies; no wrong verdict built); (iv) the `#if` wrap
  diagnostic (the owner's request of 2026-10-23; fail closed, also needs a driver change); (v) the mixed overload
  set of spec-only and real routines, and the C order rule (both closed in cerastes today by record 0074 item 16).
  **Answer: "Everything owed"**: the fork sessions build (i) to (v); about one fork session more (three in all
  before the pin move), and (v) is a design of its own. Not taken: the row now and (i) to (iii) next, with (iv) to
  M8 and (v) to the session that first allows lemma templates or overloads (the planner's recommendation); only the
  row, with (i) to (v) left in the notes.
- **1001. When cerastes's EDG pin moves to the merged fork.** `plan.md` said M5b is best just before M5g; the
  owner's row said only after M4.7 merges. The facts given: the upstream merge (200 commits since the pin's base)
  changes the IL (expansion statements, `auto` casts, array subscripts of rvalues, statement positions) and what EDG
  accepts (`#pragma GCC diagnostic` accepted, unsafe multilevel pointer qualification conversions refused); M5a to
  M5f read prototype IL and pin goldens on it; M4.8's mutation run and S10's security evaluation judge whichever
  front end is pinned when they run. **Answer: "Right after M4.7 merges"**: the pin move is the first session after
  M4.7 is in `main`, before M4.8, S10, M5.0 and M5a; upstream is merged once more before M5g only if it then has
  something G2 needs. Not taken: just before M5g (the move would change the IL under finished M5 code, and the
  fork half's rehearsal would go stale).
- **1002. The three mismatches** (`GH-postfunc-subst-error` cases 10, 11 and 14 print one error more for an
  ill-formed contract since upstream's expansion-statements commit; **fail closed either way**: accepted programs
  are unaffected). The session first tries a fork fix that restores the recorded single error (the same code as
  commit R). **Answer: "Fix first, else re-record"**: if no small fix exists and the advisor agrees that the extra
  line is upstream's behaviour for the same lambda outside an attribute and is true of the program, the three
  recordings are re-made and logged for review; any cerastes `expect:` line that would gain an error is listed for
  the owner before the pin move and changes only on his word. Not taken: fix or stop (never re-record without
  asking).
- **1003. The 32-bit configurations.** The fork's `GH-*` tests have no expectations for EDG's two 32-bit
  configurations (15 mismatches in `edg_x86_32`, 71 in `edg_x86_32_cp` on 2026-12-06). cerastes never runs 32-bit;
  it matters when the series is proposed upstream. **Answer: "Measure only"**: one `changes/GH` run in the 32-bit
  posture at the final tip, the counts into the upstream draft's to-do list, no override files. Not taken: record
  them now (one to two hours and a read of about ninety outputs); skip.

**Settled by the planner, for the owner's review** (none has soundness content: no cerastes code, test or pin
changes in M5b's three fork sessions):
- **1004. The work runs on a branch `m5b`** in `.claude/worktrees/m5b`; sessions 1 to 3 commit documents only there
  (nothing under `src/`, `tests/`, `scripts/` or `doc/`), and the owner merges them into `main` after each session.
  Not taken: commits on `main` beside two live branches.
- **1005. No new decision record number is taken by sessions 1 to 3** (M4.7 is live and has 0076; a second branch
  taking 0077 would collide): each fork rule's amendment is drafted in `internal/pending/m5b/record-drafts.md` and
  filed by the pin move, which is when cerastes's behaviour changes; the upstream draft's new sections go to
  `internal/pending/m5b/upstream-sections.md`. For the same reason the sessions do not edit
  `internal/upstream/attribute-registration.md`, records 0001 and 0007 or `internal/notes/m5.md` (the unmerged
  `m4.7` changed them): what they learn goes to `internal/notes/m5b.md`.
- **1006. Questions 1010 to 1049 are M5b's sessions'.**
- **1007. The series lands on the fork's `cerastes` by fast-forward** from a branch `cerastes-m5b` of the clone (the
  merge commit, its fix-ups, then small commits with tests): never a rebase or a force; the owner pushes.
- **1008. The pin move is planned in a short planning session of its own** when M4.7 is in `main`, from
  `internal/notes/m5b.md`: its flips (tests, goldens and pages that change with the new front end, the
  first-declaration rule on `predicate` and `pure`) need the owner and cannot be listed before the rehearsal has
  run. Not taken: planning it now on a guess.
- **1009. Session 3 merges upstream again only if that merge has no conflict under `src/`**; otherwise the next
  upstream merge is the one answer 1001 names (before M5g, if G2 needs it).
- **Part O's rule is wider than the note that asked for it** (fail closed): the cold read found that a set of a
  spec-only and a real routine named as an argument (`apply(h)`) changes an overload resolution in which the
  spec-only routine is no candidate; the plan makes such a name, used other than as the callee of a call, the name
  error. Reasoned from the language rules, not run; table T-O decides the places. Record 0074 item 16 refuses the
  mixed set in cerastes today, so nothing is open before that refusal is lifted.
- **The planning ran no spike and built nothing.** One cold read (a read-only agent):
  `internal/pending/m5b/planning/cold-read.md`, with what the plan did with each finding.

## M4.7 session 5 (2026-12-23): Merge M of S16, Part R

- **749. A pointer to `const` function-pointer cells: may a `const` table be passed to a function? The owner's (a), 2026-12-23: yes.** Fail closed before (refused by question 743's default, now changed on this point). `K *const *` is a type
  of a parameter and of a local; a `const` table decays to it for a read range, as record 0075 item 11's `const` integer arrays decay to `const int *`. A commit of its own after Commit 6, with its own audit; the pin `fnptr_cell_reject_pointer_to_const_cell.c` flips as far as its form opens (his answer covers that line). Every other `const` cell of question 743 stays S15's.
- **800. A callback type whose parameter is a table (`step_fn **t`) or a pointer to `const` callbacks (`step_fn *const *t`).** Fail closed (refused, `unsupported_type`, with a pin). Asked on 2026-12-23 (push, text, 15 minutes), no answer: the default (b), refused, home M8, **for your review**. Opening it: about ten lines in the reader, a check, 4 to 6 tests, a short audit.
- **801. Two lists in one contract that may both be empty.** Fail closed. `nodes(*a) && nodes(*b)` (a list held through a pointer, record 0076 item 13) is refused beside a second instance; `nodes(a) && nodes(b)` over two plain parameters is accepted and gives a false `permission` error where both can be empty, since cerastes asks for `a != b` there (a loop invariant counts them right since record 0074 item 10). Asked on 2026-12-23 (push, text, 15 minutes), no answer: the default (a), both stay
  as they are, home M8, **for your review**. Spiked this session (`internal/pending/m4.7/s5/il-analyst-c-report-1.md`): the counting verifies `append(struct node **a, struct node **b)` with both empty, and every wrong twin fails. My recommendation was (b): build it for both forms after Part N1 (about 60 lines in the lowering, 60 to 100 in the lint, 6 to 8 tests, an audit of its own; it changes the Viper of existing programs with two lists and turns two pinned false alarms into verified programs).
- **802. `cerastes_owns(*n)` alone in one clause list where the other list holds the list at `*n`** (settled by the advisor on 2026-12-23, session 5, as a correction of its own earlier ruling of the same day; for your review). It accepts a form, sound by argument and read by Audit N: a function may make a list through a pointer to its first link, or give one up. Without it
  neither could be written, and the plan names the form ("in `requires`, `ensures` and both", section 6). Record 0076 item 13.

**The owner's answers after the last commit** (2026-12-23, 19:47Z, written into the handoff's §8; the questions in full: `git show ca7cabbf:internal/handoff.md`). His message: "I have answered each of the questions. I think we can
consider fixing all of these as another session of M4.7 or two before we move onto 4.8". So the row gets one or two more sessions; their input: `internal/notes/m4.7.md`, "For sessions 6 and 7".

- **738** (a function of another file returns the wrong object through a `void *`; **unsound where that file breaks the trust**): **"Fix it now".** The question's fix was (b), a refusal that changes existing `expect:` lines: those are listed for him first.
- **801** (two lists in one contract that may both be empty; fail closed): **"a"**, both forms stay as they are. It conflicted with his 803 (b), whose text builds 801's (b) with it, and with "all of these": asked again the same day ("Should 801 be built together with 803?"). **His answer: "Yes becuase now it seems more pertinent"**: (b), both forms are built with 803. The two tests that pin the false alarm go to him before their `expect:` lines change.
- **803** (`push(&head, -1)`, `push(&head, i - 1)`, `push(&head, p->v)`; a list built by `push(&head, i)` in a loop; fail closed): **"b"**, built before M4.8.
- **800** (a callback type whose parameter is a table of callbacks; fail closed): **"b"**, built.
- **740, the third form** (what a predicate says about a callback: `== NULL`, `== f`, a getter that returns it; fail closed): **"c"**, all three.
- **789** (three calls of a function without a body on real cells take two minutes; no soundness content): **"a"**, the fix stays.

## The planning of M4.7's sessions 6 to 8 (2026-12-24): questions 804 to 813

The plan: `.claude/plans/m4-7-sessions-6-to-8.md`. The execution sessions number from 820.

**Answered by the owner (the question dialog, 2026-12-24):**
- **804. May the `expect:` lines that 738's fix changes change?** The fix refuses a handed-out `static` local beside a function without a body
  whose output has any other type. A read-only survey (nothing was built) found 24 files, all in `tests/memory`: 13 that are `verified` today
  because the other function's output has another type, `static_local_ext_{enum_other_width, hidden_block_other_type, hidden_block_struct_output,
  loaded_other_type, loaded_other_type_handed_out, sign_other_width, tagless_one_tag, tagless_other_count, tagless_other_name, tagless_other_width,
  tagless_two_tags}.c` and `fnptr_cell_static_other_type{.c,_cpp.cpp}`, and their 11 must-fail twins in `negative/`. No doc example.
  **"Approve all 24":** the 13 become `rejected cerastes-unsupported_declaration`, the 11 twins are deleted; a file outside the list that changes,
  or a listed one that does not, is a stop for him. Not taken: keep the twins as second refusal pins; hold 738 (it would stay stated on the page).
- **805. How far does 801 go?** The counted pair row turns two pinned false alarms into verified programs
  (`tests/memory/negative/pred_rec_pair_two_nulls.c`, `pred_seq_pair_call_two_nulls.c`, `error permission @ L66`); the spiked rule covers two
  instances of one predicate; two different predicates that may both be null have the same false alarm and need only the weaker row
  `a != b || a == null`, not spiked. **"Flip both, add two predicates":** both pins become `verified`; two different nullable predicates are
  opened if spike S64 passes, else pinned for M8 and he is told. Not taken: one predicate only.
- **806. How wide is 803?** Beside the value arguments and the loop over a local he had asked for: (1) a pointer read as the argument,
  `nodes_dispose(n->next)`; (2) a loop in a function that holds the list through its parameter, `for (...) push(n, i);` beside `nodes(*n)`
  (another mechanism, not spiked, about half a session more). **"Add (1) and (2)":** both, three sessions; if (2)'s spike fails it is pinned for
  M8 and he is told. Not taken: (1) only (the planner's recommendation); as asked, no neighbours.
- **807. The soundness auditor's model** (the weekly Fable budget, 88% on 2026-12-23). **"Fable for semantics, Opus for the rest":** Fable at
  `xhigh` for every round on new verifier semantics (738, the arguments, two lists, both loops, 740's forms); Opus at `xhigh` for the round on the
  parallel check, question 800's, the pages' and every re-read scoped to a fix. Not taken: Fable for every round; Opus for every round.

**Settled by the planner, for the owner's review** (each fail closed or without soundness content):
- **808.** The stages of `check.sh` keep their order and the check stops at the first red stage; each stage is made parallel inside. *Alternative:*
  stages side by side (the self-tests beside the tests stage): a job budget to split, interleaved output, and the harness's own tests pin the
  order. Noted for a side session (`internal/notes/side-sessions.md`).
- **809.** 738 is closed by the refusal the question named, not by the narrower rule the notes left open ("the cover takes every pointer output
  whatever its type"): for an output of another type the cover can only withhold the permission where the result is the local, no contract can
  say that it is not, so every use of such a result would be a `permission` error at the use instead of one message at the declaration; it is no
  narrower for any program that uses the result.
- **810.** An argument beside an instance is opened as a pure read only (constants under operators, arithmetic, reads of variables, members,
  elements). A call, an assignment, `++`/`--`, a comma and a read through an `owning` link beyond record 0073 item 11 stay refused (M8).
- **811.** Beside a predicate loop only record 0076 item 17's local and the place `*n` are opened; every other cell stays refused (record 0070
  item 11; the `pred_loop_reject_cell_*` pins stay).
- **812.** `internal/notes/m4.7.md` said the parallel self-tests need no edit of a test file. They do: `scripts/test_check_parts.py`
  (`DEFAULT_COMMANDS`, the twelve suites contiguous) and `scripts/test_run_tests.py` (`check_sh_problems`, its mutation fixtures) pin
  `check.sh`'s command lines and their order. They are rewritten to pin the same properties, and Audit K reads them.
- **813.** Not built: a keep-going mode of `check.sh` for a Silicon time limit under load (every recent full check needed its later stages run
  from a patched copy). A candidate for M4.8 (`internal/notes/m4.8.md`); sessions 6 to 8 write their box script against the new `check.sh`.

## M4.7 session 6 (2026-12-24, UTC): 820 the owner's

- **820. Which tree does session 6 start from?** (Not a soundness question.) The plan starts from the tree that joins S12, M4.7 and the fixes of
  questions 1020 and 1021: `s12` at `2107d8544d`. `main` stood at `a2c6abbe` without it, and S12's joint full check was still running (nothing red
  so far). Options: (a) merge `s12`'s tip into `m4.7` now, and merge again if S12 lands a fix; (b) wait until `main` holds it. **The owner: (a)**
  (2026-12-24, in the session). The merge: `a263fab538`, no conflict.

- **821. The leaf types that 738's approved rule still listed** (unsound; older than session 6; found by the advisor before the code). Item 19 at the width of 804 took an output of the type of one of the local's scalar leaves as listed. Through a
  `void *` a function of another file can return under it the address of the whole local or of a member of another type: `static struct { unsigned char c; int k; } s;` beside `int *get_int(void)` with `void *p = where(); return p;` in the other file.
  cerastes said `verified`, the binary returned 0 (clang 21 and GCC 16 at `-O0`, no warning). (a) List the leaf case only where every scalar leaf of the local has exactly the output's type; four more `expect:` changes (`static_local_ext_leaf_kinds.c`,
  `static_local_ext_leaf_kinds_enum.c` become `rejected`, their `_checked` twins are deleted), a commit of its own. (b) Keep to the 24 files, the gap stated on the page. **The owner: "Close the gap"** ((a), 2026-12-24, about 01:20Z).
- **822. Nine cases of the VIR self-test that 738's fix turns into refusals** (fail closed). 804's list came from a survey of `tests/` only; `src/viper/selftest_cases80.inc` pins the old border with the same pairs of types:
  `fnptr_decl_handed_other_width`, `fnptr_decl_struct_{one_tagged, two_tags, member_name, member_count, member_width, array_count_name, cycle_apart}`, `fnptr_cell_rule_c_apart`. (a) They become refusal cases, with one added for the use of the
  as-one type test that remains. (b) Hold the fix. **The owner: (a)** (2026-12-24, about 01:20Z).

- **823. The local's own type under another of its addresses** (unsound; older than session 6; Audit S, B1). `static struct point { int x; int y; } s;` handed out beside a declared-only `struct point *get(void)`: the other file returns `&s.y` as a
  `struct point *` through a `void *`; the cover lists the address of `s` only, and a wrong `check` verified. (a) The whole-object case is listed only where the local has one address (a scalar, or a structure with exactly one scalar leaf in no
  array). (b) Trust: the other function promises bytes outside the local. **Settled with the advisor: (a)**, inside the owner's answers to 738 and 821, provided that no committed expectation changes (else the list is the owner's first); for his review: he
  can reverse it with 824.
- **825. A `static` local whose address nobody takes** (fail closed). Item 19's widening refused a `static int` counter beside a wrapper with a body that returns an `int *` and any declared-only function with an output of another type, with an untrue
  message ("whose address `pick` hands out"). **Settled with the advisor:** accept, in rule (C) only, a scalar or pointer local whose address no expression takes. **Not built, by the evidence before its code:** the front end's mark `address_taken` is clear in
  forms where a pointer to the variable exists, and a rule that accepts programs must not rest on it. So the advisor's alternative stands: the over-refusal is pinned, its message made true, M8.

- **827. An output at a member of the result** (unsound; older than session 6; the re-read of 823's fix). `struct box *get(void)` with `cerastes_owns(r->in)`, `in` of a type that the cover lists, beside a handed-out `static` local: the cover compares a member of the result with a member of the local, which are never one place in the model, so
  the output was listed and never covered; a wrong `check` verified and the binary contradicts it. **Settled under the owner's answers to 738 and 821** (fail closed; by a scan of the emitted Viper no program of the suite has the form): only an output whose place is the result itself is listed, no member of it and no array. In 823's commit. *Alternative:* the leaf case alone,
  leaving the whole object at a member place accepted by an argument.

- **824. A promised heap block that is a handed-out `static` local** (unsound where the other file breaks its contract; older than session 6; Audit S, B2). A function without a body whose `ensures` hands over a block (`cerastes_owns_block(r)`, an `owning` result, a new block behind an out-parameter or an `owning` member) can return this file's
  `static` local: the caller gets the cells, and a wrong `check` verifies (`internal/pending/m4.7/s6/audit-s/b1`). (a) Close it, fail closed, as a part of its own in session 7: a handed-out local is accepted only where the other function's `ensures` holds no block site that its `requires` does not hold; a table of block sites first, a survey of
  the tests that change (the VIR self-test's cases too) to the owner before the code, a Fable round. (b) Trust in the contract ("a heap block", which the local is not), stated on the page; M6's manifest closes it for files verified together. **The owner: (a)** (2026-12-24, about 04:30Z). Until then the page names the gap.
- **828. An address handed out without a permission** (unsound where another file breaks its contract; older than session 6; on the page since it): answered in session 7, below.
- **826. Four cases of the VIR self-test that pin the strict pair row** (fail closed). Part L (801, 805) changes `predbody_a3_pair_same_pointer` (still `permission`, at the counted row), `predbody_a3_two_null_instances` (805's false alarm in VIR: now the callee's own `a != b` fails, `precondition`), `seqb_pair_two_instances` (4 rows counted become
  7) and `seqb_pair_call_and_contract_keep_the_strict_rows` (renamed `..._have_the_counted_rows`, 4 become 11); 805's list came from `tests/` only. (a) They change so. (b) Part L waits. **The owner: (a)** (2026-12-24, about 04:30Z).

## M5b session 1 (2026-12-23; numbers 1010 on)

**Asked of the owner** (push and text at 04:47Z, 15 minutes; the answers are below each):
- **1010. What `main` does about a contract that EDG drops silently, until the pin moves** (**unsound on `main`: a wrong
  program is reported as verified**; a rare form). `bb` loses its `requires` in
  `CERASTES_REQUIRES(P) void aa(void), bb(void) CERASTES_ENSURES(1);` when `aa` was already declared with the same contract.
  Shown after the question went out: `internal/pending/m5b/s1/probes/lead-hole2/h1.c` and `h1.cpp` verify at today's pin (Silicon,
  2026-12-23) though the caller breaks `P`; the twin with the contract behind `bb` is an error. (The question's text said that the
  check was missing in the Viper and that Silicon had not run.) It needs the contract in front of a declaration of two
  functions, the first already declared with the same contract, and another clause on the second. (Audit 1010, later that day: a body of the second
  function in the file does as well as another clause, and so does a declaration through a typedef: record 0007, the amendment.)
  The fork's fix (`internal/pending/m5b/record-drafts.md` 1) arrives with the pin move. Options: (a) state it as an
  unsound known gap; (b) cerastes refuses a function declared second or later in one declaration (EDG's IL flag
  `is_decl_after_first_in_comma_list`, TRUE on `bb`; a small check with tests in S16, M4.7 or a short session; a rough
  search found no test or example that would change); (c) an early pin move. Recommended: (b); without an answer (a).
  **No answer in 15 minutes: (a), the default. It fails open: `main` stays unsound in this form. (b) is asked again in the
  handoff's §8.**
  **The owner, 2026-12-23, 14:11Z: (c).** Built the same day on `m5b`: the pin moves to `76cfd06573` (the fork branch `cerastes-1010`: the
  old pin and the one fix); records 0007 (amendment) and 0001. M4.7's branch takes `23c58997bf` (the same fix on its own pin).
- **1011. Two more fork changes for M5b, relayed by M4.7's session** (its questions 744 and 745; its log has the owner's answer (b) to both;
  `internal/pending/m5b/s1/probes/fork-asks/`). (744) A typedef of a pointer to a function type declared twice with different contracts is an error; today EDG keeps the
  first type and the second list vanishes: fail closed inside one file, between two files the trust of any shared declaration (M4.7's reading; the question as sent on
  2026-12-23 said only that it vanishes silently). (745) A contract may name a place of a structure completed later (fail closed today). Recommended: 744 in session 2, 745 in
  session 3 or the fourth, after a table that says whether EDG can parse the argument late.
  **No answer in 15 minutes: planned as recommended; nothing is built before session 2, which asks again.**
  **The owner, 2026-12-23, 14:11Z: "1011 M4.7 has asked for this session to handle them."** Read as: both, and now, in the session that was open.

**Settled with the advisor** (`internal/pending/m5b/s1/reports/advisor-report-1.md`), for the owner's review:
- **1012. The fix of 1010's hole is a fork commit of session 1** (outside the plan's list; before commit Q).
- **1013. T-Q's defaults** (fail closed): a predeclared function is never "first", used or not; "first" is decided by a new
  bit of the declaration, whose default is the error. In builds that defer the scan of template bodies (EDG's stock
  build in clang mode, not cerastes's configuration) a mark between a template's definition and its instantiation is
  accepted; nothing can have been evaluated before it.
- **1014. R2 also refuses what the rescan evaluates wrongly** (fail closed): a requires-expression in a contract's lambda,
  a lambda in a contract's requires-expression, a class or union definition, an enumeration and a default argument in
  such a lambda. The list stays a list; M5 has a named precondition before it accepts a lambda in a template's contract
  (`internal/notes/m5b.md`, "Owed by M5").
- **1015. Three findings older than M5b become fork commits of session 2** (none reachable in cerastes today): a virtual
  destructor whose override forbids constant evaluation; spec-only code run by constant evaluation in a GNU statement
  expression; a template's contract that is not converted to `bool`.
- **1016. The fork's tip is eligible for the pin only with a refusal of `#pragma GCC ivdep`** ("Owed by the pin move" 1): no session pins it before M5b's pin move. `CLAUDE.md`'s
  Toolchain text ("bring the fork's `cerastes` up to date ... then move the pin") reads otherwise: for the owner. **The owner, 2026-12-23: "you can change the rule"**: the text now says that the pin moves,
  and upstream is merged, only in a session planned for it or on the owner's word.
- **1017. A fourth small fork commit in session 2:** the C++ generator closes a `[[...]]` group that ends in a registered attribute; until then two new tests are recorded as failures
  of `edg_x86_64_cp` (no soundness content: cerastes does not build that back end).
- **1018. Session 1's lane branches are deleted after the landing** (`m5b-q`, `m5b-r`, `m5b-asm`): every landed commit has its lane commit's patch (compared by the advisor);
  `internal/pending/m5b/s1/reports/edg-fork-m-report-2.md` maps the names the reports use.
- **1002, used:** the three `GH-postfunc-subst-error` recordings were not re-made; R1 restores the recorded output.

**Settled by the orchestrator:** `#pragma GCC ivdep` is a named refusal owed by the pin move (the plan's rule for table T-U;
`internal/notes/m5b.md`, "Owed by the pin move" 1); lanes are assembled Q first, then R; `RAF_NO_CONSTANT_EVALUATION`'s limit in
EDG's GNU and Microsoft modes is stated, not fixed (cerastes emulates clang).

## M5b, on the owner's answers (2026-12-23, after session 1's close)

- **747 on `main`.** The owner gave it to M5b's session (passed on by S16's session; not said here directly): `q747-main` is merged into `m5b`, and reaches `main` when the owner merges `m5b`. Audit 1010 read it beside
  S16's code: no call of a function without a contract that is still accepted (about 60 forms); its 31 test files ran again (109 runs).
- **1019. Should a contract in C be able to read a member of a structure that is completed later** (`self->n > 0` before `struct w { ... };`)? Fail closed today: an error. **The owner, 2026-12-23: "Leave it"**, (a): it stays an error. The place alone (`cerastes_owns(*self)`) is built
  in the fork (745). *Settled on the way, fail closed:* the late reading of the whole contract is not built, because it sees the declarations that follow the contract, and in C++ a later overload changes which function it calls without a diagnostic
  (`build/m5b/s1b/edg-fork-745-report-1.md`, copied to `internal/pending/m5b/s1b/`); the place form takes effect in C only (Audit 745 item 1); the flag alone turns it on, without a second marking of `cerastes_owns` and its kind (no meaning changes).
- **744, two choices** (fail closed): the error stands at the later declaration of the typedef, not at the contract, which is written on another typedef; an alias template of a specialization over its own parameter and a contract type,
  declared twice alike, is refused (M5).
- **64 jobs on the box for one full check, outside the night window:** the owner, 2026-12-23, 14:50Z ("64").

## M5b session 2 (2026-12-23): questions 1020 to 1027

- **1020. An annotation that the program's own macros can see** (**unsound on `main`, every version**). `CERASTES_CHECK(1)` is an attribute for cerastes and nothing for another compiler, so
  `#define OPT(...) __VA_OPT__(+ 1)` with `return 1 OPT(CERASTES_CHECK(1));` returns 2 here and 1 in the binary, and `ensures(r, r == 2)` verified. Found by the orchestrator while the table of Part P was
  read; three routes shown with Silicon (`__VA_OPT__`, `#`, an invocation prevented), three more reached Viper (the advisor's: an is-empty idiom, a `#if` line, a name formed later). Options: (a) fix now on a branch from `main`; (b) a stated
  gap until the pin move. **The owner, 2026-12-23: "a".** Built on `q1020-main`: record 0011 item 4, "No annotation that changes the program beside it".
- **1021. `#if` arithmetic at the width of `int`** (**unsound on `main`, every version**). EDG computes character constants, and in C++ comparisons and `true`, in 32 bits in a condition, the compilers in 64: `#if ('a' << 25) < 0` takes
  another branch here; two C programs and one C++ program verified a wrong value. Found by Part U (EDG bug 0027). Options: (a) the pin gets one fork commit, Part I's diagnostic, which `cerastes verify` makes an error; (b) every character constant in a condition
  refused by the text scan (refuses `#if X == 'a'` too, and guesses in C++); (c) a stated gap until the pin move. **The owner, 2026-12-23: "A, and you may add this one commit to the EDG pin".** Built on `q1020-main`: the pin
  is the branch `cerastes-1021`, `602e10f496` with 1027's two commits (record 0001); records 0011 item 4 (k) and 0022 item 3.
- **1027. Two more commits in the pin** (the first closes an unsound hole in 1020's fix, found by its audit before it landed: the front end's preprocessed output prints `sizeof é` as `sizeofé`, so two different programs compared equal). (a) The option `--separate_pp_tokens`, and Part I without its check of literals (five existing tests, already refused,
  would else get another error); (b) no option: every name outside ASCII refused; (c) the literal check stays and five `expect:` lines change. **The owner, 2026-12-23: "A".** The question also asked whether the second read of the repair may run on Opus (Fable's budget): **"Use fable".**

Settled without the owner, for review:
- **1022. How 1020 is refused: the two readings of a program are compared, token by token,** instead of a list of forms. The advisor's ruling was a list (an annotation beside a macro with `__VA_OPT__`, `#` or `##`, or beside a function-like macro's bare name, with two exemptions); he named the comparison as
  the lasting fix, with a home the owner would choose (M8). The orchestrator tried it first with a script: every wrong program caught, 9,615 of 9,666 tests equal, the 14 others all refused already. Taken now because it closes the class, refuses no harmless macro and is no larger. Price: two more runs of the preprocessor per `verify` (nothing measurable for C, 80 ms on
  a C++ file with the library's headers).
- **1023. Part P's table:** the chain of macro invocations is the front end's own, not the IL's records (which leave the annotation out of `#define W(x) ANN(__COUNTER__)`); events are recorded only on request, and an embedding program that did not ask cannot read an empty list; they are saved in a precompiled header.
- **1024. Part A's table:** every attribute that is not registered raises an event, not the dropped ones alone (about thirty places drop one); no diagnostic (a pragma in the source silences it). Beside spec-only code, `[[]]`, a trailing comma, a `using` prefix and a label or `case` stay accepted, everything else in front of the `;` is an error.
- **1025. Part I's table:** one diagnostic for wraps, overflows, conversions that change a value, shift counts and literals that do not fit, a remark by default. No fork change for `u`, `U`, `u8` constants in a condition (cerastes refuses them: record 0011 item 4 (c)); drafted as EDG bug 0027.
- **1026. Fable's budget** (the owner, 2026-12-23: 88% of the week's Fable used): Parts P and A were audited in one round; one advisor call beside the first.

## The planning of S12 (2026-12-23): questions 1100 to 1111

S12 numbers its questions from 1100 (clear of M4.7's 800s on the branch `m4.7` and of M5b's 1000 to 1049); its
sessions go on from 1112, to 1149. The plan: `.claude/plans/s12-return-in-loop.md`; the facts:
`internal/pending/s12/planning/` (`spikes.md`, the three surveys, `cold-read.md`).

**Answered by the owner (the question dialog, 2026-12-23):**
- **1100** May the planning run spikes: emitted Viper of the pinned tests copied into the session's scratchpad,
  edited by script, Silicon run on the copies with the M5b worktree's build, one run at a time? **"Run them now."**
  Not taken: no spikes (the design a Step 0 table, the row sized for the larger fallback, likely two sessions).
- **1101** Which design? **"Landing block":** a `return` inside a loop keeps its value in place and jumps to a
  block after every loop, where its scope exits and the function's end rows stand unchanged; no loop invariant
  changes; 113 of 13,086 programs change, each by a move a script undoes. Not taken: "carry the `ensures` sites"
  (the design `internal/notes/s12.md` assumed: a loop that holds a `return` also carries what the `ensures` hands
  back; new invariants and guards, each with an aliasing argument; the assigned parameter and every later kind of
  resource left as false alarms; not spiked; likely two sessions).
- **1102** May three tests pinned as false alarms change from `error permission` to `verified`: the row's two
  pins (`tests/memory/negative/own_list_limit_ordinary_loop_return.c`, `own_list_limit_loop_return_frame.c`) and a
  third the row did not name, `loop_reassigned_param_return_no_atom.c` (decision 0040's false alarm for a
  pointer parameter the function assigns)? **"All three flip."** Not taken: discuss the third first.
- **1103** Where may S12's one full check run? **"The box at 64 jobs"**, in S12's own lane and container, only
  while no other session's full check or EDG suite runs there. Not taken: the box at 24 jobs; this workstation.

**Settled by the planner, for the owner's review** (each fail closed or without soundness content):
- **1104** The `return`'s value is evaluated where the statement stands, inside the loop; only the rows after it
  move. A call or a read in the value is a statement of the loop for every analysis of the loop (what it uses,
  writes and carries). *Alternative:* the whole statement at the landing (the loop's analyses would then
  disagree with the emitted text).
- **1105** The `return` half of the three carry triggers stays (`loop()`'s `frame`, `struct_local_framed_in`,
  `loop_carries_groups`): redundant for the moved rows, kept so that no loop invariant changes in S12.
  *Alternative:* remove it (those loops would carry less: a second Viper change of another kind with its own
  audit; a question of speed only). A line for `internal/notes/m8.md` at S12's close.
- **1106** An outward `goto` is unchanged: its scope exits stay at the jump, and what they need the loop carries
  (the probe `g1`, a `goto` that leaves a block enclosing its loop, verifies today). *Alternative:* landings for
  jumps too (no program shows a need).
- **1107** Names and layout: the label `l_ret__<k>`; a method with a landing gets one `goto l_end` before the
  first, so that a fall-through never reaches a landing (*alternative:* none after a non-`void` body's `assert
  false`, which leans on Silicon assuming a failed assertion); the self-test file `selftest_cases90.inc` (M4.7
  stands at 83).
- **1108** The base is `main` (`849b4b64`); S12 waits for neither M4.7 nor M5b. Whichever of S12 and M4.7 merges
  second resolves two small conflicts, in `ret()` and in the function's epilogue.
- **1109** The internal error a probe met (a pointer local into a string literal, read in a loop of a function
  with a block parameter: exit 3) is the one `internal/notes/m4.8.md` 364 lists; it fails with `break` too, so it
  is older than S12 and not its subject. S12's literal test uses a shape that verifies without the `return`.
- **1110** The lint lands first, in a commit of its own that admits both shapes (the cold read's safer split);
  the lowering's commit then refuses the old shape. *Alternative:* one commit (then the record's commit is the
  only split point before hour 8).
- **1111** A `return` whose own expression reads what the loop does not carry stays reported at the read:
  through a parameter the function assigns (decision 0040's documented limit), and inside a predicate loop,
  which carries its instances and nothing else (`return s->count;` in a list loop). Fail closed; a local set
  before the loop mends it; the Memory page says so where the limit's bullet stood. Until S14 a list loop that
  keeps its list fails at its back edge anyway; S14's planning takes the `return` in a walk
  (`internal/notes/s14.md`). *Alternative:* evaluate the value at the landing in a predicate loop (a design of
  its own: the value may read the loop's own node).

**What the cold read changed** (`internal/pending/s12/planning/cold-read.md`; it found no way for a wrong
program to verify through the rule): the inverse transform renumbers a self-test file's `@ L<n>` headers and the
map's first column; the lint's rule says where a method's fall-through ends once it has landings; F3's twin
keeps `*p` before the loop; the full check and the close run past the ten-hour mark by plan, with an outcome
for a box that is not free; Merge M at the start if `main` moved; 1110 and 1111.

## S12 session 1 (2026-12-23): questions 1112 to 1117 settled without the owner, for review; 1118 and three requests answered by him

Each fails closed or has no soundness content for a user's verdict; the advisor's two reports: `internal/pending/s12/s1/advisor-report-1.md`, `-2.md`.
- **1112** Does T-A's first row apply although two spellings name a local that a path did not assign (a guarded block site's `t__<n>` under a
  false guard; `out_<n>` and `exm_L<n>__0` after an `assert false`)? *Yes* (the advisor): the first is vacuous, on the second the path has failed
  or is infeasible; both are the texts from before. *Not taken:* a stop for the owner over two unchanged texts.
- **1113** Does the lint admit a loop's own node variable named in a landing, as the plan's 9a said? *No* (the advisor): no row of a `return`
  names one; a text that needs it gets its admission then (`internal/notes/m4.8.md`). *Not taken:* an admission no text needs.
- **1114** Is a method that names a landing's label refused for a `goto l_end` inside a `while` from the lint's first commit on? *Yes* (the
  advisor): stricter than the plan's split. *Not taken:* a half-landed method unread between the two commits.
- **1115** Three self-test cases more than the plan's list, each with a failing twin, for the locals the moved rows assign, which none of the
  113 changed programs exercises? *Yes* (the advisor). *Not taken:* the lowering's three `t__` paths and `out_` untested in a landing.
- **1116** No lint rule read the scope exit of a plain local at a `return`: dropped from the emitted text, a function that hands back the address of
  its dead local lints clean and verifies (the lowering writes the row; on `main` before S12 too). *The orchestrator recommended* tests and a note;
  *the advisor ruled otherwise:* measure a narrow rule for landings first, and build it if it refuses no correct text. It does not (0 of the
  corpus's landings; all 102 dropped exits refused): **built** in Commit 1's lint, beside five must-fail tests. *Not taken:* the rule for every
  method (the whole corpus: `internal/notes/m4.8.md`); a stop for the owner.
- **1117** Three shapes of correct programs whose landing text the lint refused (no test had one). *The advisor:* mend each at most once, and take a
  mend that fails its audit out again. **G2 built** (an array bound in an `if` with the `return` in it). **G1 built, audited and taken out** (a
  plain block that ends in a `return` or `continue`: the reader let two or three dropped exits lint clean together). **G3 not built** (arrays in
  braced `switch` cases). G1 and G3 are in `internal/notes/m4.8.md`.
- **The owner's words on the full check** (2026-12-23): "Can we do the check on the other SSH box instead of waiting several hours?" (the old computer reset five minutes into the tests: that run is
  void); "Can we combine the full check for this and M4.7 then to avoid losing an entire day?" (`m4.7` merged into `s12`); "You can merge and push what needs to be done to handle this combined check"
  (the EDG branch `cerastes-1021-fntype` pushed to the organization's fork); "You can merge and push main for this combination of things".
- **1118** Does the joint check also take M5b's fixes of questions 1020 and 1021 (`q1020-m47`)? *The owner:* "Yes." *Not taken:* a check of S12 and M4.7 alone, then another merge and another full check
  for whichever branch came second.
- **A correction to 1111:** `return s->count;` in a loop over the list of `s` is not reported as `permission` at the read: the loop is refused
  (`unsupported_statement`, record 0070 item 11), before S12 too. The Memory page names the assigned parameter alone.

## `mutate.py` reads typed locals (2026-12-23, a side session; the owner's question 11 of 2026-10-27)

No numbers are used here: three other sessions are live and number their own. Both answers were given in the planning dialog.

- **Which check closes the session?** (Fail closed either way: the change is in the mutation tooling, no `src/` file and no emitted Viper changes.) **The owner: the PR tier** (`CERASTES_CHECK_BASE` at the
  branch point) instead of `CLAUDE.md`'s full check. An exception for this session, not a change of the rule.
- **Which model audits it?** **The owner: Opus for all rounds** (the `soundness-auditor` file says Fable; the weekly Fable meter stood at 88%).
- *Settled on the way, fail closed:* a file that includes a header of its own, and a function that names a macro of its file, get no typed names (two mutants of `tests/annotations/lemma_own_header.c` leave the bucket);
  `f(x);` in a nested block makes `x` unknown unless `f` can only be a function; `assert` counts as the macro only with `<assert.h>` or `<cassert>`.

## M5b session 3 (2026-12-24): questions 1028 on

- **1028. Where vlibc's new functions are merged** (scheduling, not soundness). vlibc's branch `more-functions` (`3d992b4`: contracts and bodies of `abs`, `labs`, `llabs`, `strncpy`, `strncmp`) and cerastes's branch `vlibc-more` (`1362c7eb`) must land together: `test_vlibc_contracts.py` reads the vlibc
  clone's working tree, so one half alone turns every worktree's checks red. (a) With M5b's pin move, which asks the owner's word for `expect:` lines and runs a full check anyway; (b) a session of its own, with a full check of its own. **The owner, 2026-12-24: "a".**
- **1029. Three existing tests that the vlibc pin changes** (fail closed: the new refusals are right). `tests/vlibc/abs_user_contract.cpp` and `negative/abs_user_contract_post.cpp` give `abs` a user's contract, and `abs` becomes a reserved name: rewritten around a function vlibc does not cover whose platform declaration has an attribute, so that they still
  pin record 0046 item 7. `negative/string_cxx_reject_overload_strlen.cpp`: two more `rejected` lines, `string.h` L124 and L130 (`strncpy`, `vlibc_strncpy`); its three lines stay. **The owner, 2026-12-24: "follow recommendation"** (this is his word for these `expect:` lines).
- **1030. May `vlibc_<X>` have a contract when `<X>` has none?** Record 0048 item 2 says no, which keeps out `isdigit` and `isxdigit` (macros in glibc's C, inline functions with bodies on macOS) and `<stdbit.h>`. (a) Yes, when its tag says `unpaired` with a reason and its header does not redeclare `<X>`: a call of `isdigit` stays what it is, the contract is
  verified against vlibc's body, the reviewer of a pin move loses the comparison with a second declaration; `isdigit` and `isxdigit` first (`<stdbit.h>` also needs a header where the platform has none and helpers of another shape); (b) no. **The owner, 2026-12-24: "a".** To build with a vlibc session after the pin move; record 0048 item 2 is amended there. The facts: `vlibc-more:internal/notes/vlibc-more.md` §2.
- **1031. The recording of an existing fork test** (`GH-spec-only-inst` case 7; not a soundness question): with Part O's early error a side warning of it went. (a) record it again; (b) unchanged: the early error for a selected ghost only where a failure would be silent. Asked at 04:58Z with a push; no answer in 15 minutes: **(b), the plan's default**, built after the auditor had found it as strict (`0905e6a90d`). For review.
- **1032. The expected line of an existing fork test** (`GH-spec-only-names` case 23; fail closed): `using ::lem;` of a ghost and then a call of it. (a) every using-declaration of ghosts alone is the error: the simpler rule, and the case's error moves from line 147 to 146 (recommended); (b) only where the named namespace has a using-directive: the case is unchanged. Asked at 05:19Z with a push; no answer in 15 minutes: **(b)**, built (`c2a98463af`). To have (a) later: drop the condition in
  `check_using_not_spec_only`, `internal/pending/m5b/s3/names-case23.patch`, ten minutes. For review.

Settled without the owner, for review (the advisor, on Opus since Fable's limit was reached at 05:03Z, read them before the landing: no objection to 1031 to 1035, 1036 confirmed):
- **1033. Part O's table.** The rule covers a *selected* ghost too (a deleted one was silent); it stays the error when nothing at all is viable (a false refusal, listed); `(h)(x)` is refused rather than exempted by a second check at the closing parenthesis; `cleanup(h)` is covered; a rescan is not exempt (a ghost declared between a template and its instance was seen by deduction). In a template a set with one real function is bound as that function: no refusal, but what the erased program binds; the audit attacked it with 3,264
  programs and found it right.
- **1034. Part C's table.** One bit where the front end finds an external name again; the existing error text; the two second nets keep written reasons, no test. The wider refusal in modes that emulate gcc before 3.4 stays.
- **1035. A wrong ruling of the orchestrator, corrected by the audit:** the rule on using-declarations of ghosts alone was first left out, "because the erased program does not compile". With a using-directive it compiles, and names another function.
- **1036. What the fork lists instead of refusing** (the third round of the same item): an attribute on an elaborated type specifier, what a lambda in a contract can declare, instantiations that a contract makes first, a pragma line between the parentheses (`record-drafts.md` 13). 120 programs run: refused, or with the value of a native build. On the first, the advisor's better reason: EDG does it in ordinary code too, so cerastes must refuse the attribute everywhere, and a rule for ghost code alone would have no consumer.

## The planning of M5b's pin move (2026-12-25): questions 1037 to 1049

The plan: `.claude/plans/m5b-pin-move.md`; its sessions number their questions from 1600 (to 1649). Read only: nothing was built or run. The owner answered 1037 to 1040 in the planning's question dialog, each time the recommended option, and gave 1041 in a message.

- **1037. How wide is the refusal of pragmas?** Unsound at the fork's tip without one: the merged front end accepts `#pragma GCC ivdep` in silence and g++ honours it. Twice in this upstream range EDG learned a pragma it used to reject, and cerastes's net (#161, #1675) loosened by itself. (a) A closed list of accepted pragmas (`once`, `mark`, `push_macro`, `pop_macro`, `GCC diagnostic`); every other pragma of a verified file is refused, also those EDG passes in silence today (`GCC target`, `optimize`, `visibility`, `push_options`, `STDC FP_CONTRACT`, `GCC unroll`, `novector`): programs accepted today are
  refused, no test or page has one; (b) `ivdep` by name only, and every later upstream merge searched again. **The owner: (a).**
- **1038. `__COUNTER__` and `_Pragma` in a program's own file, outside every annotation** (fails closed either way). The fork's events can tell inside an annotation from outside. (a) Keep refusing all of them; the events are a second net behind the text scan; no `expect:` line changes; (b) accept the ones outside annotations: soundness leans on the fork's chain rule with question 1020's comparison behind it, the pins of today's refusal flip, about three hours more. **The owner: (a).** (b): M8.
- **1039. When does the owner give his word for the 17 `expect:` changes that three rehearsals showed alike** (16 test files and one page example; the plan's §1)? (a) Now, each only with exactly the outcome listed, and whatever else the comparison finds as one question after the execution's first step; (b) all after the comparison. **The owner: (a).** This is his word for those lines.
- **1040. Where do his answers 842 (b) and 1210 (b) go** (neither touches the EDG pin)? (a) A flat row of their own, S18, one session with a short planning, before M4.8; (b) two more parts of the pin move; (c) into S15's planning. **The owner: (a).**
- **1041. The order, and the comparison.** **The owner, in a message while the planning read:** "You execute after S14 and S15 are merged. Plan the comparison as the first step, not as a result."

Settled by the planner, for his review (each fails closed or has no soundness content):
- **1042.** The type-transforming builtins that upstream's `06d634f299` accepts outside templates (`__remove_pointer(int*) x = 0;` as a statement, a first parameter, a functional cast, under `sizeof`) are refused by name; home M5.0. The notes left the choice between a must-verify pair and a refusal; no consumer in M4 has the form, and it was never accepted at the old pin.
- **1043.** EDG's own diagnostic pragmas are refused wherever they stand, a system header too: the pragma outlives its header and would silence the driver's errors. No header of the toolchains holds one.
- **1044.** Every new net (the pragma list, the reader of the events, the attribute match) reports only in a run that has no other report, as `report_program_macros_in_protected_files` does. So no rejected test's `expect:` lines change by one, and a form that two rules see is reported once.
- **1045.** No new record number: amendments of 0001, 0006, 0007, 0011, 0017, 0074 and 0076 (1005 stands).
- **1046.** The planning's commit is on `m5b`, not on `main` (the handoff's step said so): S14's session 2 and S15's planning are live on their branches, and a commit on `main` would turn each one's fast-forward into a merge.
- **1047.** Fable, by 1401: the advisor's read of the pragma and event rules before they are filed; one audit of the events' reader in session 1 (with the fork's chain storage, which no auditor has read); one of vlibc's twelve trusted contract lines in session 2.
- **1048.** Upstream is not merged again in this row (1001): `edgcpp/main` was still `6c9d69db9f` on 2026-12-25, the commit the fork holds.
- **1049.** `vlibc_` twins for `<ctype.h>` (839, "Owed by the pin move" 22) and contracts on `vlibc_isdigit` and `vlibc_isxdigit` (1030) stay a later vlibc session's; the pin move brings `vlibc_abs`, `vlibc_labs` and `vlibc_llabs`.

## The planning of S17 (2026-12-24): questions 1300 to 1310

S17 numbers its questions from 1300. The plan: `.claude/plans/s17-contracts-that-also-run.md`. None of them touches verification: `cerastes verify` never reads the run-time forms. The owner answered 1300 to 1303 in the planning's question dialog, each time the recommended option.

- **1300. Which contracts does the opt-in run?** C++26 wants a by-value parameter that a postcondition names to be `const` in every declaration, `p` in `*p` too. Of 600 positive tests compiled with a prototype header, 573 build with preconditions and checks only, 241 with postconditions too. (a) Two levels, `=1` and `=2`; (b) all or nothing; (c) never postconditions. **The owner: (a).**
- **1301. What does a clause do that uses `cerastes_old`, `cerastes_forall` or a ghost sequence?** (a) It is not reported when it comes out false after reaching such a value: a correct program is never stopped, and a wrong conjunct after it can go unseen; (b) the unknown counts as true: more is checked, and correct programs are stopped (`old(x) > 0 ? A : B`, `r == (a && ...)`: reproduced); (c) users mark such clauses with a new macro. **The owner: (a).**
- **1302. What do the ownership predicates answer?** (a) False for a null pointer, else true, which means "not contradicted"; (b) always true. **The owner: (a).**
- **1303. Which full check closes S17?** (a) Its own, on clang4, when no other cerastes check runs there; (b) joined with M4.7's or S13's; (c) the PR tier. **The owner: (a).**
- **Settled by the planner, for his review:** **1304** the run-time forms are a second header, `include/cerastes_run.h`, included only under the opt-in; **1305** a contract reached while another clause is evaluated is not judged (a pure function whose contract names itself would never end); **1306** nothing is judged in constant evaluation; **1307** the opt-in in C++ without contracts is an `#error`, in C it does nothing; **1308** `cerastes::old` is deleted under the opt-in, with the text "write cerastes_old(e)" (as a function it would read an object that may be freed); **1309** audits and advisor on Opus, no Fable read owed; **1310** a section of "Ordinary compilers" documents it, no tutorial chapter.

## S17 session 1 (2026-12-24): questions 1311 to 1313

Settled with the advisor (Opus, by 1309), for the owner's review. None touches verification: they decide what a program built with the opt-in does. The record: 0008, "Amended by S17".

- **1311. What do the ownership predicates answer once a clause has used something that cannot be evaluated?** The plan had them true unless the pointer is null. But `cerastes_old(p->n) > 1 ? cerastes_owns(p->n) && p->n > 0 : true` (a reference count that frees at zero) takes the first arm always, and reads a
  freed object when the count was 1: a correct program could crash. (a) As planned, the case only listed; (b) false from then on, so that `&&` stops in front of the read (the clause can no longer be reported, so nothing is lost); (c) leave the evaluation by a non-local jump: closes more, and puts `setjmp` into every function with a contract.
  **Settled: (b);** `cerastes_strlen` keeps counting. It departs from the letter of your 1302 ("else true") only where nothing is reported any more. What is left is on the page with its way out (write `cerastes_old(g) == 0 || E`).
- **1312. Does `cerastes::owns(*p)`, the C++ spelling, notice a null `p`?** It takes a reference, which a compiler may assume to be not null; the plan therefore had it true always. (a) So; (b) the address is taken behind an empty `asm`: measured at `-O0` to `-O3`, both compilers. **Settled: (b),** which gives your 1302 in both spellings.
- **1303, changed by the owner during the session** (2026-12-24; three sessions had a full check running or waiting on clang4, and he asked: "Can we consolidate this?"). (A) One check for M4.7, S13 and S17, on a joined tree that M4.7's session merges (`m4.7` and `s13` conflict in `encode.cpp`, `selftest.cpp`, `check.sh` and this file; `s17` merges cleanly with both and changes nothing in `src/`);
  (B) S17 rides with M4.7, and the joined check of M4.7 and S13 comes later. **The owner: "A".** S17 has no full check of its own.
- **1313. The audit found four forms of correct programs that the opt-in stops or crashes, and no change of the header closes them without a price: may S17 close with them listed?** Your answer 1301 reads "a correct program is never stopped"; that is no longer true in general. The forms: an overloaded pure function
  (inside a C++26 contract every name is `const`, so the overload for `const int *` may be called); a condition over a ghost sequence that divides by its length or recurses without a case for the empty one; a very deep recursion with a postcondition at level 2, which can no longer be a tail call; `sizeof(__typeof__(cerastes_old(e)))`. None occurs in
  the repository's verified tests and examples, except that every recursion with a postcondition has the third form: there only the depth is rare. (a) List them on the page with their ways out; (b) hold the close for your word. **Settled: (a),** by the plan you approved (its section 2: "fixed or listed"). Home: `m8.md`, "From S17", for sequences and `old`; the overload and the tail call come from C++26 and g++.
- **A correction of the plan's design in the same review, no question:** ghost sequences stand as the empty sequence, not as unknowns: a correct recursive pure function (`cerastes_seq_len(s) > 0 ? ... : 0`) would never have ended. It trades one form for another: with unknowns the two sequence programs of 1313 would have passed.

## The planning of S13 (2026-12-24): questions 1200 to 1207

S13 numbers its questions from 1200 (clear of M4.7's 800s, M5b's 1000 to 1049 and S12's 1100 to 1149). The plan: `.claude/plans/s13-deeper-folds.md`. The owner answered in the planning's question dialog.

- **1200. How far should S13 go?** (Fails closed whatever the answer.) The row makes the fold on demand recursive for nodes owned through `owning` members; it retires about 10 written folds in tests and those of 4 doc examples, while about 480 written folds are over predicates a user
  defines. (a) The recursive fold and the opening through a loaded node (`s->head->value`); (b) the folds only; (c) user predicates too (3 to 4 sessions); (d) as (a), with user predicates as a new row. **The owner: (a), "Folds + loaded reads".** User predicates: `internal/notes/m8.md`.
- **1201. Spikes during planning?** **The owner:** "Yes, 4 runs at a time and the older box mborland@192.168.1.167 is also available and has been validated as working by running a full test overnight". The planning exceeded the 4 once, for about two minutes (6 runs): told to him.
- **1202. Which model audits?** Fable's weekly limit was reached until 2026-12-28, 03:00 New York time. **The owner:** Opus at `xhigh` for every round and the advisor, then one Fable read of the whole diff before M4.8.
- **1203. The flips, and the condition of a `switch`** (invariant 1; correct programs that are refused today). Nine files go from `error permission` to `verified` (one of them, the tutorial's error example, is deleted): `own_list_fold_two_deep_missing.c`, `own_list_fold_two_deep_call_missing.c`, `own_list_loop_entry_two_deep_missing.c`,
  `own_list_loop_backedge_two_deep_missing.c`, `own_list_create_chain_open.c`, `own_tree_fold_deep_missing.c`, `own_nodes_folder_wrap_no_fold.c`, `own_list_limit_load_deref.c`, `lists_owning_second_no_fold_error.c`. **The owner: "Approve all nine".** `switch (n->value)` opens `n` as an `if` does (one case of Q-3 of 2026-12-08, brought back
  because S13 edits this code), and `own_list_limit_switch.c` flips with it. **The owner: "Yes, include it".**
- **Settled by the planner, for his review** (each fails closed or has no soundness content): **1204** a written `CERASTES_FOLD` stays one node deep; **1205** the depth is the number of nodes a function can have open, not a constant (478 of 563 programs keep their Viper); **1206** the deeper node is spelled as an
  expression, not held in a local (no speed gained); **1207** in a loop a chain that starts at a holder (`s->head->value`) is not opened, and `switch (n->value)` opens `n` only where the loop's own invariant holds `n`'s list (anywhere else a loop that is accepted today would be refused: `internal/pending/s13/planning/programs/loop_switch.c`).

## S13 session 1 (2026-12-24)

- **1208. A record handed over by a block site beside the list whose deeper node owns it** (fails closed; found by the advisor's read of record 0073 item 17 before it was filed; settled with the advisor). `take(s, r)` with `cerastes_owns_block(s) && cerastes_owns_block(r)`, `r` the record that the list's second node owns: the plan's (C2) compared only the
  nested node with the sites, so the nested fold would have taken the record along, and the program would have ended in a false `lifetime` or, at a `return`, in Silicon's own failure. **Built:** a nested block compares each payload of its node with the same sites, `permission`. The same form with the record of the *first* node is older than S13: a false `lifetime` at a call, exit 3 at a
  `return` (probed on the base). Audit F found that a second open node, which hid it behind `permission` before, now reaches it: the row stands at the first node too wherever more than one node can be open. With one open node it stays as it was: its row would change the Viper of eight tests (two older than S13, `fnptr_node_payload.c` and `fnptr_node_payload_untested.c`) and four self-test cases, two of them pins of today's outcome (`internal/notes/m8.md`). **The owner, 2026-12-24: yes, in S14** (question 1415, "The planning of S14"): S14's Commit Q.
- **1209. One changed program takes 1.35 times its old time** (no soundness content; settled with the advisor; an exception to the plan's §4, which allows 1.3 and says to lower the cap of the depth for trees first). `tests/memory/own_tree_two_children.c`: 5.6 to 7.5 s; the other 37 changed programs at most 1.18. The cost is the number of checks in the nested blocks. A cap of 2 for
  nodes with two links would meet the rule (1.12) and refuse three open nodes on one path again (`own_deep_folder_two_items.c`, `t->left->right->value`). **Accepted;** the cap stays 4.
- **1210. A correct program that verified before S13 is refused by the opening through a link** (fails closed; found by Audit U; settled with the advisor; for the owner's review). A link that is written only under a flag, read as `have && n->next->value > 0`, and then a *written* `CERASTES_UNFOLD` or `CERASTES_FOLD` of another list: `permission` at the written step. No program of the
  tests or the pages has the form. (a) A listed limit, on the page, pinned; (b) the read's condition in front of the guard, new rule text and another audit round. **Settled: (a);** two ways out for a user, both tested: write `n->next = NULL` when the node is made, or put the read into an `if` of its own. (b) in a narrow form: M8. **The owner, 2026-12-25** (written into the handoff's §8 under the question, whose (b) read "Repair it before M4.8: the condition in front of the inserted step where it reads plain locals only"): **"b"**. Its home: the row S18 (question 1040; `internal/notes/s18.md`).
- **1212. A lemma that reads through a holder** (fails closed; found while the developer notes were written; settled by the orchestrator, confirmed by the advisor). `s->head->value` in a lemma under `cerastes_reads(*s) && cerastes_reads(*s->head)` verified before S13; with the opening through links the lemma held an `unfold`, which a lemma may not. **Built:** no opening from a holder in a lemma, as in a loop.
- **1211. A cast in a path of links** (no soundness content; settled with the advisor): `((struct node *)n->next)->value`, with or without `const`, is opened, as `((struct node *)n)->value` is: the VIR does not keep such a cast. The plan's "Not built" had listed "through a cast".
- **1213. Stop S13's full check for a joint one?** (no soundness content) The owner had decided on one full check for M4.7, S13 and S17 on a tree that M4.7's session merges; S13's own run on clang4 was a third through (12,753 test lines passed, none failed). (a) Let it run until the joint tree is ready; (b) stop it now. **The owner: "b"** (2026-12-24, 14:49 New York time). S13 closes without a full check of its own; the joint one is owed.

## M4.7 session 7 (2026-12-24, UTC): 828 to 831, 839 and 840 the owner's; 832 to 836 and 838 settled by the standing rule, for his review; 837 open

- **828. May a `static` local whose address this file hands out without a permission be refused too?** (Unsound where another file breaks its contract; older than session 6.) `struct pair *where(void)` promises only `r != NULL` and returns the address of its `static` local; a function of another file keeps it and returns it under `cerastes_owns(*r)`; a wrong `check` verifies in the file that has the local
  (`internal/pending/m4.7/s6/audit-s3/d/d04_noperm_hand.c`). (a) Refuse it too: fail closed; the tests that change join 824's list. (b) Keep the trust, as the page says. **The owner: (a)** ("Q 828: a", the first message of the session). Part S2.
- **829. Who audits while Fable is at its limit?** (Not a soundness question by itself.) The limit resets on 2026-12-28 at 03:00 New York time; answer 807 gives this session's three full audits (S2, B1, B2) to Fable, and the advisor is Fable's. (a) Opus at `xhigh` in its place now, and one read of B1 and B2 by Fable in session 8; (b) Opus alone; (c) wait. **The owner: "Yes until Fable is reset"**, taken as (a).
- **831. Part S2's list, and what counts as "the address leaves"** (unsound cases closed; every option fail closed). A `static` local whose address another file may hold is refused where a function without a body, or a function type, could give it back: as a heap block (824) or under any permission (828). Measured over every test, example, long test and self-test case. (1) One test changes, `tests/memory/static_local_ext_live_no_output.c` (`verified` to `rejected`): it pinned the trust that 828 (a) withdraws. **The owner: yes.**
  (2) Eight hand-built cases of the VIR self-test need their setup corrected, no expected result changes (the kit's `calloc` lacked the library's mark; `owning_cover_pick_leak`'s `pick` gets the two marks that the encoder sets, its `get` stays without a body). **The owner: yes.** (3) (a) Every use of the address as a value counts; or (b) passing it to a function of this file, or giving it to a local pointer, that provably keeps nothing does not (`init_state(&st);`). **The owner: (b)** ("yes, yes, b"). The rule covers two more wrong programs that the advisor found before the code (P1, P2: record 0076, Table S3).
- **830. May `tests/memory/negative/pred_addr_reject_getter_check.c` change with Part B1?** (Fail closed either way.) The approved plan accepts a getter over a list held by a local's address in a `check` (`push(&head, 1); CERASTES_CHECK(nodes_count(head) == 1);`), but its list of changing tests left out the file that pins the refusal. (a) Yes: a positive test with a failing twin; (b) no: copy `head` into a plain local first. **The owner: yes.**
- **832. A second name for a file-private function** (unsound; older than session 7; found by the advisor while Part S2's rule was read). `#pragma weak pub = count` gives the `static` function `count` an external name; a function of another file calls it back and changes its `static` local, and a wrong `check` verified, in C23 and C++20; clang and gcc contradict it at -O0 and -O2 (`internal/pending/m4.7/s7/orch/weak/p4.c`). `#pragma weak f`, an alias attribute, `#pragma redefine_extname` and a file-scope `asm` were refused already. **Settled by the standing rule** (a
  refusal closes it, no existing expectation changes): every `#pragma weak` in a verified file is refused, not only the `=` form: through a macro, before the definition and with a C++ mangled name it did the same unseen; and so is every `#pragma redefine_extname`, which a macro in it hid (a wrong `check` verified: the call of `one` ran `two`); a commit of its own.
- **831, added after the owner's answer:** the survey with the final code refused a second test whose address never leaves the file (a file-private function that returns it to its callers). **Settled with the advisor inside (b):** the result of a function that only this file can call is followed to its calls (record 0076 item 19, the last point); the test keeps its `expect:` line.
- **833. `#pragma pack` is read differently by the front end and the compilers** (unsound; older than session 7; found while 832 was closed). gcc does not expand a macro in it and the front end does (`#define Z 0`, `#pragma pack(Z)` after `#pragma pack(1)`), and clang ignores `#pragma pack(pop, name)` for a name it does not know while gcc and the front end pop: a wrong `check` of a `sizeof` verified, and a binary contradicts it (`internal/pending/m4.7/s7/edg-backend-d`). A structure that the front end itself packs was
  refused already. **Settled by the standing rule** (fail closed; no existing test, example or vlibc header has an accepted one): every `#pragma pack` in a verified file is refused. The narrower rule, the literal forms that all three read alike, needs a scan of the source text: M8. The owner can reverse it.
- **834. The body of a specification function that nothing applies** (unsound; older than session 7; Audit S2). `[[cerastes::pure]] int *peek(void) { return slot(); }` is not read when no annotation applies `peek`, but another file can call it, and it hands out what the file-private `slot` returns; a wrong `check` verified (`internal/pending/m4.7/s7/audit-s2/p/q8_pure_main`, `q5_escaped_by_pure`). **Settled by the standing rule** (fail closed; no existing expectation changes): such a body may mention no function that is not a specification function, in a constant or an initializer either; the older scan for global variables in such bodies did not see those (`int *p = &g; ++*p;`), and does now.
- **835. A C `inline` function with external linkage** (unsound; older than session 7; Audit S2). The definition that runs may be another file's, which can call this file back or return an address that it kept; at -O0 both compilers do that, and a wrong `check` of a `static` local verified (`i1_inline_giver`, `a2_inline_tick`). With no `static` local at all, a recursion through a callback closed the same way (`internal/pending/m4.7/s7/orch/p5`: verified, and the program never ends). (a) Refuse every such function that has a body, in a C file, specification functions apart (`CERASTES_PURE` is written with `inline`); (b) treat it as a function without a body everywhere, which changes accepted Viper. **Settled with the advisor by the standing
  rule: (a)** (fail closed; the message says `static inline`; no existing expectation changes). The owner can reverse it: C headers do use plain `inline`.
- **836. Three more ways past the front end, and a compiler's helper** (unsound; older than session 7; Audit P, `internal/pending/m4.7/s7/audit-prag`). A `register` local with an asm label; `#ident`, whose string gcc copies into the assembler's text; a declaration of a function or a file-scope variable whose symbol is a name reserved for the compiler, which can be a `static` C++ function's mangled name or a helper such as `__divti3` (in C `static` ones too; in C++ those with C linkage, non-member functions with internal linkage and global variables): a wrong `check` verified through each, and a binary contradicts it. **Settled by the standing rule** (fail closed; no existing
  expectation changes): each is refused in a verified file; one commit. The search for more of this family ends there for the session: the lasting answer is a comparison of the object file's symbols (M8).
- **838. A program's own definition of a library function that a compiler calls by itself** (unsound; older than session 7; suspected by Audit P, asked for by the advisor at the close, shown by a run). `int memmove(int x) { return x; }` beside an ordinary loop that shifts an array: `verified` in C23 and C++20, and clang at -O2 calls the program's `memmove` for the loop. `memcpy`, `memset`, `memcmp` and `strlen` were refused already (vlibc has them). **Settled by the standing rule**, as the advisor recommends (fail closed; no existing
  expectation changes): a definition of a name that gcc or clang may call without the program's word is refused; one commit, and the full check runs again after it.
- **839. May a program define its own version of a C library function that compilers know, such as `abs`, `isdigit` or `toupper`?** (Unsound; older than session 7; Audit H, `internal/pending/m4.7/s7/audit-838`.) gcc and clang use the library's meaning in the place of such a definition, at -O0 too: an `abs` that returns 0 for a negative argument verified, and both binaries return 3 for -3. (a) Refuse every definition of these names, right ones among them, as `memcpy`'s is; (b) state the gap on the page. **The owner: (a), "We should rename them like memcpy then"**,
  read as: the standard name is refused and vlibc offers a twin, as `vlibc_memcpy` is `memcpy`'s. `vlibc_abs`, `vlibc_labs` and `vlibc_llabs` wait on vlibc's branch `more-functions` for M5b's pin move; twins for `<ctype.h>`'s functions, which vlibc does not have, are asked for there (`internal/notes/m5b.md`, "Owed by the pin move").
- **839, added after the answer:** its re-read (H2) found the last names: `realloc`, `fegetround`, `getenv`, three of the dynamic loader's, and in C++ every definition a program writes in `namespace std` (g++ replaces a call of `std::move` by its argument): in the same commit. A file-private `static int abs(int)` is refused too, though the compilers leave it alone (`internal/notes/m8.md`).
- **840. One full check for M4.7's session 7, S13 and S17 on a joined tree?** (No soundness content.) S17's session relayed the owner's choice (his "A" to its question 1303); asked again here, because this session would merge two others' branches. (a) A new branch `joined` = `m4.7` + `s13` + `s17`, the three left as they are, a proof that each side's output is unchanged, an audit of the two sides together, one full check; (b) this session's own check on `m4.7` alone. **The owner: "Yes"** (2026-12-24): (a).
- **837. A getter over a list held by reference as a loop's measure** (fail closed: refused today; asked at the close): open, in full in `internal/handoff.md` §8.

**M4.7 session 8** (2026-12-24/25), for the owner's review.

- **841. May a contract that other files can read name a `static` of a header?** (Unsound; older than session 8; found by Audit Q1/Q2 for a function's name (`r == inc`), widened to variables by the orchestrator; `internal/pending/m4.7/s8/orch/static`.) Each file that includes the header has its own object: the file that defines the function and the file that calls it both verified, and gcc and clang contradict the `check`. (a) Refuse the name wherever the header is involved: the name and every declaration of what it names must be written in the primary file (the advisor's stricter form of the
  first proposal, `advisor-report-2.md`); no existing `expect:` line is expected to change; open and on the page: two `.c` files that each write such a contract over their own `static`, and one file built twice with different `-D`. (b) Refuse it in the `.c` file too: closes that gap, up to 13 tests change, and a callback type over a file's own counter is lost. (c) State the gap only. **The owner: "A".**
- **740, the third form, as built:** record 0076 item 24, read by the advisor (Fable) before its code; its seven questions settled there (`advisor-report-1.md`), none the owner's.
- **841, after the answer:** the way out named in the question, `extern` with one definition, is refused in every file that only declares the variable (a global defined in another file: M8); the message and the page say what works (the object's address as a parameter). The owner was told in the session. The rule also counts a named constant and a specification function that each file declares above the `#include` (fail closed, no existing expectation changes).
- **837. A getter over a list held by reference as a loop's measure** (fail closed: refused). Asked at session 7's close and twice in session 8, not answered: **its default, (c): M8** (`internal/notes/m8.md`, "From M4.7 session 8"). Both `expect:` lines stay.
- **842. How far should cerastes go against a header that means something else in each file?** (Unsound where it happens, older, on the page; found by Audit 841 and its re-read.) (a) State it, and close it in M8 by comparing the contracts of all files; (b) a refusal before M4 ends as well: a contract in a header may use nothing that the `.c` file defines. **The owner, 2026-12-25** (written into the handoff's §8 under the question): **"b, since we should handle unsoundness generally as soon as we find it"**. Its home: the row S18 (question 1040; the question in full: `internal/notes/s18.md`).
- **No joint full check of M4.7 session 8 and S14 session 1** (no soundness content). The owner asked for one and agreed; then S14's session told that it owed none of its own before its second session, so nothing would be saved, which the orchestrator had said wrongly. **The owner: "Fine run your own check if everything is idle and ready to go anyway".**

## The planning of S14 (2026-12-24): questions 1400 to 1415

S14 numbers its questions from 1400 (1414 to 1449 are its sessions'). The plan: `.claude/plans/s14-kept-walks.md`. The owner answered in the planning's question dialog; the measurements are `internal/pending/s14/planning/spikes.md`.

- **1400. Spikes during planning?** **The owner:** "Yes, 3 at a time here". Kept: three runs at once at most, each under a memory limit; nothing ran on another machine.
- **1401. Where is Fable still used while a session executes?** (No soundness content by itself: it decides who reads, not what is checked.) Counted from the kept reports, a session makes 2 to 5 advisor calls and 5 to 11 audit rounds, each a fresh agent at `xhigh` that reads the plan, the record and the code again. In every option the Sonnet agents get an Opus advisor of their own, and the
  orchestrator's process checkpoints and fail-closed questions go to it. (a) Fable reads the record before it is filed, and audits the session's riskiest new semantics once; everything else Opus; (b) Fable reads the record, and the whole row's diff once at its end; (c) Fable audits each part of new semantics, only the advisor moves to Opus. **The owner: (a), "Design read + one audit per session".** Built by
  this planning: the agent `counsel` (`.claude/agents/counsel.md`), the other agents' files, `plan.md`'s "Session protocol". It is the rule for later plans too until he says otherwise.
- **1402. S14's scope.** (a) Both halves of the row: walks over structures owned through `owning` members, and walks over a user's predicate with facts carried, `push_all.c` ported; 2 sessions, likely 3; (b) the first half only, the port a new flat row. **The owner: (a).**
- **1403. How a user states what a walk over a predicate of his own keeps.** Two things must be said (measured): a condition on the part the cursor still holds, and a fact about the whole once it is back. (a) A loop clause `CERASTES_KEEPS(when, then)` with `cerastes_whole(g(n))` for getter `g` of the whole, `CERASTES_KEEPS()` when nothing is carried; (b) the same as a conjunct of the invariant;
  (c) a clause that names the whole list by a variable. **The owner: (a).**
- **1404. `while (n->next != NULL)`: a node dereference in the condition of a kept walk** (refused today for every list loop, M8; fail closed either way). **The owner: "Yes, build it".** For walks over structures owned through members only; consuming loops keep the refusal.
- **1405. A kept walk inside another loop** (no consumer in the row). Recommended: refuse it, M8. **The owner: "Build it".** Measured after his answer: inside a loop that holds the list and has an integer measure it verifies (`n1_rounds.c`); inside a walk of the same list the outer loop's measure fails (1410).
- **1406. Where a list that is walked and then dropped is reported** (a forgotten `free`, a forgotten `ensures`; `leak` today at the loop's closing brace; seven files expect it there). (a) Keep it at the loop, by one more check row per kept walk: no `expect:` line changes; (b) at the function's end: simpler Viper, seven `expect:` lines and a tutorial passage change. **The owner: (a).**
- **Settled by the planner, for his review** (each fails closed or has no soundness content): **1407** the list is given back at fixed places (right after the loop, or after the last statement that uses the walking pointer), not where it is next needed: the on-demand form gave a correct `stack_push_all` a false `permission` on a path where Silicon cannot tell two lists apart, and its tighter guard broke three
  programs that had verified (`spikes.md`, "What changed the design"); **1408** a walk over a user's predicate is a kept walk only with the clause, so no existing program over one changes its Viper; **1409** each part of the clause that applies no getter is evaluated into a ghost when a wand is made (Silicon refuses a leak row whose bound variable stands inside a larger term); **1410** a walk
  inside a walk of the same list is `termination` at the outer loop (the limit of question 574), pinned, M8; **1411** no new error category (`invariant-entry`, `invariant-preserved`, `fold`, `leak`, `permission` carry the new rows), and the dereference is also accepted in the `for` step of a kept walk; **1412** the planning's commit is on the branch `s14`, cut from `joined`, not on `main` (S14 needs S13's and
  session 7's code; a commit on `main` would have turned the owner's fast-forward of `joined` into a merge).
- **1413. The cold read's corrections, made after the owner's approval** (no wrong program was found that the rule lets verify; every correction fails closed or accepts a correct program; settled by the planner, for his review). An Opus agent read the plan cold (`internal/pending/s14/planning/cold-read.md`). Two places could not have been built as written: the backstop leak rows refused a walk inside another kept walk
  outright, and the step before a `return` was placed where a loop inside the walk does not hold the walk's state. Eleven smaller faults, among them correct programs that would have been misreported: a second walk that reuses the cursor variable (`p = h;` again), a node opened below a passed one (`t->left->value`, then `t = t->right`), an assignment in the loop's condition, a `break` out of a `switch` between the walk
  and its give-back, a nested walk reported at the wrong loop. The plan's §2 marks each changed sentence **(C)**; its §1 lists what is newly named as not built: a cursor advanced by a conditional expression, a second pointer kept into the structure (`found = p; break;`), a length for a list owned through members (an unguarded `k++` is `overflow`), and what was known of the nodes' values before a walk. Two of
  the four programs it asked to run were run and fail as they must (an outer loop that never advances around a walk: `termination`; an append that can lose its tail: `leak`); the other two are in the sessions' test lists. None of the corrections was run in Silicon: tables T-J and T-P do that before Commit 1.
- **1414. `joined`'s close merged into `s14` at the planning, and a place for question 1208** (no soundness content; settled by the planner on a note from M4.7's session, for the owner's review). `joined` was closed at `ddb338ea` after `s14` was cut (documents only after `8680fa92`, the commit of the joint full check, green), and a merge conflicted in `internal/handoff.md`, `internal/status.md` and `plan.md`, of which the plan's §0 named the first only. **Done:** the merge is made on `s14` (the handoff is `joined`'s text with S14's passages put back; the status log keeps both entries; `plan.md` has row 6 from `joined` and row 7 from `s14`), and §0 names the three files for a later merge of `main`. **1208** (S13's, still open for the owner) recommends its repair "in S14", which the approved plan did not name: the plan now holds it as **Commit Q, built only on the owner's yes** (given the same day: 1415), alone at the head of the next S14 session and before that session's baseline, so that the proofs of S14's own commits stand on it (about two hours, one Opus audit; the two pins it turns are named in the plan, any other changed `expect:` line is a stop). Without a yes nothing of it is built.
- **1415. Question 1208, S13's: repair it, in S14** (the owner, 2026-12-24: "Yes" to the planner's recommendation "yes, in S14", given with the facts of 1414; fails closed either way). The separation row of record 0073 item 17's (C2, payloads) also stands where only one node can be open, so a record handed over beside the list whose first node owns it is `permission` and no longer a false `lifetime` at a call or Silicon's own failure at a `return`. **The yes is the owner's word for two pins:** `tests/memory/negative/own_deep_limit_root_payload_site.c` goes from `lifetime` to `permission`, and the self-test case `s13f_root_payload_site_one_level_has_no_row` is turned round; any other changed `expect:` line is a stop (the verdicts of the other changed programs were judged to stay by reading, not by a run). It is S14's Commit Q, alone at the head of session 1 and before its baseline (`.claude/plans/s14-kept-walks.md`, §1). **Built** (2026-12-25, S14 session 1, Commit Q; Audit Q found nothing blocking).

## S14 session 1 (2026-12-25): questions 1416 on

- **1416. The approved rule text had one unsound place; repaired in the record before any code** (soundness; nothing of it was ever built; settled by the orchestrator with the advisor's read; the owner, told the same evening: "I'm good with 1416"). Viper's `apply` gives back a wand's right side whatever its left side held, and no leak row looks inside a wand. The plan's §2 let a step's wand be proved without using its left side: where the body
  clears `n->next` through its address (`cut(&n->next);`, a callee with `cerastes_owns(*pp)`) and goes on along a saved pointer, every node but the first is leaked, and where an instance of the empty list is held besides the function **verified** in the spiked form (`internal/pending/s14/s1/cut/x2.hole.vpr`). Found twice on the same evening: by the advisor's read, and from il-analyst-L's question about table T-P. **Repair:** (a) *the link row*, one assertion before every step: the
  cursor is still a link of the node just passed (`x3.linkrow.vpr`: one error, at that row); it also gives a walk that passes two nodes its `leak`; (b) item 1 refuses a call that may write a link and a store of any pointer to a node, as a second fence; (c) item 14 says why a wand must be proved from its left side. It accepts no program that the approved text refused, and it refuses no correct one that was found.
- **1417. An inner walk that did not run, inside an outer walk with a null cursor, ends in exit 3 on a correct program** (fails closed; the advisor's finding 3; first settled as a listed limit for M8). **Repaired before Commit 1:** Audit K reached it with an ordinary counting loop (`while (k < 10)` over a tree or list that may be used up), so it is no rare form. A ghost per walk, `w_r`, says whether the walk ran, and the give-back asks it first; where `w_r` is false the walk has made no wand since the last reset, so skipping the give-back loses nothing; a wand held all the same meets the leak rows of item 6. Both walks go over the same predicate.
- **1418. The leak row at a walk has a text of its own** (no soundness content; category and line stay as the owner's 1406 (a) has them): "`f` may return while it still owns the list `n` that this loop walks, which its `ensures` does not hand back". The plan's text said that an iteration leaks, which is no longer what happens.
- **1419. A chain that starts at the walking pointer may stand in the condition of a kept walk too** (`while (n->next != NULL && n->next->value < x)`, a sorted insert's search; fails closed either way; a reading of the approved item 10, which names record 0073 item 18). A chain that starts at a holder stays refused there.
- **1420. Tree walks are slow; a smaller fold depth in a function with a kept walk was built, measured and not taken** (no soundness content; for the owner's review). A tree search takes 10 to 14 s, a walk that also reads one link further down 50 to 200 s, and four must-fail tree tests 240 to 560 s, near or past a user's limit of 300 s. Record 0073 item 17 counts every `t = t->left;` of the walking pointer as a node that may stay open, so the folds go
  up to four levels deep. The plain change (such a move counts nothing) broke two correct programs that move the pointer twice in one iteration; with one more condition every outcome was as before, but the gain was 0 to 33 %, and the slowest tests did not change: halving the emitted text bought nothing there (the cost seems to be the number of paths Silicon splits into: inferred, not measured). **Settled: left as it is;** the slow tests go to `tests/long/`; the patch, the two
  programs and the times are in `internal/pending/s14/s1/depth/` (M8: the cost of a two-link hand-over).
- **1421. A function whose contract hands the head of a list over by its block site, and that walks the list, is `permission` at its end** (fails closed; found by edg-backend; older than S14: a call that takes the list and gives it back ends the same way, and no test had it). `h != NULL && cerastes_owns_block(h)` asks for the node open, and the give-back returns the list folded. Two ways out, both tests now: `CERASTES_UNFOLD(cerastes_owns_block(h));` behind the
  loop, or the contract `h != NULL && (h == NULL || cerastes_owns_block(h))`. Should cerastes insert that `unfold` before a `return`? (a) Leave it to M8, on the page; (b) repair it in S14's session 2: the `unfold` before every `return` of a function whose `ensures` has a block over a list node (the Viper of every such function changes; its own proof, a lint shape, an audit round; about two hours); (c) the same only in functions that hold a kept walk. (b) and (c) turn `tests/memory/negative/own_walk_limit_block_site_contract.c` (`permission`) into a program that verifies.
  **The owner, 2026-12-25** (written into the handoff's §8 under the question): **"b and you may change the expect line"**: his word for that one `expect:` line. S14's session 2 had started (09:04 New York) before the answer was read, in the planning of M5b's pin move; the owner was asked there to tell that session himself.
- **1422. `cerastes_strlen` in `CERASTES_KEEPS` is refused** (fails closed; settled with counsel). Record 0075 item 4 lists the places of that term and the clause is none of them; no program needs it (M8). Nothing else of the clause's grammar changed.

## The planning of S15 (2026-12-25): questions 1500 to 1514

S15 numbers its questions from 1500 (1520 to 1599 are its sessions'). The plan: `.claude/plans/s15-const-objects.md`. The owner answered in two question dialogs of the planning and by one message; the measurements are `internal/pending/s15/planning/spikes.md`, the surveys and the cold read beside it. Every option of every question fails closed: a form that is not built stays refused at its C line.

- **1500. Spikes during planning?** Asked with the facts: S14's frozen build of the same commit, read only; scratch files in the session's scratchpad only; S14's session 2 live on the machine. (a) Yes, 2 Silicon runs at a time; (b) 4 at a time; (c) none, every unknown a Step 0 table. **The owner: (a).** Kept: two at a time, each in a memory slice of 10 GB; nothing ran on another machine.
- **1501. How much of the row does S15 build?** Told: no form has a consumer except the row itself (580): the 13 owed VeriFast ports, vlibc's sources and M4's acceptance use none; a `const` local that is a cell is held at full `write` today and only the refusal of `(int *)cp` and of contracts across `const` keeps it from being written; question 78's model holds every `const` object below `write`. (a) The model, the lift and the objects (`const` locals and parameters, the lift, `const` structure objects, `&K`, `static const` scalars, `const` function-pointer objects; 2 sessions, likely 3; recommended); (b) everything the row names (also `const` members and array members, `const` arrays of structures, rows, `bool` and enumerations, the row parameter, `sizeof("abc")`; 3 sessions, likely 4 or 5; compound literals refused in any case); (c) the model and the lift only (1 session, likely 2). **The owner: (b), everything the row names.** *Where it applies:* the plan's §2; record 0078 items 2 to 10.
- **1502. Where does the one commit of the pointer conversions stand relative to M5b's pin move?** Told: the pin move brings EDG's own errors for qualification conversions below the pointee and re-expects `reject_qualified_pointer_init.c` and `_arg.c`; S15's commit touches only the pointee's own `const`; it needs only the `const` locals before it; it is never cut in pieces (if it has not landed when the pin move is ready, its work is taken out whole, kept as a patch, and built again on the new front end). (a) First, before the pin move (recommended); (b) after the pin move in any case. **The owner: (a).** With his message during the planning: "put the const pointer conversions in one commit, either finished before M5b's pin move or left until after it." *Where it applies:* the plan's §1, Commit 2.
- **1503. What does the row deliver for a result that points into an argument (`strchr`, `strrchr`, `memchr`, `strstr`)?** Told: vlibc declares none of them and its pin is frozen until the pin move; a contract can already say `p <= r && r - p == k` for a result into a range, and across `const` it is refused only by the rule the lift removes; a string atom on a result has M8 as its home in M4.6's plan and S15 in the row's notes. (a) The contract form, vlibc's four functions a side session after the pin move, the string atom M8 (recommended); (b) also the string atom on a result (`cerastes_string(r)`, so that the caller may pass `r` to `strlen`; not spiked when asked; half a session to a session; a spike and a pin if it fails); (c) the lift only. **The owner: (b).** Spiked after his answer: it is a tie of the result to the argument's string with today's rows (`ts_tie.vpr`, 7 s, three wrong variants fail). *Where it applies:* record 0078 item 12, Part S; vlibc's functions stay a side session (1510).
- **1504. Four forms inside "everything the row names" that each need something the row does not have: which of them too?** (1) `owning` on a pointer to `const` (record 0052 item 3 calls its refusal permanent because the owner could not free what it holds; after the lift `free((void *)p)` works); (2) a `const` array of pointers (`int *const tab[2] = {&a, &b}`; the string table stays refused, literal addresses in static storage being M8 for every global); (3) `K` or `&K` as a global pointer's initializer (the pointer is read back from memory, where no function knows what it points to; about a session, not spiked); (4) `K *const *` to `K **` (record 0076 item 10). Asked with each form's cost and no recommended option (the planner's draft had left all four refused, M8). **The owner: all four.** *Where it applies:* Part C (1 and 4), Part A (2), Part P with table T-P2 and a pin if the spike fails (3).
- **1505. What does M5b's pin move wait for, now that the row is 5 sessions?** Told: its planning session had been told that it executes after S14 and S15 are merged; session 1 holds everything the pin move touches; the later sessions change nothing it changes and start from a merge of `main` and a baseline of their own in any case. (a) Session 1 only (recommended); (b) the whole row (about two days more); (c) sessions 1 and 2. **The owner: (a).** Read by commit, not by session: for the pin move "S15 merged" means Commit 2 (the conversions) in `main`.
- **The owner's message during the planning:** "S14's session 2 is executing beside you. Confirm that your files and functions don't collide with its Part F". Checked against S14's live tree and its briefings, and again by the cold read: the same seven files, no function in common in S15's session 1 (the plan's §1 holds the table and the rule). Three of S14's functions were where S15 would have gone and are routed around: `read_only_in_stmt` (holders are reused unchanged), `ro_stmt`, `loop()`.
- **Settled by the planner, for his review** (each fails closed or has no soundness content): **1506** the const share is `write / 2` for every declared `const` object, as M4.6's arrays have it; a local gives the other half up by an `exhale` where its initialization ends; no `inhale`, no axiom, no predicate (BRiCk's `const.v` marks the fraction instead; Viper's permissions have no such mark); **1507** a `const` member in a heap block is no `const` object (C23 6.7.3p7 speaks of objects *defined* `const`) and stays at `write`; a whole-object atom over a structure type with `const` members asks the const share on those leaves, and table T-M may cut that to "asks `write`" (pinned, M8), told to the owner then; **1508** only `const` is lifted; `volatile`, `_Atomic` and `restrict` conversions stay, and a qualifier changed below the pointee stays refused byte for byte; **1509** an atom on a read-only block of static storage, the markers on a pointer to `const`, and `const` compound literals stay refused (M8); **1510** vlibc's `strchr`, `strrchr`, `memchr`, `strstr` are a vlibc side session after the pin move; **1511** each session writes the page sentences of what it lands; **1512** the end of a local's initialization is a field of a statement, not a new statement kind; **1513** Fable by 1401, and a call refused for the limit is Opus's with the same read owed before M4.8; **1514** the planning's commit is on `s15`.
- **The cold read's corrections, made before the owner's approval** (an Opus agent; `internal/pending/s15/planning/cold-read.md`). Two were blocking, both in the first text of record 0078 item 2: (1) **unsound as first written:** a `goto` over the declaration of a `const` array or structure skipped the freeze and left the object at `write`, so with the lift a write through `(int *)a` would have verified (`goto_problems` refuses a skipped declaration only when it has an initializer expression, which an array's or a structure's never has); now such a jump is refused for every frozen local; (2) a false alarm: an exit before the declaration (`return`, `break`, `goto out`) meets the cell at `write`, since cells are allocated where their block is entered, and the exit row at the half would have reported `lifetime` on a correct program; now a row states the const share only after the freeze in the text of its block. Also: five flips moved from "known" to "survey" (the two `?:` pins, the difference pin, the two casts of a read-only array's address); a local `const` table of function pointers, accepted today at `write`, and `constexpr` added to Part L; the functions that end a dynamic initializer, `lint_scope_exits`' reach, and records 0037 item 12, 0045 item 13 and 0065 item 7 named. It found no wrong program through the sums of shares, the lends or the loop rule. None of its programs was run in Silicon: Audits L and C get them.

## S15 session 1 (2026-12-25): settled without the owner, for his review

- **1520. Where the approved text of record 0078 item 2 was not enough** (found by the orchestrator, il-analyst-V and il-analyst-L before any code; settled by the advisor, Fable: `internal/pending/s15/s1/advisor-report-1.md`; every change fails closed). The plan said that a jump past a `const` local's declaration in a `switch` is refused already. That is true only for a declaration with an initializer. (1) **Would have been unsound with the pointer conversions:** in C, `switch (n) { const int a[2]; case 0: ... }`, and the same declaration between two labels, is accepted today; the step that gives the write permission up would be skipped, and a write through `(int *)a` would verify. Now refused where the object is a `const` local held in memory; the text names the way out, braces around the declaration. No test, example or long-tier program has the form. (2) **A false alarm on correct programs:** a `break` before the declaration, and a value that no `case` matches, reach the one scope exit of the `switch` body without that step. The orchestrator proposed to refuse such declarations; the advisor chose to give the permission up on those jumps too, so that no program that verifies today is refused. (3) The exit of an array states the exact amount, so that a skipped step can never pass unseen. (4) The list of `const` objects that stay refused names three more (a `const` matrix, a structure local with a member of another kind, a `const` union). (5) **It narrows 1507:** in C++ a member that is declared `const` is a `const` object also in a heap block ([basic.type.qualifier]p1), so writing it is undefined there; such a structure stays refused in a heap block in C++ until Part M decides its form. In C 1507 stands.
- **1521. Three more existing tests that Commit 1 lifts** (asked in the session on 2026-12-25; fail closed: each pins a refusal of a correct form). The plan had approved four flips of Part L; the same gates also lift `fnptr_cell_reject_const_struct_local.c` line 23 (a `const` structure local that holds a callback; line 29, a `static const` one, stays refused), `fnptr_cell_reject_const_param_address.c` lines 19 and 23 (a `const` function-pointer parameter and local whose address is taken: the file verifies) and `fnptr_cell_reject_pointer_to_const_cell.c` line 23 (the file then reports `lifetime` at line 18, in a function without a contract that was never checked before). (a) Change all three, and give `param` in the third the contract it lacks, so that the file verifies (recommended); (b) the same, but the third expects `lifetime`; (c) keep the forms refused by a rule of their own. **The owner: (a).**
- **1522. Twenty-seven existing tests that the pointer conversions (Commit 2) change** (asked in the session on 2026-12-25 with every outcome measured on a build of Part C, `build/s15/s1/t-f-c.md`; each pins a refusal that the approved row lifts). Twelve of the thirteen flips that the plan had approved came out as listed; the thirteenth and the plan's "survey" pins, with five pins on no list, were the question. (1) Fourteen become `verified`: `const_array_reject_cast_away_c.c`, `const_array_reject_const_cast.cpp`, `const_array_reject_owns_range_param.c`, `str_reject_owns_atom_const.c`, `reject_struct_const_pointee_contract.c`, `reject_owns_range_pointer.cpp`, `reject_owning_const_local.c`, `reject_owning_const_result.c`, `reject_owning_field_const_pointee.c`, `reject_owning_global_const.c`, `reject_owning_static_local_const.c`, `fnptr_kconst_reject_contract_mixed.c`, `fnptr_kconst_reject_owns.c`, `lit_reject_cast_char.c` (`(const char *)"abc"`). (2) Seven fail in verification instead: `reject_owning_const_int.c` (`permission` L14), `fnptr_kconst_reject_const_cast.cpp` (`permission` L28), `reject_free_const.c` (`invalid-free` L11), `char_reject_malloc_const_cast.c` (`leak` L14), `heap_char_reject_const.c` (`leak` L15), `ptr_spec_reject_diff_qualifiers.c` (`pointer-comparison` L11, `lifetime` L16), `fnptr_kconst_reject_drop_const_return_member.c` (`lifetime` L20 and L25, `null-dereference` L20, its warning). (3) Two lose one line: `ptr_spec_reject_elem_forms.c` L67, `ptr_spec_reject_range_forms.c` L111. (4) Four get a small correction of the program: `reject_owns_const_cell_inner.c` the clause `*pp == cerastes_old(*pp)` (then `permission` L16, as the plan has it), `fnptr_kconst_reject_cast.c` a contract that says the parameter is null or alive (`verified`), `fnptr_kconst_reject_drop_const_return.c` a contract for `drop` (`verified`, its warning stays), `reject_owns_block_const.c` a caller that passes a `const` object (`permission` at the call). Options: (a) all of it (recommended); (b) the same, but `(const char *)"abc"` stays refused; (c) the same, but the four programs stay as they are. **The owner: (a).**
- **1523. Two correct programs that verify before Commit 1 and are refused after it: a limit, not a repair** (fail closed; settled by the orchestrator under the rule for a finding that is still open after three audit rounds; for the owner's review). A loop whose invariant says `cerastes_reads(*c)` and whose body assigns `c` and writes through it, in the scope of a `const` local of the same type whose address is taken (`internal/pending/s15/s1/auditor-report-3.md`, F1 and F2): the invariant lets `c` point at the `const` local, so the write is `permission`. It is the third finding of one class in three rounds: the first two repaired the ordinary shapes (a loop that only reads through `c`; nested loops). Of the two programs one (F1, whose write stands under a test) comes from the last repair, the other (F2) follows from the rule itself: no amount repairs it. Ways out, both tested: `cerastes_owns(*c)`, which is what such a loop does, or naming where `c` points. On the page; pinned; home M8. No test, example or long-tier program has the form.
- **1524. Seven long tests whose time limits were too small for the test server** (no soundness content; found by the joint full check; settled by the orchestrator with the CI session, by record 0057 item 5; for the owner's review). The seven files `tests/long/memory/**/own_walk_*` of S14 had their `// timeout:` from times on the workstation (112 to 474 s, limits 360 to 960); the rule asks for twice the time on the x86-64 server, which needs three to four times as long for them (up to 1,727 s). The check lost 12 of their 14 runs to those limits, and 12 of 14 when they ran alone. With every limit times four all 14 have the outcomes of their `expect:` lines on the server, and at the old limits on the workstation. (a) Raise the seven limits by the rule (360 to 960 s become 840 to 3,600 s), after the check, changing nothing else; (b) leave them, and every full check on the server ends red; (c) make the programs smaller first, and check again. **Taken: (a),** in two commits: `c6b9265ebf` from the first run on the server, and `fc7a1889f7` for six of them from a second run there, which passed 30 of 30 and was slower in most files (times on that server move by up to a third between two runs; the larger counts). **One limit is short of the rule:** `negative/own_walk_in_walk_two_below.c` took 1,833 s, twice that is more than the 3,600 s that record 0057 item 1 allows, and it stands at 3,600 (1.96 times). Making it smaller is noted in `internal/notes/m4.8.md`; the maximum was not raised, since that is the owner's rule. The final values were not run again: every run had ended inside the smaller ones.
- **1525. The full check is not green. Do you accept it as this work's check, and bring `ci` into `main`?** No soundness content: no test gave a wrong verdict. *The facts:* 41,096 runs passed; 12 runs of seven long tests of S14 stopped at the time limit in their own header; every other stage is green. The limits were too small for the server (set from this workstation's times). The seven tests were run again in both modes: all pass on this workstation at the old limits, all pass on the server with larger ones. Since the check only their seven `// timeout:` lines changed (and the time in the comment beside each), to twice the server's time; one, `negative/own_walk_in_walk_two_below.c`, stands at the maximum of 3,600 s, 1.96 times its slowest run. *The options:* **(a) accept it (recommended):** what a new check would show beyond this is that the seven files fit their new limits, and all 14 runs ended inside them on the server when run by themselves, four at a time (a full check runs up to 24 at a time and may be slower: the factor of two is for that); the pin move runs a whole check within days, and GitHub runs one after your push (§2 step 2). M4.7 and S12 were closed on a check with one such time limit. (b) Run the whole check again before `main` moves: about five to six hours on the server, 24 jobs, on the branch `ci`; the pin move waits for it. (c) Bring in nothing until the seven tests are made smaller: a session's work, and the pin move waits. **The owner, 2026-12-26: "A. Yes, fast forward main and you may push."** Done the same day by S15's session.

## S14 session 2 (2026-12-25): 1421 answered by the owner; 1423 on

- **1421: the owner's (b)** (above). He passed it to this session at 14:30Z ("From M5b: look at question 1421 with answer b"). Built as record 0071 item 6, last bullet, in a commit of its own (Commit E), with `own_walk_limit_block_site_contract.c` turned into a program that verifies.
- **1423. A false `leak` for a walk inside a walk of the same list, over a predicate of the user's own, when both clauses `CERASTES_KEEPS` have the same shape** (fails closed; found by the test-mutator; settled by the orchestrator). At the end of an outer iteration the row that asks whether the inner walk's kept part was given back can meet the outer walk's own kept part, when one node is left and the ghosts are equal: a correct program is refused, no wrong one verifies. Listed limit, pinned (`tests/memory/negative/pred_walk_limit_same_shape.c`), M8. The other choice, a weaker row at that place, needs rule text of its own and no program of the plan needs the form (the plan's "Not built" names a walk inside a walk of one structure).
- **1424. A clause that divides, shifts or indexes a getter's value by a plain local (`/`, `%`, `<<`, `>>`, a sequence's index, `take`, `drop`), or the reverse, is refused** (fails closed; found by il-analyst-L; settled by the orchestrator). `nodes_count(n) / m` puts `m != 0` into the wand over the ghost of `m` alone, and Silicon refuses such a term in the leak rows' `forperm`: the program ended in exit 3. Refused at the clause instead (`unsupported_annotation`, M8). A constant divisor, two getters, and a division without a getter (it is a ghost with its own rows) verify; the re-read RF found one more way into exit 3, a constant operand behind a guard (`i == 0 || nodes_count(n) / 2 >= 0`): repaired before Commit 3. Not taken: binding each such term in the `forperm` in place of the ghost, which changes the shape of item 6's rows and the lint's rule for no program that needs it.

## The planning of S18 (2026-12-25): questions 1700 to 1721

The owner's answers (the question dialogs of the planning session; his words are the options he chose). The plan: `.claude/plans/s18-header-contracts-and-guarded-links.md`.
- **1700. Spikes during the planning?** (no soundness content) Probe programs in the session's scratch directory, run with S14's finished build. **The owner: "Yes, 2 Silicon runs".** Run and kept: `internal/pending/s18/planning/spikes/`.
- **1701. When does the Fable read of S13's whole diff run** (owed by 1202)? (a) After S15's Audit C (recommended: both draw on one limit); (b) now, beside the planning; (c) after December 28. **The owner: "Now, beside the planning".** Done the same day: no finding (`internal/pending/s18/planning/s13-fable-read.md`); for S18 it found what 1210 (b) costs (1719).
- **1702. How far does 842's refusal reach?** (unsound today; a spike: one header contract reads `r == 3` in `a.c` and `r == 4` in `b.c`, both verified) (a) Also what the contract reaches (recommended); (b) the contract's own text only; (c) (a) and `-D` macros. **The owner: "Also what it reaches".**
- **1703. May S18 change the `expect:` line of `tests/memory/negative/own_via_limit_unset_link_written_unfold.c`** from `error permission @ L34` to `verified`, only if the repaired build gives exactly that (the file leaves `negative/`)? **The owner: "Yes, exactly this flip".** Every other changed `expect:` line stays a stop.
- **1704. When does S18 run?** (a) After the pin move's Commit 1 and S15's session 2 (recommended); (b) after S15's session 2, beside the pin move; (c) as soon as S14 and S15's Commit 2 are in `main`. **The owner: (a).**
- **1717. Which headers does the macro rule hold for?** (unsound: the first cold read's pair, a header's only contract inside `#ifndef QUIET`, went around the planner's narrowing) (a) Every user header, always (recommended; it also refuses an X-macro list and a per-file configured header); (b) only headers a contract depends on (a trigger that misses is a wrong verification). **The owner: "Every user header, always".**
- **1718. An ownership atom or a predicate in a header's contract over a structure that the `.c` file defines** (unsound today: each file can define it differently). (a) Refuse it (recommended; the definition goes into a header, a private one is enough; a pointer that is only compared, copied or passed on stays accepted); (b) keep accepting it, state it. **The owner: "Refuse it".**
- **1721. A `#define` above the includes that a system header tests** (unsound: with `#define _GNU_SOURCE`, a header's `#ifndef PATH_MAX` / `#define PATH_MAX 1024` reads 4096 in one file and 1024 in the other). (a) Refuse it (recommended): a `#define` above the includes is accepted only if no file the run reads, system headers included, names or expands it; the macro goes on the command line or into a header; (b) keep it trusted, as 672 (ii). **The owner: "Refuse it".** For a file that includes one of the program's headers this replaces his 672 (ii).

Settled by the planner, for the owner's review (each fails closed or has no soundness content):
- **1711** Part H (842) before Part U (1210): the unsound one first.
- **1712** Part U guards chains only, not the root variable's own `unfold` (an unset variable starts at `null`; the freed and the unassigned forms verify today: spikes), nor a kept walk's head and step, nor the `unfold` before a hand-over. 3 existing programs change instead of about 17.
- **1713** No new record number and no new tag: amendments of 0076 item 8 and 0073 item 18; `unsupported_annotation`; the report stands in the primary file.
- **1714** `-D` macros, an include that differs per file, C against C++ and the options stay trusted and on the page (M8). The front end records no guarded second include (a spike), so the include form cannot be read from the IL.
- **1715** Fable (1401): the advisor reads the rule text before Commit R; Audit H before Commit 1; every other round Opus.
- **1716** The planning's commit is on `s18`, cut from `s14`.
- **1719** In rule U: a condition that is total in Viper only; the range of an `if` ends with its condition. **What (b) of 1210 costs** (found by the Fable read; the spike `p4_written_fold.c` verifies today): a later use of the link's node that opens nothing itself, a written `CERASTES_FOLD` or `&n->next->value` behind a read under a flag, relied on the unconditional opening and is `permission` afterwards where the flag is false. No test or page has one; pinned and on the page.
- **1720** Rule H is written as **what is accepted** above a `.c` file's last include of a user header (includes, conditionals, a `#define` that no file of the run names or expands), after its lists of refused uses leaked at two cold reads (eight ways around). **It refuses more than the owner's answers named:** any code of the `.c` file above such an include, and a data include in mid-file. Fails closed; no verified test has own text there (a count over the 117 test files with such an include; table T-H1 of the session confirms). The narrower rule: M8. The owner approved the plan with it. The third cold read found four more pairs at the rule's edges, all entered; no fourth read was made.

Asked at the same planning, on the owner's request to have them written out, and open: **1705** (M4.5e1f: build it after S15, or M8) and **1706 to 1710** (M4.8: loops that lose values or owners; aliased parameters; three refused forms; an internal error after the right error; question 529). In full: `internal/handoff.md` §8.

## The planning of MA (2026-12-26): questions 1800 to 1802, answered by the owner in the planning's dialog, and 1803, approved with the plan

The owner asked on 2026-12-26 whether x86-64 assembly can follow the C support, with OpenSSL as the example, and
then for a plan that runs it beside M5 and M6 (`.claude/plans/ma-assembly-lane.md`; `internal/notes/ma.md`). The
three questions as asked, each with the options, the planner's recommendation and his answer. The sizes in them are
the planner's guesses in execution sessions.

**1800. How wide is the first acceptance of layer 4 (standalone assembly: OpenSSL's generated `.s` files, verified
against the contract of the C declaration)?** No soundness content: until a routine is verified, its C declaration
stays trusted, exactly as a bodiless function is today.
- (a) Bignum first: OpenSSL's integer Montgomery multiplication `bn_mul_mont` (`x86_64-mont.pl`): general
  registers, flags, stack, memory, the System V ABI; about 15 to 25 sessions; SIMD crypto (AES-NI, GHASH, SHA) is the
  next row of the same lane, sized afterwards. **Recommended.**
- (b) Bignum and one SIMD family (AES-NI or SHA-256) in the first acceptance: adds vector registers, bit-vector
  reasoning and a functional specification; about 25 to 45 sessions before the layer closes.
- (c) Decide after the spike: the milestone fixes layers 1 to 3 and a one-session spike; nothing of layer 4 is
  planned until then.

**The owner: (a), "Bignum first".** Rows A4 and A7.

**1801. Which of these become rows of the milestone after the four layers?** What is not chosen is an M8 entry and
stays refused with a diagnostic (fail closed).
- SIMD intrinsics (vector types, `_mm_*` contracts per consumer; about 6 to 10 sessions). **Recommended.**
- Constant-time (branches, addresses and variable-time instructions independent of secrets, in C and in assembly;
  about 6 to 10 sessions). **Recommended.**
- AArch64 assembly (about 10 to 15 sessions after layer 4).
- Intel syntax and Win64 (about 3 to 5 sessions).

**The owner: "SIMD intrinsics" and "Constant-time".** Rows A5 and A6; AArch64, and Intel syntax with Win64, are in
`internal/notes/m8.md`, "From the planning of MA".

**1802. When may the lane start?** It must start on the tree that has M5b's pin move; beyond that nothing in it
needs the rest of M4, M5 or M6.
- (a) Plan now, build after M4.8: planning sessions of its first rows any time after the pin move (they change no
  code); execution from M4.8's close, beside S10 and then M5. S10 evaluates M4's tree without the lane's code; the
  lane gets a security evaluation of its own at its end. **Recommended.**
- (b) Build right after the pin move, beside S15, S18 and M4.8 too.
- (c) Strictly after M4 closes, planning included.

**The owner: (a), "Plan now, build after M4.8".** Row A8 is the lane's own evaluation.

**1803. May a session of the lane close with its full check owed to the critical path's next one?** Soundness:
none while the comparisons below hold, because the lane's commits then change no existing program; what is risked
is a red stage found a session late. `CLAUDE.md` and `plan.md`'s invariant 8 say that `check.sh` is green before a
session ends, without exception. The owner joined the checks of sessions that closed together on 2026-12-24 (1303,
840) and for the CI side session (1705: "one joint full check where the timing allows"), each time for that case.
For the lane the plan made it a standing rule, and the message that asked for the plan's approval said so: "One rule
your approval covers: a lane session closes with its full check owed to the critical path's next one on the joined
tree, provided it shows that the Viper of every existing test is unchanged byte for byte."

**The owner approved the plan.**

**Narrowed by the planner after the cold read, fail closed, for the owner's review** (`internal/notes/ma.md`,
section 2, rules 2 and 3; `counsel`'s findings 3 to 5, `internal/pending/ma/planning/counsel-report-1.md`):
- the comparison is of two things, not one: the Viper of every existing test byte for byte, and the rejection
  corpus (`scripts/rejections.py`) unchanged but for the flips the session's plan lists. The lane lifts refusals,
  and a refused program has no Viper to compare;
- the session itself runs `check.sh` in the pull-request tier against its base, green;
- it closes on its branch; its commits reach `main` only inside a joined tree whose full check is green or accepted
  by the owner;
- at most one closed session of the lane waits; before a second closes, the lane runs the full check itself on
  its tree joined with `main`.
A wider rule (lane commits in `main` before the joined check) was not asked and is not built.

## The planning of MA A1 (2026-12-26): questions 1804 to 1808, answered by the owner in the planning's two dialogs; 1809 to 1820 settled by the planner, for his review

The plan: `.claude/plans/ma-a1-builtins-and-intrinsics.md` (approved by the owner on 2026-12-26). The evidence:
`internal/pending/ma/a1/planning/` (`spikes.md`, seven surveys, two cold reads). Sizes are execution sessions, the
planner's estimates after the spikes.

**1804. May the planning run its spikes in plan mode, with scratch files only in the session's scratchpad?** No
soundness content. Two sessions were live on the workstation (load about 27). (a) Run now, one verifier run at a time,
with S15 session 2's frozen base binary, read-only (recommended); (b) run now, up to four at a time; (c) no spikes: each
becomes Step 0 of the execution with a decision table, and the design for header intrinsics and the session count stay
open until then. **The owner: (a).**

**1805. When does A1 execute?** No soundness content either way: a lane session shows the Viper of every existing test
and the rejection corpus unchanged, and its commits wait on its branch for a joined full check (1803). His answer 1802
(a) of the same morning said "Plan now, build after M4.8"; his message for this planning said that he would clear
context and execute once the plan was written. (a) After M4.8's close, as 1802 says: the plan's Step 0 reads the tree of
that day; (b) now, beside the pin move and S15's session 2, as a third session, from the pin move's Commit 1; (c) when
the pin move has closed. **The owner: (a), "After M4.8's close (1802 stands)".**

**1806. Which compiler builtins does A1 build?** Whatever is not built stays refused as today
(`call_without_contract`): fail closed. Found: on x86-64 with gcc or clang OpenSSL's C uses only
`__builtin_{add,sub,mul}_overflow`, `__builtin_expect`, `__builtin_ffs`, `__builtin_ctz` and `__builtin_ctzll`; `clz` and
`bswap` only on its Elbrus path; `popcount`, `parity` and the rotates nowhere. The row he had approved that morning
names `bswap`, `clz` and `popcount` too, so leaving them out was a narrowing to ask about. (a) OpenSSL's set and `clz`,
`popcount`, `parity`, `bswap`: 3 sessions (recommended: the bit builtins ordinary C most often uses); (b) OpenSSL's set
only, with its type forms: 2 sessions (the consumer rule); (c) the wider set and the rotates and `__builtin_addc*`: 4 to
5 sessions, and the rotates are clang-only, so their contracts could not run against the CPU under g++. **The owner: (a).**

**1807. What does A1 do about header intrinsics on general registers** (`_addcarry_u64`, `_subborrow_u64`, `_mulx_u64`,
`_lzcnt_u64`, `_tzcnt_u64`, `_pdep_u64`, `_pext_u64`, `__rdtsc`, `_rdrand64_step`)? Fail closed either way: a call
without a contract is refused. Found: OpenSSL's C uses none of them with gcc or clang; a user can already give one a
contract by declaring it again in the program's own file (verified for `_addcarry_u64` in C and C++; that contract is
the user's, trusted like any declared-only function); contracts of cerastes's own need recognition by name in the
headers, x86-only tests and an x86-only CPU run, and for most a `-m` flag in `cerastes verify`, because compilers reject
the call without it. (a) Not in A1: the family moves to A5, whose scope sentence is widened, and A1's page shows the
user-written contract as an example (recommended); (b) the four carry intrinsics now, which need no flag: about 1
session more; (c) all of them now: 2 to 3 sessions more, including a design for target-feature flags in the driver (a
user-visible option that changes which program is verified) and a CPU-feature check before each run. **The owner: (c),
"All of them now".** A1 is therefore 5 sessions, likely 6, where `plan.md` had said 2 (3) before any scope was set.

**1808. May two existing `expect:` lines flip?** (Invariant 1.) Accepting `__builtin_expect` turns two rejection tests
into programs that verify: `tests/scalar/negative/reject_builtin_expect.c` (`if (__builtin_expect(x, 0))`, today
`rejected cerastes-call_without_contract @ L11`) and `tests/scalar/negative/reject_assert_shape_callee.c`
(`(__builtin_expect(!(x >= 0), 0) ? abort() : (void)0);`, today `rejected cerastes-call_without_contract @ L14`; `abort`
has vlibc's contract, so nothing else refuses it). The three macOS-only shape tests keep their line (`__assert_rtn`
still has no contract); `reject_builtin_trap.c` and `reject_builtin_unreachable.c` are not touched. (a) Yes: both become
`verified` and move out of `negative/`, each only with exactly that outcome, and any other change the execution's first
step finds is one question before code (recommended); (b) decide after that survey. **The owner: (a).**

**Settled by the planner, for the owner's review.** Each fails closed, or is sound and weaker, or has no soundness
content. In full in the plan's Context and in its §2 (the text of record 0079).

- **1809. A contract, not a definition.** A table function is a *view*: a function without a body whose contract the
  encoder builds, as the heap's typed view is. Measured: from a contract that characterizes the result a caller verifies
  in 7 to 16 s; from a chain definition of `ctz` the same caller does not finish in 150 s. `__builtin_expect(e, c)` alone
  is `e`. *What is trusted* is therefore each contract; 1810 is the net.
- **1810. Three nets, in `check.sh`.** The views A1 can build are a finite grid; each is proved satisfiable for all
  arguments by a witness body in the VIR self-test (a contract that could not be met would let every caller assume
  `false`); each clause is one tree rendered as the view and as C text, and the C text runs against the CPU under g++ 16
  in generated wrappers, with a golden list that the audits read; hand-written twins and converses show that the view
  says no more than its C text. Two cold reads shaped this: the first text tested only a hand-written C statement, never
  the view's own clauses.
- **1811. The verdict line does not count views** (a builtin is part of the tool's reading of C, as `<<` is; A2's
  blocks are counted because their contract is the user's). It names the `-m` flags when one is given.
- **1812. Stay refused as today:** a builtin call that the front end folded (`__builtin_ctz(8u)`); a builtin in a
  contract, a `pure` function, a predicate, a lemma or ghost code; `__builtin_trap` and `__builtin_unreachable`. Under
  `--strict-init` the result pointer of a view follows that profile's rule for `must_init`, so
  `__builtin_add_overflow(sum, x, &sum)` needs the default profile.
- **1813. `popcount`, `parity`, `_pdep`, `_pext` are stated inexactly** (sound, weaker): the range, zero, all ones and
  `r <= x` for the first two; `r <= m` (for `_pext` also `r <= x`) for the others. Measured: the exact 64-term bit sum
  costs every caller over 20 s and does not decide `popcount(1 << k) == 1` in 150 s; an exact clause per constant mask
  would be a view that the suite cannot prove satisfiable in advance. An exact statement needs a specification function
  a user can name: `internal/notes/m8.md`, "From the planning of MA A1". **To change it:** say so before session 2; the
  cost is that vocabulary, about one session more.
- **1814. Type siblings are built, aliases are not.** Built at a table line each: `ctzl`, `ctzll`, `clzl`, `clzll`,
  `ffsl`, `ffsll`, `popcountl`, `popcountll`, `parityl`, `parityll`, `bswap16`, `bswap32`, the eighteen typed
  `__builtin_{s,u}{add,sub,mul}{,l,ll}_overflow`, `_addcarry_u32`, `_subborrow_u32`, `_lzcnt_u32`, `_tzcnt_u32`,
  `_pdep_u32`, `_pext_u32`, `_rdrand16_step`, `_rdrand32_step`. Not built (refused as today, on request): `_mulx_u32`
  (gcc on x86-64 has none, so nothing could run it); the `<x86intrin.h>` names of built builtins (`__bswapq`,
  `_popcnt64`, `__bsfq` ...); the rotates. `ma.md`'s first list for A1 had named "the byte swaps, counts and rotates of
  `<x86intrin.h>`"; the dialog of 1807 listed nine names, and the plan builds those.
- **1815. The feature flags** are a closed list, `-mbmi`, `-mbmi2`, `-mlzcnt`, `-mrdrnd`, each meaning "verify the
  program as built with it" (it defines the one macro that clang 21 and gcc 16 define for it). An intrinsic is accepted
  only with the flags that clang **or** gcc demands (the stricter reading: `_lzcnt_u64` needs `-mlzcnt` because gcc
  asks for it, though clang's header does not); otherwise `rejected cerastes-target_feature`. A `target` attribute on a
  user's function stays `unsupported_attribute` (A5). Stated, not closed: a program built with a flag it was not
  verified with reads `#ifdef __BMI2__` otherwise (question 672's residual, narrowed).
- **1816. OpenSSL's unsigned `safe_math.h` helpers** end in `return a + b;` after the overflow was found. That wraps,
  and cerastes reports `overflow` (record 0022) whatever A1 builds. A1 verifies them with `return r;` (the wrapped value
  the builtin stored) and pins the form as written; the signed helpers verify as written. The home of the form as
  written is the opt-in for modular arithmetic (M8).
- **1817. `<stdbit.h>` is not A1's:** question 1030 (a) gave it to a vlibc session (verified bodies under `vlibc_`
  names; `ma.md` had said that no number was taken). `<stdckdint.h>` needs nothing: clang's `ckd_add` is a macro over
  the builtin.
- **1818. A program's own contract on a redeclared intrinsic means what it means today.** Where it is accepted (in C,
  for a name that does not begin with `__`; in C++ not for the four multiversion ones) the table steps back and the
  contract is the program's, trusted as before: no accepted program changes, and a user can state more than the table
  does. Any other redeclaration of a table function by the program refuses the call. (The dialog of 1807 said that a
  user "can already" do this; the first draft would have refused it for table names, and the cold read caught that.)
- **1819. Fable and the full checks.** Fable by 1401: the advisor's read of record 0079 and Audit V in session 1, Audits
  T, I and J in sessions 2, 3 and 4, one a session; everything else Opus. By lane rule 3 sessions 2, 4 and the last end
  with a full check, proposed first as a joint one.
- **1820. The planning's commit is on `main`** (documents only; A1's base at its execution is `main` after M4.8's
  close). Record number **0079** and the questions 1804 to 1849 are A1's (1821 to 1849 its sessions').

## The planning of MA A2 (2026-12-26): questions 1850 to 1852, answered by the owner in the planning's dialog; 1853 to 1863 settled by the planner, for his review

The plan: `.claude/plans/ma-a2-opaque-inline-asm.md` (approved by the owner on 2026-12-26). The evidence:
`internal/pending/ma/a2/planning/` (`spikes.md`, two cold reads). Sizes are execution sessions, the planner's estimates.

**1850. May the planning run its spikes in plan mode?** No soundness content. Two sessions were live on the workstation
(load about 50). The row's own spike is where the contract attaches to an asm statement; the front end's source said
that an attribute written before `asm` lands on the asm entry and that cerastes's attribute table can name that target
with one changed line, which only a build shows. (a) Front-end displays and verifier runs on stand-in files with S15's
frozen build, one run at a time, files only in the scratchpad, and one build of the front end from a copy of the sources
in the scratchpad (recommended); (b) probes and stand-ins only: the syntax stays a decision table for Step 0; (c) no
spikes. **The owner: (a).**

**1851. Should the contract on an asm statement also be checked while the program runs, under
`-DCERASTES_RUN_CONTRACTS`?** Fail closed either way: a net, it changes nothing that verifies. An A2 block is trusted
whole, so nothing checks its contract; A3 later verifies templates. (a) Not in A2: the two macros expand to nothing under
the opt-in and the page says so; a run-time check planned with A3 (recommended; A2 stays 2 sessions, likely 3); (b) yes,
in A2: `requires` before the statement and `ensures` after it, C++ only as S17, a clause with `cerastes_old` not checked;
A2's tests of real instructions run against the CPU in `check.sh`; about one session more (3, likely 4). **The owner:
(b), "Yes, in A2".** The two cold reads then sized the first parts again (the clone of a clause and its route past
`encode_contract`, every refusal, the harness and the audit of the reading do not fit one session with the record): the
approved plan is **4 sessions, likely 5**, where `plan.md` had said 2 (3).

**1852. Where do GNU statement expressions in code go?** Fail closed: cerastes refuses every `({ ... })` in code today.
OpenSSL writes its byte swaps and rotates as an asm statement inside one (`BSWAP8`, `BSWAP4` in
`include/crypto/modes.h`; `ROTR`, `PULL64` in `crypto/sha/sha512.c`), so those macros stay refused whatever A2 and A3
build; `value_barrier` and all of `crypto/bn/asm/x86_64-gcc.c` use none. (a) A3's planning sizes it and asks: A2 builds
none (recommended); (b) in A2: a C feature in the shared expression encoder, about 1 to 2 sessions more, not measured;
(c) M8. **The owner: (a).** The note is in `internal/notes/ma.md`, A3's section.

**Settled by the planner, for the owner's review.** Each fails closed, or has no soundness content. In full in the
plan's Context and in its §2 (the text of record 0080).

- **1853. The syntax.** `[[cerastes::requires(e)]]` and `[[cerastes::ensures(e)]]` before the statement: their
  registration gains the asm target (`"r"` to `"r|a"` in `src/backend/register_attributes.cpp`; no fork commit; shown by
  the scratch build in C23 and C++20). The macros are new, `CERASTES_ASM_REQUIRES` and `CERASTES_ASM_ENSURES`: under the
  run-time opt-in `CERASTES_REQUIRES` is C++26's `pre`, which cannot stand before a statement. Under cerastes
  `CERASTES_REQUIRES` before `asm` reads the same; only the new macros build under the opt-in, and the pages show only
  them.
- **1854. The reading is a call, not a new statement.** VIR has no havoc and no assume, and the emitted Viper has no
  `inhale` (invariant 4). An asm statement under a contract is a call of a function without a body whose contract is the
  one written. The values a clause reads before the block are read as code and saved; an output that is a plain variable
  is first assigned any value of its type, and the call then states the contract over the new values, by value: measured
  at 6 s, and it keeps clear of an older internal check that the other route (every output by address) meets with
  `owns_range` (`internal/notes/m4.8.md`, "From the planning of MA A2"). Memory goes by address under atoms, and the
  encoder owns each output's place itself.
- **1855. No `expect:` line changes.** `tests/scalar/negative/reject_asm.c` keeps its tag and line; its message gains the
  two macro names.
- **1856. The memory rule holds both ways.** The row's half, read per pointer: a `memory` clobber needs an atom written
  in the contract, and each pointer-typed input names one pointer variable and needs an atom on memory reached through
  it. Added by the planner, fail closed: an atom written in the contract needs the `memory` clobber (GCC: the clobber says
  that the block reads or writes memory beyond its operands; its absence where a pointer is dereferenced is the commonest
  fault RUSTInA found). Correct programs that lack the clobber are refused with `asm_memory`; so is a pointer input that
  is only compared, a loaded pointer and a null constant. **To change it:** say so before A2's session 3; the other
  choice trusts the contract's footprint alone.
- **1857. Operands, and what the planning found it cannot build.** Built: integer types of at most 64 bits, pointers as
  inputs, the constraints of general registers, memory and immediates, matching operands, `&`, `%`, alternatives; without
  a use in OpenSSL's C, at a test each: `rdtsc` and `cpuid` (the row names them) and `pause` (a block without operands;
  basic asm under a contract). **Not built, each refused with a diagnostic and a home** (the plan's §9): pointer-typed
  outputs (`rep movsb`'s `+D` and `+S`: record 0037 item 12 refuses the clause `d == cerastes_old(d) + n` between two
  arguments of a function without a body, and the other route, a pointer cell, ends in the internal check of `m4.8.md`;
  A3's planning); two element outputs through one pointer (`cpuid` into `regs[0]` to `regs[3]`: record 0060 item 3 gives
  a parameter one element atom of each kind; variables work; M8); a fence or a compiler barrier, which has a `memory`
  clobber and no operand to state a footprint with (the row's own rule; A3's planning). Also refused: `bool`,
  enumeration and flag outputs (`"=@ccc"`), x87, MMX, SSE and mask constraints, 128-bit and aggregate operands, a `const`
  output (the front end only warns), a side effect or a call in an operand, `asm goto`; in a clause: predicates, string
  atoms, `pure` functions, quantifiers, `static` locals. **To change one:** each needs an older limit lifted in code that
  is not the lane's; say which you want sized.
- **1858. The success line** gains "; trusts the contracts of N asm statements" inside its parentheses when N is 1 or
  more; a program without asm prints the line of today (the harness's pattern and the driver's self-test hold).
- **1859. Linux on x86-64 only.** The front end's operand layout (`RECORD_RAW_ASM_OPERAND_DESCRIPTIONS`) and its x86
  constraints (`GNU_X86_ASM_EXTENSIONS_ALLOWED`) depend on the host; on macOS every asm statement stays refused as today.
  An opaque block on AArch64 would need only the constraint reading: `internal/notes/m8.md`.
- **1860. `"cc"`.** The front end drops the clobber with its warning #1205 ("cc" clobber ignored) and nothing of it
  reaches the IL. cerastes leaves the warning: on x86 every asm statement clobbers the flags. A program such as
  `x86_64-gcc.c` prints one warning a statement. **To change it:** one line in the driver's command silences it.
- **1861. Run time (the forms of 1851).** Prefix forms that keep the asm statement as their substatement, so an `if`
  without braces means the same with and without the opt-in (measured under g++ 16 at both levels and both optimization
  levels); `requires` at levels 1 and 2, `ensures` at level 2, each a `contract_assert` at the macro's line; a clause that
  uses `cerastes_old` is not checked, as for a function's `ensures`; in C nothing runs.
- **1862. Fable and the full checks.** Fable by 1401, one call a session: the advisor's read of record 0080 in session 1,
  Audit V (the reading) in session 2, Audit M (memory) in session 3, Audit Z (the row's whole diff against the record) in
  session 4; everything else Opus. By lane rule 3 sessions 2 and 4 end with a full check, proposed first as a joint one.
- **1863. The planning's commit is on `main`** (documents only). Record number **0080** and the questions 1850 to 1899
  are A2's (1864 to 1899 its sessions').

## The planning of M4.5e3 (2026-12-26): questions 1950 to 1953, answered by the owner in the planning's dialog, and the flips, approved with the plan; 1954 to 1970 settled by the planner, for his review

The plan: `.claude/plans/m4-5e3-quantifiers-over-structure-members.md` (on the branch `m4.5e3`). The facts: `internal/pending/m4.5e3/planning/` (`spikes.md`, five surveys, `cold-read.md`). The owner's opening words: "Make a plan for M4.5e3", which brings the row back from M8 (the re-plan of 2026-12-04, decision 2, had moved it there).

- **1950. Spike S50 at planning** (nothing in it can make a wrong program verify). S50 was never run; it checks on hand-built Viper what the rule text rests on: two members of one element under one quantifier with one ghost per member, a loop invariant over a member, a member array as the argument, a global array in a contract. Options: all four parts now (recommended); only the two-member part; none, Step 0 by a table. **The owner: "All four parts now".** They ran (38 Silicon runs with the twins and the vacuity probes; `spikes.md`).
- **1951. Two additions** (fails closed: both forms are rejected today). Record 0064 item 14 as written was sized at 3 sessions, likely 4 (the old note said 2, likely 3). A user of exactly its forms meets two M8 neighbours at once: a count read from memory (`cerastes_forall(nonneg, s->items, s->top)`, question 248), and `cerastes_old` of a member in a loop invariant (`p[k].y == cerastes_old(p[k].y)`), without which a loop that writes `.x` cannot say that it leaves `.y` alone. Options: both (recommended; about one session more); only the count; only `cerastes_old`; neither. **The owner: "Both".** He answered on "4 sessions, likely 5"; the cold read then sized the row at five, likely six (the first commit cut in two: the key with every gate shut, then the first form).
- **1952. The larger neighbours, asked again** (fails closed). Declined on 2026-12-01 (question 412): a member array of structures as the argument (`s->entries[i].key`; it stands on array shapes that are mostly M8, question 348) and a `pure` function whose body reads an array of structures. Not offered: matrices under a quantifier, a global or member named inside the quantifier's function, a heap array of structures in a loop invariant, `const` global arrays. Options: none, all stay M8 (recommended); the member array of structures (one session more, likely two); `pure` bodies (the same); both. **The owner: "None: all stay M8".**
- **1953. The start** (no soundness content). S15's session 2 has changed `contract_read` and `wf_method`, the two functions this row reworks first, and the pin move brings a new pin and a rule for every constant the encoder reads. Options: session 1 after both are in `main` (recommended); now, beside them, with a second bootstrap, baseline and proof at the merge. **The owner: "After they are in main".**
- **The `expect:` changes** (invariant 1), approved by the owner with the plan, each only as its §2 lists: F-1 (`forall_reject_member_array_code.c`, the row of L52), F-2 (`global_array_reject_expressions.c`, L52 and L57), F-3 (`forall_reject_member_array_code.c` L23 and L35 and the file; `struct_array_reject_annotations.c` L62 and L75), F-4 (`forall_reject_argument_reads_memory.c` and `forall_reject_argument_cell_by_name.c` retired, their programs kept as new tests). Read from S15's recorded rejection outputs, not run on this row's base: Step 0's table T-F runs them, and any other row is one question to the owner.
- **1954. Members of one element are one class.** A slot class is (argument, the argument's offset, `c`), today's class; its reads carry leaf paths; one binder per slot class, and a clause carries one trigger set per choice of one leaf per binder (S50 (a): with one set that holds both leaves a fact is not instantiated where one leaf's term stands). Record 0061 item 6's limits for two classes (questions 253, 255, 261) then stand between two slots, so `!p[i].used || p[i].v >= 0` and `p[i].x + p[i].y <= 10` are accepted. The old plan had one class per leaf ("two classes with two binders' rows"), which would have refused both.
- **1955. One ghost per (root, root path, leaf path, state)**, the root a formal or a global, read from the argument's root node; the keep fact (d) is written over one named interval per kind of root, and a range atom gives none for a member root (the cold read's finding 3: at a count of 0 nothing is held). The old text's "(root, member path, state)" did not tell `p->a[i]` (the path before the index) from `p[i].x` (after it), and `lower.cpp` reads the root through `Expr::index`, which is the member number for a member (trap 2 is worse than it was recorded).
- **1956. Fact (c) only between two formals of one pointer type with empty root paths;** none for member roots and globals (fails closed: a false alarm where two parameters alias one structure and a contract reads the member array through both; M8).
- **1957. Framing on the element slot by the bases** (S48 (j)'s and S50's form: the block equality and the interval over the binder, no `parent_of`), with the site's element type and leaf decided statically; a site of another type frames nothing (fails closed).
- **1958. A member read that the binder does not index** (`p[r].x`, `p->x`) is built where the site accepts the same read outside a quantifier and record 0061 accepts `a[r]` (wider than item 14's text, which is silent; without it `v[j].key <= v[r].key` cannot be written).
- **1959. Leaves are `bool`, integers, enumerations and pointers;** a pointer leaf is refused in a `check` and under `cerastes_old` in a loop invariant, as a pointer element is today; an array member of the indexed element (`p[i].a[j]`) stays refused (M8, with 1952's forms). In a `check`, a guard that reads one member does not narrow the rows of the member behind it (`!p[i].used || p[i].v >= 0` asks `.v` initialized for every `i`: the lowering drops heap-reading guards from a row's reach; a false alarm, pinned, M8).
- **1960. F2's roots are those whose single read the site's mode frames today** (Step 0's T-A lists them); the argument is passed collapsed, as named arrays are (record 0065's offset rules misread the decay as an argument at an offset). Refused, M8: `r->a` of the result, a by-value parameter's `s.a` in a contract, `v[1].a`, `p->a + 1`, `p->q->a`.
- **1961. `const` global arrays stay refused** (record 0075 item 11; S15's row works there); the encoder gets an explicit refusal at the same tag and line, since lifting the global-in-a-contract gate would leave only the checker behind it.
- **1962. F3 and A1 are not for a `pure` function's own contract or body** (record 0041 item 12; `loaded_read` and `value_reads_memory` skip quantifiers on the assumption that their arguments are formals).
- **1963. The marked rule goes by the argument's root for the new forms** (a member step, a member array of a marked parameter); the offset form `p + 1` keeps today's outcome, `permission` at the clause where a bare `p` is rejected (probed on the built tool: fail closed both ways; changing its category would be a flip nobody asked for; M8).
- **1964. A1 takes plain reads only, of arguments whose parameter is not a pointer:** no application and no `cerastes_old` as a trailing argument, and a pointer argument still reads no memory (a loaded pointer `p->q`: M8). **It is refused where the quantifier's function uses that parameter in an index or under `cerastes_old`** (the cold read's finding 1: the lowering's places, the tie of fact (b) and `old`'s whole-chain rule all rest on "an index reads no memory"; without the refusal a post-state ghost could be tied at a pre-state value), and an application's argument for a parameter that the callee's quantified clause names still reads no memory (record 0062 item 7 unchanged). In a `check` the value is bound to a local before the quantifier's rows.
- **1965. A2 only where `cerastes_old(a[k])` is accepted today** (the same roots, the index the bound variable itself); the other shapes keep their refusal.
- **1966. The stale texts of question 416** (and the others that name "Part F", "M4.5e1e2 (continuation)" or "M4.5e3" for a form that stays refused) are re-pointed to M8 in the row's last commit; the ones a part lifts go with that part.
- **1967. Record 0082;** the branch `m4.5e3` cut from `main` at `c29229d6fd`, the planning's commit on it and not on `main` (three orchestrators live, two more sessions in the main checkout); question numbers 1950 to 1999; `selftest_cases109.inc`.
- **1968. The lint's hardening lands first, with the key and before any new text** (Commit 1, on today's text; the hardened lint runs over the whole baseline corpus before the cut): one trigger parser for every rule (four rules re-parse the trigger today and pass what they cannot read), every read under a binder tied to its trigger term, `computed_loc_problem` over every argument, ghost names parsed positively, fact (d) per leaf with its interval; that a `__wf` row's ghost is the one of the clause's read is checked only if Step 0 finds the two texts alignable, and is listed under "what the lint cannot check" otherwise.
- **1969. No false-alarm pin flips.** `array_struct_loop_keep_false_alarm.c` and `range_struct_loop_keep_false_alarm.c` get a positive beside them that states the invariant; `struct_array_loop_malloc_fill_false_alarm.c` does not (a heap structure's array part frames no loop annotation: M8).
- **1970. A clause that would need more than 8 trigger sets is refused** (M8): the product of the leaves per binder.

## M4.5e3 session 1 (2026-12-27): questions 1971 to 1978; 1971 and 1978 answered by the owner; the rest settled with counsel, for his review

- **1971. A count read from a `const` structure of static storage** (open, for the owner; fails closed: a correct program is refused; nothing before session 5's code waits for it). `tests/memory/negative/const_stat_struct_reject_quantifier.c` line 22 pins that `cerastes_forall(above, P.x)` over a `static const struct point P` is refused (`unsupported_annotation`). Part A1 (question 1951: a count read from memory) as approved would accept it, and the test is not among the approved flips F-1 to F-4. (a) A1 leaves out reads of named read-only objects: the pin stays, M8 (recommended, and what record 0082 item 8 says until he answers); (b) a fifth flip: the program verifies (`P.x` is 3 wherever it is read), the test becomes a positive.
  **Answered, 2026-12-27: (a)**, as 1980 below: it stays refused, record 0082 items 1 and 8 stand.
- **1972. The form of a member array as the argument** (no soundness content). Table T-A sends it to counsel where the collapsed form needs more places than the six that the planning counted; it needs about ten. (a) Keep the collapsed form: each further place is a root test that a bound local needs too, and a contract cannot bind a local; (b) the bound local. **Settled: (a)** (counsel), each widened test naming the admitted roots, never "a member of array type".
- **1973. When two pointer parameters share a fact** (item 5 (c); question 1956 said "of one pointer type"). Today's rule for scalars asks for the same cell field only, so `long *` and `long long *` share it; a type test there would change the Viper of existing programs and is not needed (one location, one field). **Settled:** today's test where no member is involved; for members also one structure type and equal leaf paths; and never where the argument is a member array (`p = &v[0]`, `q = &v[1]`: one block, but `p->a` and `q->a` are two arrays: **sharing the fact there would be unsound**, which the orchestrator's first short wording had missed and counsel found).
- **1974. `gs.a`, a member array of a global structure, as the argument** (fails closed). The plan left it to table T-A: its single read is framed in contracts, loops and `check`s, so it is built as a quantifier's argument in the three, not for a `const` structure and not in a `pure` function's contract. As the argument of a `pure` application the front end folds it to a constant: built if a small exact reader of that constant does, else pinned (M8). **Settled** so (counsel).
- **1975. A quantifier whose condition is literally `false`** (the lint only: the second net under the lowering, no program known; older than the row). `(D && false) ==> E` proves nothing and lints clean; by table T-L that blocks Commit 1. (a) A rule: admitted only in a loop invariant whose two framing rows for the same read assert `false`, as the lowering writes them where nothing frames a read; (b) list it as unseen. **Settled: (a)** (counsel, who found that both rows are needed, not one).
- **1976. Two more rules of the lint** (no soundness content for a user; counsel, 1972's call): a read that no binder indexes is admitted by its receiver, from the corpora and from the lowering's own list of shapes; and the elements of one pointer have one cell field in one method (a swapped field lints clean today). **Settled:** both in Commit 1.
  **For his review, and a deviation:** the approved plan names two things that the lint cannot check (a tie's scalar ghost; a row of the contract's method against its clause). The record names more, found by the battery on today's lint: a binder-free read's root, and a guard that is false or a consequent that is true in another spelling than the literal. No verdict rests on the lint; the advisor accepts the list on the condition that each limit has a must-fail test or a mutation class that turns red on that fault, shown before Commit 1.
- **1977. The rules and the list of what the lint cannot see grew again, before Commit 1** (the lint only; no verdict rests on it, no program is known to verify wrongly; for his review, and a deviation). Record 0082 item 11 was reworded after its filing, by counsel's and Audit L's findings. *Rules:* one pointer has one cell field in a method, for the pointers that a quantifier triggers on (six older tests of the lint read one variable at several types; every planted fault is still refused); the row that covers a literal `false` stands directly before the loop (with an assignment between, a wrong program's text verified and linted clean); no literal `false` as the consequent of a `requires` or `ensures`, nor in the condition of a read's own membership. *The list of limits* names the kinds of fault that the audit planted and the lint admits: of a read (two reads of one array at neighbouring positions swapped, an `old` dropped, a flag read for a value, a read left out, the constants), and of a row (not there, narrowed, vacuous in another spelling). **Settled** (counsel and the auditor, by the advisor's terms of 1976): each has a test that turns red on that fault.
- **1978. The joint full check of `c8a2f7b72d` is not green, for the time limits of two tests that neither row touched, one of which passed when run alone** (answered by the owner, below; no soundness content): `internal/handoff.md` §8. Recommended: accept it, and session 2 repairs the test first. Default without an answer: `main` stays where it is.
  **Answered, 2026-12-27, at about 14:14Z, (a)** (told to M4.5e1f's session, which passed it on: "I accept the branch check. Let the other agents know as well"); that session brought `main` to `fceea164a0` on his word. The repair: `fceea164a0` (`atoms.cpp` split in two; the strcpy test with `n == 4`) and `e7e3b9715d` (the strcpy test without `n`, and the right numbers: the counts of z3 seeds in the first commit's message are wrong, killed runs had been counted as finished).

## M4.5e3 session 2 (2026-12-27): question 1979, settled without the owner, for his review; 1980, answered by him

- **1979. Two kinds of framing that the approved record 0082 item 4 lists are not built for contracts** (fails closed: less framing, a false alarm at most; no program known that meets it; settled by the plan's own rule "build only what a consumer needs", after Audit T's one should-fix). A member read under a quantifier, `p[i].x`, is framed by the function's ownership atoms. Item 4 also lists an atom over a larger object that contains the element's structure (`owns(*o)` with `struct o { int k; struct P t; }`) and an atom over a structure with an array of such structures (`owns(*s)`, `s->v`). Both were written, and both only help where the contract says that `p` points into that object (`p == &o->t`, `p == s->v`). No contract can: a member's address, an array's decay and the address of an element of anything but a pointer parameter are refused in contracts (41 programs of the re-read tried; `p == &g` of a whole global structure is accepted, and that site is built). So no verdict could rest on the code (a contract with `owns(*o)` beside such a quantifier did write the extra condition, to no effect) and no test could pin it, which invariant 2 asks for. (a) **Removed (chosen):** item 4 says so, and the part that first lets a contract state such an address builds them with their tests. (b) Kept with tests that skip the checker: tests of a case that no program can state. (c) Kept and named as untested: against invariant 2.
- **1980. May session 3 retire what session 2 pinned of the two forms that session 3 builds?** (open, for the owner; no soundness content; no default, invariant 1): the two `expect:` lines of `forall_struct_reject_code.c`, the self-test cases `fqm_rej_check` and `fqm_rej_loop_invariant`, two assertions of the lint's `test_a_loop_a_check_and_a_pure_function_hold_no_leaf_yet`: `internal/handoff.md` §8. Recommended: yes, these and no others.
  **Answered, 2026-12-27: (a)**, an "a" typed under the question in `internal/handoff.md` §8 (found uncommitted in the worktree when session 3 started; under 1528, 1529 and 1971 too); session 3 told him in its first message that it reads them so.

## M4.5e3 session 3 (2026-12-27): question 1981 on; settled without the owner, for his review

- **1981. Which memory frames a member read in a loop invariant: narrower than the approved record 0082 item 4** (fails closed: less framing, a false `permission` at most; no wrong program can verify by it). Item 4 says that "a cell place, an array place, a range place" of the loop frames `p[i].x`. Built are those a program of the row reaches and a test shows: a range over the structure (a parameter's, or a global array's `owns(g)`), a local or `main`'s global array of structures, and a cell atom of the contract whose object is the element (`q == p && owns(*q)`, `p == &g`, `p == s->h`). Left out: an `owns_block` (it cannot stand beside the range), the element as a member of a larger object (`p = &o.t`), an array of structures inside a structure, a structure local, one heap object, a global structure that `main` holds without an atom, atoms written in the invariant itself. They matter only when a function assigns or compares a pointer parameter so that it points into them. (a) **As built (settled with counsel): no form that the row builds needs them, and it fails closed; home M8.** (b) Build them with a test each: about half a day. 1979 is no full precedent: there no contract can state such an alias, here code can (`p = &o.t`).
- **1982. A local array of structures with about eight members gets no answer, with a quantifier or without** (fails closed: exit status 3, never "verified"; older than this row; found while the new form was measured; settled with counsel, for his review). Through the tool on a loaded machine: `struct W v[2]` with 8 `int` members and its 16 writes, no quantifier: no answer in 300 s, the same with the binaries of the base; with a correct `check` over it none in 900 s; with 4 members 10 s, 13 s, and 27 to 43 s for a `check` that fails. Hand-built Viper points the same way for loops over a range (a failing invariant: 2 members 4 to 18 s, 4 members 34 to 54 s, 8 members no verdict in 280 s). (a) **Built as planned; the limit is on the page and in `internal/notes/m4.8.md` with the programs (settled).** (b) Look for the cause before this commit: it is in the text of every program with such an array, so a repair changes existing Viper and wants a comparison and a check of its own. (c) Refuse structures of many members: programs over a range that verify today would be refused.
- **1983. The rows of a `check`'s quantifier speak of the elements the fact reads, no longer of all** (a deviation from the plan, for scalar arrays too; settled with counsel; no wrong program: each row still covers every element that is read, record 0082 item 4). `!(0 <= i && i < n) || !p[i].used || p[i].value >= 0` gave a false `out-of-bounds` in a `check`, and so did the same spelling over an `int` array before this session. (a) **Repaired for both (settled): no program of the corpus changes.** (b) Members only: the spelling stays a false alarm for scalar arrays.

## M4.5e3 session 4 (2026-12-28): questions 1984 to 1986, answered by the owner

- **1984. May the self-test case `fqm_lower_global_array_argument` change its expectation?** (no soundness content; no default, invariant 1; it blocked Commit 5). The case, session 2's backstop, builds a `requires` with `cerastes_forall` over a global array of structures and expects the checker to refuse it and the lowering to end in an internal error behind the checker. Part F3, approved with the plan, accepts that form; the case is not on the plan's list of flips. (a) It keeps its name and its program and becomes a must-fail case: the function holds no atom for the array, so `permission` at the quantifier. (b) It is re-pointed to an argument that stays refused, and the `permission` gets a case of its own. (c) Hold Commit 5. Recommended: (a). **The owner, 2026-12-28: (a).**
- **1985. May four entries of the lint's own tests change from "refused" to "accepted"?** (no soundness content: no verdict rests on the lint; asked because 1980 had asked for the same kind; it held back the lint's part of Commit 5). `scripts/test_lint_viper.py` lists `loc(GB_g__0(), q0)`, `loc(member(loc(GB_g__0(), q0), 0), 0)` (Part F3), `loc(member(v_p, 0), q0)` and the ghost's name `hvq_f__1__p_a__0_r0_pre` (Part F2) among the texts that the parser must not read; record 0082 item 11 admits each with its part. (a) The four entries become accepted ones, near misses join the refused lists, no other assertion changes; (b) they stay, and neither part can be committed. Recommended: (a). **The owner, 2026-12-28: (a).**
- **1986. The name of 1985 in one more list** (no soundness content; it held back the lint's part of Commit 6). `hvq_f__1__p_a__0_r0_pre` stands also in the refused list of `test_a_ghost_key_is_the_formal_the_leaf_path_and_the_state`; the two tests check two readers of the same names. (a) It leaves that list too, and `_r0_m0`, `_r01`, `_r` join it; (b) it stays, and Commit 6 cannot be committed. Recommended: (a). **The owner, 2026-12-28: (a).**

## M4.5e3 session 5 (2026-12-28): questions 1987, answered by the owner, and 1988, settled for his review

- **1987. A count behind a pointer that is itself read from memory, as the argument of `cerastes_forall`** (`cerastes_forall(nonneg, a, s->hdr->len)`, `*s->np`; scope, both answers fail closed). Record 0082 item 8, read literally, accepts it ("reads the site's mode accepts outside a quantifier"); no consumer of the plan names one, and the array behind a loaded pointer (`v->data`) stays refused in this row in any case. (a) Refuse it with a diagnostic, a pin, home M8, together with that array; (b) accept it: the lint needs a new word on the method's head line and about 60 lines, two or three tests, about an hour. Recommended: (a). **The owner, 2026-12-28: "A".**
- **1988. A count whose element index itself reads memory** (`cerastes_forall(nonneg, b, a[a[0]])`, `s->items[s->top]`; found by Audit C: accepted in a `check` and, over a named array, in a loop invariant, where record 0082's sentence of the same afternoon said that a read's address "holds no load"; a contract refuses such an index as ever). No wrong program verified through it (the audit's probes, four must-fail rows). (a) Keep it, since item 8 accepts "reads the site accepts outside a quantifier" and this is one, correct the sentence, add a pair of tests; (b) refuse it by name in both gates. **Settled by the orchestrator, (a):** the approved rule's own words; nothing is read through a pointer that was loaded (1987). Tests: `forall_argument_reads_index.c`, `negative/forall_argument_reads_index_wrong.c`.

## The CI side session (2026-12-25): questions 1700 to 1716; 1700 to 1705 the owner's with the plan, 1707, 1708, 1712, 1714 and 1716 the owner's in the session, the rest settled narrower for his review

- **1700. The seven tests that reach the driver's 300 s on GitHub's runners** (fails closed; no soundness content). (a) a time scale for hosted runners; (b) move them to `tests/long/` by record 0057 item 5; (c) both. **The owner, with the plan: (a).** Built as record 0016 item 18 (`time_scale = 4` in every macOS and Linux profile, `CERASTES_TIME_SCALE`). Alone on the loaded workstation the seven take 31 to 121 s, `tests/run_contracts/atoms.cpp` 236 s (`internal/pending/ci/s1/slow-tests-alone.txt`).
- **1701. The macOS jobs that no runner takes** (no soundness content as asked; Audit H1 found some in the first form, see 1711). (a) a second workflow re-runs the failed jobs of such a run; (b) by hand; (c) a paid plan or a runner of the owner's. **The owner, with the plan: (a).** Built as record 0016 item 19, narrowed by 1709 and 1711.
- **1702. The nightly's load** (no soundness content; it lowers how often four toolchains are checked). (a) the four non-reference Linux profiles rotate, one a night, with 12 parts; (b) all five nightly with 12 parts; (c) weekly. **The owner, with the plan: (a).**
- **1703. `tests/scalar/pp_value_wraps_ok.c` is refused on macOS** (fails closed; the fix accepts a form that was refused). (a) widen rule (f) of record 0011 item 4 in this session; (b) split the test by platform; (c) leave it. **The owner, with the plan: (a).** Built in the narrower form of 1706.
- **1704. `tests/memory/negative/register_asm_label.c` fails on macOS** (`ebx` is no arm64 register). **The owner, with the plan:** the test is `platform: linux`, a macOS half with `x19` is added with pre-registered `expect:` lines; no existing `expect:` line changes.
- **1705. Base, landing, evidence.** **The owner, with the plan:** the branch `ci` is cut from `s14`; one joint full check where the timing allows; after his push of the branch, one dispatched full check of the two references on GitHub.
- **1706. The accepted shape of 1703 is narrower than the plan's** (fails closed against the plan; settled with `counsel`, whose read of the first text found it would accept lists that (d) flags, a signed suffix pasted onto a number from 2^63). The constant macro is not "a `system_constant_maker`" but a *known constant macro*: every definition function-like with one named parameter, its list exactly `p ## S` or `(p ## S)` with S an integer suffix, and `nS` a constant that (d) passes (record 0011 item 4 (f)).
- **1707. A chain stays refused on macOS** (fails closed; accepting has soundness content): in Apple's published Libc `PTRDIFF_MAX` is `INTMAX_MAX`. (a) accept an object-like system macro whose list is the name of an accepted constant; (b) a stated over-refusal, M8. **The owner, in the session: "1707) a".** Built.
- **1708. Rule (d) did not count a system header's constants** (**unsound; older than the session, commit `2e0ad03014`; found by `counsel`'s read; confirmed by a probe**, `internal/pending/ci/s1/probe-1708.md`: a system header's `#define BIG 9223372036854775808`, bare, in parentheses, or with a signed suffix pasted on, and a program's `#if -1 < BIG`: cerastes verified the true branch, gcc 15 and 16 and clang 21 build the false one). (a) close it now, fail closed, with Part F; (b) list it. **The owner, in the session: "1708) a".** Built: such a constant is left uncounted only as the `n` of a use `M(n)` of a known constant macro that every expansion reads as that use (1710).
- **1709. The re-run workflow leaves alone every run that ended `cancelled` and every run of a pull request** (narrower than 1701 (a); found by the workflow agent; settled by the orchestrator): it could otherwise undo a cancel, or cancel a newer run of the same pull request. After 1711 the event list is `push`, `schedule`, `workflow_dispatch`.
- **1710. The first form of 1708's fix could be taken apart** (**unsound before the commit, never committed**; found by the tests agent, then a second shape by the code agent; settled by the orchestrator, narrower, inside the owner's (a)): a left paste in a system list (`LEFT(UL_C(n))` with `#define LEFT(a) Q_ ## a`), and a parenthesis supplied by another macro. The exemption now asks that M is no parameter of the list's macro and no operand of `##`, that every parenthesis open around the use groups, and that every list the condition reaches has balanced parentheses. A use that a macro only passes on (`W(UL_C(n))`) is refused too (fail closed).
- **1711. The re-run workflow re-runs only a run whose every non-green job is a job that no runner took** (narrower than 1701 (a); Audit H1's blocking B1; settled by the orchestrator). The first form re-ran the real failures of such a run too, up to a third attempt: a test that fails now and then, a must-fail test that sometimes verifies among them, could have ended green. Price: a run with a real failure beside such jobs stays red and its macOS results stay missing until someone re-runs it by hand.
- **1712. The pull-request tier's parts** (no soundness content). Since the check runs in parts, the one job that reached the six hours was a Linux part of the pull-request tier on a large merge push (`3452b1b6`, 6.1 h). (a) Linux from 4 to 6; (b) both platforms; (c) unchanged, as the plan said. **The owner, in the session: "A".**
- **1713. The accepted forms of rule (f) held "whatever a system macro does inside"** (**unsound, older than the session; found by Audit F** before Part F's commit, `internal/pending/ci/s1/audit-f-report.md`): a paste inside a system list in parentheses, or behind `NAME(number)`, can form a number (`TEN8(922337203685477580)` with `#define TEN8(p) p ## 8`), the name of a macro that holds the number or a `defined`, or the name of a list that opens a call around a constant's use (which took 1708's exemption apart a third time); the chain of 1707 as first built made three such shapes accepted that the old binary refused. Nine shapes: cerastes verified the true branch, gcc 16 and clang 21 build the false one; a scan of 6,822 installed header files found no real header of such a shape. **Settled by the orchestrator, narrower, inside the owner's answers to 1703, 1707 and 1708: a condition reaches a paste only as a checked `n ## S`** (record 0011 item 4 (f)). Newly refused, fail closed: a use that another macro passes on, and a constant macro that only wraps another (`#define UINT64_C(c) __UINT64_C(c)`, GCC's freestanding `<stdint.h>`).
- **1714. Rule (d) does not read a system header's own `#if` lines** (**unsound, older than the session; Audit F's F4**): a system header's `#if -1 < 9223372036854775808` chooses one `#define` for the front end and the other for gcc and clang, and cerastes verified the program's `#if SYS` against the wrong one (a fixture header; a grep of the installed headers found no such line). (a) close it in this session: read system headers' `#if` and `#elif` lines for the constants of (c) and (d); (b) state it, home M8. **The owner, in the session: "A".**
- **1715. A system header's macro whose name holds a character outside ASCII is invisible to rules (c) to (h)** (**unsound, older than the session; found by the tests agent after Audit F**): rule (i) refused such a macro in verified files only, and the lookups miss a system one as they miss a program's: a system header's `#define T_é(v) v ## 8` or `#define T_ó 9223372036854775808` reached a program's `#if` unseen (cerastes verified the true branch, gcc 16 and clang 21 build the false one; also with the name written `\u00e8`). No header of glibc, GCC or clang defines such a macro. **Settled by the orchestrator, narrower and fail closed, in the line of the owner's answers to 1708 and 1714:** rule (i) holds for system files too; the program is refused at the `#include`. **Stated, not closed, with 1714:** a constant that a paste forms on a system header's OWN `#if` line still goes unseen, and rule (f) cannot be asked of such lines, because glibc's own headers form names by paste there (`#define __GLIBC_USE(F) __GLIBC_USE_ ## F`); system headers are trusted for it, and the lasting answer is M8's comparison of what the front end evaluated.
- **1716. A paste on a system header's OWN `#if` line is not checked** (**unsound in principle, older than the session; the stated limit of 1714; Audit F2**): rule (f) cannot be asked whole of such lines, because glibc forms names by paste on 185 of them (`#define __GLIBC_USE(F) __GLIBC_USE_ ## F`). The audit's fuzzer of system lines found 103 accepted cases where a compiler takes the other branch, all through such a paste; no installed header has one. (a) Build a narrower rule now: on a system header's own line only a checked `n ## S` and a paste `T ## p` of a written identifier onto the left of a parameter, every macro whose name starts with `T` then counting as reached and no number exempt; everything else refused. Risk: Apple's headers are not known here, and a header that pastes otherwise in a condition would refuse every program on macOS, seen only in CI. (b) Leave it stated. **The owner, in the session: "1716) b but log that we should look at this later".** Stated in record 0011 item 4 ((c)/(d), "What this does not close"). **To look at again** (`internal/notes/m8.md`, "From the CI side session"; the handoff): after the first macOS CI run with this session's changes has shown what Apple's headers write on their `#if` lines, decide between the narrower rule (a) and M8's comparison of what the front end evaluated; Audit F2's fuzzers (`internal/pending/ci/s1/audit-f2-report.md`; `fuzz_sys.py` in the session's audit directory, kept under `internal/pending/ci/s1/tools/`) measure either.

## M5b's pin move, session 1 (2026-12-26)

- **1600.** The owner, in his first message: "You may push vlibc when you need to automatically": the push of vlibc's `main` before the cerastes commit that pins it needs no question.
- **1601. What finds the live pragmas of a verified file** (both options refuse the wrong programs; what differs is what is refused beside them). The plan's carrier, the front end's preprocessed output, loses three live forms that gcc honours (`%:pragma`, a comment over lines in the directive, a pragma inside a macro's arguments: table T-P; 4 for 63). (A) the plan's fallback, a scan of the text alone, which refuses pragmas in skipped groups too (`#ifdef _MSC_VER`);
  (B) the same scan, with a line exempt that the front end's own listing marks as skipped in both readings of the program. **The owner: "B".** `counsel` had it first (seven conditions, `internal/pending/m5b/p1/counsel-report-1.md`). Record 0017, the amendment of 2026-12-26.
- **1602. `#pragma mark` off the list of accepted pragmas** (it was on the list of 1037's plan): the front end does not know it (#161), so nothing changes for a user; named to the owner with 1601, no word against it.
- **1603. The type-transforming builtins** (1042; for Commit 3; fail closed). 1042's reason, "never accepted at the old pin", was wrong: a typedef, a global, a later parameter of `__remove_pointer(int*)` verified there. (a) Refuse the 16 names as identifiers of verified C++ files, which newly refuses programs that nobody has shown; (b) accept them with a pair of tests each.
- **1604. The second `expect:` line of two files** (fail closed: both programs stay refused at the same line). `tests/annotations/negative/forall_function_template_decltype.cpp` L10 and the page example `forall_decltype_parameter.cpp` L9: 1039 approved the first line's change and said that the other lines stay; the front end's error ends the run before cerastes's own checks, so `cerastes-unsupported_annotation_expression` goes too. (a) Remove it in both; (b) keep it: both tests stay red.
- **1605. Two C++ forms that the merged front end newly reads right** (no wrong verification known; Audit C ran about 30 wrong programs): `T{{4, 5}}.a[i]` and `sizeof(T{{4, 5}}.a)`. (a) Keep them, with must-verify and must-fail tests and the page's sentence; (b) refuse them by new code.
  **The owner to 1603, 1604 and 1605, put in one message with (a) recommended in each: "A".** Read as (a) for all three.
- **1606. `#pragma GCC system_header` and the closed list** (settled without the owner, for his review; no soundness content: the list's gate stands behind its own refusal). The plan's list (1037) does not name it as accepted, its G item 2 names it as judged elsewhere; as first built the list refused it in the primary file (a warning before) and in a library directory's header, where record 0046 item 3 says that the run verifies and a self-test holds that. It is on the list now. Not taken: a change of 0046 and of its test. A test of this session that had pre-registered the refusal in the primary file (in no commit) went with it.
- **1607. UNSOUND, older than the session (Audit B; reproduced at the old pin): in C++ g++ evaluates the run-time bound of an array type where the front end and clang do not.** `int x = (int)sizeof(((int (*)[n++])0)[0][0]); return n;` under `n == 1`, `r == 1` verified; g++ 16 returns 2. The same in `static_cast<__typeof__(...)>` and through the type builtins of 1042 formed by a paste or `-D`. (a) Refuse a C++ function that holds an array type with a run-time bound anywhere;
  (b) only the forms with the builtins, the rest stated.
- **1608. UNSOUND, rare, older too (found while 1607 was built): a lambda that the front end runs at compile time and g++ at run time.** In an array bound under `sizeof`, a lambda that asks `std::is_constant_evaluated()` and loops past g++'s limit of 262,144: the front end folds the bound, nothing is left in the IL's code, g++ runs it and it changes a variable of the program. (a) A lambda is refused wherever it stands in a C++ function (contracts keep their rules), with (b) as the
  fallback if the IL does not show one; (b) the names `is_constant_evaluated` and `if consteval` refused; (c) stated as a gap.
  **The owner to 1607 and 1608: "A for both, but we should add lambdas back in at some point. For the if consteval paths we should think about allowing it to compile to the resulting code and use that rather than reason about it. Again, that can be done later."** The two later points: `plan.md`, M7; `internal/notes/m6-m7.md`, last section.
- **1609. UNSOUND, older too: 1608's (a) did not close its class** (Audit I; the orchestrator had told the owner that it would). `sizeof(((int (*)[({ int q = 3; if (!__builtin_is_constant_evaluated()) n++; for (int i = 0; i < 10; ++i) {} q; })])0)[0][0])` verified at both pins; g++ 16 returns 2, clang 1; the same with a `constexpr` function of the library past g++'s loop limit and with `__builtin_constant_p` at `-O2`. (a) A closed list of what the bound of an array type may be made of in C++ (record 0020, the amendment, item 3);
  (b) refuse calls, statement expressions and side effects in a folded bound; (c) commit without it and state the gap. **The owner: "A"** (a few minutes after the 15 had passed and (a) had begun).
- **1610. UNSOUND, rare, older too: the closed list of 1609 misses a bound that the front end drops from the IL whole** (edg-backend-J; `internal/pending/m5b/p1/probes/x9_find.cpp`: verified, g++ 16 returns 2). What every wrong program of 1608 to 1610 needs: the program asks in which mode it is evaluated. Without that, a bound that g++ runs in the program takes the path that the front end's evaluation took, which changed nothing. (a) No text of a verified file asks for the mode (`is_constant_evaluated`, `consteval`, `__builtin_constant_p` and their kin), read after macro
  expansion from the annotated reading; the closed list stays as a second net; (b) state the gap and wait for a change of the EDG fork. **The owner: "a, but we should add a task somewhere to fix this bug, upstream it, and then allow this again".** The task: `plan.md`, "Any time"; `internal/notes/side-sessions.md`, last section. The orchestrator offered to take the closed list out again; not taken up, so it stays.
- **1611. UNSOUND, rare, older: 1610's reasoning had a gap** (edg-backend-J, asked to attack it): a program without a query of the mode still differs, through the order in which arguments are evaluated (`std::max(++i * 10, ++i)` in a statement expression in a dropped bound: `internal/pending/m5b/p1/probes/order_max.cpp`, verified, g++ 16 returns 2). Settled fail closed, for the owner's review: a statement expression is refused in C++ also where only the text shows it (cerastes supports none), beside 1610's names; that no third way exists is not proved, and record 0020 says so;
  the owner's task (1610) closes it. Not taken: another round of rules in cerastes.
- **1612. Does Commit 4 (vlibc's five functions and its pin) join the one full check of this day?** Its audit is Fable's by the plan, and the session had used its two Fable calls (1401). (a) Yes, with a third Fable call; (b) yes, audited by Opus, a Fable read owed; (c) no: the row's session 2, with a full check of its own. **The owner: "a".**
- **1613. May three more existing tests use another function than `abs`?** (no soundness content; blocks Commit 4 only.) `tests/memory/compiler_knows_near.cpp`, its twin `negative/compiler_knows_near_wrong.cpp` and `negative/compiler_knows_abs.c` (question 839, written on the day of 1029's answer) define `abs`, which vlibc's contract covers from Commit 4 on. (a) Their function becomes `ffs`, `ffs` and `imaxabs`, every `expect:` line as it is; (b) no change, and Commit 4 stays out. **The owner: "yes, change the function names in those three tests"** ((a)).
- **1614. UNSOUND, older too, and in standard C++: the front end drops what was written behind a folded constant, in more places than array bounds** (Audit K; edg-backend-K). `int a[std::string_view("c").compare("a") + (int)std::string_view("abc").find('c')] = {}; a[3] = 1;` and a `case` label of the same kind verified; the front end computes `compare` as 2, g++, clang and libc++ as 1 (the language promises a positive value only). The IL tells such a constant: a written literal keeps its position, a written expression stays behind the value, a dropped one has neither. The same without a drop: the elements of a file-scope array were read by value, though the expression stood behind them (`constexpr int a[1] = {(int)std::string_view("c").compare("a")};`, `return a[0];`).
  Settled fail closed (the owner was told at once): a constant with neither is refused wherever the encoder reads one. It takes the place of 1610's and 1611's "stated as open" for every constant that the IL holds and that shows a sign of it; the rest is question 1616.
- **1615. UNSOUND, older, and met by ordinary code: the size of a library class is another library's** (Audit N). cerastes reads libc++, an ordinary Linux build links libstdc++: `sizeof(std::string)` 24 and 32, `char a[32] = {}; a[sizeof(std::string)] = 7; return a[24];` verified with 7, both binaries return 0 (`internal/pending/m5b/p1/probes/k01.cpp`). (a) `sizeof` and `alignof` of a class of the C++ library are refused; types that are no class, and C's structures, stay; (b) accepted, and the page says that the program is built with libc++.
  **The owner: "A, but we need to fix this".** The fix (cerastes reads the library that the build links) is a task of its own: `plan.md`, "Any time"; `internal/notes/side-sessions.md`, last section.
- **1616. UNSOUND, contrived, older: what is left of 1614** (Audit N, re-read R6). A constant whose written expression the front end dropped *and* whose own evaluation made no call looks in the IL like a written literal: `constexpr int x = (int)sizeof(char[DIFF]) + 0 * (int)sizeof(std::string_view("").find('a'));` (`internal/pending/m5b/p1/probes/c09.cpp`: verified with 2, the compilers give 1; the old pin too). It takes a value on which the front end and the compilers differ (`compare`'s size, `noexcept` of a library function), an operand that is not evaluated and holds a call with a default argument, and no use of the value's own call.
  (a) State it as open, with the EDG fork session (1610) as its home and as the next session; (b) identify a literal by its source text: built and taken out again (`internal/pending/m5b/p1/text-test.diff`): R6 found gaps in it (a macro expanded twice, a header included twice) and ordinary programs that it refused (`#include <condition_variable>`, a `{}` written over two lines). **The owner, told of (a): "Ok make it the next session then. Can we handle it concurrently with our active sessions?"** Its planning and its fork half can (a worktree of the fork, no file of a live session); its cerastes half waits for the joint check.
- **1617. UNSOUND, older, no ordinary program known: types of the C++ library that are no class and have another size in libstdc++** (re-read R7). `std::filesystem::perm_options` 1 and 4 bytes, `std::messages_base::catalog` 8 and 4, `std::regex_traits<char>::char_class_type` 2 and 4 (5 of 78 compared differ; two are `rep`s of `std::chrono`). `char a[2] = {}; a[sizeof(std::filesystem::perm_options)] = 7; return a[1];` verified with 7 (`internal/pending/m5b/p1/probes/k33.cpp`), and without any `sizeof`: `std::messages_base::catalog c = 3000000000;` keeps its value here and not in the build (`catalog_type.cpp`; the old pin too). **More of the kind (2026-12-28):** another type of one size picks another overload: `std::make_signed_t<std::streamoff>` (4 here, 3 in the binaries; `internal/pending/m5b-keep-written/b2/auditor-T2/lf/l02f.cpp`); and functions: question 2041. A cast to a library's enumeration under `decltype` is the same: `g(decltype(+std::regex_constants::syntax_option_type(0))(3))` (1 here, 2 in the binaries; re-read Z2, `internal/pending/m5b-keep-written/b2/orch/auditZ2/d_plus0.cpp`).
  (a) Stated as a known gap in record 0020 item 6 and on the page, home the session "the C++ library that the build links" (1615), which removes the cause; (b) refuse `sizeof` of every enumeration and member type of the library: does not close it, and refuses `sizeof(std::string::size_type)`. A third choice offered: (c) refuse the three types by name wherever they appear.
  **The owner: "A since we have the fix ordered already"** (2026-12-26).

## The planning of the C++ library row (2026-12-26): questions 2100 to 2124; 2100 to 2106 and 2120 to 2123 the owner's, 2108 to 2119 and 2124 settled by the planner for his review; 2107 void

- **2100. May the planning run spikes, and where?** (the front end over libstdc++ 15 and 16; the value probe; scratch drivers with libstdc++'s directories compiled in and the C++ tests on them.) (a) All three on this workstation, 2 verifier runs at a time; (b) the drivers and tests on the old computer; (c) only the first two; (d) none. **The owner: "All three here, 2 runs".**
- **2101. How is cerastes told which C++ library?** Measured: the front end reads libstdc++ 15 and 16 as they are; 79 of 598 compile-time values differ between libc++ and libstdc++, none between libstdc++ 15 and 16 nor between clang and g++ over one libstdc++; 15 and 16 differ in 4 `__cpp_lib_` macros and in 457 public C macros their headers bring along. (a) An option with versions (`--stdlib=libstdc++|libstdc++-15|libc++`, default by platform, the table made at bootstrap); (b) the option, newest libstdc++ only; (c) the compiler's own answer (`--compiler=g++-15`, asked at each run); (d) (a) and (c). **The owner: "Versions and the compiler"** ((d)).
- **2102. What does the success line say?** (a) "; built with libstdc++ 16" when the translation unit read a file of the library, else today's line; (b) for every C++ file; (c) a note line of its own. **The owner: (a).**
- **2103. The choice and the build do not match (UNSOUND if silent).** cerastes sees one translation unit, not the build. (a) Stated in the success line, refused where cerastes sees it (a library or version not installed); (b) (a) and a line a program may carry, which cerastes and an ordinary compiler refuse under another library; (c) (b), required in every C++ file that reads a library header. **The owner: "And a check in the build"** ((b), opt-in).
- **2104. Do the tests run on both libraries?** (a) Everything on libstdc++, the C++ tests that include a C++ library header again on libc++ (about 125 runs), tests of one library's own things tied to it, goldens per library; (b) the whole C++ side twice (12,558 more runs, +52%); (c) one library per platform. **The owner: (a).**
- **2105. When does the refusal of 1615 end?** (a) In this row (then planned as session 2; session 3 in the plan as approved), with the 598-value probe as a permanent check and one Fable audit; (b) only in a file that carries the build's check; (c) it stays until M5 needs it. **The owner: (a).** 1617 closes with it.
- **2106. The `expect:` lines and goldens that change** (the plan's §1): one file's lines go with the refusal (`reject_library_class_sizeof_wrong.cpp`, replaced by tests per library); nine files are tied to libc++ with every line as it is; ten goldens renamed per library and ten added. (a) Approved as listed, anything else at Step 0 is one question then; (b) the size test comes back first; (c) no ties, the tests are split. **The owner: (a).**
- **2120. One more test, found after 2106** (fail closed either way): `tests/vlibc/negative/reject_guard_defined_before_stdlib.c` (`rejected cerastes-call_without_contract @ L16`, modes c23 and c++20; it defines vlibc's include guard before `<stdlib.h>`). Asked under the planner's first design (the shim after the library's directories), where the guard cut glibc's header off in C++. (a) The test becomes C only; (b) vlibc's shim forwards before its guard and the test is split; (c) left for Step 0. **The owner: (a).** The design changed twice after it (2121, 2123); under the design as approved the answer applies again: with the shim forwarding before its guard, the C++ run reads glibc's `exit` and the program's own `void exit(int);` gets the front end's warning `omitted_exception_specification @ L10`, so the C++ run goes.
- **2121. UNSOUND as first planned, found by the cold read and confirmed by a probe: the shim after the C++ library's directories.** A program that includes `<vlibc/stdlib.h>` then passes the library's own `stdlib.h` wrapper by, so `abs(long)` is not declared for cerastes and is for g++ and clang (`probes/b2_vlibc.cpp`); with the contract on `abs` (the pin move's Commit 4) a wrong program would verify. (a) A forwarding `<cstdlib>` in vlibc's shim directory, the search order as today; (b) nothing for `<cstdlib>` (under libstdc++ `call_without_contract`, the six tests tied to libc++); (c) the shim forwards before its guard and stands after the library. **The owner: (a).** Refined by 2123.
- **2123. UNSOUND as tried, found by the second cold read and confirmed by a probe: the plain forwarder of 2121.** After `<cstdlib>` alone it makes cerastes read libstdc++'s `stdlib.h` wrapper (`using std::abs;` at global scope), which a build that wrote only `<cstdlib>` never reads: `sizeof(abs(1L))` 8 for 4 (`probes/b3_cstdlib_global.cpp`). Measured with a fingerprint of the global names and header guards after 13 ways of including the header, read by g++ 16, clang 21 and cerastes (`s3/fp/`): (1) today's vlibc: equal in all 13 under both libraries, no contract through `<cstdlib>` alone under libstdc++; (2) the plain forwarder: 4 of 13 differ under libstdc++; (3) the forwarder with libstdc++'s own pass-through macro (`_GLIBCXX_INCLUDE_NEXT_C_HEADERS`) around its include of the shim, and the shim's two headers doing their `#include_next` before their guard: equal in all 13 under both, the six tests have their contracts. (a) (3), the guard test C only (2120), the fingerprint a permanent check in `check.sh`, session 1's Fable audit on this part; (b) (1): nothing for `<cstdlib>` in this row, (3) a later vlibc session; (c) (3) with the guard test split. **The owner: (a).**
- **2122. UNSOUND in principle, older, wider once the size refusal ends: a build that sets the library's ABI switches on its command line.** `-D_GLIBCXX_DEBUG`: `sizeof(std::vector<int>)` 56 for 24, `std::map<int,int>` 72 for 48; `-D_GLIBCXX_USE_CXX11_ABI=0`: `sizeof(std::string)` 8 for 32 (g++ 16). cerastes takes no `-D` of a reserved name, so it cannot verify such a program as built. (a) Stated in record 0083 and on the page, and the opt-in check line also refuses such a build; (b) (a), and sizes stay refused in a file without the check line (it would amend 2105); (c) stated only. **The owner: (a).**

**Settled by the planner, for the owner's review** (each fails closed or has no soundness content; the plan's Context has the reasons):
- **2107.** Void (the shim's place in the search list instead of a forwarder: unsound, see 2121).
- **2124.** libstdc++ 14 (CI's `ubuntu-24.04` profiles) is not installed on the workstations and is unmeasured; Step 0 measures it in a container, and a header that the front end does not read there is a question.
- **2108.** Plain `libstdc++` is the GCC installation that clang selects (the newest); `libstdc++-<N>` any that bootstrap found; one libc++.
- **2109.** `--stdlib=` and `--compiler=` are refused for a C program and when given twice.
- **2110.** `--compiler=`: only the library's directories are taken; an answer whose other directories are not cerastes's own is refused; a version with `--compiler=` is refused.
- **2111.** The build's check is two macros, `CERASTES_BUILT_WITH_LIBSTDCXX(<major>)` and `CERASTES_BUILT_WITH_LIBCXX(<major>)` (the owner was shown `CERASTES_BUILT_WITH(libstdcxx, 16)`: a macro that pastes the library's name is refused by the macro rules, tried).
- **2112.** The library's identity macros stay refused in a verified file (group C), with a true text; the compiler's part of group F stays M8's.
- **2113.** Goldens per library: `<test>.libc++.golden`, `<test>.libstdc++.golden`.
- **2114.** The second run is a second pass of the harness (`run_tests.py --stdlib=libc++`) over the tests whose own text has an `#include <name>` without `.h`; not a new mode.
- **2115.** Four sessions (likely five): sessions 1 to 3 are what M5 waits for; session 4 runs beside M5.
- **2116.** No EDG change and no fork commit; in vlibc exactly 2123's change with vlibc's own rules and tests for it: a need for more is a stop.
- **2117.** Fable: the advisor's read of record 0083; Audit P (the forwarder, session 1); Audit S (session 3); Audit C (session 4).
- **2118.** No tutorial chapter (an option and a statement, not a verification concept).
- **2119.** `vlibcpp`'s rule "build with `-stdlib=libc++` because cerastes reads libc++" is the owner's to change after session 2.

## The C++ library row, session 1 (2026-12-27 and 28): questions from 2125

- **2125. May session 1 start from a `main` that holds only half B's Commits 1 and 2?** (nothing unsound either way.) Half B of "keep what was written" landed in two parts; the plan's start condition was all of it. (a) Yes, and session 3 (the end of the size refusal) still waits for all of half B; the header, value and name checks are repeated when the EDG pin moves again; (b) no, wait. Recommended: (a). **The owner: "2125: a"** (2026-12-27).
- **2126. `offsetof`, and in C23 `unreachable`, behind a bare `<stdlib.h>` or `<string.h>`** (**unsound**, in `main`, older than the row: since vlibc `35e9b6f` of 2026-11-04; found by Step 0, confirmed by runs). vlibc's shim included the whole `<stddef.h>`, so the two macros existed for cerastes and for no compiler: `#ifdef offsetof` verified the arm that no build takes (C and C++; the binaries of gcc 16, gcc 15 and clang 21 return 2 where 1 was proved, and read behind an array). (a) vlibc's two headers take only `size_t` and `NULL` from `<stddef.h>` (`__need_size_t`, `__need_NULL`, glibc's own way), in this row's part P; the plan's 2116 allowed no more change in vlibc than the forwarder; (b) a later vlibc session, the hole stated until then. Recommended: (a). **No answer within 15 minutes: (a), for his review** (2026-12-28, asked 04:52Z).
- **2127. A program that tests a name of `<cerastes.h>` or a guard of vlibc's without including that header** (**unsound**, in `main`, older; found and confirmed with 2126). The shim includes `<cerastes.h>` for its contracts, so behind a bare `<stdlib.h>` `#ifdef CERASTES_H` (or `CERASTES_ENSURES`, `cerastes_old`, `VLIBC_STDLIB_H`) takes the arm that the build does not. The names cannot go. (a) Such a test is refused in the program's files unless the program has included the header itself before it, built in session 2 of this row, which edits `config_macros.cpp` anyway; stated until then; (b) the same in session 1; (c) stated only. Recommended: (a). **No answer within 15 minutes: (a), for his review** (2026-12-28, asked 04:52Z). *Widened by the advisor (fails closed):* not only a test in `#if` or `#ifdef` but every read of such a name is refused, since `__VA_OPT__`, a name made a string and a program's own function `CERASTES_CHECK` read it without a conditional (record 0083 item 10).

- **2128. The tests that the switch to libstdc++ touches and that are not on the list of 2106** (no soundness content). Step 0 compared 13,030 C++-mode runs of verify tests and 487 front-end tests on `f292611d16`: under libstdc++ 43 verify tests and the ten goldens differ. 13 of them, all added to `main` after the planning, need the tie `// verify-options: --stdlib=libc++`, because they compute with a number or a name of libc++: `null_computed_{value,static,global}_wrong`, `const_arr_ptr_null_library_{leaf,local,static}`, `const_arr_ptr_null_callback` (all `sizeof(std::string) - 24`), `reject_system_index_{bound,walk,folded,member}_wrong` (`std::regex_constants::error_collate`, 1 there and 0 in libstdc++) in `tests/memory/negative/`; `reject_constant_dropped_capacity_bound_wrong` (`std::string("").capacity()`, 22 and 15), `reject_mode_query_names_static_assert` (libc++'s own names) in `tests/scalar/negative/`. Ten of the 13 fail their `expect:` lines under libstdc++, by another refusal; three hold but would then pin another rule. **None verifies there.** `reject_library_class_sizeof_wrong` needs the same tie between session 2 (the switch) and session 3 (which removes it). Two ties of 2106 are not needed any more (`reject_constant_dropped_bound_wrong`, `..._sizeof_wrong`). (a) The tie on the 13 and, for one session, on the 14th; no `expect:` line changes; beside them libstdc++ tests of the same rules where the number has a counterpart (`- 32`, `== 15`), so that the default library is tested too; (b) the programs are rewritten to hold under both libraries; (c) only the ten that fail are tied. Recommended: (a). Table: `internal/pending/cxx-library/s1/step0/outcome.tsv`. **Answered: (a)** (the owner, 2026-12-28, 10:57 New York: "Yes" to "May I record (a) for all six questions: 2128, 1540, 2142, 2148, 2149 and 2150?"): the 13 ties, and the 14th for one session.

- **2129. A header of the user's in a `-I` directory, with the name of a system header, is passed by** (**unsound**, in `main`, older than the row, for ordinary programs; found by the advisor's read, confirmed by runs; asked 2026-12-28 05:27Z). The driver gives the user's `-I` directories to the front end after every system directory (`verify_main.cpp`, `build_edg_command`; 0046 item 2), every compiler searches them first. With `-I include` and a file `include/limits.h`, `#include <limits.h>` and also `#include "limits.h"` read the platform's file here and the user's in the build: the program verified and its binaries (gcc 16, clang 21, g++ 16) read behind an array. A quoted include finds a header beside the including file first in both, so only `-I` is concerned. (a) Refuse: a unit that read a file of a system or library directory while a `-I` directory holds a file of the same relative name is not accepted (exit status 2, naming both files); a commit of its own in this session, with an audit; (b) the same in session 2, stated until then; (c) the user's directories first, as the compilers have them: the lasting answer, but it lets a user's `cerastes.h` or `stdlib.h` stand before cerastes's own and needs a design (M8 or a side session); (a) or (b) first in any case. Recommended: (a). **No answer within 15 minutes: (a), for his review;** the rule is record 0011's amendment of 2026-12-28 (a file with the same bytes is harmless: a second checkout of vlibc or cerastes on the path).
- **2130. `NULL`, `size_t` and the functions that vlibc declares again, under a guard of the platform's header that the program defines itself** (**unsound**, in `main`, older, contrived; the advisor, confirmed by a run in C23; asked with 2129). After `#define _STRING_H` (a name reserved for the implementation) `<string.h>` is empty for every compiler, while vlibc's shim still brings `NULL` and `size_t`, so `#ifdef NULL` verifies the wrong arm. (a) The shim takes nothing from `<stddef.h>`: such a program is refused; it flips the self-test `test_vlibcs_contracts_hold_when_the_platforms_header_is_skipped_in_cpp`, which pins today that such a program verifies; (b) vlibc's contracts say `nullptr` for `NULL`: no flip, more change in vlibc than 2116 allows, and `size_t` stays; (c) stated in record 0083 item 4 (c) and on the page. Recommended: (c): the program defines a reserved name, which the standard gives it no right to. **No answer within 15 minutes: (c), for his review.** *It is wider than he was told at first* (he was asked about `NULL` and `size_t`; edg-backend-B and counsel): `malloc`, `free`, `abort`, `abs`, `memcpy` and the others that the shim declares again are seen by cerastes alone too. A program that calls one of them there does not compile, so what is left is a macro test and an overload. **Mostly closed since by 2141** (the shim adds its part only where the platform's guard is defined). What stays of (c): a program that defines the platform's own guard itself (`_STDLIB_H`, `_STRING_H`), which the self-test named in (a) pins as verified.
- **2138. 2129's refusal and the documented `-I <vlibc>/include/vlibc`** (fails closed as first filed; found by its builder). With the flags that the page gives for ordinary compilers, `/usr/include/stdlib.h`, which the shim reaches by `#include_next`, met the user's `stdlib.h` (the shim itself) and the program was refused. (a) Harmless when a vlibc directory of the driver's list holds the same bytes under that name: the same files are read in the same order; (b) refuse, and say on the page to leave the option out for cerastes. **Settled: (a), narrowed** (the orchestrator): as first written (a) let a wrong program verify where the shim's directory is given twice or behind `<vlibc>/include`; the builder's comparison with `gcc -H` and `clang -H` found it. The exemption holds for the documented order only (record 0011's amendment, (i) to (iii)); the page says "`include/vlibc` first".
- **2139. The forwarder reads vlibc's shim only when libstdc++'s own `<cstdlib>` was just read** (**unsound as filed in 2131**, new with part P, never committed; found by edg-backend-B, confirmed by runs). After `#define _GLIBCXX_CSTDLIB` (or libc++'s `_LIBCPP_CSTDLIB`) the build's `<cstdlib>` is empty, and the forwarder read `<stdlib.h>` all the same: `#ifdef EXIT_FAILURE` verified the wrong arm. Compared on 33 include forms, 12 pre-definitions and three libraries (1,287 rows each): (1) only `#ifdef EXIT_FAILURE`: 15 rows left, a program that defines that name too; (2) with several names: the same with more names; (3) a file with the contracts only: 45 rows, more change in vlibc; (4) no forwarder (2121's (b)); (5) only when the library's guard became defined by the read itself: no row of the forwarder's left. **Settled: (5)** (counsel's proposal, taken by the orchestrator; Audit P attacks it), with glibc's guard `_STDLIB_H` beside the library's: counsel's `_GLIBCXX_HOSTED` is refused in a verified file, and without a second test a program that undefines that macro verified wrongly (edg-backend-B's second instance, with the prover).
- **2140. 2129's refusal is a comparison of two readings, not of file names** (**unsound as first built**, never committed; Audit Q1: eleven findings, two blocking). With the rule on names a wrong program still verified: `<curses.h>` then `<ncurses.h>` (the front end skips the second by its include history, and the user's own `ncurses.h` is never compared); a copy of the system's `drm/radeon_drm.h` in a `-I` directory (the same bytes, but its `#include "drm.h"` finds another file); a clang header map; a copy of `<cstdlib>`. (a) Close each and list on; (b) preprocess the program once more with the user's directories first, as compilers have them, and refuse unless the tokens are the same, with the machinery of question 1020. **Settled: (b)** (the orchestrator). Audit Q2 refuted its first form too (two blocking findings, each with its fix): the third reading must be the erased one, a compiler's, and a file that only it opens is refused, since no check has read its text. So a header of the user's is accepted only where it has the system file's bytes. 2138's exemption is not needed any more and is withdrawn; it needs part P's vlibc, so the commit follows part P's.
- **2141. vlibc's `stdlib.h` and `string.h` declare their functions also where the platform's header was not read** (**unsound**, contrived: it takes a `#define` or `#undef` of a reserved name; older with libc++, reached with libstdc++ through `--stdlib=` too; edg-backend-B's second instance, with the prover; asked 2026-12-28 07:20Z). After `#include <version>`, `#undef _GLIBCXX_HOSTED`, `#undef _GLIBCXX_USE_C99_STDLIB` libstdc++'s `<stdlib.h>` reads no platform header, and the shim declares `labs` and the others all the same: a program with an own `labs` in a namespace verified with the wrong overload. It is the sibling of 2130. (a) Each of the two headers adds its part only where the platform's header has really been read (its guard is defined: `_STDLIB_H`, `_STRING_H`; `_STDLIB_H_`, `_STRING_H_` on macOS), in part P of this session: one `#if` a header, no existing test changes, and it closes all of 2130 but a program that defines the platform's own guard itself; the plan's 2116 allows no more change in vlibc without the owner's word; (b) stated with 2130. Recommended: (a). **No answer within 15 minutes: (a), for his review.**
- **2142. `#include_next` in the program's own files** (**unsound for a build with clang**, older, in `main`, no `-I` needed; found by edg-backend-A's fourth instance, confirmed by runs). A header beside the program that says `#include_next "limits.h"`, with a `limits.h` of the user's beside it: cerastes and gcc 16 read the platform's file, clang 21 reads the one beside (with a warning), so a program verified whose clang binary reads behind an array. `#include_next` is an extension for headers that wrap the system's. (a) Refuse it in the program's own files (vlibc's and the system's keep it), like the other texts that compilers read differently (`ambiguous_source_text`), in session 2 of this row; the tests that hold the directive in their own text are rejected ones already, so none should change its outcome, though a report may (to be measured there); (b) refuse it only in a file that was not found through a searched directory, where the compilers differ: narrower, more to get wrong; (c) stated. Recommended: (a). Programs: `internal/pending/cxx-library/s1/q2140/incnext/`. **Answered: (a)** (the owner, 2026-12-28, 10:57 New York: "Yes" to "May I record (a) for all six questions: 2128, 1540, 2142, 2148, 2149 and 2150?"): built in session 2.
- **2143. A header that is a link to `/dev/null`** (**unsound**, older, in `main`, contrived; found by test-mutator's third instance, confirmed by runs). The usual trick to blank a header out, `limits.h -> /dev/null`, beside the program or in a `-I` directory: gcc and clang read an empty file, the front end takes only a regular file (`fopen_with_result`, `host_envir.c`) and goes on to the platform's header, so `#ifdef INT_MAX` verified the arm that no build takes. The comparison of 2140 does not see it: its reading is the front end's own. (a) A change of the EDG fork, a character device is opened as the compilers do, with the next fork change that is planned anyway (keep-written's half B, session b2, for 2030); stated until then; (b) the driver looks at every name on the search path before a file that was read and refuses one that is no regular file: another list; (c) stated only. Recommended: (a). **The owner: "A"** (2026-12-28, to the session "keep what was written", which asked it as its own next fork change and told this session): built by half B's session b2, with a test in the fork and the two programs as must-fail tests; stated until then. Programs: `internal/pending/cxx-library/s1/q2140/devnull/`.
- **2144. vlibc's declarations take `noexcept` out of the types of the C library's functions, in C++** (**unsound**, in `main` for the default library, older; no reserved name and no trick; Audit P (Fable), F1, confirmed by runs; asked 2026-12-28 08:51Z). glibc declares its functions `noexcept`; vlibc declares them again without it, and the front end's merged type then has none. In C++ `noexcept` is part of a function's type, so an overload over `long (*)(long) noexcept` is not chosen: `sizeof(pick(&std::labs))` is 2 here and 1 in all four binaries. Of the 17 functions `labs`, `llabs`, `malloc`, `calloc`, `free` and the eight of `<string.h>` were seen to lose it. A correct program that wants the `noexcept` type is refused. (a) In C++ each declaration of vlibc's repeats what the platform's says, `noexcept(noexcept(labs(0L)))`, by one helper macro that the header defines and undefines; measured: g++, clang and the front end keep the type; in part P, now; (b) a later vlibc session, stated until then. Recommended: (a). **No answer within 15 minutes: (a), for his review.** *Built more simply:* plain `noexcept` where the platform is glibc, which declares all 17 so; the operand form refused a program whose platform header is skipped, which a self-test pins as verified (Audit P2, finding 1).
- **2145. vlibc's own names (`vlibc_abs`, `vlibc_malloc`, ...) behind a bare `<stdlib.h>`** (**unsound**, in `main` for the default library, older, contrived; Audit P, F2). The names are not reserved, and only cerastes sees vlibc's functions there: a program with an `int vlibc_abs(long)` of its own that calls `vlibc_abs(1)` verified with vlibc's `vlibc_abs(int)`. (a) A declaration of one of these names in a file of the program is refused (`annotation_reserved_library`, as for a C function of the name today), whatever its type and kind; in this session, a small change of `check_reserved_library`; (b) in session 2; (c) vlibc's own names only behind `<vlibc/stdlib.h>`: another header layout, every user of them changes his code. Recommended: (a). *No answer within 15 minutes: (a) was built, and flips three existing tests* (`vlibc_cxx_overload.cpp`, its twin and `string_reject_user_restrict_vlibc_twin.c`: record 0050 item 8 says that a C++ function of such a name is an ordinary one). The 15-minute rule does not cover an existing expectation, and two of the three are right: they include `<vlibc/stdlib.h>` themselves, so the build sees vlibc's functions too. **So: (b), in session 2, with 2127,** which builds the recognition of the program's own include of a `<vlibc/...>` header anyway: refused only where the program has none, and only an entity that is not vlibc's function itself (another linkage or kind). Stated until then. The draft: `internal/pending/cxx-library/s1/draft-2145/`.
- **2146. `NULL` that the program has taken away by a pragma** (**unsound**, contrived; older behind `<stdlib.h>`, new with the forwarder behind `<cstdlib>`; Audit P, F3). After `#pragma push_macro("NULL")`, `#include <cmath>`, `#pragma pop_macro("NULL")` the build has no `NULL` behind `<cstdlib>`, and the shim defines it again for its contracts. (a) vlibc's contracts say `nullptr` (C23 and C++ have it) and the shim asks `<stddef.h>` for `size_t` only: the shim names no macro of the platform's any more (what `<stddef.h>` still does with a program's own `__need_` names: 2148); six lines of the committed list of trusted contracts change with it; in part P, now; (b) stated. Recommended: (a). **No answer within 15 minutes: (a), for his review** (with it six lines of `trusted_contracts.txt` changed).
- **2147. The front end's warning #541** (no soundness content for a build with g++; settled by the orchestrator for his review). vlibc's declarations now keep `noexcept` (2144), so a program that declares a library function again in C++ without it (`extern "C" void exit(int);`) gets the front end's "allowing all exceptions is incompatible with previous function", which vlibc's own declarations had hidden; gcc and clang are silent, and eleven existing tests fail on the unexpected line. (a) The driver suppresses the warning, as `check_vlibc_headers.sh` did; (b) such a program is refused: flips. **Settled: (a).** The narrower rule, and what the warning was the only sign of: 2149.
- **2148. A program that defines one of `<stddef.h>`'s own reserved names before it includes vlibc's headers** (**unsound**, contrived; older behind `<stdlib.h>`, new with the forwarder behind `<cstdlib>`; Audit P2, finding 3, confirmed by runs; asked 2026-12-28 11:20Z). With `#define __need_NULL` and `NULL` taken away by a pragma, the shim's own `#include <stddef.h>` brings `NULL` back for cerastes alone; `#define __need_size_t` is gone after the header, `#undef _SIZE_T` is undone. (a) The shim takes no `<stddef.h>` at all: its declarations write the type of `sizeof` in another way; a vlibc change with the next one; (b) it saves and restores the names around its include, by the pragmas that it already uses; (c) stated. Recommended: (a), stated until then (record 0083 item 4 (e)). **Answered: (a)** (the owner, 2026-12-28, 10:57 New York: "Yes" to "May I record (a) for all six questions: 2128, 1540, 2142, 2148, 2149 and 2150?"): at vlibc's next change; stated until then.
- **2149. A program's own declaration of a C library function without `noexcept`, in C++** (**unsound** for a program that depends on the type, older, any library function; Audit P2, finding 5, confirmed by runs; asked with 2148). After `extern "C" void abort(void);` g++ takes `noexcept` out of the function's type, clang keeps it, and the front end does the one or the other by function and order; its warning #541 was the only sign (suppressed now, 2147). A program with an overload over the pointer's type then verified with another one than its build takes. (a) Such a declaration is refused in C++ in a file of the program (`ambiguous_source_text`'s kind: the compilers read it differently); it flips at least two existing tests in their C++ runs (`tests/vlibc/exit_redeclared_after.c`, verified, and its twin `negative/exit_redeclared_after_removed.c`, `error postcondition`), and up to nine rejected tests may report another or a second message; session 2 measures them and shows the list, on his word; (b) only where the program also names the function as a value, which cerastes refuses today in code but not in a constant expression; (c) stated. Recommended: (a), in session 2. **Answered: (a)** (the owner, 2026-12-28, 10:57 New York: "Yes" to "May I record (a) for all six questions: 2128, 1540, 2142, 2148, 2149 and 2150?"): built in session 2; **the list of the tests that change goes to him before any `expect:` line does.**
- **2150. `__GNUC_PREREQ` that a program defines as 0, with `<sys/cdefs.h>` read again** (**unsound**, contrived, older: Commit 1 does the same; Audit P3, item 2, not vlibc's). After `#include <features.h>`, `#undef __GNUC_PREREQ`, `#define __GNUC_PREREQ(a,b) 0`, `#undef _SYS_CDEFS_H`, `#undef __THROW`, `#include <sys/cdefs.h>`, `#include <cstdlib>` an overload over the `noexcept` type of `labs` is another one for cerastes than for g++. Every name is reserved for the implementation. (a) Stated; the rule for all such programs, a reserved name that the program itself defines or takes away before a system header is refused, with its cost measured, goes to S10 (security evaluation) as an input, with 2130 and 2148; (b) that rule in session 2 of this row. Recommended: (a). Programs: `prereq_*`, `cdefs*` in `internal/pending/cxx-library/s1/audit-probes/audit-p3.tar.xz`. **Answered: (a)** (the owner, 2026-12-28, 10:57 New York: "Yes" to "May I record (a) for all six questions: 2128, 1540, 2142, 2148, 2149 and 2150?"): stated; the rule is an input of S10 (`internal/notes/s10.md`).
- **2137. `__cpp_modules`, which only the front end predefines, and `__cpp_lib_modules`, which libstdc++'s headers build on it** (**unsound**; the first is older and in `main`, the second is reached with `--stdlib=libstdc++` now and by default from session 2 on; Audit T1, F1, confirmed by runs; asked 2026-12-28 05:55Z in the session's text and again at 06:51Z with a notification; not before session 2). `#include <version>`, `#ifdef __cpp_lib_modules`: cerastes verifies the arm that none of the five builds takes (g++ 16 and 15, clang 21 over three libraries). It is of the class that question 672 (ii) left to M8 (feature-test macros), but the switch makes it the default on Linux. (a) Both names go on 0011's closed list (group A: what only the front end defines), so a program that reads one is refused, in session 2 with the other edit of that list; the two names that g++ alone defines (`__cpp_lib_is_layout_compatible`, `__cpp_lib_is_pointer_interconvertible`) with them; (b) stated until M8, as 672 (ii) has it. Recommended: (a). **No answer within 15 minutes: (a), for his review;** session 2 builds it, so his word before then still changes it (it narrows his 672 (ii) for these four names).
- **Settled by the advisor (Fable) in its read of record 0083, for the owner's review; each fails closed or has no soundness content:** **2131** the forwarder's exact text: the library's `<cstdlib>` before the guard, and libstdc++'s pass-through macro set and unset only where nobody has set it (the text tried for 2123 was unsound where the program defines `VLIBC_CSTDLIB` or that macro: confirmed by a run); vlibc's scripts admit the file by its text. **2132** `--compiler=` accepts only an answer whose library is a row of bootstrap's table (narrower than 2110: a library that no check ever ran on is refused). **2133** Bootstrap makes a libstdc++ row only for a major version that the project measures (14, 15, 16 today). **2134** A unit that reads a file of another row's library than the chosen one is refused, and so is `-I` of a library's directory. **2135** The comparison of public macros over one library is kept as a check from session 2 on; 2032 is not closed before it. **2136** The check line's list of ABI switches is completed by measurement before part B: libc++ has six more switches that change a size (`_LIBCPP_ABI_BOUNDED_ITERATORS` and kin).

## The C++ library row, session 2 (2026-12-28): question 2040, answered by the owner; questions from 2151

- **2040. The headers that each compiler brings itself: may this session close it?** (**unsound**, older, in `main`, C and C++; found by half B's re-read T3 and asked first in that session, whose entry on the branch `m5b-keep-written` has the text in full; asked again here because it widens this session's approved plan and changes pinned numbers.) GCC and Clang each have copies of their own of some headers (`<stddef.h>`, `<limits.h>`, `<stdatomic.h>`, `<xmmintrin.h>`, `<cpuid.h>` and more), cerastes reads Clang's, and the macros differ: `#ifdef _SIZE_T_DEFINED` behind `<stdlib.h>` verified with 2 where GCC's program returns 1, and `_MM_ROUND_MASK` (`unsigned` in the one copy, `int` in the other) picked another overload; both repeated here with the prover and both compilers. (a) This session: every such name is measured, in C too, and a program that reads one is refused, as the names on record 0011's closed list; the self-test's counts of that list change; a list of the existing tests that change goes to the owner before any `expect:` line does; (b) a session of its own, the gap stated on the page until then. Recommended: (a). **The owner: "A"** (2026-12-28, 12:07 New York, in this session). **Not built in that session: three audits did not approve it; it goes on by question 2157 (a). The text and the code are on the branch `cxx-library-rule6`.**

- **2151. The five existing tests that the refusals of 2127, 2145 and 2149 change** (no soundness content in the choice: the refusals are decided, this is how the tests follow; measured on every test and doc example, both modes, both C++ libraries; `#include_next`, 2142, changes none). *Three use a name that only cerastes sees* behind a bare `<cstring>` or `<stdlib.h>` and never include its header: `tests/vlibc/string_cxx_overload_after_include.cpp` (verified; an overload of vlibc's `__vlibc_bytes_equal`), its twin `negative/string_cxx_overload_after_include_wrong.cpp` (`error postcondition`) and `negative/vlibc_free_only_platform.c` (`error invalid-free`, both modes; gcc does not compile it: `vlibc_free` is undeclared). *Two declare `void exit(int)` again after `<stdlib.h>` without glibc's `noexcept`*, which changes their C++ runs only: `tests/vlibc/exit_redeclared_after.c` (verified) and `negative/exit_redeclared_after_removed.c` (`error postcondition`). (a) The three include vlibc's header by its name in place of `<cerastes.h>` (one line each; tried: every outcome and every `expect:` line stays as it is); the two run in C23 only, and a new C++ pair of the same programs with `noexcept` keeps their C++ claim; the refusals get must-fail tests of their own; no `expect:` line changes. (b) The five expect the refusal: five `expect:` lines change, and what the tests pin today (vlibc's contract decides beside an overload, a platform block given to `vlibc_free`, the repeated contract of `exit` in C++) is pinned nowhere. Recommended: (a). **The owner: "A"** (2026-12-28, 12:18 New York).

- **2152. One case of a self-test of the harness pins that a program verifies which no compiler builds** (the refusal is the sound side; found by edg-backend-B's second instance with 2151's method, compiled by the orchestrator). `LibraryFixtureTests.test_vlibcs_contracts_hold_when_the_platforms_header_is_skipped_in_cpp`, case `guard_skipped.cpp` (C++, libc++): the program defines the platform's own guards (`_STDLIB_H`, `_STDLIB_H_`, `_LIBCPP_STDLIB_H`) before `<stdlib.h>` and calls `exit`. The header is then empty for a compiler and `exit` is undeclared (clang 21 over libc++, and over libstdc++ g++ 16 and clang 21 refuse the header itself); cerastes sees vlibc's declaration alone and verified it, since the reviews of vlibc's linkage (question 170). Record 0083 item 10 refuses the call (`verifier_header_name`): `exit` is a name that only the shim declares in this unit. With it most of what question 2130 left stated is closed. (a) The case expects the refusal (exit status 2, that name, and no `annotation_reserved_library`, which is what question 170's fix is about); the twin without the `#define`s still verifies and pins the contract. (b) Item 10 leaves out the functions that vlibc declares for the platform, also where the platform's header did not: the test stays, and 2130 stays open. Recommended: (a). **The owner: "A"** (2026-12-28, 12:33 New York).

- **2153. Three rows of the harness's self-test for `-I` that the filed rules change** (`UserHeaderPassedByTests` in `scripts/test_run_tests.py`, written with question 2129; nothing unsound in the choice: each new refusal is the filed one; seen by a run of the class on the built rules, 41 tests, these three red). (1) `test_dash_I_of_another_librarys_directory_is_refused`: `-I/usr/include/c++/15` beside `--stdlib=libstdc++-16` is refused as before, exit status 2, but on the command line (record 0083 item 5) and so with another text than the one the row looks for. (2) `test_a_header_read_again_by_quotes_that_asks_it_is_refused_by_its_tokens`: the half of the test that shows the program accepted *without* `-I` is refused now, because the program's own `limits.h` says `#include_next` (2142, the owner's (a)). (3) `test_a_copy_of_the_librarys_cstdlib_before_a_copy_of_the_shim_is_refused`, the case that reads `VLIBC_STDLIB_H`: its accepted half is refused, because the program reads that name behind a bare `<cstdlib>` (record 0083 item 10); there the build does define it, by the `-I` of the shim's directory, so it is a correct program refused (fail closed, the way out is `#include <vlibc/stdlib.h>`). (a) (1) looks for the new text; (2) loses the `#include_next` line of its header, with which both halves keep their outcome in C and C++ (tried); (3)'s accepted half expects the new refusal, its other case (`offsetof`) still shows a program accepted there. (b) Item 10 counts the guard as the build's where `-I` names a copy of the shim's directory: more to get wrong, for a program that tests vlibc's own guard. Recommended: (a). **The owner: "Yes"** (2026-12-28, 13:45 New York, to "Is it (a) for 2153, and (a) for 2154?").

- **2154. What the refused names of question 2040 do not close** (**unsound**, older, in `main`; measured by il-analyst's second instance, `internal/pending/cxx-library/s2/il-analyst-2-report-1.md`; four of its programs repeated by the orchestrator with the prover and both compilers). 2040's (a) refuses the names that one compiler alone defines or gives another value or type: 1,765 of them, no existing test holds one. The measurement found besides: *(1) the front end's own feature-test macros differ from both compilers:* `__cpp_constexpr` is 201907 here and 202002 in g++ and clang, so `#if __cpp_constexpr >= 202002L`, an ordinary line, verifies the arm that nobody builds; `__cpp_structured_bindings`, `__cpp_static_assert`, `__cpp_pack_indexing`, `__cpp_coroutines` too, and `ATOMIC_CHAR8_T_LOCK_FREE` in C. The owner's 672 (ii) left the feature-test macros to M8. *(2) another spelling of an ordinary name* (`INT_MAX`, `SHRT_MAX`, `DBL_MIN`; same value and type), which a program sees by pasting: `CAT(SHRT_MAX, 0)` is 327670 for clang and 0x7fff0 for gcc. *(3) by a trick with parentheses,* `DBL_MIN` only. *(4) an ordinary name that is there after one header for one compiler only* (`#ifdef INT32_MAX` behind `<stdatomic.h>` alone). (a) This session refuses the names of 2040 and of (1), and a program in which a macro of its own that pastes is given a name of (2) (measured: no existing test has that shape); (3) and (4) are stated, and a session of its own is proposed that closes the whole class: the program is preprocessed once more with GCC's own headers and predefined macros and refused unless its own tokens are the same, as question 2140 ended the lists there. (b) As (a) without the rule for pasting: (2) is stated too. (c) Nothing by name now; that other session closes all of it, and the holes stay in `main` until then. Recommended: (a). **The owner: "Yes"** (2026-12-28, 13:45 New York, to "Is it (a) for 2153, and (a) for 2154?") (no `expect:` line and no other pinned outcome changes but the counts of the list, which 2040's answer covers). *As settled with counsel before its code:* the rule for pasting is read from the front end's record of macro calls (the text as first written missed a name that is handed on through another macro, and refused an ordinary `DECL(1, INT_MAX)`); names are refused in the language in which they differ; what stays off the list, each with its reason, is in record 0011. **Not built in that session: three audits did not approve it; it goes on by question 2157 (a). The text and the code are on the branch `cxx-library-rule6`.**

- **2155. The operand of a `noexcept(...)` in a declaration** (**unsound**, older than the row, in `main`, C++; Audit W2b, finding 1; five programs repeated by the orchestrator with the prover, on this branch and on half B's newest build, which lets them through too). `noexcept` is part of a function's type, and the front end computes the operand's value itself: after a program's own `extern "C" int abs(int);`, `int foo(const char*) noexcept(noexcept(abs(1)));` is a `noexcept` function for g++ and clang, which know `abs`, and none for the front end; an overload over the pointer's type is then another one, and a program verified whose three binaries read outside an array (`internal/pending/cxx-library/s2/audit-w2b/ub1.cpp`). Without a library function too: `noexcept(__is_same(decltype(&ex), void(*)(int)))` over a function with `__attribute__((noreturn))`, which clang keeps in the type; and a value of the library's (`source_location`). In code, in a bound, a `case` label or a `static_assert` such an operand is refused; in a declaration's specifier nobody judges it. (a) This session, with the refusal of 2149, which rests on it: in a file of the program a `noexcept(E)` specifier is refused unless E is a literal (`true`, `false`, a number), wherever a function's type is written; no existing test has the form but for one that is refused already. (b) Half B's next session; stated on the page until then. (c) Refuse only the three kinds that were found: a list, and the next kind gets through. Recommended: (a). **The owner: "A"** (2026-12-28, 14:00 New York).

- **2042. clang keeps `__attribute__((noreturn))` in a function's type** (**unsound**, older, in `main`, C++; found by Audit W3, measured by half B's session, whose entry on `m5b-keep-written` has the text in full). g++ and cerastes's front end do not, so a program that compares two function types picks another overload in clang's binary (`internal/pending/cxx-library/s2/audit-w3/e2.cpp`, verified, reads outside an array); `[[noreturn]]` has no such difference; the system's `abort` and `exit` have the attribute. (a) This row's session refuses in C++ such a function under `decltype` and `__typeof__` and wherever its type becomes a template argument; stated on the page until then. The owner's "A" was given in half B's session and relayed (2026-12-28, 15:10 New York); asked again here, because it widens this session's plan. **The owner: "Yes"** (2026-12-28, 15:13 New York, in this session).

- **2156. The rule on names that only cerastes sees becomes a comparison** (**unsound** as built for five kinds of program, each older than the rule and in `main`; Audit W2a (Opus), five blocking findings, two repeated by the orchestrator with the prover and g++). The filed rule (2127, 2145) decides from the program's text and include lines whether the build has a name. Each reader of it found ways around it, the last one without any reserved name: `#include <string>`, `#include <vlibc/cstdlib>`, `#ifdef VLIBC_CSTDLIB`. (a) Mend the five and audit again; (b) as in question 2140: preprocess the program once more as the build has it, without the shim directory, compare, and decide on what the build's reading holds; what is built lands first, since it closes most of the class and opens nothing, with the five stated (and a sixth, a name in the body of a `-D`: refusing it whatever the program includes would have refused a correct program that a self-test pins as accepted; the comparison accepts it again). **Settled: (b)** (the orchestrator, for the owner's review: it is how 2127 and 2145, answered (a) before, are built, and refuses no more than they allow). Until the second commit the five are open, and the page says so. *Counsel's read of the comparison* found another older one, in ordinary words: `<vlibc/stdlib.h>` included inside a namespace after a bare `<stdlib.h>` (verified with 7, all three compilers return 1; repeated with the prover here and on the base); stated with the others, closed by the comparison. The first rule stays in front of it, so that no test of the first commit changes. *Built in the second commit* (`4090494a52`), with a rule for `#line` directives that only another reading processes (Audit X1); approved by Audit X4; no existing test changed.

- **2157. The macros on which GCC and Clang differ (the owner's answers to 2040 and 2154): the session does not close it. How does it go on?** (**unsound**, older, in `main`, C and C++; nothing got worse.) Both were answered (a): this session closes it. It was built three times and no audit approved it, so none of it is in the tree. *Three kinds.* (1) A name that only one compiler defines, or with another value: `#if __cpp_constexpr >= 202002L` verifies the arm that neither compiler builds. (2) The same value written otherwise: `INT_MAX` is `0x7fffffff` for GCC and `2147483647` for Clang; only a program that pastes it with `##` sees that. (3) Names that `-O2` makes macros: `#ifdef toupper`. *What went wrong:* the rule for pasting. It refuses ordinary programs: 22 of 86 everyday ones that work today were refused in the last audit, nearly all by it (an `assert` over a macro that pastes a field's name), and the audits still found programs that it misses, all contrived. In the rule for the names the last audit found no wrong program beyond a contrived one that is stated. **(a)** Session 3 begins with the names: (1), and (3) in `#ifdef` and for a function or variable of the program's with such a name; one audit and one repair at most, then part S goes first. The rule for pasting is dropped; pasting `INT_MAX` stays open and on the page. A session of its own (the row's session 5, beside M5 and before S10) closes the rest by reading the program as each compiler does and comparing. A user may meet: `#if __cpp_structured_bindings >= 201606L` or `#ifndef static_assert` in his files is refused. This is option (b) of 2154. **(b)** Session 3 finishes the whole rule, pasting too: a fourth round; ordinary programs with a table of limits or a logging macro may stay refused, and M5 waits longer. **(c)** Nothing by name; the comparison session closes all three; until then all three stay open, and whether the comparison can be built is not tried. **Recommended: (a)** (counsel's advice too, `internal/pending/cxx-library/s2/counsel-report-3.md`). **The owner: "a"** (2026-12-28, 19:58 New York, in this session).

- **2041** (half B's session asked it; its entry on `m5b-keep-written` has the text in full): a header of libc++'s brings in a function of the C library that libstdc++'s does not (`#include <stdexcept>` with the program's own `int toupper(long)`: `toupper(1)` verified as the program's, the binaries of g++ and clang++ call `<ctype.h>`'s). **The owner's "A" there, as that session relays it: this row's switch closes it,** with the program among its tests. Checked here: refused under libstdc++ (`call_without_contract`), and so are or fail `std::streamoff`, `std::ios_base::openmode`, `std::messages_base::catalog` and `std::make_signed_t<std::streamoff>` in evaluated calls.

## The planning of M5b keep-written (2026-12-26): questions 2000 to 2010

The plan: `.claude/plans/m5b-keep-written.md` (record 0084); its sessions number their questions from 2011 (to 2059).
Surveys by reading, IL probes with the pin's front end and a prototype of the fork fix on the old computer were run
(2001); reports: `internal/pending/m5b-keep-written/planning/`.

- **2000. The record's number** (no soundness content). The owner's prompt named 0082; M4.5e3's approved plan reserves it (`2322d59e21`), 0083 is cxx-library's. (a) 0084; (b) keep 0082, and M4.5e3 takes another. **The owner: "0084".**
- **2001. Spikes at the planning.** Three predictions were unrun (an everyday form that loses its expression; what `{}` and its kin look like in the IL; whether C can drop a constant), and the 62 wrongly verified programs lay in a build directory. (a) IL probes only; (b) probes and a prototype of the one-function fix in the fork, built on the old computer; (c) none. **The owner: "Probes and a fork prototype".** Results: `planning/probes-and-prototype.md`.
- **2002. Optional parts** (each fails closed). (a) `sizeof` of a call or a temporary in a C++ array size comes back (Audit K, note 5); (b) the `using enum` crash is fixed too; (c) the text gates of 1610 and 1611 are taken out; (d) template arguments keep their expression. **The owner: (a) and (b).** So the gates stay as a second net until `constexpr` functions come (M6/M7), and template arguments are M5's planning.
- **2003. Expression or mark** (the planner; D1 of the plan). Both: a literal has no expression by design, so the expression alone can never make a miss refusable; the mark alone would refuse an everyday form that the front end drops today (`enum { W = 2 * 8 };`, `constexpr int x = W + 1;`: run). The mark is the sign, the kept expression keeps programs accepted. Not taken: a list of written bounds on the scope (not needed with the mark); a "computed" mark set at every fold (a forgotten site verifies).
- **2004. The mark's rules** (the planner; fail closed where a rule forgets to set, audited where it could forget to clear): set only where the scanner makes an operand from a literal token; lost by default, wherever an expression is lost, at every grammar form whose result can be an operand's own constant, and (a second net) wherever an operand's source range has grown beyond the literal's; part of the sharing key. EDG's own flag of this kind, `is_simple_zero`, is inherited wrongly (survey), which is why the rules are explicit and Audit M is Fable's.
- **2005. Record 0084 before the fork's code** (invariant 6): a documents commit on the branch, after the advisor's read.
- **2006. Five bug files, 0035 to 0039,** each a branch from upstream `main` `6c9d69db9f`: the dropped expression (upstream's `20f4cc541d`), `__builtin_memcmp`'s value, `_Noreturn` with two declarators, `gnu::noreturn` where no function is declared, `using enum` with an attribute at class scope. The mark and the pragma operator's event are commits of the series. Upstream is not merged again in this row (1048 stands).
- **2007. The fork's `cerastes` moves only with half B's pin commit** (a fast-forward), so half A changes nothing that a live session reads.
- **2008. Fable** (1401): half A: the advisor's read of record 0084, Audit M (the mark in the fork). Half B: Audit E (the acceptance rule and the last gate). Everything else Opus.
- **2009. A missing refusal that table T-W shows** (for example `noexcept` of a library call, whose value is the library's) is built in half B without a further question when it only refuses; one that would accept more is a question.
- **2010. The driver's check of the annotated reading for pragma operators stays** (the pin move's note said it "could go" once the event carries its operand): an equal rejection corpus would show no difference on known programs, not that the event covers the check (the cold read). The event's rule gets the operand's positions and macros beside it. Home of the removal: M8.

## M5b keep-written, half A, session 1 (2026-12-27): questions from 2011

- **2011. The size of a string that the translation composes, read through a type or a bound** (**unsound**, older than this row, in `main` since M4.5e1e1; found by A0's tables, confirmed by two runs). `sizeof(__typeof__(__PRETTY_FUNCTION__))` in `unsigned long f()` verifies as 18 (the front end and clang 21); g++ 16's binary returns 22. `char b[sizeof(__FILE__)] = {}; return sizeof(b);` verifies with the length of the path that the command line spells (115), and the same text built as `n2.cpp` returns 7. The plain forms (`sizeof(__PRETTY_FUNCTION__)`, `decltype`) and every read of such a string's bytes are refused, `__VERSION__` too. (a) Half B closes it with C3 of record 0084: an array type with a count and no written bound is accepted in four named places only; no `expect:` line changes, and the handoff states the hole until then; (b) a small session closes it on `main` first, in the function that half B rewrites. Recommended: (a). **The owner: "A".** The programs: `internal/pending/m5b-keep-written/a1/tables/to/` (`p1.cpp`, `t2.cpp`).
- **2012. A computed string with the bytes of a literal** (fails closed; rule text of record 0084, M6; found by the fork's suites). With the field in the comparison of shared strings, a computed string is no longer one constant with a literal of the same bytes, and the front end's own test `static_assert(__builtin_FILE_NAME() == "Test_name.c")` fails: it compares addresses by sharing. (a) Strings are shared as before, and one shared between constants whose fields differ holds none: a literal can lose its mark (such a program is refused), a computed string never gains one; (b) keep them apart and record the lost merging in the expectations (not upstreamable). **Settled by the orchestrator: (a);** Audit M reads it.
- **2013. A `_Generic` that selects an enumerator leaves no trace in the IL** (**unsound**, older than this row, in `main`; Audit M, F3; confirmed by a run). `enum E { A = 1, B = 2 }; int f(void) CERASTES_ENSURES(r, r == 2) { return _Generic(((struct iphdr *)0)->ihl, unsigned int: B, default: A); }` with `<netinet/ip.h>` verifies; gcc 16's binary returns 1 (a bit-field operand has a type of its own there), clang 21's 2. The front end hands out the enumerator's definition in place of the constant that has the `_Generic` behind it, so cerastes sees `return B`; where a number is selected the `_Generic` stays and is refused. (Every `_Generic` that selects an enumerator is read this way, whatever its operand, in bounds and bit-field widths too; wrong only where a compiler gives the operand another type.) No verified test uses `_Generic`. (a) The front end keeps the expression (record 0084, D; bug 0044, a branch for upstream), in this half, effective with half B's pin; `main` keeps the hole until then, stated in the handoff; (b) the same, and a small session on `main` now that refuses the word `_Generic` in verified code. Recommended: (a). **No answer within 15 minutes (his rule of 2026-12-09): (a), logged for his review;** (b) stays open to him, since the hole is in `main` until half B lands. The program: `internal/pending/m5b-keep-written/a1/tables/f3/h1.c`.
- **2014. `#pragma pop_macro` gives back the wrong value** (**unsound**, older than this row, in `main`; re-read M3, S1; confirmed by runs in both languages). `#define N 1`, `#pragma push_macro("N")`, `#define N 2`, `#undef N`, `#pragma pop_macro("N")`, `int f(void) CERASTES_ENSURES(r, r == 2) { return N; }` verifies, with a warning that `N` was redefined (gcc warns too, clang does not after a push); `r == 1` is refused; the binaries of gcc 16 and clang 21 return 1. The front end changes a macro's definition in place when it is redefined without an `#undef`, and restores the first one at the pop only if the macro is still defined. Record 0011 item 4 (e) accepts a push and a pop with one plain string (`tests/scalar/source_push_macro_plain_literal.c`, with the `#undef` before the second `#define`, is right). The fork's fix is built and audited (bug 0045). (a) It reaches cerastes with half B's pin, with a must-fail and a must-verify test of this shape; `main` keeps the hole until then, stated in the handoff; (b) a small session on `main` now refuses a program that redefines a macro without `#undef` while a push of it is open; it could close 2013 in the same check. Recommended: (a). **No answer within 15 minutes (his rule of 2026-12-09): (a), logged for his review;** (b) stays open to him, together with 2013's. The program: `internal/pending/m5b-keep-written/a1/tables/m3/pop.c`.
- **2015. Two old recordings of the fork's suites change, and ten configurations were not run** (no soundness content; the plan's stop rule for suites). `gnats-27216` (one line of generated C++ in a diagnostic, `((int)0)` for `(0)`) and `gnats-26294-fn-disp` (two more constant entries, the rest renumbered) follow from M6 of record 0084: constants that were written differently are no longer one object. (a) Take both, stated; the 32-bit, macOS, Windows, variants and legacy configurations, which no session of M5b ran, stay unrecorded and stated; (b) make sharing blind to the field for the generator; run the ten. **Settled by counsel: (a), for the owner's review.**

## M5b keep-written, half B, session b1 (2026-12-27): questions from 2016

- **2016. Two files under `src/driver` for the refusal of `__generic`** (fails closed; no wrong program is known: gcc 16 and clang 21 reject the word; asked in the session, because the plan and record 0084 closed `src/driver` to this row). Record 0084 C6 promises to refuse EDG's keyword `__generic`, which picks one of several expressions and leaves no trace of the choice; the one place that sees every use after macro expansion is `src/driver/two_readings.cpp`. (a) Edit that file and its self-test: exact, with a message of its own; a C++ program that uses the reserved name as an identifier is refused too; (b) refuse it in `src/backend`: coarser, more code, a less fitting category. **The owner: "a"** (2026-12-27).

- **2017. Which constant arrays may an element in a C++ array bound come from** (fails closed as built: a correct program is refused; found by S15's session 3). Record 0020's list has "an element of a constant array of integers". `bound_constexpr_array` walks every depth and every integral or enumeration element, so once S15's Part A accepts the declarations, `int a[M[1][0]]` (a `constexpr` matrix), `int a[B[0]]` (`bool`) and `int a[C[1]]` (an enumeration) would be accepted without anybody having decided it. Built with half B's Commit 2: the function says what the record says, one dimension, integers. (a) Keep that; (b) accept the three kinds too, with a sentence in 0020: no wrong verification is known as long as every element's value is asked for (`kept_constant`); S15's table (its `build/s15/s3/edg-backend/bounds-table.md`, kept in `internal/pending/m5b-keep-written/b1/orch/q2017/`): no form verifies with a value that nobody saw. **The owner: "A"** (2026-12-27).

- **2018. A null pointer that the front end computed is taken at its word** (**unsound**, older than this row, in `main`; found by counsel's read of Commit 2, confirmed by runs). `int* f() CERASTES_ENSURES(r, r == nullptr) { return (int*)(sizeof(std::string) - 24); }` verifies; the binaries of g++ 16 and clang 21 (libstdc++) return `0x8`. `(&g + 1 == &h) ? &g : nullptr` verifies as null too, and clang's binary returns `&g` at `-O0` and `-O2`, g++'s at `-O0`. `Encoder::constant_value` answers "null" when the folded value of a constant of pointer type is 0, before it looks at the expression behind it. Record 0084 C1 (a) already says that this expression "is then what is judged". The programs: `internal/pending/m5b-keep-written/b1/orch/f0/`. (a) Half B closes it with its Commit 2 (only refuses more; the question needs no word for that: 2009); (b) a small session closes it on `main` first. Recommended: (a). **The owner: "A"** (2026-12-27).

- **2020. An address that the front end picked is taken at its word** (**unsound**, older than this row, in `main`; the sibling of 2018, found by the agent that closes it, confirmed by runs). `static int* p = (sizeof(std::string) == 24) ? &g : &h;` and `CERASTES_CHECK(p == &g)` in `main` verify, and so does the same as a member of a `static const` structure; the binaries of g++ 16 and clang 21 (libstdc++) hold `&h`. An address constant that is an initial value is read without a look at the expression behind it. The programs: `internal/pending/m5b-keep-written/b1/orch/f0/c2.cpp`, `c3.cpp`. (a) Half B closes it with its Commit 2, with 2018; (b) a small session on `main` first. Recommended: (a). **The owner: "A"** (2026-12-27).

- **2021. A null member of a `const` structure stays readable** (settled by the orchestrator, for the owner's review; the rule that closes 2018 would have refused a correct program that `main` verifies). `static const struct S s = {0, 1};` and `s.p == 0`: the front end folds the comparison's operand to a null pointer behind which the expression `s.p` stands. Accepted: a member path of a named `const` object with a constant initializer, where that member's own constant in the object's own list is a written null, or the list leaves the member out. Refused: the same with a computed null in the list, an element path (`T[1].p`), a `mutable` member.

- **2019. `sizeof` of a call in the size of a C++ array** (fails closed today: a correct program is refused; the owner's 2002 (a) and the plan's acceptance promise it, record 0084 C4 as filed took it back: "what the same operand is accepted as outside a bound", and there a call is `side_effect_not_evaluated`). `int b[sizeof(f(1)) / sizeof(int)];`. gcc 16 and clang 21 accept `sizeof(f(1))` without a warning (clang warns for `sizeof(x++)` only); nothing runs the call. (a) Keep the refusal; (b) accept it in an array's size only, where every callee is declared in a verified file, nothing names the C++ library, no type has a run-time size and no other effect stands there: no `expect:` line moves; (c) accept it wherever `sizeof` stands, C and C++, on the same conditions: records 0020 item 5 and 0024 are amended and one existing line goes (`static_assert_near_sizeof_call.c` L11, by reading). Recommended: (b). **The owner: "B"** (2026-12-27).
- **2022. Unary plus on an enumerator in C** (no wrong value found by Audit C's probes; found there). `c == +PEAR` between two enumerations is refused at the old pin, in C only, and accepted from the pin's commit on (EDG bug 0044 keeps the `+`): `+PEAR` is an `int`, in C++ it verifies in `main` already, gcc 16 and clang 21 give no warning, and a wrong claim over it is reported. `c == PEAR` stays refused, as the compilers warn there. (a) Accept it, with a must-verify and a must-fail test; (b) refuse it again in C. Recommended: (a). **The owner: "A"** (2026-12-27).

- **2023. One self-test of the harness states a limit that the new front end lifts** (an existing expectation, no `expect:` line; stricter afterwards). `EventsReaderTests.test_a_system_pragma_operators_operand_is_in_no_chain` pins that the event of a system header's `_Pragma` does not name the program's macro in its operand, so that the reader classes it "accepted" and only another gate refuses the program; its comment says "When the fork collects the chain after the operand, this expectation changes". With the pin of half B the chain names it and the reader says "refused as the program's own"; the program is refused with the same message as before. (a) Take the new text; (b) keep the old one, red. Recommended: (a). **The owner: "A"** (2026-12-27).

- **2024. The `expect:` lines of nine existing tests that the new front end changes** (fails closed: every program in them stays refused; measured on the pin commit's build, the same on Commit 2's development build). Causes: the front end keeps the expressions that it dropped (0035), computes `compare` as the compilers do (0036), warns at an attribute before `using enum` (0039). UE is `cerastes-unsupported_expression`.
  (1) `memory/negative/const_stat_reject_constant_dropped.cpp`: a `static_assert(g.x == 2)` in it is false now and hides its 13 lines: replaced by two files with all 13 units (`== 1`), 8 + 5 lines, all UE. (2) `scalar/negative/attr_dropped_using_enum_linkage.cpp`: two warnings more, L20 and L22. (3) `reject_constant_dropped_bound_wrong.cpp`: the front end's error `subscript_out_of_range` at L36 stands for its six lines; a new file (`reject_constant_dropped_compare_bound_wrong.cpp`, Commit 2) keeps the six units.
  (4) `reject_constant_dropped_converted_wrong.cpp`: L156 is `case_not_in_enumeration`, L239 is not reported beside the others. (5) `..._loop_wrong.cpp`: one line more, UE at L12. (6) `..._sizeof_wrong.cpp`: one more, `unsupported_declaration` at L12. (7) `reject_mode_query_dropped_bound_wrong.cpp`: UE at L15 for L13 and L14. (8) `reject_mode_query_names.cpp`: UE at L56 for L54 and L55; L69 and L73 are not reported beside the others. (9) `reject_statement_expression_dropped.cpp`: L20 for L19.
  Each unit that stops being reported in its file is refused when it stands alone, and moves to a file of its own (as built: not L54 and L55 of (8), one function that is refused as a whole at L56; the six units of (3) follow with Commit 2). (a) Take these lines; (b) leave named files as they are, red. Recommended: (a). **The owner: "A"** (2026-12-27).

- **2025. The length of a string that a system header's macro makes, in an array's size** (**unsound**, older than this row, in `main`; Audit E (Fable), B1; confirmed by runs). `char b[sizeof(XS(ATOMIC_FLAG_INIT))]; return sizeof(b);` (`XS` makes a string of its argument) verifies as 8, the binaries of g++ 16 and clang 21 return 6: the macro's text is libc++'s here and libstdc++'s there; the same with `NULL` (gcc 12, verified 11) and `offsetof`. The bytes of such a string are refused already (record 0075 item 10 (d)), only the length is not. *A further case, found while closing it, the same day:* with the program's own macros only, the front end counts the white space of a stringized argument otherwise than gcc and clang where a macro in it expands to nothing (`XS(+EMPTY +)`: 3 against 4 in both; 10 of 356 texts differ: `internal/pending/m5b-keep-written/b1/orch/auditE/ws/`); it verifies in `main` too and is closed with the same change. (a) Half B: the length gets the test of the bytes, with its Commit 2; (b) a small session on `main` first. Recommended: (a). **The owner: "A for both as well"** (2026-12-27).
  *A third case, found by session b2's comparison of lengths (2026-12-28), confirmed by runs, covered by the same answer (C++ only):* a raw string literal that goes on over a line's end inside a macro's definition (`#define M R"(a` / `b)"`): the front end stores the line's end as the two characters of `\n`, so that `char b[sizeof(M)]` has 5 elements for it and 4 in both binaries. Closed in the scan of the text, with 2029. Programs: `internal/pending/m5b-keep-written/b2/orch/rawmacro/`.
  *A fourth, the same day, confirmed by runs, C and C++:* bytes that are no UTF-8 in a `u8` literal behind a macro (`#define M u8"<C0 AF>"`): `sizeof(M)` as an array's size is 2 here and 3 in gcc's binary; clang refuses the file. Closed in the same place. Programs: `internal/pending/m5b-keep-written/b2/orch/badutf8/`.
- **2026. What stands under `sizeof`, `_Alignof` and `__typeof__` is never judged** (**unsound**, older, in `main`; Audit E, B2; confirmed by runs). The front end's *type* of the operand is taken, and compilers can see another one: `sizeof(*(1 ? (void*)(0 && a) : p))` verifies as 4, both compilers return 1 (they do not take `0 && a` for a null pointer constant); `sizeof(_Generic(<a bit-field>, unsigned int: (int)0, default: (long)0))` verifies as 4, gcc returns 8; `malloc(sizeof(_Generic(...)))` verifies and gcc's program writes 8 bytes into a block of 4 (address sanitizer). *Measured since (il-analyst-2, `internal/pending/m5b-keep-written/b1/tables/`):* the types of about 57,000 generated operands in the three compilers; beside the selections and the null pointer constants, `__typeof__(*u8"a") x = -1;` in C23 is `char` here and `unsigned char` in both compilers (a program verifies with -1 whose binaries return 1; every evaluated use of such a string is refused). And inside a function the front end keeps only the *type* for a `sizeof` in a local enumeration or structure, which cannot be told from a written type. (a) Half B judges the operand as it judges code, its value and checks dropped, in a commit of its own behind Commit 2, with its own audit: a `_Generic`, a selection and a computed null pointer are refused there as elsewhere; ordinary operands stay; (b) a session of its own later, the hole stated until then. Recommended: (a). **The owner: "A for both as well"** (2026-12-27).
  *Another, of question 1617's kind (a type of the C++ library that is no class), found by session b2's tests, confirmed by runs:* `__underlying_type(std::memory_order) x = 0; return pick(x);` over `pick(int)` and `pick(unsigned)` verifies with the second and the binaries of g++ 16 and clang 21 call the first (clang with libc++ calls the second); `std::underlying_type_t<std::memory_order>` too. Closed with C7. Programs: `internal/pending/m5b-keep-written/b2/orch/underlying/`.
  *Three more, found by Audit T (Fable) on the first build of C7, confirmed by runs, C:* a `const` object behind `typedef __typeof__(*gp) T;` once `cerastes_old` reads an object of the type; a deduced local in a statement expression under `sizeof`; `sizeof(_Atomic(struct S3))`, 4 here and in clang, 3 in gcc. Closed with C7. Programs: `internal/pending/m5b-keep-written/b2/orch/auditT/`.
  *And four by the re-read T2 (Opus), confirmed by runs, C:* `__typeof__(cerastes_old(*gp)) x` in code, a program macro that writes the shape of `cerastes_old` twice, `sizeof(__typeof__(cerastes_unfolding(1, g)))` over an array (8 here, 12 in both), an overload of `<tgmath.h>` picked by an operand that C7 did not ask (4 here, 16 in both). Closed with C7. Programs: `internal/pending/m5b-keep-written/b2/orch/auditT2/`.
  *And one from the C++ library row's audit of the same day, confirmed by runs, C++:* `std::conditional_t<(sizeof(std::string) == 24), int, long>{}`, evaluated or under `decltype`: the front end keeps no name of the type in `T{}`, and the overload `pick(int)` verifies where both compilers call `pick(long)`. Closed with C7. Programs: `internal/pending/m5b-keep-written/b2/orch/tbrace/`.
  *And one more in C, confirmed by runs:* `__alignof__(Fn)` over a function type `Fn` verifies as 1; clang's binary returns 4 (gcc's 1). Closed with C7. Programs: `internal/pending/m5b-keep-written/b2/orch/alignfn/`.
  *A further case, found by session b2's comparison (2026-12-28), confirmed by runs, covered by the same answer:* in C++ `int x = 1; decltype(__extension__ x) y = x; y = 5; return x;` verifies as 1, and both binaries return 5 (a member `s.m` too; `decltype(auto) y = __extension__ x;`: clang alone returns 5). Programs: `internal/pending/m5b-keep-written/b2/orch/ext/`.
- **2027. Ten predefined macros differ between gcc and the front end** (**unsound**, older, in `main`; Audit E, B3; confirmed by a run). `__INT_FAST16_MAX__` and `__INT_FAST32_MAX__`, their `UINT` and `_WIDTH__` kin and the four `__[U]INT_FAST{16,32}_TYPE__`: `return __INT_FAST16_MAX__;` verifies as 32767, gcc's binary returns 2^63 - 1. Record 0011 item 4 refuses such macros by a list, and these ten are not on it. The auditor compared all macros of the two compilers: no other common one is missing. (a) Half B puts them on the list, with Commit 2; (b) later. Recommended: (a). **The owner: "2027. A"** (2026-12-27).

- **2028. Two counts in a driver self-test** (no soundness content; an existing expectation in `src/driver`, which is closed to this row). `src/driver/selftest.cpp`, `test_config_macros`, says that the list of refused configuration macros holds 213 names, 25 of them of the compiler. Question 2027 adds ten: 223 and 35. (a) Change the two numbers with the list; (b) keep them, red. Recommended: (a). **The owner: "a"** (2026-12-27).

- **2029. A string or character literal that touches a macro's name, in C++** (**unsound**, older than this row, in `main`; re-read E2 (Opus), B1; confirmed by runs). `"%"PRId64` or `"k"__sep` without a space: the front end reads one token, a literal with a user-defined suffix, as C++11 says; g++ 16 warns (`-Wliteral-suffix`), ends the literal and expands the macro; clang 21 refuses it or reads it as the front end does. `return PICK("k"__sep);` with `#define __sep , 7,` verifies as 3 and returns 7 in g++'s binary; `char b[sizeof(XS("%"PRId64))]` has 10 bytes here and 11 there. C is not affected. The fix refuses such a literal in C++ (`ambiguous_source_text`, `src/backend/pp_scan.cpp`), after a generated comparison of touching tokens for the three compilers. (a) Half B closes it, in its next session with 2026, in a commit of its own; (b) tonight, behind Commit 2; (c) S18, which edits that file now. Recommended: (a). **The owner: "A"** (2026-12-27).

- **2030. One more small addition to the EDG fork, for 2026** (fails closed either way; for half B's next session, which builds 2026). Inside a function the front end keeps only the type of a `sizeof` or `_Alignof` operand in a local enumeration, in a local structure (bound, bit-field width, `alignas`, `static_assert`, a default member initializer) and in a parameter of a block-scope prototype: such a constant cannot be told from `sizeof(int)`. (a) The fork keeps the operand there, as it does for the bounds of a function (one commit with its test, the suites, an audit, a pin move, your push); (b) cerastes refuses every `sizeof` in these places, `enum { N = sizeof(int) };` in a function with it. Recommended: (a). **The owner: "A and a"** (2026-12-27, to 2032 and 2030).

- **2031. May half B's Commits 1 and 2 go into `main` before half B is finished, with a joint full check tonight?** (no soundness content in the choice; it decides how long eight kinds of wrong verification stay in `main`). The plan has one full check, at half B's end, which is a later session (2026, 2029, Commit 3). S18's session 2 runs a full check tonight, between 04:00Z and 08:00Z by its estimate, and offers a joint one. (a) Yes: Commit 2, then the merge with S15's and M4.5e3's work (`f7956220ce`) and its proof, S18 takes the branch into its tree, one check for both; half B's end gets another; (b) no: they wait for half B's end, as planned. Recommended: (a), if Commit 2 is in time; else (b). **The owner: "yes"** (2026-12-27): (a).

- **2032. A name that only one of the two C++ libraries defines as a macro** (**unsound**, older than this row, in `main`, C++ only; re-read E3 (Opus), B1; confirmed by runs). After `#include <string>`, `LC_ALL` is a macro with libstdc++ and none with libc++, which cerastes reads: `#ifdef LC_ALL` takes the other arm (a function verifies with 2, the binaries of g++ 16 and clang 21 return 1; clang with `-stdlib=libc++` returns 2), and `char b[sizeof(XS(LC_ALL))]` has 7 bytes here and 2 there. Between 10 and 320 such public names a header (`NULL` and `EXIT_FAILURE` behind `<cmath>`, `errno` values behind `<stdexcept>`), more the other way. Record 0011's group H holds some of them; its comparison missed what arrives through other headers. (a) The C++ library row closes it (record 0083, planned: cerastes then reads the library that its success line names, libstdc++ on Linux, which removes the cause for a build with that library; between two versions of libstdc++ names differ too, 457 between 15 and 16 by that row's count, and the success line states which one was read); stated in the handoff and on the page until then; (b) half B's next session lists the names, several hundred a direction, as a stopgap. Recommended: (a). **The owner: "A and a"** (2026-12-27, to 2032 and 2030).

- **2033. An enumerator of a C++ library's header as an index into a `const` table** (**unsound**; in `main` for a member array, wider on S15's branch and in the merge with it; re-read E4 (Opus), B1; confirmed by runs). `constexpr B b = {{7, 1, 7}}; constexpr int x = b.a[std::regex_constants::error_collate];` verifies as 1; the binaries of g++ 16 and clang 21 return 7: `error_collate` is 1 in libc++ and 0 in libstdc++. A system file's enumerator is refused as a value (record 0018), and the readers of an index did not ask. An array's size (`int a[error_collate];`: 4 bytes here, none in the binaries) and a `case` label (`case T[error_collate]:`) took one too, in `main` and in half B's Commit 2 (`c64f820526`), which must not be used without the merge. (a) Closed in the merge for the joint check of 2026-12-27 (it only refuses); (b) later. Recommended, and being built: (a). **The owner: "A"** (2026-12-27).

## M5b keep-written, half B, session b2 (2026-12-28): questions 2034 on

- **2034. `decltype(__real__ x)` in C++** (**unsound**, older than this row, in `main`; found by this session's type comparison, confirmed by runs). `__real__` gives the real part of a complex number; over an ordinary `int` it is just the value. `int x = 1; decltype(__real__ x) y = x; y = 5; return x;` verifies as 1 and both binaries return 5: for g++ and clang++ `__real__ x` is no plain name, so `y` is a reference to `x`; the front end drops the word and leaves no trace of it (a member `s.m` too; `decltype(auto) y = __real__ x;`: clang alone). Complex numbers are refused everywhere, no test and no header of ours uses the word. (a) Refuse the four words `__real__`, `__real`, `__imag__`, `__imag` in the text of verified code, C and C++, where `__generic` is refused already (one place in `src/driver/two_readings.cpp`, with its self-test: `src/driver` is closed to this row by the plan, and your 2016 opened it for `__generic` alone); the price: `int y = __real__ x;` over an `int`, which verifies today and is right, is refused. (b) The EDG fork leaves a mark at the word, and only `decltype` over it is refused: keeps that form, a further change of the fork with its test. (c) Stated as a known gap. Recommended: (a). **The owner: "A"** (2026-12-28). Programs: `internal/pending/m5b-keep-written/b2/orch/real/`.

- **2035. Five existing tests pin refusals that this session lifts** (fails closed today: correct programs are refused; an existing `expect:` line changes on the owner's word alone). Last session wrote them on purpose as pins of forms "refused although right", with this session as their home. (1), (2) `scalar/negative/reject_static_assert_system_enumerator.c` and `.cpp`: a `static_assert` over a system header's enumerator (`PTHREAD_CREATE_JOINABLE == 0`), which record 0024 item 3 skips. (3) `scalar/negative/reject_constant_prefixed_length_wrong.cpp`: the length of `u8"ab"`, `L"ab"`, `R"(ab)"` and of a literal with a trigraph's spelling in an array's size. (4) `memory/negative/reject_const_path_left_out_wrong.cpp`: a copy of a part that a `const` table's list leaves out. (5) `memory/negative/reject_const_path_element_address_wrong.cpp`: an address read from an element of a `const` table. (a) Each may change, to exactly what the final build gives, and only where the program's contract is right and it verifies, or a wrong contract is reported by a verification error at its line; a file that then verifies moves out of `negative/`; a form that is not lifted keeps its test as it is; (b) named ones stay refused. Recommended: (a). **The owner: "A"** (2026-12-28).

- **2036. Two more ways by which the front end passes by a header that a compiler reads** (**unsound**, older than this row, in `main`, both contrived; Audit G (Opus) on the fix of 2143, confirmed by runs of mine: base and the new build say "verified", the programs of gcc 16 and clang 21 return the other value). *(A) A header that cannot be opened.* The front end opens a header by an absolute name made from the working directory; where that fails for any reason but "not there", it goes on to the next directory in silence. In a working directory whose parent is closed to the user (mode 000, entered before), or whose path is longer than 4096 bytes, the compilers open `d1/n.h` by its relative name, and the front end reads `d2/n.h`. *(B) A header without a suffix.* For `#include <foo>` the front end also tries `foo.stdh` in each directory (`DEFAULT_INCLUDE_FILE_SUFFIX_LIST`), so that a `d1/foo.stdh` is read before `d2/foo`; no other compiler does that. (a) Close both now; each only refuses or reads what the compilers read: (A) in the fork commit of 2143, whose suites run again anyway: only "not there", "a part of the path is no directory" and "a directory" are passed by, every other failure is an error; (B) one option in the driver's command line, `--incl_suffixes=::`, in `src/driver/verify_main.cpp`, with a test (`src/driver` is closed to this row by the plan: your word opens it for this line). (b) (A) now, (B) by the C++ library row, which edits that file. (c) Both stated as known gaps. Recommended: (a). **The owner: "A"** (2026-12-28). *Afterwards:* (B) needed nothing here: the C++ library row's Commit 3 (`120f214fec`, question 2129) passes that very option already, and both programs are reported on its tree; it reaches `main` with that row's joined tree. Programs: `internal/pending/m5b-keep-written/b2/orch/passedby/`.

- **2037. One existing test is refused one line earlier, for another reason** (fails closed: the program is refused before and after; an existing `expect:` line changes on the owner's word alone). `annotations/negative/own_text_false_include_raw_string.cpp` (S18, question 842) holds a raw string literal that goes over two lines' ends inside a `#define`; the new rule for the third case of 2025 refuses exactly that, at line 7 (`ambiguous_source_text`), and the older report at line 8 (`unsupported_annotation`: whether a line is a directive depends on how a literal above it is read) is not reached any more. (a) The line becomes `cerastes-ambiguous_source_text @ L7`, and a new test keeps the older rule pinned with a raw literal that stays on one line, if such a program reaches it; (b) the test's program changes so that its raw literal stays on one line, its line kept; (c) the new report is given behind the older one: about 20 lines in the driver and the encoder, for one test. Recommended: (a). **The owner: "Yes"** (2026-12-28): (a).

- **2038. Two older holes in C++ where the front end and a compiler give a number another type** (**unsound**, both in `main`, confirmed by runs; found by Audit B (Opus) of this session). *(A) A decimal number from 9223372036854775808 on, without a `u`:* g++ 16 gives it the type `__int128`, clang 21 and the front end `unsigned long long`. `return ~9223372036854775808 > 0 ? 1 : 0;` verifies as 1 and g++'s program returns 0; `sizeof(9223372036854775808)` verifies as 8 and is 16 there. In C the front end refuses such a number already. *(B) An overload picked by a zero that is not written as `0`:* with `int g(int *p, int k);` and `int g(unsigned short p, long k);` the call `g(int{}, 1)` verifies with the first and clang's program calls the second; `g((long)0, 1)` verifies with the second and g++'s program calls the first. Compilers disagree which zeros are null pointers (`int()`, `int{}`, `long{}`, `(long)0`; of 6,538 generated overload sets only these differed). (a) Close both now; each only refuses: (A) the number is refused in C++ as in C, with "write a `u` behind it"; (B) a call of an overloaded function with such a zero as an argument is refused, "write `0` or `nullptr`". (b) A session of its own later; stated as known gaps on the page until then. (c) (A) now, (B) later. Recommended: (a); a few dozen lines, with tests, read by the audit that reads this session's last fixes anyway. **The owner: "A"** (2026-12-28). *Built with (A), found by its comparison and confirmed by runs:* the same with the suffix `z` in any base (`0x8000000000000000z > 0`: unsigned for clang and the front end, signed for g++). *Found by the re-read B2 beside (B), confirmed by runs, closed with it:* a string literal (`g("ab")` over `char *` and `bool`: 1 here and in g++, 4 in clang) and a braced list (`g({{{1}}}, 1)` over two structures) pick different overloads too. Record 0084 C8 has the whole rule. Programs: `internal/pending/m5b-keep-written/b2/orch/auditB/`, `auditB2/`.

- **2039. A contract written a second time in other words that fold to the same value** (settled by the orchestrator, fail closed, for the owner's review; an older gap, found by the re-read of the fork's change, confirmed by a run). A function may carry its contract on a header's declaration and again on its definition, and the front end checks that the two are the same (record 0006 item 6). It compared folded constants by their value alone and dropped the second text: `ENSURES(r, r == (int)sizeof(int))` on the declaration and `ENSURES(r, r == (int)sizeof(*(1 ? (void *)(0 && n) : (int *)0)))` on the definition verified, though the second says `r == 1` for both compilers. What is proved is the first contract, so no caller was misled; the second was judged by nobody. (a) The fork compares what was written: contracts whose constants are written differently are the mismatch error that exists already (`r <= 2 * 50` against `r <= 100` too: write the same text); (b) the fork keeps the second text and cerastes judges it: more code for the same end; (c) stated. *First taken: (a).* Its re-read (F4) found two crashes and three roads on which a different text still passed for the same (a typedef's contract, a `u8` string, a template argument). **Taken in its place: (b):** the fork keeps the later declaration's contract on that declaration, the comparison stays as it was (`r <= 0x64` against `r <= 100` is the same contract, as before; `2 * 50` against `100` is a mismatch, as before: measured by the test agent), and cerastes judges the later text: what it does not judge there is refused, "write the contract once".

- **2040. The headers that each compiler brings itself** (**unsound**, older than this row, in `main`, C and C++; found by the re-read T3 (Opus), confirmed by runs). GCC and Clang each have a copy of their own of `<stddef.h>`, `<limits.h>`, `<stdatomic.h>`, `<xmmintrin.h>`, `<cpuid.h>` and some more; cerastes reads Clang's. Their macros differ: *(1) a name that one copy alone defines:* `#ifdef _SIZE_T_DEFINED` behind `<stdlib.h>` takes the `#else` arm here and in Clang, the other in GCC (verified with 2; GCC's program returns 1); `INT32_MAX` behind `<stdatomic.h>` alone the other way round. *(2) another value or type:* `bit_PKU` of `<cpuid.h>` is 4 here and in Clang, 8 in GCC; 25 constants of `<xmmintrin.h>` and its neighbours (`_MM_ROUND_MASK`, `_MM_EXCEPT_INVALID` ...) are `unsigned` here and `int` in GCC, which shows in `__typeof__`, in `auto` and in the choice of an overload. It is the kind of question 2032 (two C++ libraries), one level lower. (a) **The C++ library row closes it** (live; it edits the list of such macros, `config_macros.cpp`, today and measures the names that differ for its question 2135): the measurement takes in the compilers' own headers, in C too, and the names that differ are refused in `#if`, `#ifdef` and in code; until then the page states it as a known gap. (b) This session: the 25 constants and `bit_PKU` go on the list now (a few lines and the two counts of a self-test, as in 2028), the names of (1) in the C++ library row. (c) A session of its own. Recommended: (a). **The owner: "A since the agent is available. Make sure you communicate this change to them"** (2026-12-28): (a), told to that session the same hour. Programs: `internal/pending/m5b-keep-written/b2/orch/auditT3/`; the lists: `auditor-report-t3.md` there.

- **2041. A function of the C library that only one C++ library's headers declare** (**unsound**, older than this row, in `main`, C++; found by the re-read B2 (Opus), confirmed by runs). With `#include <stdexcept>` and the program's own `int toupper(long c);` the call `toupper(1)` verifies as the program's function; libstdc++'s `<stdexcept>` brings in `<ctype.h>`, whose `int toupper(int)` fits better, and both binaries call that one. It is question 1617's kind (two C++ libraries), for functions. (a) **The C++ library row's switch closes it:** tried, with `--stdlib=libstdc++` cerastes refuses the program, and that library becomes Linux's default in the row's session 2, which runs today; this program and three others join its tests (`g(std::streamoff{})` and its kin); stated on the page until then. (b) A rule here: an unqualified call of a function that shares its name with one of the C library is refused in C++. Recommended: (a). **The owner: "A"** (2026-12-28). Program: `internal/pending/m5b-keep-written/b2/orch/libeval/`.

- **2042. Clang keeps `__attribute__((noreturn))` in a function's type** (**unsound** for a clang build, older than this row, in `main`, C++ only; found by the C++ library session and by this session's test agent, confirmed by runs). `std::is_same<decltype(&ex), decltype(&ey)>` for a function with the attribute and one without is false in clang++ and true in g++ and in the front end, so a type that a template of the library picks by it is another one: `std::conjunction<std::is_same<decltype(&ex), decltype(&ey)>, std::allocator<long>>::value_type` is `long` here and in g++, `bool` in clang++; `pk(t)` over it verified as 1, clang's binary returns 0. glibc's `abort` has the attribute, so a program needs none of its own. `[[noreturn]]` makes no difference; in C the forms that would show it are refused. (a) **The C++ library row's session, which runs today and closes the same difference in `noexcept(...)` (2155), closes this with it:** in C++, a function that has the attribute is refused as the operand of `decltype` or `__typeof__` and wherever its type becomes a template argument, stated on the page until then; (b) this session builds it before its last commits: a third rule on the evening of the joint check; (c) stated only, until templates are read (M5). Recommended: (a). **The owner: "A, communicate this requirement to that agent"** (2026-12-28); told to that session at once. Programs: `internal/pending/m5b-keep-written/b2/orch/noreturn/`.

- **2043. A template argument written out on one of `<cerastes.h>`'s own templates** (**unsound**, older than this row, in `main`, C++, both libraries; found by the second round of re-read Y, confirmed by a full proof). In a contract, `cerastes::old<std::remove_const<decltype(hh(int{}, 1))>::type>(n)` verifies as the parameter's entry value; the front end and g++ read the argument as `int`, clang++ as `char`, so that for clang++ the contract says something else (`f(300)` breaks it). The IL keeps the instance (`old<int>`), not what was written. Nobody has to write such an argument: `cerastes_old(n)` and `cerastes::old(n)` deduce it; only `cerastes::seq<T>` needs one, where `T` is a type's name in every test. (a) **The next session that works on C++ contracts closes it:** an argument list that is written out is refused on every function template of `<cerastes.h>` (the front end has a flag for it, `expl_template_arg_list_used`), and `cerastes::seq<..>` takes the name of a fundamental type or a plain typedef only; until then it is stated on the page. (b) This session builds it tonight: a new rule after its time, with its own audit, in the hours before the joint check. (c) Stated only. Recommended: (a), by the C++ library row's next session, which has the scan of template arguments. **The owner: "A"** (2026-12-28). Programs: `internal/pending/m5b-keep-written/b2/orch/oldarg/w6.cpp`, and `later3.cpp` there, the same root in a contract written twice: `std::add_const<T>::type` as a function pointer's parameter, whose outermost `const` the front end takes off and the trait's name with it (3 of the C++ library session's 599 spellings are left after Commit 5).

## S15 session 2 (2026-12-26): questions 1526 on

- **1526. Three tests that pin the refusal of a `const` function pointer of static storage** (asked in the session, 13:34 New York time; fail closed: each refuses a correct program). Record 0078 item 4 makes such an object a read-only block; the plan had listed the three as "survey". `fnptr_cell_reject_const_global.c` and `fnptr_cell_reject_const_static_local.c` measured `verified` in C23 and C++20 (`internal/pending/s15/s2/t-f-g1.md`); `fnptr_cell_reject_const_struct_global.c` belongs to Part G2. (a) All three become `verified`, the first two with Commit 3, the third with Commit 4 and only if it measures exactly that in both modes (recommended); (b) the first two only, the third asked again; (c) none, and `const` function pointers of static storage stay refused by a rule of their own. **The owner: "A".**
- **1527. One more pin of a `const` structure of static storage** (asked in the session, about 14:08 New York time, before it blocked; fail closed: a correct program is refused). `fnptr_cell_reject_const_struct_local.c` line 29, `static const struct ops b = {inc, 0};` in a function: the local form of 1526's third file; 1521 had left this line refused until static storage came. (a) It becomes `verified` with Commit 4 if it measures exactly that in both modes (recommended); (b) it stays refused by a rule of its own. **The owner: "A".**
- **1528. Lending a whole structure is exponential in its members. When is it repaired?** Fail closed: no wrong program verifies. A function with `cerastes_reads(*p)` over a structure, called with a structure of n scalar members, makes the Viper text grow about 4.5 times with each member: 25 KB at two, 394 KB at four (9 s), 1.8 MB at five (33 s), 8 MB at six (exit status 3 after 145 s), 162 MB at eight. It is older than S15 (measured on the pin move's Commit 1 too) and concerns every structure, `const` or not. The cause is one helper of the lowering that writes its operand twice for each member; the way out for a user is on the page (name the members that the function reads: ten members take 4 s). (a) **In M4.8 (recommended, the default; the entry is in `internal/notes/m4.8.md`, "From S15 session 2"):** the repair is small, but it changes the Viper of every program that lends a structure whole, so it wants a comparison and a check of its own. (b) A side session now, about half a day with its full check. (c) Leave it: the page says what to write. **The owner, 2026-12-27, in S15's session 3: "Follow recommendation for all 3": (a), M4.8.**
- **1529. May the address of a `const` object be given to a parameter whose only atom is `cerastes_live`?** Not fail closed: it accepts more than you approved. No wrong program is known (Audit G's probe `lv01.c`: seven shapes of the argument, and a false claim behind each is still reported). Example: `int touch(const int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(r, cerastes_live(p));` called as `touch(&LIMIT)`. The text you approved for record 0078 item 4 says "a parameter with a `reads` atom or none"; what is built accepts `cerastes_live(p)` too, because the callee gets a share of the object's lifetime and nothing else, and one that keeps it is reported. (a) **Keep it, and the record's text says so (recommended, the default: it is built and tested).** (b) Refuse it: a small change of the encoder and new `expect:` lines for a few of this session's own tests (`const_stat_scalar_keep_live.c` for one), and a function that only asks whether a pointer is alive could not be given a `const` object. **The owner, 2026-12-27, with 1528: (a), kept as built; record 0078 item 4 says so.**
- **1531. The joint full check of `ce3b20c69d`, not green for one run at its time limit** (no soundness content: 1 of 42,380 runs reached Silicon's time limit, none gave a wrong verdict). (a) Accept it; (b) another full check first. **The owner: "I accept the joint check that failed"** (2026-12-27, about 14:11Z, to half B's session of M5b keep-written; to the C++ library row's session: "accept the full check, half b is currently running so you may communicate with it"): (a), so half B starts. He had been told by the second session that M4.5e3's check lost the same test again (question 1978; the test's repair is `fceea164a0`).
  **Answered, 2026-12-27, (a)**, as M4.5e1f's session reports (it brought `main` to `fceea164a0` on his word at 14:14Z). The same session reports its question **1920, answered (a)**: M4.5e1f's session 2 waits until S15's sessions 3 to 5 are in `main`.
- **1530. A C++ array bound over a `constexpr` structure's member** (`int sizes[cfg.n];`; settled narrower at the merge with the pin move, for the owner's review; fail closed: a correct program is refused). Commit 4 had accepted it; the pin move's closed list of bounds (questions 1607 to 1609, record 0020's amendment) names literals, enumerators, named constants, `const` locals over those, `sizeof`, arithmetic and casts. (a) The list stays; four of this session's new tests use another bound and one pins the refusal (**taken**: the list is a soundness rule of another row, written the same day after three audits); (b) add a member of a `constexpr` structure of static storage whose initializer has been read: about 20 lines and a must-fail test, the exact conditions in `internal/pending/s15/s2/edg-backend-d-report-1.md`, "Option A" (edg-backend-d's recommendation). A `static const int n = 8;` or an enumerator as the bound verifies.

## S15 session 3 (2026-12-27): questions 1532 to 1539; 1532 to 1535 and 1538 answered by the owner, 1536, 1537 and 1539 settled without him, for his review

- **1532. 21 existing tests and 14 cases of the VIR self-test pin refusals that Parts A and Z lift** (fail closed: each refuses a correct program; asked before the code, 09:12 and again 09:20 New York). (a) Yes, each test only at exactly the outcome listed for it, in every mode it runs in; the self-test cases keep their names and pin a neighbouring shape that stays refused (recommended); (b) ask again with the measured table; (c) name the forms that stay refused. **The owner: "1532 a".** Seven of the 21 outcomes were predicted wrongly: 1535. The table as measured: `internal/pending/s15/s3/t-f-a.md`.
- **1533. The size of an array can follow the spelling of the file's path** (`char a[sizeof(__FILE__)]`; **unsound**, older, in `main`): the same question as 2011 of the session "keep what was written", which the owner had answered ("A": its half B closes it, record 0084 C3); asked a second time by mistake. **The owner here: "a"**, the same. New here, with programs sent to that session: C23, a `static` bound, `__BASE_FILE__`, `__FILE_NAME__`, a macro over `__FILE__`, `sizeof(char[sizeof(__FILE__)])` as a value.
- **1534. In C, a matrix that is not `const`, handed to a `const int m[][3]` parameter, is refused. Where is that repaired?** Fail closed: a correct program is refused at its line. `int sum(const int m[][3], int n);` and `int a[2][3]; ... sum(a, 2);`: the front end warns (#167, argument types incompatible) as C before C23 has it, and cerastes makes that warning an error (record 0032 item 3); gcc and clang accept the call, C23 allows it, and in C++ cerastes accepts it too. The front end's rule is older; the parameter itself is accepted only since this session. The way out for a user is a written cast, `(const int (*)[3])a`. (a) **In M8, by a change in the EDG fork (recommended, the default):** the front end should not warn in C23 mode; a small change with its test. (b) The driver keeps the warning and cerastes's encoder judges this one conversion: no fork change, but a second place that decides what a conversion may do. With (a) or (b) `tests/memory/negative/const_arr_reject_row_param_mutable.c` becomes a positive (one `expect:` change, your word). (c) Leave it: the page names the cast. **The owner, 2026-12-27, with 1528: (a), M8.**
- **1535. Seven of 1532's 21 tests did not have the outcome that the orchestrator had predicted** (fail closed; asked at 10:40 New York, before it blocked). Six (`const_array_reject_{bool,enum,typedef,struct_elem,matrix,no_initializer}.c`) hold no function, so the accepted file ends in "nothing to verify" (exit status 2); `array_rows_reject_const.c` reports `lifetime` and `null-dereference` at its three stores, not `permission`, as the same file without `const` does. (a) Each of the six gets one function that reads the array and becomes `verified`, and its `frontend-warning` line goes; `array_rows_reject_const.c` keeps its program and takes the six measured lines (recommended); (b) delete the six; (c) keep some forms refused. **The owner: "a".** The longer header moved that file's three statements from lines 14, 19 and 24 to 16, 21 and 26 (told to him).
- **1536. What may an element structure of a `const` array hold?** (settled by the orchestrator before the code, inside the text of record 0078 item 7, which says "structures"; for his review.) Built: scalars of every kind, callbacks, one nested structure, and one-dimensional arrays of integers, characters, `bool`, enumerations and pointers. Refused, each with a pin and a home in M8: a matrix, an array of structures or an array of callbacks inside an element; an array of three dimensions. No soundness content: what is not built is refused at its line.
- **1537. Three points of the last lint audit (AL2) are not fixed in this session** (settled by the orchestrator with counsel; for his review). The lint is the second net over cerastes's own output and decides no verdict. Two points: a wrong row in a contract's well-formedness method lints clean; a wrong program could pass only if the lowering were at fault too. The third refuses a correct text that no test has. Fixing them would have cost about two hours of whole suites and moved the joint check; they open session 4 (`internal/notes/m4.8.md`, "From S15 session 3").
- **1538. May the orchestrator move the local `main` to `s15` after the joint full check, and what if the check is red only by time limits?** Asked at 17:10 and 17:31 New York, when the first run had been lost (`tests/memory/pred_addr_two.c`, C++20, 300 s, while clang4's load average stood above 2,000 for other people's builds; alone it verifies in 53 s). **The owner: "Yes. And i'm ok with accepting a red run where the only failures are timeouts like before"** ("before": 1531 and 1978: no wrong verdict, every lost run passes alone). Not covered: any other failure, and a push. **Overtaken an hour later by 1539.**
- **1539. `s15` does not go into `main` by itself, whatever its check says** (**unsound**; found by the session "keep what was written", its question 2033, confirmed here by 19 programs; settled by the orchestrator the fail-closed way, told to the owner at 18:35 New York). A C++ table read with an index that is an enumerator of a system header's enumeration (`constexpr int x = m[0][std::regex_constants::error_collate];`: 1 in libc++, which cerastes reads, 0 in libstdc++, which a Linux build links) verifies with an element that the binary does not take. New with Commit 5: a matrix, an array of structures, an array of `bool`, also as a `case` label and in a `static_assert`. Older, in `main` too: a one-dimensional array of `int`, a member array of a `const` structure. Refused already: such an enumerator as a value inside a table, tables of pointers and callbacks, `sizeof(std::string)` in the index. That session's merge with `f7956220ce` refuses all of them at every reader; the row goes into `main` with the joint check of that tree. Programs: `internal/pending/s15/s3/sysenum/`.

## The planning of M4.5e1f (2026-12-26): questions 1900 to 1904, answered by the owner in the planning's dialog and with the plan; 1905 to 1915 settled by the planner, for his review

The plan: `.claude/plans/m4-5e1f-range-call-rows.md`. The facts: `internal/pending/m4.5e1f/planning/` (`spikes.md`, three surveys, `cold-read.md`). The owner's opening words: "Make a plan for M4.5e1f", which answered the question on this row that the planning of S18 had left open on the branch `s18` (its 1705: build it after S15, send it to M8, or order D only).

- **1900. How far the fix of question 238 reaches** (fails closed: a correct program is refused with `permission`). After a callee kept part of one element's read share (`requires reads(*x)`, `ensures live(x)`), a later use of the whole range is refused, because the share is measured on the first element. Options: every read lend at a call (recommended; a loop or a structure copy after the keeping call stay false alarms, pinned, M8; 1 session, likely 2); calls and structure copies; calls, copies and loops (the loops in a second session after S15's close, because S15 works in `loop()`; 2 sessions, likely 3); scalar `reads_range` only. **The owner: "Calls, copies and loops".**
- **1901. Order D** (question 242; no soundness content). A function that forwards one element more than it owns fails two rows at the call; over structures and rows their texts differ and the user sees two `permission` errors for one mistake. Order D writes an owned range's marked rows before its shape row: one error; it reorders rows in the Viper of about 720 emitted programs and takes four tests from two `expect:` lines to one. Options: build it (recommended); do not build it. **The owner: "Build it".**
- **1902. Question 394** (fails closed). A function that owns `*p` and `*y` calls a declared `int *pick(int *a)` whose contract keeps `owns(*a)` and returns `owns(*r)`, and cannot then give `owns(*p)` back. It still reproduces (the planning's `q394/`, also for a plain `int *p`); its cause is the liveness amount a call lends, not the range rows. Options: re-run and pin it, its fix M8's (recommended); diagnose and fix it here (unspiked, half a session to one more). **The owner: "Re-run and pin; fix in M8".**
- **1903. Spikes at planning.** About 30 Silicon runs on emitted Viper edited by script, in the scratchpad, two at a time beside two live sessions. **The owner: "Run them now".** They ran (41 runs with the loop, copy, one-statement and consistency probes; `spikes.md`).
- **1904. The `expect:` changes** (invariant 1), approved by the owner with the plan, each only with the outcome its §2 lists: F1 and F2 (two pins of 238 verify and leave `negative/`), F3 (`permission @ L29` becomes `lifetime @ L30`), F4 to F7 (two `permission` lines at one call become one, under order D), and ten self-test cases that pin the same false alarm (four in session 1: one verifies, three report `lifetime` at a scope exit; six in session 2: `permission` moves from the loop to the function's return). The ten were read, not run. Any other change is a stop.
- **1905. The least statement is written only in a function that holds a keeping call** (fails closed both ways: the statement where it is not needed is sound, the first slot where the least was needed is today's false alarm). The alternative, the statement at every read lend, changes the Viper of 1,273 emitted programs, 823 of them over strings, with their times at risk, and puts the encoder's one `inhale` into most of the corpus.
- **1906. Its locals are declared in place, with counters of their own** (`lm__<n>`, `lw__<n>`): fresh at each entry into the enclosing braces by Silver's and Silicon's sources; no `t__<n>` is renumbered (self-test cases pin those numbers).
- **1907. One `inhale` holds bound and witness** (two were spiked too: the same verdicts and times): one statement, one state, one tag, and `emit.cpp` composes both from one set of parts.
- **1908. The first-slot rows stay** (a slot held at `none` then fails at `none < amount` with the same text): fewer changed lines.
- **1909. Dispatchers and kept-walk steps keep the first slot** (fails closed; M8): no keeping call precedes a lend inside a dispatcher, and the lint refuses every `inhale` in both today.
- **1910. Read-only blocks (`const` arrays, literals held by a function) wait for session 2** (fails closed until then, pinned): S15's sessions 2 to 5 work in that lowering and in the lint's `ro_*` rules.
- **1911. A keeping call inside a loop's body stays a false alarm** (M8): the back edge cannot hold one share.
- **1912. The base is `main`, beside S15 and the pin move** (the plan's §1, by function; a trial merge before each cut). The planning's commit is on the branch `m4.5e1f`, not on `main`: a planning session of MA A2 was live in the main checkout with uncommitted edits to the handoff's lines, and it had taken record 0080, so this row's record is **0081**.
- **1913. The allow-list entry for `inhale` and the lint's rule land in the commit that emits the first statement:** the text rule accepts any tagged `inhale` today, `inhale false` included, and the token table is the only barrier.
- **1914. Literal lends are unchanged** (their amount takes the liveness cell only).
- **1915. Under order D the length-fact rows of an aggregate range stay where they are** (the spike moved the marked rows alone).

## M4.5e1f session 1 (2026-12-26 and 27): questions 1916 to 1919; 1916 and 1918 answered by the owner, 1917 settled by the plan's table and 1919 by it and the 15-minute rule, both for his review

- **1916. A test that session 2's loops would make verify, in no approved list** (fails closed today; no soundness content; **the owner, 2026-12-26, 22:37 New York: "a"**). `tests/memory/negative/main_args_callee_consumes.c` expects `permission @ L25`: `main` lends `argv[0 .. argc]` to a function that keeps its read share (`requires` reads the range, no `ensures`), then reads the same range in a loop. The program is correct: `main` still holds a part of every element. The error at the loop is a false alarm, since a loop takes the function's own amount, which the callee has reduced. Record 0081 item 6 (loops, session 2) would make the program verify; counsel found it by reading (`internal/pending/m4.5e1f/s1/counsel-report-1.md`, finding 5), it was not run. The plan's section 2 names no such flip, and an `expect:` line is the owner's. Options: **(a)** it flips with session 2's loops: the file moves to the verifying tests, with a new must-fail twin (recommended: it is what 1900 asks for); **(b)** `main`'s argument range keeps today's amount in loops, the test stays, and so does the false alarm. His answer approves this one `expect:` change, for session 2: the file becomes a verifying test and gets a must-fail twin.
- **1917. A function that holds several read atoms of one element type keeps the first slot** (fails closed; settled by the plan's own rule: section 5 and table T-S, row 4, "takes more than section 5 allows: the shape keeps the first slot; its program is a pin, `m8.md`"; for the owner's review, because it narrows his answer to 1900). Audit A found that with the least statement a **wrong** program of this shape gets its error much later or not at all ("Silicon did not finish", never "verified"). Measured, base against with the least: two read ranges of one type, 6 s against no verdict in 180 s (Silicon alone); one read range beside two separate read cells, 167 s against none in 300 s; an owned range beside two read cells, 83 s against none in 300 s. No other trigger of the statement's quantifier removes it (`internal/pending/m4.5e1f/s1/s1-time.md`): the time goes into Silicon's merge checks of permission chunks that may be one block. **The rule built:** in a function whose `requires` holds, of the lent element type, two or more read ranges (an element atom `reads(p[i])`, a string and a structure's array member count as one each) or two or more `reads` atoms of single objects, the lend takes the first slot's share, as before the session. **Which correct programs stay refused:** in such a function, a read of the whole range after a callee kept part of a later element's share, twice, or once before a call with two read atoms. **Not concerned, measured fast on both sides:** one read range beside one read object, beside one structure with two members of the type, or beside an owned range. Two read objects beside a local array are switched off with the rest and were not measured. Pinned: `range_least_two_ranges_pin.c` for two ranges, and the self-test's `least_two_ranges_first_slot`, `least_two_cells_first_slot`, `least_owned_range_two_cells_first_slot`. Options for his review: keep the rule (recommended; home M8, with a faster Silicon merge or a summary of the chunks); or take the least there too and accept "did not finish" on such wrong programs.
- **1918. Order D hides some later errors: for every owned range, or only where it has its gain?** (fails closed; the owner was asked on 2026-12-26 at 20:46 New York; the recommended option was built after 15 minutes without an answer, and he confirmed it at 22:35, with option (D) before him: **"Continue with the chosen option for D"**, read as order D as built, (B)). Question 1901, "build order D", did not name a cost that Audit D found: Silicon goes on after a failed shape row (the length of the block) as if it held, but ends the path after a failed marked row (the permission of every element). With the marked rows first, a wrong call over an array of known length with a symbolic count (`int a[4]; fill(a, n); a[n] = 1;`) ends the path, and later mistakes on it are printed only once that call is mended. The gain, one error instead of two, exists for ranges of structures, rows and matrices, whose rows carry two texts; over cells both rows print one text already, except beside a separation row (F7). Options: **(A)** order D for every owned range, as first built: F4 to F7 print one error each, and later errors are hidden over cells too; **(B)** only for structures, rows and matrices (recommended, **built**): F4, F5 and F6 lose their duplicate line, F7 (a `strcpy` test, approved in 1904 to lose one) keeps its two errors, cells keep every later error, and over structures, rows and matrices later errors are still hidden until the call is mended; **(C)** no order D: nothing is hidden, and F4 to F6 keep two errors for one mistake; **(D)** the old order everywhere, and the driver leaves out a marked row's error where the same atom's shape row is reported at the same call: F4 to F6 print one error and nothing is hidden, F7 keeps two (named by Audit D; not tried; he was told of it at 22:26, before his answer). (B) builds less than his answer to 1901 ("Build it"). To go to (A) later: the condition `owned_first` in `call_atoms`, the lint's reading over cells, the self-test's indices, F7, `range_later_error_cells.c`, the record and the pages.
- **1919. Which structure copies keep today's first slot, by the time rule?** (fails closed; the owner was asked on 2026-12-26 at 23:07 New York, no answer in 15 minutes; what is built is the plan's own rule, section 5 with table T-S row 4, for his review). After a callee kept part of the share of one element of `s->a`, `t = *s;` was refused with a false `permission`; with the least share it verifies. Audit C found that for copies some **wrong** programs then get their error 3 to 6 times later, or not at all ("Silicon did not finish", never "verified"), when the function's `requires` names further objects of the element type: `t = *s` beside `owns(*e)`, 12 s before, 36 s with the statement; `t = *s` beside `reads(*x)` of one `int`, 6 s before, none in 200 s; `*d = *s` beside a third structure `owns(*e)`, 24 s before, 117 s or none in 80 s. Options as he was asked: (a) such copies keep the first slot; (b) the statement stands in all of them and "did not finish" on such wrong programs is accepted and stated on the Memory page; (c) no copies in this session. **Corrected after the question** (counsel's reading of the time tables, then measured, `s1/auditor-report-C.md` and the state log): the message said that under (a) plain `*d = *s` keeps its false alarm; that form, with nothing else of the type, was never slow (7 to 9 s with and without the statement, a hard false check; the correct program verifies in 5 s). **Built, (d):** the first slot stays where `requires` names two or more objects or ranges of the element type, the source included, **not counting the copy's own destination**, nor an owned range. So `t = *s`, `*d = *s`, and copies from a local or allocated structure beside one more object verify; `t = *s` or `*d = *s` beside one MORE object of the type keeps its false alarm. Pinned: `struct_array_copy_after_keep_pointer_pin.c`. For his review: keep (d) (recommended, consistent with 1917), or (b): `many_read_atoms` in place of `many_field_atoms` in `array_copy_stmt` (the patch as audited: `internal/pending/m4.5e1f/s1/partc.patch`), with the pins and a sentence on the page; whoever takes (b) looks at 1917 again.

## S18 session 1 (2026-12-27): question 1730, answered by the owner; a correction to 1721

- **1730. May two existing tests of question 745 change their program, so that 1718 ("Refuse it") can be built?** (**unsound today**; existing tests, so it waited for his word.) The pin move landed after S18's plan and brought, for 745 (b), `tests/memory/contract_incomplete_in_header.c` (`verified`) and `tests/memory/negative/contract_incomplete_in_header_requires.c` (`error precondition @ L22`): a header with `struct widget;` and `cerastes_owns(*w)` in a contract, the structure defined in the `.c` file. That is the form 1718 refuses. Shown on the base (`internal/pending/s18/s1/p1730/`): with two members in `a.c` and one in `b.c` both files verify, and the linked program breaks the check that `b.c` proved. (a) Refuse the form; the two tests complete the structure in a private header that the `.c` file includes, their `expect:` lines unchanged to the letter; new must-fail tests hold the old form (recommended). (b) Both `expect:` lines become `rejected`: no test left for a header's contract over a structure completed in another header. (c) Keep accepting it and state the hole. **The owner, 2026-12-27, 09:30 New York: "A".** 745's own use, a callback's type that owns the structure it is a member of, completed in the same file or header, is untouched.
- **A correction to 1721** (his answer stands; one of the two ways out he was told does not exist): the macro cannot go "on the command line": `cerastes verify -D_GNU_SOURCE` and `-D_POSIX_C_SOURCE=...` are refused (a reserved name, record 0011 item 2), as they were on the day of the question; `-DNDEBUG` is accepted. The way out that works, run on 2026-12-27: a header that holds the `#define` and that every file includes first. The page and record 0076 item 30 name only that one.

Settled in the session without the owner, for his review (each fails closed; record 0076, "Amended by S18", has the texts):
- **1731. What "nothing above the includes" is judged on** (the advisor's read, Fable, and tables T-H1 to T-H3): the front end's own preprocessor output, its macro invocation records and a scan of the directive lines, not the raw text of plan section 2. A header's end is judged on live text; a header that ends in a bare `}` which the `.c` file could go on with is refused; `#include_next` above everything; the `.c` file that a header includes again; `__BASE_FILE__` and `__INCLUDE_LEVEL__` in a header.
- **1732. `cerastes_live` counts as a permission** in a header's contract over a structure that the `.c` file defines (item 27; the advisor): it goes beyond the words of 1718. Accepting it would need a proof that its encoding is free of the structure's layout; M8.
- **1733. A line that can be read in two ways is refused** (item 25; after Audit H and its first re-read each found a wrong pair through a misread literal; counsel, call 1). It concerns a number directly followed by `'` and then `$` or a character outside ASCII; digit separators, apostrophes in comments and character constants stay accepted.
- **1734. What the `.c` file completes is more than a structure's members** (item 27; Audit H2 and its re-reads, each with a linked pair that misbehaves): a structure passed or returned by value in any function type that a header holds (a function, a pointer variable, a typedef, a member), an enumeration that only the `.c` file completes, a second declaration of a header's function whose type is compatible but not the same (an array's length, `enum mode` for `unsigned`), a `_Noreturn` that only the `.c` file writes; and two headers of one file that declare a function or a variable with two such types. Refused, with a contract or without. **It can refuse an old C API** that declares `unsigned` in the header and defines the function with an enumeration: the way out is the header's type in the definition. Harmless and refused as well, both rare: a header that declares a function of the C library again with a `va_list` (`vprintf`; the message names a wrong structure), or `getrusage`, `bind` or `accept` under `_GNU_SOURCE`.
- **1735. An out parameter of an opaque type stays accepted** (`int make(struct s **out)` with `cerastes_owns(*out)`; item 27, "a pointer's own cell"): the cell holds a pointer, and every use of the pointer needs a permission that no header can give over such a structure (`ptr_use`, shown in the code and by runs), or a place in a global's block, which another file cannot use today (M8: the row that lifts that owes the check).
- **1736. A header's macro that forms the place itself** (`#define OWNS_ALL(p) CERASTES_REQUIRES(cerastes_owns(*p))`) over the `.c` file's own structure is refused although the program can be right (item 30): the `*` is the header's text. The way out, on the page: a macro that takes the place itself (`OWNS(*w)`).

## S18 session 2 (2026-12-27): the owner's answers to 1528, 1529, 1971 and 1706 to 1710, and the questions from 1737 on

**Eight questions of older sessions, answered by the owner** with a letter typed under each in `internal/handoff.md` §8 of the worktree `s18`, between session 1's close (15:28 New York) and session 2's start (15:55); none concerns S18's code. The questions in full: `git show 4c995e60e3:internal/handoff.md`, §8. The same letters stood under 1528, 1529 and 1971 in the worktree `m4.5e3`.
- **1528** (lending a whole structure is exponential in its members; when is it repaired?): **"a"**: in M4.8 (`internal/notes/m4.8.md`, "From S15 session 2").
- **1529** (may the address of a `const` object be given to a parameter whose only atom is `cerastes_live`?): **"a"**: keep it, and record 0078's text says so.
- **1971** (may the count of a quantifier be read from a `const` structure of static storage?): **"a"**: it stays refused (record 0082).
- **1706** (M4.8: loops that lose values or owners, F1, F3, F4, F5): **"d"**: all four in M4.8 (not the recommended (a), F3 and F4 only): F1 whole is three more rules, so M4.8's plan sizes a session of its own at least.
- **1707** (M4.8: aliased parameters C1, C2, F6, the measurement C9): **"a"**: a measurement in M4.8, a fix only if a flag is enough.
- **1708** (M4.8: three refused forms R3, R4, R5): **"a"**: all three to M8.
- **1709** (M4.8: an internal error after the right error, E8, E9, E10): **"a"**: one driver rule in M4.8, if its record holds.
- **1710** (question 529, pointer ordering between members of one structure): **"a"**: C's own reading, in M4.8; the flip of `ptr_spec_order_members_wrong.c` still needs his word for that line, with M4.8's plan.

**Settled in session 2 without the owner, for his review** (each fails closed; record 0073 item 19):
- **1737. The root variable's own `unfold` keeps its text** (counsel, call 1). `n = o; if (have) { n = malloc(...); ... } v = have && n->value > 0;` and then a written `CERASTES_UNFOLD` of `o` is `permission` on a correct program, older than S13: where the flag is false, `n` is `o`. The plan guards chains only; its reason ("an unset variable starts at `null`; the freed and the unassigned forms verify") does not cover this form (table T-R found it); a read through a link of `n` is hit too. (a) M8, pinned (`own_via_limit_root_alias.c`) with its way out, the read in an `if` of its own, on the page (taken). (b) The condition in front of the variable's step too: about 17 programs of the corpus change, the lint's variable form and the kept walks' head with it; about a session. **Say so if you want (b).**
- **1738. The condition stands only in a function that writes a `fold` or an `unfold` of a list by hand** (Audit U, counsel call 2). His 1210 (b) was built first for every function. The audit showed that it costs more than he was told at the planning (a written `fold` of the link's node, `&n->next->value`): a loop invariant or a contract that reads the node, and `n->next == m`, stopped verifying in ordinary functions, and a tree read under six flags took 128 s before and gave no verdict in 280 s after. The false alarm of 1210 arises only at a written step (every other statement folds on demand first: read in the code, statement by statement), so every other function keeps its text byte for byte now. (a) As taken. (b) For every function, with the losses on the page: correct programs that verify today would be refused. (c) Only where a written step can run after the read: a flow analysis; M8. **What is left with (a):** in a function with such a written step those later uses are reported where the condition is false, each with a way out on the page. *One exception, by reading:* a function that already has 8 nodes open on one path (4 with two links, 3 with three, 2 with more) can still meet the alarm at a hand-over without a written step, as before.

## S15 session 4 (2026-12-28): question 1540, the owner's (answered (a) on 2026-12-28); 1541 settled by the 15-minute rule, for his review

- **1540. May two existing tests change their expected outcome (one to `error permission`, one to `verified`), and one self-test case get another program?** (Fails closed; existing expectations, so it waits for his word.) Part P (his 1504: the address of a `const` object as the initial value of a pointer with static storage) lifts a refusal that three places pin. Measured on the built code, C23 and C++20: `tests/memory/negative/const_array_reject_ptr_global_init.c` (`static const int K[3] = {1, 2, 3}; static const int *gp = K;`, and a function that returns `gp == 0 ? K[0] : 1`; today refused at line 9) becomes `error permission @ L13`, because its function reads the global `gp` and its contract does not say `cerastes_reads(gp)`; `tests/memory/negative/const_stat_scalar_reject_ptr_global_init.c` (`static const int K = 5; static const int *gp = &K;`, `main` returns `gp == NULL`; today refused at line 11) becomes `verified`; the program of the self-test case `rosg1rej_k12_ptr_global_target` (`src/viper/selftest_cases106.inc`) is accepted. Two more refusals keep their tag and line and change their words (`const_array_reject_struct_member_init.c`, `const_stat_struct_reject_static_init.c`). (a) The first test stays under `negative/` with that line; the second becomes a positive, `const_ptr_init_scalar.c`, whose `main` gets one line more, `CERASTES_CHECK(*gp == 5)`, with a twin that checks `*gp == 6` and fails; the self-test case gets a `static` local pointer, which stays refused, its name and message the same (recommended). (b) All three stay, and Part P is not landed: the branch `s15-part-p` is deleted and record 0078 item 11 says "not built". *Asked first on 2026-12-27 at about 23:50 New York with a wrong outcome for the first test (`verified`), again on 2026-12-28 with the measured ones.* **Answered: (a)** (the owner, 2026-12-28, 10:57 New York: "Yes" to "May I record (a) for all six questions: 2128, 1540, 2142, 2148, 2149 and 2150?"): the three expectations may change as the table says; Part P lands with S15's session 5, by the README on `s15-part-p`.
- **1541. May a pointer inside a table or a structure hold the address of a `const` object too?** (`static const int *const Q[2] = {K1, K2};`, `static const struct ref R = {&K};`; fails closed.) His 1504 and the plan name a pointer global; two sentences of record 0078 (items 5 and 7) and two pins pointed to this session for the wider forms, which item 11 does not cover. (a) Both stay refused, home M8 (recommended); (b) build it: every function that names `Q` would hold every table it points to, and `Q[i][j]` needs a case split over all of them (not tried; about a session, by estimate). Asked on 2026-12-27 at about 23:50 New York; no answer in 15 minutes: **(a)**. A string table (`const char *const names[] = {"a", "b"}`) is the same shape with literals and stays M8 as before.
- **1542. Two forms at the edge of item 11** (counsel, call 1; fail closed). `static int *gp = (int *)K;`: accepted, as item 3 reads such a cast everywhere (a write through `gp` is `permission`); a cast through an integer type or `void *` is refused. `gp == &K` in a contract: accepted beside `gp` alone, although item 4 refuses `&K` in contracts, because otherwise no function but `main` could use a pointer to a scalar or a structure; the header rule of question 841 holds for it (no contract that another file can read names an object of internal linkage).
- **1543. In C++ a `const` pointer that the program has once for several files is refused** (the advisor; fail closed; M8): an `inline` variable, a `static` local of an external `inline` function, of a template, of a function defined in its class. The linker keeps one pointer, initialized from whichever file's `K`; `p == K` would verify and can be false at run time. Accepting it under the page's single-unit assumption would be his to choose. (The mutable twin that the base accepts, `static int *sp = &g;` in such a function, was tried: it gives no wrong claim, `m8.md`.)
- **1544. What is read through a `const` pointer** (the orchestrator; not in the advisor's text). `*p`, `p->m`, `(*p).m` are read as `K` (or `K[0]`) and `K.m`, although `*K` written out is refused as before: they are what such a pointer is for.

## S15 session 5 (2026-12-28): 1545, 1546, 1549 and 1550, the owner's, all answered (a) on 2026-12-28; 1547 settled by the 15-minute rule and 1548 by the orchestrator, for his review

- **1545. May five test files change what they expect when `const` members are accepted?** (Fails closed; existing expectations, so it waited for his word.) Part M (his 1501) accepts structures with a `const` member (`struct item { const int id; int count; };`). Asked with predicted outcomes, each to be applied only if the build gives exactly that in every mode listed: `reject_struct_const_member.c` (refused @ L8) becomes `verified`, moves out of `negative/` and gets a must-fail twin; `fnptr_cell_reject_const_member.c` (refused @ L16) likewise; `struct_array_reject_members.c` loses the line for L26 (`const int a[4]`) alone; `const_arr_reject_element_leaves.c` loses the line for L39 (`const int x` in an element structure) alone (not on the plan's list); `fnptr_node_reject_const.c` (a list node with a `const` callback) becomes `verified` in C and stays refused @ L13 in C++, where a `const` member is a `const` object on the heap too: the file is split by language. (a) All five as listed (recommended); (b) name the ones that stay. **Answered: (a)** (the owner, 2026-12-28: "1545 a").
- **1546. Two related forms that session 5 does not build** (fails closed; scope). (i) An array of structures with a `const` member that is not itself `const` (`struct item stock[10];`: a local, a global, a member, a range in a contract); (ii) a loop invariant `cerastes_owns(*c)` over a pointer to such a structure. The plan's row names "`const` members and `const` array members" and neither lists nor excludes them; they need a second kind of freeze, range rows at calls, returns and loops, lint rules and an audit: half a session to a session, by estimate. (a) A commit of its own with its own audit in S15's session 6 (recommended); (b) M8, and S15 closes with session 5. **Answered: (a)** (the owner, 2026-12-28: "1546 a").
- **1547. A contract without a body whose `ensures` says that a `const` member changed** (**unsound as the first draft of record 0078 item 10 had it**; found by the advisor before any code, never built or committed). In C a member of a `malloc`ed block may be written through a cast, `const` or not (1507), so `void set(struct item *p, int v)` with `requires(owns(*p))` and `ensures(owns(*p) && p->id == v)` can be true of a right library function; but `owns(*p)` gives a callee only half of `id`'s permission, the block's owner keeps the other half and the old value, and `id == 1` beside `id == 5` lets everything behind the call verify. (a) Such an `ensures` is refused where it is written unless it says that the member kept its value (`p->id == cerastes_old(p->id)`); the message names `cerastes_owns_block(p)` and the atoms on the members (recommended; fails closed; a harmless `r == p->id` is refused too until it is written so); (b) accepted and stated on the page; (c) the owner of the block forgets the member around such a call (a tagged `inhale`, more work). Asked on 2026-12-28 at about 12:10 New York; no answer in 15 minutes: **(a)**.
- **1548. A read under `cerastes_old` in such a contract** (settled by the orchestrator, for his review; no wrong program follows). The words of 1547 (a) refuse `ensures(r, owns(*p) && r == cerastes_old(p->id))` too, an ordinary getter. It reads the value on entry, which the caller has, so it contradicts nothing that the block's owner kept; it is accepted, as the VIR's checker had it. Every read of the value at the return stays refused but for `p->id == cerastes_old(p->id)`.
- **1549. A contract without a body that says nothing about a `const` member** (**unsound at the trust boundary**; found by the pages' audit on the built code, before any commit). `void touch(struct account *a)` with `cerastes_owns(*a)` in both lists and no word on `a->number`: the owner of a block from `malloc` keeps half of the member's permission and with it the old value, so `CERASTES_CHECK(a->number == 0)` behind `touch(a)` was `verified`; linked with a C function that writes the member through a cast (legal on such a block) the program exits 5 (`internal/pending/s15/s5/audit-d/n/`). A function whose body is verified, here or in its own file, cannot do this. (a) A contract without a body (and a contract type) that asks for a whole-object `cerastes_owns` over a structure with `const` members is refused unless its `ensures` says that each of them kept its value; the message names that clause, the atoms on the members, and `cerastes_owns_block`; a `const` array member has only the last two (recommended; fails closed; one clause more in such headers, which a caller of a local mostly needs anyway); (b) accepted, and stated on the page as trusted. **Answered: (a)** (the owner, 2026-12-28: "A").
- **1550. One expectation of M4.5e3's `forall_member_reject_forms.c` in the joined tree** (fails closed; an existing expectation of that session, so it waited for his word). Its first form gives `p->val` over `struct fixed { int len; const int val[4]; }` to a quantifier. On that branch the program is refused at the member (L22), because `const` members did not exist there; with Part M the member is accepted and the same program is refused at the argument (L42, `unsupported_annotation`; both sessions had agreed that it stays refused). Measured in both modes; the file's other nine expectations hold. (a) `// expect: rejected cerastes-unsupported_declaration @ L22` becomes `// expect: rejected cerastes-unsupported_annotation @ L42` (recommended); (b) the line stays, and the joined tree has one red test. **Answered: (a)** (the owner, 2026-12-28: "A").

## M4.5e1f session 2 (2026-12-28 and 29): 1920 answered by the owner; 1921 to 1924 settled by the 15-minute rule and 1925 by the plan's table, for his review

- **1920. When does session 2 start?** (process; asked on 2026-12-27 at 09:08 New York) S15's sessions 3 to 5 were open and edit `loop()` and the read-only blocks. (a) Wait until they are in `main` (recommended); (b) loops now on `m4.5e3`'s branch, read-only blocks later; (c) only time measurements now. **Answered: (a)** (the owner, 2026-12-27). S15 has a session 6 since (question 1546); both sessions proposed that it follows this one.
- **1921. May the merge of `m4.5e3-texts` stay, although 21 refusal texts changed and not the 19 of its list?** (no soundness question; asked on 2026-12-28 at 22:39 New York, no answer in 15 minutes) The two more, `const_arr_ptr_null_callback_libstdcxx.cpp` and `const_arr_ptr_null_library_leaf_libstdcxx.cpp`, are the libstdc++ twins of two files of the list; the C++ library row made them (`ea5ea37979`) when that list was already written. The same words change ("M8" for finished milestones); exit status, tag and line are the same. (a) The merge stays (recommended); (b) it is reverted (`9591cb2729`). **Taken: (a).**
- **1922. Two shapes of session 1's calls are over the plan's time rule** (fails closed; in `main` since 2026-12-27; found by table T-P's measurements; asked on 2026-12-28 at 23:36 New York, no answer in 15 minutes). A function that calls one which keeps a share and then lends (i) a range over a structure of three `int` members: a wrong program is reported after 100 s against 7 s, the correct one verifies in 13 s; (ii) a range over a structure of two `int` members beside a `reads(*x)`: a wrong one took 268 s, and in a second run had no verdict in 300 s, against 11 s; the correct one verifies in 90 s against 5 s. (a) Calls stay as they are, the page says that these shapes can take minutes, M4.8 looks at the time (recommended: a correct program that verifies today keeps verifying); (b) calls take the loops' rule: quick answers, and correct programs that verify in `main` are refused with a false `permission`. **Taken: (a).**
- **1923. After a callee kept a share, may a loop run over a range beside ONE more object of the type that is only read?** (fails closed; asked on 2026-12-28 at 23:36 New York, no answer in 15 minutes) `cerastes_reads_range(p, n) && cerastes_reads(*x)`. Every program measured got the right answer. As asked: the wrong ones take 16 s (a plain range; 6 s without the keeping call; the plan's limit is 19 s), 18 to 20 s (rows; the correct one 25 s), 23 to 26 s (a matrix), 36 s (at an offset), 57 s (a guarded range, against 6 s). Found after the question, by Audit P: a plain range takes 93 to 105 s in another wrong program, against 6 to 13 s. So all are over the limit of section 5 in some program, and the plan lets a shape over it keep the first slot. (a) All of them keep today's refusal, one simple rule: two things read of one type (recommended); (b) all are admitted (one line of the lowering, `two_atoms` in `loop_keeps_first`; the pins become positives). **Taken: (a).** The rule narrows the owner's 1900 ("calls, structure copies and loops") besides: two read ranges and three things of one type keep the false alarm in loops, a range over a structure of three members of one type among them, and so do a range beside a heap array and two heap structures of one type in one loop (table T-P and Audit P: a wrong program is answered late or never); of the plan's six approved self-test flips two happened, the four `two_reads` cases keep their text.
- **1924. After a callee kept a share, may a loop read one range and WRITE another of the type?** (fails closed; found by Audit P; asked on 2026-12-29 at 00:27 New York, no answer in 15 minutes) `cerastes_reads_range(p, n) && cerastes_owns_range(q, m)`, the copy loop. A wrong program is reported after 41 to 46 s (three runs) against 14 to 16 s without the keeping call; the plan's limit is about 31 s. (a) Today's refusal stays, by the plan's section 5; the rule for loops is then one sentence: the `requires` names one object or range of the type (recommended); (b) accepted (one line of the lowering). **Taken: (a).** With it, by the same section and without a question: a function where keeping calls times loops times chunks is five or more keeps today's refusal (one range, three such calls, three loops: a wrong program has no answer in 300 s).
- **1925. Part Q (read-only blocks: `const` arrays and literals at calls, copies and loops) closes with nothing built** (fails closed; settled by the plan's "flipped or pinned by T-P", table T-Q of record 0081; his 1900 named calls, copies and loops, the planner's 1910 put read-only blocks here). A function that uses a `const` array holds it at a half in `requires` and `ensures`, and nothing gives a kept share back: after a callee kept a share of it the function cannot return, and is reported there, rightly. The form is correct only in `main` (or in a function that never returns). (a) Pin it, close the row (taken); (b) build it for `main`: ten lines for the call, a guessed 150 and the lint for the loop. The approved flip of `range_const_array_after_keep_pin.c` does not happen: that program is wrong at its `return`; its line stays. The loop's internal error ("cerastes bug", older) is M4.8's, with a prototype.

## The planning of S15's session 6 (2026-12-29): 1551 and 1552, the owner's, answered in the planning's dialog; 1553 to 1559 settled by the planner, for his review

- **1551. How many sessions the rest of S15 takes** (no soundness content; it decides the plan's shape). Question 1546 (a) left two parts. Part E: arrays of structures with a `const` member that are not themselves `const` (a local, a global, a member, `cerastes_owns_range` and `cerastes_reads_range` over them, a `malloc` block of several), about the size of session 5's Part M: three gates of the encoder, four rules of the checker, a second freeze method and a share for each element leaf in about fifteen functions of the lowering, then the lint. Part W: `cerastes_owns(*c)` in a loop invariant over such a structure, smaller. S15 had used 5 sessions of the planned 5 (likely 6). (a) Two sessions from one plan: session 6 builds Part E, session 7 Part W and the row's close (recommended, by the rule "one part per session" as it stood that morning); (b) one session with both parts, which stops at a split point if W has not begun. **Answered: (b)** (the owner, 2026-12-29: "One session, both parts"). *The hours in both options were the planner's. The owner's rule of the same day (`ff9789120b`) took every limit in hours out: the session takes Part E, Part W and the close in order until its orchestrator's context has been compacted, and what is left is a session 7 from the same plan.*
- **1552. A function without a body that asks `cerastes_owns_range(p, n)` over structures with a `const` member** (both options fail closed; scope). The range form of 1547 and 1549: in C such a function may write `p[i].id` through a cast in a block from `malloc`, while the block's owner keeps the other half of the member's permission and with it the old value, so everything behind the call would verify unless the contract says that each element's member kept its value. A function with a verified body cannot do this. A `const` ARRAY member under `cerastes_owns(*p)` in such a contract is refused today for the same reason (it cannot be restated whole). No test, port or vlibc function uses the form. (a) Refused where the atom is written; the message and the page name the ways out (`cerastes_reads_range`, `cerastes_owns_block(p, n)` for a block from `malloc`, a body); pinned, M8 (recommended); (b) accepted with a quantified clause, `cerastes_forall(same, p, n)` whose function says `p[i].id == cerastes_old(p[i].id)` for every `const` member: a positive rule on that function's body with its own audit round, in the kind of rule where session 5's two unsound findings were. **Answered: (a)** (the owner, 2026-12-29).
- **1553. The eight pins of the two forms** (settled by the planner; fails closed). `const_mem_reject_array_{local,global,member,owns_range,reads_range,heap}.c` and `const_mem_loop_owns_{local,param}.c` are retired with the commit that lands their form: a program that gives `verified` in every mode it lists moves to `tests/memory/` with a must-fail twin, any other is deleted and the part's new tests hold the form. No outcome is predicted in the plan (session 4: a pin's new outcome is measured before it is asked); by reading, seven verify and `_global`'s function has no contract and is a `permission`. Any other existing `expect:` line that changes is a question to the owner.
- **1554. Loop clauses over arrays are not Part W's** (settled by the planner after the cold read; fails closed; a narrowing of the planner's first text, not of 1546). A loop clause's `cerastes_owns_range`, element atom, and whole-object `owns` over a structure that holds an array of structures are refused today for every element type, `const` member or not (records 0065 items 1 and 14, 0064 item 15; M8; pinned by `range_reject_range_in_invariant.c` and kin). Part W is `cerastes_owns(*c)` over a structure with a `const` leaf, as 1546 named it. (a) They stay refused (taken); (b) build them for every element type: a row of its own, new semantics for loops over ranges.
- **1555. What a loop's written `owns` takes of a `const` leaf** (settled by the planner; no wrong program either way). (a) What the function holds at the loop's entry, at least the half (taken): the owner of a heap block keeps `write` in the body, so `const_mem_loop_owns_block.c` and a loop that writes the member through a cast keep verifying; (b) a fixed half (table T-M's row 11 read so): simpler, and refuses those loops.
- **1556. Two `owns_range` atoms over an element type whose every leaf is `const`** (settled by the planner; no soundness content: the cold read). A range atom's `__wf` gives its shape line alone and a caller's rows are asserted, so no fact that the two parts differ is taken or needed. Table T-R tries the pair; a false alarm there is pinned (M8).
- **1557. Two forms not built** (settled by the planner; both fail closed; **say so if you want either in the session**). (i) 1552's (b), by the owner's answer. (ii) Audit J's S1: `first(p->m, 4) == 5` over the mutable array of a structure with a `const` member, in the `ensures` of a function without a body, is refused with a text that speaks of the `const` member; the notes had sent its repair to S15's session 6 "after a re-read of question 1547's rule". It stays in `m8.md`: the repair changes what such a contract may read, at the trust boundary, for a misleading text that has two ways out.
- **1558. Quantifiers over a range of such elements** (settled by the planner; fails closed). `cerastes_forall` and a `pure` application over a range of structures with a `const` member are accepted only where table T-F shows the rows that elements without a `const` member have; any other form is pinned (M8, record 0082).
- **1559. Fable in the session** (1401): the advisor's read of the amendment of record 0078 item 10 (Parts E and W in one text), and Audit E. Every other round is Opus.

## S15 session 6 (2026-12-29): 1560 settled by the 15-minute rule, 1561 by counsel, for the owner's review

- **1560. The C heap forms of Part E do not exist for any structure** (scope; fails closed). The plan's row E promised "in C a view of several from `malloc`, `calloc`, `realloc`, with `owns_block(p, n)` and `free`", and a heap block of a structure that holds such an array. Step 0 found, on the base and without any `const`: a counted allocation of structures is refused (records 0065 items 1 and 20, M8), `calloc` of a count and `realloc` too, a literal count (`malloc(2 * sizeof(struct item))`) too, `cerastes_owns_block(p, n)` is vlibc's own form, and a heap structure with a member array of structures is refused (record 0064 item 15, question 348). The encoder's net for a `const` member there stands before those refusals and hid them from the planning. (a) The heap forms stay refused, for every structure alike; `const_mem_reject_array_heap.c` keeps its lines, so Commit 10 has five flips and not six (recommended; **taken on 2026-12-29 after 15 minutes without an answer**); (b) the same, and a new row in M4 for heap blocks of several structures (allocation, initialization by element, `free`, leaks; a plan and at least one session of its own); (c) build it in this session (no design, no tables). **Say so if you want (b).**
- **1561. `cerastes_owning(n)` over elements with a `const` member** (scope; fails closed; settled by counsel on 2026-12-29). The encoder refuses such a counted owning parameter by a net that the plan did not name; the pin `const_mem_reject_owning_range.c` is not among the plan's flips. (a) It stays refused, M8, with the heap blocks of several structures (taken): no caller can own such a block, and without a body question 1552's rule refuses it anyway; only the message is reworded, since "an array of such structures is M8" is no longer true; (b) open it for a function with a body: a form without a consumer, and an `expect:` line outside the plan's list.
- **A correction to 1552's text** (no soundness content): the ways out that its answer (a) names include `cerastes_owns_block(p, n)`, which a program cannot write (it is vlibc's own form). The refusal's message and the page name `cerastes_reads_range` and, for a function, a body.
- **1562. C's array of such structures without an initializer has no source test** (no soundness content; settled by the orchestrator on 2026-12-29). `struct item a[2];` is accepted in C and frozen at its declaration, but the front end warns ("uninitialized const field"), and the test harness takes that warning in a `rejected` test only. (a) Two self-test cases of the lowering (verified; a store into the member is `permission`) and a `rejected` test of a jump past such a declaration, which asks the encoder's own decision to freeze (taken); the source pair is kept in `internal/pending/s15/s6/noinit/`; (b) allow the warning in `verified` and `error` tests: a change of `scripts/run_tests.py`, which this session's plan leaves alone.

## The planning of M4.8 (2026-12-29): 2200 to 2203, the owner's, answered in the planning's dialog; 2204 to 2213 settled by the planner, for his review

The plan: `.claude/plans/m4-8-c-parity-close-out.md`. The facts behind each question: `internal/pending/m4.8/planning/` (eight surveys of the code, by reading; nothing was run).

- **2200. Which positions of `cerastes_forall` does M4.8 build?** (Fails closed: each form is refused at its line today.) `cerastes_forall` is accepted only as a positive conjunct. On 2026-11-23 the owner said of the other positions "M4.8 must handle them" (question 249); since 2026-12-04 the consumer rule holds, and no port, tutorial example or vlibc contract needs one. By reading the code they fall into three groups. (i) Positions whose lowering exists for contracts and is refused elsewhere: under `||` and in a `?:` arm of a loop invariant or a `check`, on the left of `||`, in a `do ... while (0)` invariant: 6 pins, about half a session; a search loop meets it: `found || cerastes_forall(...)` is accepted in `ensures` and refused in the invariant that proves it. (ii) Negation: `!cerastes_forall(...)` everywhere, `r == cerastes_forall(...)`, and an `exists` macro (new in `cerastes.h` and `cerastes_run.h`): about 32 pins, one to one and a half sessions. (iii) A nested quantifier, one in arithmetic, in a `?:` condition, in an atom's guard, in a measure, under `cerastes_old`: three sessions or more, and a design first. (a) Group (i) only, in S19; (ii) and (iii) to M8, their messages re-pointed (recommended); (b) (i) and (ii), as a row of its own beside the others, about 2 sessions (3); (c) none: all to M8, the consumer rule as it stands; (d) all three groups: a row of 5 sessions or more with a planning of its own. **Answered: (a)** (the owner, 2026-12-29).
- **2201. Question 529 again: which form of C's reading is built?** (Not unsound for code; an ANNOTATION that C makes false verifies today: `CERASTES_CHECK(!(p < q))` with `p = &s.x`, `q = &s.y`.) The owner chose 1710 (a), C's own reading. Reading the code showed that (a) taken literally changes more than the one pin: today `p <= q` in a contract also says that both point into ONE array, and two documented idioms lean on that: `p <= q && q - p == k`, and a string result's `s <= r && r <= s + cerastes_strlen(s)`. With C's order everywhere, four programs that verify today are reported (`ptr_spec_diff_compare.c`, `ptr_spec_result_order.c`, `const_conv_compare.c`, the page's `pointer_arithmetic_contract.c`), six wrong twins gain an error, and the 58 string-result tests keep their meaning only by an extra rule. (a) C's order where it is checked: in code, in a `check` and under a negation two members of one object are ordered as declared (`check(p < q)` verifies, its negation fails, code may compare them); a positive `p <= q` in a contract or an invariant keeps saying "both in one array", so every program that verifies today still does (a caller that passes two members there is refused: fail closed); nested structures and array elements stay undecided; two expectations change, if the build gives exactly this in both modes: `ptr_spec_order_members_wrong.c` (`error check @ L19`) becomes a verified test with a new wrong twin, and `ptr_arith_order_two_objects.c` loses its line for L28; about one session (recommended). (b) C's order everywhere, as 1710 (a) was worded: the four verified programs become errors, and string results need a rule of their own (not recommended). (c) Undecided across members (his 1710 (b)): neither `p < q` nor its negation verifies; no existing expectation changes; about half a session. (d) As (a), at full depth: nested structures, elements of arrays of structures and matrix rows are ordered too; about one session more. **Answered: (a)** (the owner, 2026-12-29); with it his word for the two expectations, under the condition stated.
- **2202. How far does F1's index rule go?** (Fails closed.) His 1706 (d) takes F1 whole. Four of its five pins fall to one mechanism: the loop records which object and which member each store reaches, so `s.n = ..` no longer loses `s.a[2]`, `p[i].x = ..` no longer loses `p[k].y`, and a call given `c[i]` reaches only `c`. The fifth, `array_struct_loop_keep_false_alarm.c` (`v[i].x = 0` from `i = 1` loses `v[0].x`), is the same member of the same array: only knowledge of the INDEX keeps it. That is another kind of rule: an automatic invariant "the elements below the index's entry value keep their values while the index only grows", with an analysis of the index, a ghost, two new row forms and lint rules: about as much work as the other three together. It is sound either way (the kept value is an invariant that Silicon checks; a wrong guess gives an internal error on a right program, never a wrong "verified"). For plain arrays the design says today that such a loop writes its invariant: five pins are "by design" (`array_loop_fill_then_read` and four more). (a) Arrays of structures only, as 1706 (d) was asked: the pin verifies; about one session, S20's last part; the same loop over `int a[]` behaves differently and the page says so; about 26 test files change their Viper (recommended). (b) Every array (structures, plain arrays, ranges): one and a half to two sessions; the Viper and the time of every loop that stores `a[i]` with a growing index change, and the five "by design" pins flip. (c) Not built: the pin stays with its way out on the page; M8; S20 is about one session shorter. **Answered: (a)** (the owner, 2026-12-29).
- **2203. How many sessions beside each other?** (No soundness content.) The work is cut by the functions it edits, so that rows can run at once: S19 Repairs at calls (lent amounts, quantifier calls, costs); S20 Loop values (F1); S21 Loop owners (F3, F4, F5 and three internal errors of loops); M4.8 Close-out, whose first session (question 529, the driver rule of 1709, the VeriFast differential, the mutation run on clang4) needs none of the others and whose last session joins all branches and hosts the one full check. Estimate: S19 3 (4), S20 2 (3), S21 2 (3), M4.8 3 (4), so 10 (14) sessions against the row's 1 (2). Limits: this workstation 20 verifier runs and 58 GB for all sessions together, clang4 24 jobs by day; the C++ library row's session 3 was live and S15's session 7 near its end. (a) Four at once: about three sessions of wall-clock, then the close; the price is the usage of four orchestrators at once and a join of four branches (proved file by file, with one audit of the join) (recommended). (b) Three at once: the loop repairs as one row; one orchestrator and one join less, about one and a half sessions longer. (c) Two at a time: the least load, about twice the wall-clock. **Answered: (a)** (the owner, 2026-12-29). *The shares in the question (4 runs and a 10 GB slice a row here) did not survive the cold read:* one Silicon run may take 12 GB, so the plan gives a row 2 small runs in a 12 GB slice here and 4 jobs by day in a lane on clang4, where everything larger runs.

**Settled by the planner, for the owner's review** (each fails closed or has no soundness content):
- **2204. The cut is by the functions edited, not by theme.** The loop internal errors go to the loop rows (E1 and E18 to S20; E4, E21 and E9 to S21), the driver rule and question 529 to the close-out's first session, the quantifier positions of 2200 to S19, whose functions they share with E7. So no two rows edit one function, and no row waits for another before the join.
- **2205. E9** (a loop that fills a `must_init` range while its invariant applies a function over the part not yet filled: a time-out instead of `uninitialized`; his 1709 named it with E8 and E10). A time-out is outside the driver rule. S21 asserts the flag row as an ending row (about 30 lines) only if its table shows the wrong program reported in time and the prefix-only twin still verifying; else M8. (b) would be M8 at once.
- **2206. E5** (a loop-stepped pointer passed to a function or returned: a false `lifetime` with exit 3). The exit 3 goes; the false `lifetime` stays, with its way out on the page (an invariant `q == a + i`). The automatic fact that would remove the alarm is M8, as record 0065 item 13 chose when it was built.
- **2207. E21** (any loop that touches memory in a function that holds a `const` array, a `const` object or a string literal, after a callee kept a share of it: "cerastes bug"). The prototype of M4.5e1f's session 2 is finished: `permission` at the loop in the place of exit 3. Right programs of that shape in `main` stay refused (his 1925 (a) stands; (b) there builds it for `main`).
- **2208. E22 and E7 (ii) are one defect** (a `pure` function whose quantified clause reads its pointer without the bound variable, applied in a `check`: exit 3 on a correct `check`). It gets the refusal that member arrays have, widened in its unindexed-read test alone, not the row that would accept it. **E2's limit** (a by-value structure of thousands of cells crashes) is the largest of 256, 512 and 1,024 cells whose pair of tests ends within 60 s; his answer to 393 asked for "a stated number".
- **2209. What is pinned for M8, not built:** F14 unless E3's repair serves it unchanged; F18's four shapes where S20's rules do not cure them; F21 (a false `division-by-zero` for a single element read in an `ensures` under a quantified `requires`); F22 (the initial zeros of a global array of structures are not known in `main`); the C-only initializer `int v = S.g[1][1];`.
- **2210. Costs without a known small repair** (the slow shapes of C4 and C11 to C14: `static` locals, a local array of structures with eight members (1982), two shapes of calls after a keeping call (1922), several `const` aggregates beside a loop, contracts with five ranges) are measured once on S19's build after its amounts are named and bound; a repair is built only where it names or binds the same value; the rest goes on the page and to M8. To M8 unmeasured: ten calls by value over one list (47 s) and S14's seven long walk tests (1524).
- **2211. The exit row over every cell of a one-dimensional `const` array** (S15's session 3: "the owner's; default: add it for every element kind at once"; it changes the Viper of programs that verify). Not built in M4.8: no acceptance item needs it and the lint sees a short freeze today; it is an input for S10 (`internal/notes/s10.md`). **Say so if you want it built:** S19 or the last session can take it with a regeneration of its own.
- **2212. The mutation run and what "explained" means.** The whole corpus over the expected rows (6,085 must-fail C and C++ tests; about 147,000 mutants by scaling the projection of record 0067 item 8: two to three uncapped windows on clang4), not a sample. A survivor is explained by a kill elsewhere in the corpus, by a new twin, or by a reason of a named class shown once by hand (a shadowed pair, a row redundant with a named row, a backstop behind a named row, a row that C cannot reach). Anything else is unexplained and blocks M4's close. `mutate.py` runs over the verified doc examples and the mask positives (his answers 10 and 49); over `tests/memory` only if its count fits two windows.
- **2213. Numbers.** Records 0085 S20, 0086 S19, 0087 S21, 0088 M4.8; questions 2220 to 2259 S19, 2260 to 2299 S20, 2300 to 2339 S21, 2340 to 2399 M4.8 (2214 to 2219 are free); self-test files 119 and 120 S19, 121 and 122 S20, 123 and 124 S21, 125 and 126 M4.8. Fable (1401): in each row the advisor's read of its record and one named audit (the amounts, the reach rules, the live places, the ordering). **MA A1 still starts at M4.8's close (his 1805), which is now the close of the last of the four rows: say so if it should start earlier.**

## M4.8 session 1 (2026-12-30): questions from 2340 on, settled without the owner, for his review

- **2340. What cerastes accepts in code when two pointers are compared for order** (**soundness content: programs whose comparison the letter of ISO C leaves undefined verify**, as the approved plan says; found by the advisor's read of record 0088, 2026-12-30). C17 6.5.8p5 names the pairs that may be compared with `<`: members of one structure, elements of one array, and one past the end of the same array; "in all other cases, the behavior is undefined". The owner's 2201 (a) and the plan's Part P ("in code its obligation becomes 'one complete object'") accept more: a pointer one past a member against the next member (`&s.x + 1 < &s.y`), a member of a nested structure against a member outside it, elements' members of an array of structures, elements of two rows of a matrix. (a) Accept them, with an answer that is undecided, so that the program must be right for both outcomes (off the edge: with the one answer that every layout gives). It is what CH2O's formal semantics defines (Def. 6.3.1: defined exactly inside one object identifier, by offset) and what C++ says ([expr.rel]/4 orders them or leaves the answer unspecified, never undefined); no compiler is known to treat such a comparison otherwise [not searched]. (b) Report the pairs that C's words do not name: stricter, one more condition in the row, and against the plan's text. **Settled: (a), the owner's approved text;** record 0088 item 1b says it in these words. One line changes it if he wants (b).
- **2341. How a test says that it expects the new note** (no soundness content for programs; it decides what the tests can still see). The plan asks for "a new header line". Built stricter than its words, by the advisor's read: the line holds the note's line AND the whole message of the internal check (another internal row could otherwise take its place unseen); it counts as an expectation (invariant 1), and `run_tests.py --check-headers` holds the list of the files that may carry one; `mutate.py`, which counted status 1 as "killed" without reading the output, counts a run with a note as a tool failure, as before. **Settled: so** (record 0088 item 2c).
- **2342. Entry E12** (a function that hands on `owns(*pp) && owns(**pp)` without `*pp == cerastes_old(*pp)`; fails closed). S19 has it "by its table": two user errors `permission` stand in the same function, so it is this session's note, with its test here, because no other row's harness knows the line. The two errors are a known cost (a call lends a share of the pointee's liveness, and without the tie the pointee that comes back need not be the old one), with their way out on the Memory page. **Settled: so.**
- **2343. Does the mutation run test overflow rows that are off by one?** (No soundness content of its own: evidence about the tests.) Found by `counsel` before Commit 3. The tool widens a bound; for an overflow row, `!(a < MIN || MAX < a)`, that makes the row stronger, so 38,894 mutants say nothing about the weaker row that would let `MAX + 1` through. (a) A new class that loosens such a bound, over the whole corpus: about as long as the rest of the run, and nearly every one survives, because a must-fail test mostly overflows by any amount; each survivor would then block M4's close by 2212's letter without telling anything. (b) State the limit (record 0067 item 2), and make the class for a targeted run in the last session's mutation step: over the tests whose value can be exactly one past the end, one kill for each integer type and operation. (c) State it only. **Settled: (b).** *Moved to the row S22 on 2026-12-31 by M4.8's last session, with `counsel`: the class was not built (2348 gives the tests' evidence to that row); `internal/notes/s22.md`.*
- **2344. A `check` that orders two members of a structure that has ended** (`int *a = &h->x; int *b = &h->y; free(h); CERASTES_CHECK(a < b);`). Found by Audit P (`internal/pending/m4.8/s1/audit/audit-p-report.md`; `fr1.c` lines 7 and 10). *Is it unsound? No false fact comes out of it:* the statement is true of the addresses that the two members had, also where a caller assumes it (an `ensures` under a negation), and code that uses the freed pointers is reported on every build (`lifetime`). But the base reported this `check` and record 0088 lets it through, so it is listed here. The same statement over two elements of a freed array verifies on the base too (`fr1.c` line 9). (a) Keep: one meaning of "one object" for arrays and structures. (b) Ask that the object still lives, for members only: two rules for one operator. (c) Ask it for every ordering in an annotation: closes both; changes what older programs may say, with a comparison of the whole tree. **Settled in the session: (a), stated in record 0088; for the owner's review, beside 2340.**
- **2345. One negation that verified before record 0088 is reported now.** (Fails closed.) `cerastes_check(!(p < ga))` with a parameter `p` and a global or `static` array `ga` verified, because the one-block order asks for `offset_of(p) < 0`; so did a member of a freed block against a member of a new one. Now `p` may lie in another member of the object that holds `ga`, and C orders the two then, so neither answer is provable (Audit P, S1). Question 2201's answer (a) was given on the text "every program that verifies today still does": that is not true of these two forms. No test or example has them (19,893 programs, 7,516 refusal runs: unchanged but for 2201's two). (a) Leave it, stated on the Memory page and in record 0088 item 1e. (b) An axiom "the parent of a complete object is no structure", which decides it: a new axiom, with an audit of its own. **Settled in the session: (a), (b) noted in `m8.md`; for the owner's review, with 2340 and 2344.**

## M4.8 session 2 (2026-12-30): questions from 2346 on

- **2346. How many jobs may M4.8's mutation run use on clang4 by day?** (No soundness content.) The plan gives each row 4 jobs from 05:00 to 21:00 UTC, the owner's rule is 24 for all sessions together; phase 1 needed about 530 more slot-hours and the box was nearly idle (load 6 on 172 cores). (a) 4 as planned;
  (b) 12, the share of the rows that are closed; (c) up to 64 while the load stays low, in this holiday week (recommended). **Answered by the owner, 2026-12-30: "Yes", and then "The yes applies until the end of Jan 3rd when the holidays are over".** Taken as asked: the mutation run alone, up to 64 jobs less what others use,
  until 4 January 05:00 UTC; the other runs of the row keep the plan's share by day. S20 and S21 were told, with a way to hold the run at 4 (S20 used it for its timing).
- **2347. What must the mutation run show before M4 closes?** (No soundness content of its own: no verdict changes. It decides how strong the evidence is that the tests would notice if the encoder lost a check.) Question 2212, settled by the planner for his review, wants a kill elsewhere in the corpus, a new test or a stated
  reason for every survivor, and does not say what "elsewhere" compares. The tool compares the whole text of a check, which differs from program to program: at 60 % of phase 1 3,823 of 5,837 texts had no kill (about 900 may still get one), and of a pilot of 40, 34 were checks that no test tried makes fail. (a) Keep the whole
  text: about 3,000 texts would each need a test or a reason, many of them the same check in another program; M4 stays open until then. (b) Compare by the line of the encoder that builds the check, together with the message it gives the user (recommended): by message alone 367 of 781 were open, 403 by the stricter rule for a kill; a pair
  without a kill gets a test or a reason, or M4 stays open; one line can write a check in several forms and one noticed form covers the others, which the record states, with both lists published and handed to S10. (c) Close M4 with the list, unexplained, as input for S10. **Answered by the owner, 2026-12-30: (b).** Record 0067 item 20.
  The first wording of (b) (by the line that writes the row) would have merged nearly every check of an expression into one unit; `counsel` found that before the question was asked.
- **2348. With which unnoticed checks may M4 close?** (No soundness content of its own: no verdict changes. It decides how strong the evidence is that the tests would notice if the encoder lost a check.) The owner chose (b) in 2347 on the number 403, counted by message alone; counted as (b) says, 1,099 were open at two thirds of phase 1 (65,555 of 95,825 mutants; the question as he read it said "four-fifths", which was wrong).
  Of a random sample of 28, 11 are explained by a neighbouring check that reports the same mistake; that leaves about 590 (400 to 750). The other 17 were measured by breaking a verified program just before the check and dropping it: for 11 Silicon refuses the program all the same, as an internal error (one of them debatable); 2 can never fail;
  4 are not covered: a wrong program might verify, or it could not be shown otherwise. (a) Every open check gets a test: strongest, four to ten sessions by estimate. (b) A fifth reason, "Silicon's own check stands behind it", shown by a run for each line of the encoder and a script over every place (recommended): two to three sessions;
  the tests would not notice a clear error that turns into "cerastes bug". (c) Test only what is judged able to verify, by reading; the rest to S10. **Answered by the owner, 2026-12-30: "I think we do a but run it along side M5 so that we can close our M4".** So: (a), in a row of its own, S22, beside M5; M4's acceptance no longer waits for it.
  Taken from the question's text, where (a) stands as "today's rule": the four reasons of 2212 stay, so a check that can never fail needs a shown reason, not a test; the fifth reason is not one. Two smaller points were asked and not answered, so today's rules stand: the run's second phase (66,873 mutants that make a check
  stronger; every line it touches has a mutant of phase 1) is run as machine time allows, and the function-pointer form of a check (about 175 open units) stays apart from the ordinary one.
- **2349. Silicon's option `--exhaleMode=2` for every program** (1707 (a)'s measurement; no soundness content: the option makes Silicon more complete; two `expect:` headers would change). Lane F's second stage, the whole suite with and without the option, was begun on clang4 on 2026-12-30 with the owner's word and stopped after 25 minutes on his question whether it is necessary: half of it is
  what the full check does, on code that the join replaces. *Known:* one time-out goes (`l1.c` in C23), no false alarm goes (C1, C2, F6 gain nothing), two pinned false alarms report one more wrong `invalid-free`, the time is the same (+0.3 %). Of 11,915 tests 1,528 had run: every C and C++ test among them the same in both settings; three hand-written Viper files differ, one of which verifies
  (`s37_c_member_alias_nofix_fail.vpr`: a right program at a known weakness of Silicon, so harmless). (a) Drop it (recommended). (b) Run the half with the option beside the joint full check, about 3 hours more. **Answered by the owner, 2026-12-30: "a".** The option stays as record 0071 item 13 has it (only for a file that declares a predicate). `mutate.py` over the doc examples and the mask positives
  (his 10 and 49) goes to M4.8's last session by the same reasoning: once, on the joined tree.
## S15 session 7 (2026-12-29): 1563 settled by the orchestrator, for the owner's review

- **1563. A local whose structure has only array members, under a loop's `cerastes_owns(*c)`** (failed closed before: exit 3 on right programs). Part W let `struct arrc { const int tag[2]; }` reach a defect that the plain
  form had already (`struct arr { int a[2]; }`: exit 3 on `main`): the loop stated the object's liveness twice, once for the local and once for the atom. Options: (a) repair the row for both forms (about 47 lines; the `const`
  form is in the plan's list, §2, row W; the plain one is not: a deviation); (b) keep the `const` form refused as before Part W and leave the plain one at exit 3 (M8). **Taken: (a)**, because one condition serves both and a user meets the plain form first. It is in Commit 11, with
  its own must-fail tests; Audit W read it apart (29 plain programs on both builds: no wrong one verifies, none that verified is lost). Nothing to do unless you prefer (b).
## S19 session 1 (2026-12-30): 2222, 2227, 2233, 2235 and 2236 answered by the owner; 2226 settled in session 2; the others settled in the session, for his review

- **2220. No edit inside `loop()` for a quantifier in a `?:` arm of an invariant.** (No soundness content.) Part B's design split such a line in the lowering of loops, which the plan rules out and two other rows edit. The clause stays one line, `c ? (forall ..) : B`; measured by hand-written Viper: the right programs verify, the wrong twins are one error at the invariant. The lint learns the line (record 0086 items 8 and 11).
- **2221. The invariant and the measure of a `do … while (0)` lose the rows of a `pure` application.** (Fails closed in every program found: a dangling pointer there is exit 3, never "verified"; a freed block, a dead block-scope array, a function that requires only `cerastes_live` and an empty range were tried on the base.) `do_once` writes the conditions and drops the statements that belong to them. The quantifier's rows need them (2200 (a)), so it is repaired in S19's Part B: stricter only. The plan expected no change of existing Viper there; if the regeneration names an existing program, the owner is told before Commit 2. Alternative: refuse `pure` applications there, which refuses programs that verify today.
- **2222. May four self-tests that pin a refused position go, now that 2200 (a) opens the positions?** (Fails closed today.) `fql_rej_check_under_or`, `fql_rej_check_in_cond_arm`, `fql_rej_invariant_under_or` (`selftest_cases32.inc`) and `fqa_rej_do_once_invariant` (`selftest_cases113.inc`) build such a program by hand and expect the refusal; the plan's list of flips names the six test files only. (a) Remove the four; the positions come back in `selftest_cases120.inc` as programs that must verify, each with a wrong twin (recommended). (b) Keep them: the four positions stay refused. **The owner, 2026-12-30, in the session: (a).**
- **2223. The refusal of an unindexed read in a `check` covers every pointer argument.** (Fails closed.) Question 2208 named a local array, a pointer parameter and a global array. A pointer local of any origin ends in exit 3 as well, and so does each of them in the invariant of a `do … while (0)`: measured over three reads, six arguments and both places; none verified. One refusal for all. Alternative: the three kinds alone, which leaves an internal error.
- **2224. A quantifier that is no top-level conjunct in the `requires` of a `pure` function is refused.** (Fails closed.) Under `||` on either side and in an arm of `?:` each such function ends in exit 3 at its definition today, applied or not. It gets a refusal at its line and a pin; M8 lifts it.
- **2225. The cap by the caller's own share reaches cells as well as ranges.** (Fails closed: a cap only lowers what a call lends.) The plan's list of changed Viper named a range lent beside a local's address. Table T-A's second report shows an ordinary program that only the cap on cells mends (`int a[2]; g(a, 2, p);`, `p` a parameter). About 1,460 files take the cap, by an estimate from the text, against 668 for ranges alone; the programs that a cap touches are run through Silicon, because a cap can refuse and the text cannot show it. The advisor (Fable) agrees.
- **2226. How large may a structure be that is passed by value?** (Fails closed: a refusal in place of a crash, or of no answer.) The plan's rule, the largest of 256, 512 and 1,024 cells whose pair of tests ends within 60 s (2208), names no number: 32 cells take 54 s, 48 take 155 s, 64 give no verdict in 300 s. (a) 256 cells, counted for one structure type, no limit on nesting. (b) 256 cells and at most 32 levels of nesting. (c) 1,024, just below the crash (about 2,000 cells). **Settled in session 2 after counsel: (a).** It is the smallest candidate and far below every crash measured on a by-value position; (b) would refuse structures of 33 levels that may be verified today, for a crash that has another cause (2238). A function that is declared and never called is refused too, as every refusal of a signature does.
- **2227. May a fifth self-test go, `fql_rej_in_do_once` (`selftest_cases32.inc`)?** (Fails closed today.) It pins the `do … while (0)` invariant that 2200 (a) opens, under another text than the four of 2222, whose count was taken by a search for texts and was wrong. (a) Remove it like the other four (recommended); (b) keep it: that position stays refused and the rest lands. **The owner, 2026-12-30, in the session: (a).**
- **2228. A quantifier given a lambda keeps today's refusal on the left of `||`.** (Fails closed.) With the position open the tool would name the lambda instead (`cerastes-forall_function`), and `tests/run_contracts/forall_decides.cpp` pins `cerastes-unsupported_annotation` at that line. No `expect:` line outside the plan's flips changes, so the encoder decides by the argument's form. Alternative: ask for a seventh flip; the text a user reads would be a little better.
- **2229. In `g || (forall(..) && x)` the rows of `x` stand without the quantifier in their guard.** (Fails closed: more is asked.) In a `check`, a loop's invariant and a `do … while (0)` invariant. The alternative, the quantifier in the guard, is as sound, but puts a quantifier on the left of an implication, which the lint refuses everywhere for good reason. Where the quantifier is what frames `x`, the user writes `x` as a clause of its own.
- **2230. May four self-tests that pin the text of a lent amount be adapted?** (No soundness content: the four programs still verify.) `mc_lend_owns_cell_ro`, `mc_lend_local_copy_owns_cell_ro` and their `_vacuity` twins (`selftest_cases74.inc`) search for the amount with its outer parentheses. (a) Adapt the four (recommended); (b) leave them: an amount less shares stands written out twice in the first cap's step (66 generated files of 33 programs, no measurable time). Asked in the session on 2026-12-30; no answer in 40 minutes: **(b), as announced in the question**, because it changes no expectation.
- **2231. A call whose rows stand before another effect of the same expression keeps the written-out amounts.** (No soundness content; the plan's stop rule.) `keep(p) == keep(p)` with a callee that keeps a share verified on the base and was refused once the second amount was bound before the first call. Alternatives: accept the loss and pin it (a program that verified would be refused, a stop; with three such calls even exit 3). Decided on the emitted text; the lint holds it.
- **2232. The lint follows a run of steps behind a least statement.** (The rule guards the encoder's only `inhale`, so Audit AL reads it line by line.) Record 0081's rule wants the amount bound in the one line right after the statements. As built, that line may be the first step: it holds every least local of the group once, and the steps below it name none and only lower, down to the amount. Alternative: refuse steps beside a least statement, that is, write every such call out, which gives up the caps of item 3 for ranges.
- **2233. Should the amount of a function's own result be capped too?** (Fails closed: exit 3 today, before and after S19.) `int *g = get(); int *h = get(); put(h); return g;` ends without a verdict, because the amount that the function hands back at its `return` is the same sum over chunks that record 0086 item 4 caps at a call. Found by Audit A. The same question holds for Audit A's other correct programs of this kind: a pointer assigned from another pointer local (`g = h;`), results kept in a member or an array element, several calls that keep a share in one expression (`internal/pending/s19/s1/probes/`). (a) Not built: an entry for M8, stated in 0086's "Not built", and on the Memory page once it is decided (the default); (b) the cap of the function's own result in S19's Part C, a change of rule with its own audit and proof. For (b): the triage of M4.8 counts an internal error on a program that looks correct as this milestone's, and entry E20 names two results of a declared-only function; against it: the form is in no row's list. Open, for the owner at session 1's close; blocks nothing. **The owner, 2026-12-30, after the close: (a), M8.**
- **2234. Where does the cap of item 3 stay out?** (Fails closed; the plan's stop rule: four must-fail tests ended in exit 3 instead of their one `permission` error.) `heldgroup_{alias_reads,pred_reads_cell}_{char_lit,int_ro}_keep.c`: the function holds a fixed share of a literal or a read-only array, the parameter is one of its cells, and the callee keeps what it is lent. S16's amendment of record 0075 item 9 (the owner's answer to question 671) keeps the older, larger amount exactly there, so that the group's own row reports the error; the cap undid it. Decided after counsel: no cap where that amendment keeps the older text (`older_text`), nowhere else. Alternatives: no cap in any function that holds a literal (my first rule: it loses the repairs of E19 and E20 there and misses the read-only arrays); a new row for the sum of both shares at the `return` (a better error in more programs, new rows in many files, outside the plan's items); the tests' lines changed (the owner's word only). For the owner's review.
- **2235. A loop invariant may compare a pointer whose object has ended; may the new positions of `cerastes_forall` do it too?** (Touches soundness: not fail-closed. **Answered by the owner, 2026-12-30: (c)**, built with Commit 2.) Found by Audit Q, item 8. `cerastes_forall(nn, b, 2)` with `nn` = `b[i] != NULL`, where `b[1]` points to a freed or dead object, verifies as a loop invariant on `main` today, as `p != NULL` with a dead `p` does; in a `check` the same is refused (`lifetime` for the plain comparison, `unsupported_annotation` for the quantified one). By record 0037 item 12 `==` in an annotation is identity in the model, so the claim is true there and nothing false follows from it; in C the value of such a pointer is indeterminate, and with contracts that run (record 0008) the comparison is executed. Part B opens `g || forall(..)`, `forall(..) || g` and `c ? forall(..) : ..`, and six wrong programs of this form verify there that the base refuses for their position. (a) Leave it: the new positions read as the old one does, said on the page. (b) Every annotation asks that a compared pointer's object is alive, as a `check` does: a change of rule for programs that verify today, a row of its own. (c) The new positions refuse a quantifier over pointer elements until (b) is decided (recommended: nothing new verifies, no consumer asked for it, one condition beside Audit Q's finding 1). Related, older: a `pure` function that only compares its argument (`same(p)`) verifies in a `check` with a dangling `p`. **(b), the owner, 2026-12-30, after the close of S19: a row of its own with S10**, S23 in `plan.md`; the two forms left in the new positions: 2243.
- **2236. May two must-fail tests that pin a false alarm become `verified`?** (No wrong program: an Opus auditor judged both from C, the contracts and the records, with 50 certainly wrong neighbours, all refused; `internal/pending/s19/s1/auditor-A2-report-1.md`. **Answered by the owner, 2026-12-30: (a)**, invariant 1; in Commit 1 as `tests/memory/call_keeps_owned_result_lent.c` and `const_stat_struct_lend_live_keeper.c` with three wrong twins and the pin of what is left, `call_keeps_owned_result_third.c`.) `tests/memory/negative/call_keeps_owned_result_pin.c` (`f` lends `y` to a callee that keeps it and hands back an owned result; the base says that `f` does not give back `*p`; the header calls it a false `permission`, question 394, M8) and `tests/memory/negative/const_stat_struct_lend_live_keep.c` (`holder` lends the liveness of its parameter to a callee that keeps it and promises nothing itself; the base says it does not give back the `const` object `A`; the header explains the error wrongly). Both verify since item 3 caps a lend by the caller's own share. (a) Flip both: they move out of `negative/` with `expect: verified`, and each gets a wrong twin from the audit's probes (`h20_group_and_param_w.c`, `k09_member_kept_w.c`) (recommended). (b) Keep both lines: the cap must stay out where a callee keeps what it is lent, and the false alarms come back, with the repairs of E19 for such callees. Question 394 is mended only in part (a third keeping call; two places of one parameter in the wrong order of atoms): its M8 entry stays, narrowed.
- **2237. One test passes the time limit because of the cap; what gives?** (Time only: the verdict is right.) `tests/memory/negative/static_local_ext_block_borrowed_content.c` in C23 mode: 28 s on the base, 212 s with record 0086 item 3 (three runs each), 8 s with the names and without the cap; over 300 s on a loaded machine. Of the 27 slowest programs compared, one other is five times slower (71 s), the rest lie between 0.6 and 1.6 times the base. Settled: the rule stays, the test is made smaller and its long form goes to `tests/long/`. Alternative: another exception to the cap for one program's time.

## S19 session 2 (2026-12-30): 2241 to 2243 answered by the owner; 2238 to 2240 settled in the session, for his review

- **2238. A large structure owned whole through a pointer crashes the tool: repair it now?** (Fails closed: SIGSEGV, exit status 139, never "verified"; older than the row.) `void f(struct S *p) CERASTES_REQUIRES(cerastes_owns(*p)) {}` crashes from about 450 cells, or from 58 levels of nested structures; owning a single member crashes from about 2,000 cells. The printer of the Viper text (`viper::expr`, `src/viper/emit.cpp`) recurses once for each conjunct of a long `&&`. Found while 2226 was measured. (a) M8, stated in record 0086 "Not built" (counsel's default, taken: no entry of the plan names it, `emit.cpp` is in no row's column, structures of that size give no verdict in 300 s anyway). (b) Print such chains in a loop: a small change whose text would be the same byte for byte; whether another recursion follows is not known. Say so if you want (b).
- **2239. How far does the answer to 2235 (c) reach?** (Not fail-closed if left open: Audit Q's re-read found a program that verified.) The answer refuses a quantifier over pointer *elements* in the new positions. `cerastes_ensures(cerastes_forall(apart, a, 2, q) || c > 0)`, whose predicate compares its plain argument `q` with `NULL`, verified after `free(q)`; the base refuses the program for its position only. The same with the comparison in an argument (`cerastes_forall(flagged, a, 2, p != NULL)`). (a) Refuse, in the new positions, every way in which the quantifier compares a pointer: elements, members, plain arguments used as a value, comparisons in an argument. (b) Pointer elements only, by the letter of the answer. **Settled: (a)**, by the reason the owner's answer rests on (nothing new verifies until 2235 (b) is decided); no program that verified on the base is refused. A quantifier over no elements at all with a dead `p` stays accepted, `cerastes_forall(f, p, 0)` as in a `check`, and `cerastes_forall(f, p + 1, 0)` as in today's positions of a contract and a loop invariant (a `check` reports `lifetime` for `p + 1`): nothing is read or compared, and no rule on the text can tell a dead `p`. The same for `cerastes_strlen(s)` as an argument after `s` was freed (measured: a `check` over it verifies on the base, plain and quantified; a loop reports `permission` on the base and now): the term is the length on entry. **Both are older than the row, not fail-closed, and belong to 2235 (b), which is the owner's.** The base refuses both in the new positions, for the position; so what verifies there is new, and leaving it was the owner's call, which the session made without him when it cut Commit 2: asked at the close as 2243, below.
- **2240. Does the repair of a loop-stepped pointer reach a copy of it?** (Fails closed: exit 3 before.) After a loop that steps `q`, `sinki(q)` and `return q` end in one `lifetime` error since record 0086 item 10 (c); `int *r = q; sinki(r);` and `sinki(q++)` still ended in "cerastes bug". (a) A row at every copy: refuses a right program that verifies today (`int *r = q; return r - a;` under an invariant that only orders the pointer). (b) M8. (c) No row at the copy: a local that got its value from such a pointer is treated as one at a pass or a return. **Settled after counsel: (c).**
- **2241. May the driver give Silicon's Java machine a larger stack?** (No soundness content: an overflow ends without a verdict, never as verified; counsel followed the exception through Silicon and the driver.) Open, for the owner; default (a): not changed. A `main` with eight handed-out `static` locals and nine calls of functions without a body ends without a verdict, because Silicon's stack overflows at the driver's `-Xss128m`; it is the number of statements of one method that counts, so any long `main` with many calls can meet it. The same program verifies at `-Xss160m` (49 s, 6.3 GB). (a) Leave it (M8). (b) `-Xss256m` (not tried: only 160m ran), set by M4.8's last session before the full check: the value stands in the driver, its self-test, `run_tests.py`, `viper_mutate.py`, `test_run_tests.py` and record 0011 item 11, and must agree; it moves the limit and does not remove it, and deep runs use more memory. Recommended: (b). **The owner, 2026-12-30, after the close: (b)**, by M4.8's last session, before the full check; it first runs `internal/pending/s19/s1/probes/c3_static8.c` at 256m, which nobody has tried.
- **2242. Arrays of structures with many members: a row of its own?** (Today it fails closed: no answer. The repair rewrites a contract that the tool trusts without proof, so a mistake in it could let a wrong program verify: it needs a record and an audit.) Open, for the owner; default (a). `struct W v[2]` with eight `int` members and its 16 writes takes 289 s, with a `check` over it no answer comes in 300 s; ordinary code meets it. The diagnosis (question 1982's (b)) found the cause and three changes that together give verdicts in 13, 65 and 187 s (Viper edited by hand, one run each); none is a naming of a value, so the plan's rule (2210) leaves it out of S19, and the first changes one line of the Viper of nearly every program that writes to memory. (a) M8, stated on the page. (b) A row of its own in M4, after the join: one session (likely two), a record, one audit, a regeneration of the whole tree and the lint's five places; the first two changes alone make the programs without a quantified `check` fast (9 s). Recommended: (b), because ordinary programs meet it. **The owner, 2026-12-30, after the close: (b)**, the row S24 in `plan.md`, after the join.
- **2243. Two forms with a dead pointer verify in the new positions of `cerastes_forall`: refuse them there?** (**Not fail-closed.** Both ran on the base in its older positions, where they verify; the base refuses the new positions as such.) A `cerastes_forall` over no elements from `p + 1` with a dead `p` (`c > 0 || cerastes_forall(f, p + 1, 0)` in a loop invariant, `cerastes_forall(f, q + 1, 0) || c > 0` in an `ensures` after `free(q)`: both ran in the new positions too), and `cerastes_strlen(s)` of a freed `s` as an argument in a `check` (in the new positions by reading). The session left them open in Commit 2 (2239) without asking. (a) Leave them, a known gap on the page. (b) The row of 2235 (b): every annotation asks for a live object. (c) Refuse both forms in the new positions now; right programs of that form are refused, none that verified on the base. **The owner, 2026-12-30, in the session: (c), built by M4.8's last session, before the join** (`internal/notes/s19.md`, "For the join"). 2235 (b) is the row S23.
## S20 session 1 (2026-12-29/30): 2260 to 2263 settled by the advisor's read of record 0085, 2264 with counsel, 2265 by the orchestrator on measurements, for the owner's review

None has soundness content: every value that record 0085 keeps is a conjunct of a loop's automatic invariant, which Silicon proves at the entry and at every back edge. A rule that is too wide ends in exit 3 on a right program, never in a wrong "verified". 2260, 2262 and 2263 go beyond the wording of the plan's rule text that the owner approved on 2026-12-29.

- **2260. The type of the index of rule D** (`v[i].m = ..` in a named array of structures keeps the elements below the entry value of `i`). The approved text says "a signed integer local", because the planning's survey feared that an unsigned index wraps round. In cerastes a wrap is an error of its own (record 0022), so no value goes round unseen; table T-D ran an `unsigned`, a `size_t` and a wrapping index. (a) Any integer type but `bool`, no enumeration (taken): `for (size_t i = 1; ..)` is the common loop; (b) signed only: a `size_t` loop keeps the false alarm, M8. An opt-in modular type (M8) must take the rule up again.
- **2261. One flip of the plan does not happen.** The plan listed the self-test case `e1e2b_loop_param_place_same_field_fail` as a flip of Commit 2, from the survey's reading. It holds `*p` of an `int *` parameter while the loop stores a member of a local, and the approved rule never spares a bare pointer's place. (a) The rule stands and the case keeps its outcome (taken); (b) a new rule "a store to an automatic local spares a parameter's place" (`*p`, and `p->k` beside a local of another structure type: `s.n = i` loses `p->k`, on the base too): true, but new semantics without a table; M8, and on the Memory page.
- **2262. Must a stored global be held by name for rule A?** The approved text calls a global "named" only where the function holds it by name, for stores and places alike. That matters for a place; a store `g.x = ..` or `ga[i].x = ..` by name can never write a cell of another named object, however the function came to hold it. (a) The test falls away on the side of the store, and the range places of a held global are spared by a store to another object (taken): two ordinary helpers lose a false alarm (two `static` structures in one function; an element of a held global array beside a local); (b) the approved text: both stay false alarms, pinned.
- **2263. Rule D through nested loops.** The approved text admits an assignment of the index in a nested loop; built so, such a program ends in exit 3, because the inner loop forgets the index and the outer conjunct `i0 <= i` is not preserved (T-D, `n_assign`). (a) Every nested loop that assigns the index, itself or in a loop inside it, carries `i0 <= i` for each enclosing loop that has the rule (taken); (b) no conjunct where a nested loop assigns the index: today's false alarm for every such nest.
- **2264. An older exit 3, found by the advisor and not built** (fails closed). A loop writes a global by name (`g = i`), or calls a function whose contract owns it, while the function holds that global only through a pointer parameter (`owns(*q)`, `q == &g`): "internal check", exit 3, on the base as on S20's builds. (a) Not built; M8, with its programs in `internal/pending/s20/s1/needs4/` (taken, by the plan's stop on forms outside a row's scope). It can be neither refused nor pinned by a test: a refusal would hit `n5_same_value.c`, which verifies today, and an exit 3 cannot be a test's expected outcome. (b) Such a place counts as reached where the function does not hold the global by name: about ten lines, and `n5_same_value.c` would lose its value. The way out for a user: write `*q = i`. **The triage's rule would have kept an exit 3 on a right program in M4.8: say so if you want it there.**
- **2265. The trigger of the kept-value rows that rules A to C add** (time only). With the text of the rows a loop had before (the slot as the trigger), one self-test case (`fqm_old_two_types_outside`, a wrong program with four errors) had no answer in 1,800 s, against 88 to 131 s on the base; nearly every small change of the line cured it, so the text was unlucky and not wrong. The limit was fixed before the measurements: 1.5 times the base's time or 10 s more, whichever is larger. (a) Two trigger sets, the slot and the read of the cell: that case in 80 to 100 s, but one corpus test (`negative/forall_struct_old_loop_pairs_wrong.c`, C23) went from 86 to 99 s to 263 to 298 s: not taken; (b) the read of the cell alone (taken): both within the limit, as every other changed file, 1,396 runs without a changed verdict; the lint takes the form on these rows alone; (c) no kept value where the loop has a user's quantified clause that reads the field: not needed.
- **2266.** Asked at the close of session 1 (time only; no soundness content), settled in session 2: the section "S20 session 2" below.

## S20 session 2 (2026-12-30): 2266 settled by its default after 15 minutes without an answer (asked at the close of session 1 and again at the start of session 2), for the owner's review; 2267 answered by the owner

- **2266. Should the index rule (record 0085 item 6) add its lines to a loop that starts at 0?** (Time only: no answer can make a wrong program verify.) The rule keeps `v[0].x` through a loop that writes `v[i].x` from `i == 1`, by one quantified line for each member that the loop writes: "every element below the start is unchanged". In a loop from 0 nothing lies below the start, and Z3 pays for the line all the same: a loop that fills four `int` members took 288 s with the lines and 216 s without (one run each; the default limit is 300 s). (a) The line in every such loop. **(b) (the recommended default, taken)** No ghost and no line where the text starts the index at the literal 0 (the first clause of the `for`, a declaration or an assignment in the loop's own statement list, with no other write of the index, no label and no `case` between). No program loses anything: the element line is empty there, and `0 <= i`, which (a) would have given beside it, the user writes as today. The lines that such a loop carries for an enclosing loop's pair stay (2263). Record 0085 item 6, third bullet; self-test cases `loop_below_from_zero`, `loop_below_inner_from_zero`, `loop_below_zero_not_written`.
- **2267. How far should the index rule go when a loop writes many members of one type?** (Time only: no answer can make a wrong program verify.) **Answered by the owner, 2026-12-30: (b).** The rule adds one line to the invariant for each member that the loop writes; Z3's time grows steeply with the written members that share a type, without the rule too. `v[i] = z` over elements of 1, 2, 3 `int` members: 6, 13, 57 s without the rule and 7, 13, 65 s with it (one run each); of 4 (six runs on clang4, both modes): 246 to 375 s and 460 to 540 s; of 5: no answer in 900 s without it. The limit fixed before the measurements was 1.5 times or 10 s more, whichever is larger: by medians four members are inside it (1.25 and 1.46 times), in the first round twice the time, and a program of 246 s passes the default limit of 300 s. Four single stores (`v[i].a = i; ..`) stay inside it. Three cheaper forms of the lines (one row for all members; the slot as the trigger; no quantifier) were not shown to be faster. (a) The rule as built. **(b)** The rule only for a type of which the loop writes at most three members per element; with more, the loop forgets them as before, and the user states them in the invariant. (c) No rule: the false alarm of 2202 stays. Record 0085 item 6, fourth bullet; numbers: `internal/pending/s20/s2/time.md`.
## S21 session 1 (2026-12-29 and 12-30): 2300 to 2303 and 2305 to 2307 settled without the owner, for his review; 2304 and 2308 to 2310 answered by him

Record 0087. Each settled answer fails closed: it can refuse a right program and cannot let a wrong one verify. Evidence: `internal/pending/s21/`.

- **2300. A block site written on an address-taken owner's field (F5): must the member be `owning`?** `owns_block(v->data)` in a loop invariant is refused today where `v` is an `owning` local whose address is taken (`pv = &v`). (a) Admit it only where `data` is an `owning` member of `v`'s own pointee (taken): the loop's other rules for such a site ask for the same; (b) admit any pointer member: more programs, but the block of a member that is not `owning` has no rule for what a replacement of `v` leaves behind. Part 3's; not built yet.
- **2301. Which stores say that a loop gives a block its value (F4)?** The plan's text counted a store only if its address goes through a pointer value, and added "or calls a function that gives a block of that type". Measured, that text refused two programs that verify today and changed three that must not change. (a) A store by name counts only in a loop that also calls a function which gives a block of the site's pointer type with values, or owns a cell of the pointee's type through a pointer parameter (taken; the advisor's read widened the second half after a probe, `n1_fill.c`); (b) the plan's text; (c) leave the pin. With (a) a flag only ever turns from true to false. **Overtaken:** the audits found right programs that (a) refuses; F4 is not committed (2310).
- **2302. E9 is not built** (by the condition of 2205). A loop that fills a `must_init` range while its invariant applies a function over the part not yet filled ends in a time-out and not in `uninitialized`. With the flag row as an ending row one shape is reported in 166 s and the other gives no verdict in 600 s. (a) M8 with its programs (taken); (b) build it for the one shape.
- **2303. A root local that the loop assigns counts as a written pointer (F3).** Under a site `v->b`, the loop sets `v = NULL`. Today's test looks at address-taken variables only, and the right program is a false `invalid-free`. (a) Count it (taken): it verifies, with a leak twin that is reported; (b) only address-taken variables, as the plan's text said.
- **2305. Where a user's written block site waits (F3).** The record's first text made it wait behind every site with places; that changed two programs that must not change. (a) It waits behind a site whose ghosts the loop carries and behind an address-taken owner's own site, and not behind entry ghosts (taken); (b) the first text. The order decides only what is held where a cell is read.
- **2306. Which sites get live places (F3).** (a) Only a site of whose block something reads a cell: a later site or its guard, an invariant, the measure, the condition (taken); (b) every site whose pointer may be written: nine programs would carry ghosts that nothing reads.
- **2307. `owns(*v)` and `owns(v->data)` on such an owner stay refused (F5).** The front end adds `owns_block(v->data)` to both by itself, so admitting the written site alone would have turned their diagnostic into exit 3. (a) Refuse any other permission through `v` beside the written site, with the text of today (taken); (b) admit them too: no lowering for them was built. Part 3's; not built yet.
- **2304. May four sets of existing test expectations change (E4, the lint of E21, the cure for two literals)?** No soundness content; no program's outcome changes. (1) E4: the self-test cases `mb_beside_heap_lit` and `mb_beside_heap_ro` with their `_vacuity` variants take the new permission text of a heap place's snapshot; (2) E4: the lint's `NEW_FORM` gets `mb_beside_heap_ro: 3`, `HeldClassTests.COUNTS` goes from 178 to 212, the fixture `snap_mb_beside_heap_ro` is emitted again; (3) the lint of E21: the fixture `snap_mb_range_lit_consume` is emitted again, which moves two `// expect:` header lines from L170 and L171 to L188 and L189; (4) the cure: the row count 6 becomes 9 twice in `loopshare_two_literals_after_live_keep`. The other way for (1) and (2): E4 only for pointers that may hold a literal's or a `const` object's address, with a missed route left as exit 3. **The owner, 2026-12-30: yes** (to all four, as listed).
- **2308. May F3 refuse some right programs that verified before (the plan's §2 stop)?** Fail closed. A loop that uses a deeper owning member (`a.b->x`) only in code that never runs can be a false alarm with F3 where the member may be null at the start or its block has a second name. (1) Accept that limit: F3 lands once an audit confirms that nothing else is refused, with two pins, the Memory page and an M8 entry; (2) accept no loss: F3 waits for another design. **The owner, 2026-12-30: yes to (1), for the next session.** Not confirmed yet: the last audit of session 1 found ten right programs outside the limit (`internal/pending/s21/auditor-report-8.md`, B9), so F3 is not committed.
- **2309. A fifth expectation for E4's lint, which 2304's list had missed.** The fixture `scripts/testdata/s16/loop_blank_literal.vpr`, Viper from before E4, holds the old text of a heap place's snapshot in three lines (`kl_h1__0`, `kv_h1__0`, `kd_h1__0`), which E4's lint rule refuses. No `expect:` line, no assertion, no soundness content. (a) The three lines get the term that E4 writes; (b) the rule accepts the old text too, and would miss the slip it is for. **The owner, 2026-12-30: yes to (a).**
- **2310. May the repair of the false `uninitialized` in `struct_copy_int` (F4, record 0087 item 3) lose one named kind of loop that verifies today?** Fail closed: a wrong program is refused either way (33 wrong programs in two audits, none verified). A right loop that copies `struct buf { int *data CERASTES_OWNING; int n; }` as a whole and also gets blocks from `malloc` is refused today (the pin `owning_field_loop_struct_copy_int_false_alarm.c`, one of the plan's three flips). F4 was built with two rules; each audit found right programs that verify today and that it refused (12, then 10: `internal/pending/s21/f4/README.md`), so it is not committed. (a) One more version in session 2, with one audit: the flag starts false only for a loop that stores a new, not yet written block into the member in every iteration and leaves it there. The pinned program then verifies; a loop that stores it under an `if` keeps today's false alarm. By reading, not built: what can be lost is a loop in which no iteration gets past that store (much as in 2308); a pin and a sentence on the Memory page say so. If the audit finds another loss, F4 goes to M8. (b) F4 goes to M8 now, and the pin stays: the row closes with one flip less. (c) No right program may be lost: the same as (b) until there is another design. The orchestrator and `counsel` recommend (a); without an answer nothing is built (b). The first wording named a class that was too narrow: `f4/programs/counsel3/k1_new_block_then_break.c` lies outside it (verified on the base, refused by F4's second build). **The owner, 2026-12-30: (a).**
- **2311. May F4 land with a one-line narrowing, although its one audit found another loss?** (S21 session 2; fail closed, no wrong program verified.) The third version of F4 (record 0087 item 3) keeps every right `while` and `for` loop but those of 2310 (a)'s class, and loses six right `do` loops that verify today: a `do` loop leaves before the row at the end of an iteration that the rule leans on (`internal/pending/s21/f4/auditor-report-11-f4d.md`). (a) F4 goes to M8, as 2310 (a) says; (b) it lands with "only `while` and `for`", which gives every `do` loop today's Viper back, with tests and a scoped re-read. The orchestrator recommended (b) and asked, since it passes the limit that the owner had set. **No answer within 15 minutes (2026-12-30, 21:22 to 21:37 UTC): (a), the owner's own condition. Not built.** **The owner confirmed it the same day: "Send it to M8".**
- **2312. F3 (loops over a chain of owning members, two of the plan's three flips) goes to M8.** (S21 session 2; fail closed, no wrong program verified.) By 2308 (1) F3 could land once an audit confirmed that it loses only loops that use the inner member in code that never runs; session 1 had set one repair and one audit as the limit. The repair is built; its audit found twelve right programs outside that class (`internal/pending/s21/f3/auditor-report-12-f3b.md`, B10; I ran the shortest on both builds). (a) M8, both pins stay, with a construction that cannot lose as the direction (`internal/notes/m8.md`, "From S21"); (b) a sixth build with three more changes and one more audit. **Settled by the limit, with `counsel` (`internal/pending/s21/counsel-report-4.md`, Q1): (a).** The owner was told, since the plan's acceptance names `chain_null_owner`. **The owner, 2026-12-30: "Follow recommendation on F3": (a).**
- **2313. F5 is built with the places of its own owner only** (S21 session 2; fail closed; for review). F5 (`owns_block(v->data)` in the invariant of a loop whose `owning` local `v` has its address taken) needs `v`'s cells as places, which was F3's second half. (a) F5 waits for F3 in M8; (b) it is built with those places asked for by nothing but a user's site of that shape. The checker refuses that shape today, so no program that verifies can be lost and every other loop keeps its Viper. **Settled with `counsel` (the same report, Q2): (b), with a limit set before the build: one build, one audit, one repair; F5 goes to M8 if a wrong program verifies and the repair does not close it, or if no right program verifies within 300 s on a quiet machine. A right program that it still refuses is a pin, not a stop.**
- **2314. Unsound, in `main` too: a false ownership claim in a loop invariant can verify** (found by the audit of F5, S21 session 2; I ran the shortest on the base, both modes). `CERASTES_INVARIANT(a[0] == 0 || cerastes_owns_block(q))` with `a[0] == 1` by contract and `q == &x` is `verified` (`internal/pending/s21/part3/programs/audit-p/g9_range_guard_plain.c`; seven such programs on the base, six more with F5's form). A written atom whose pointer or guard reads a cell that the loop's places do not hold yet (a range, an array, a later site's cell) reads the default there, is off, and asks for nothing. No program was found whose body does something wrong and that verifies. (a) close it in S21, two rounds at most (the rule of 2026-12-28): such a read is a `permission` error at the clause; (b) F5 refuses its own form, the rest is stated on the page and gets a row, and S10 has it. Recommended (a). **The owner, 2026-12-30: (a).** *For his review* (within (a), "a program whose claim was being ignored may now be refused"): right programs lost are an atom that reads a cell of a later written atom, and an `owns`, `reads` or `live` that reads a cell of an owner or of an `owns_block`, also of one written before it (`internal/pending/s21/part3/programs/audit-r/z01_*`; for `live` there is mostly no way out). No test of the corpus is among them.
- **2315. Fails closed: may the repair of 2314 have a third audit read?** Both rounds that 2314 (a) allows were used. No false claim verifies on the repaired build (r4), but the second round found right programs that `main` verifies and that r4 ends in exit 3 (`internal/pending/s21/part3/programs/audit-r3/d02_st_val_ok.c`, `d02_st_ok.c`, `d07_glob_ok.c`): a claim behind a condition over an owner, then a claim that reads through the first; the second reads ghosts of the first that are not assigned yet. No test of the corpus has the shape. (a) every later user's atom waits too (one test dropped), a third read of that change only, and (b) if it finds anything else; (b) r4 is committed as it is, the programs pinned as false alarms and named on the Memory page. Recommended (a); the default without an answer was (b), his limit. **The owner, 2026-12-30: (a).**
## The C++ library row, session 3 (2026-12-29): 2158, 2159, 2161 and 2162, answered by the owner; 2160 told to him

- **2158. Is question 2043 built in this session, whose plan does not have it?** (**unsound**, older, in `main`, C++ only.) Its answer was (a), the next session that works on C++ contracts; the handoff asked for his word first. (a) This session, a commit of its own with an Opus audit, after part S, else session 4's first
  step (recommended); (b) before part S; (c) session 4. **The owner: "Yes"** (2026-12-29, to the notification that named (a)). *Built before part S after all:* 2160 has the same root and part S cannot land without it.
- **2159. One more existing `expect:` line falls with the refusal of a library class's size** (no soundness content; not in the plan's §1, found by the advisor). `tests/scalar/negative/reject_library_class_sizeof_offset_wrong.cpp` expected `rejected cerastes-unsupported_expression @ L15` at
  `&b[(int)sizeof(std::string) / 8]` (row 40 of record 0084's table T-W). (a) The file goes, as its sibling by 2106; in its place one test tied to libstdc++ (`error postcondition`) and one tied to libc++ (`verified`) (recommended); (b) the file stays with its line changed, tied to libstdc++;
  (c) the line stays, and part S does not land. **The owner: "Follow recommendation"** (2026-12-29): (a).
- **2160. A computed template argument of a library template** (**unsound**, older, in `main`, C++ only, both libraries; found while the advisor's first finding on part S was tried). The front end keeps the template argument list of the naming that came first. With `typedef std::remove_const_t<int> a;`, the
  same over `char`, and a program's own `extern "C" int abs(int);`, `sizeof(std::remove_const_t<std::conditional_t<noexcept(abs(k)), int, char>>)` verified as 1 and is 4 for g++ and clang++ (`internal/pending/cxx-library/s3/orch/a1/b1.cpp`, `b2`, `b3`, `b6`). The same root as 2043. No question: closed in this
  session with it, by record 0084 C9, which reads every template argument list of the program's text; the owner was told on 2026-12-29. *For his review:* `cerastes::seq<..>` takes what C9 (ii) takes, not only a fundamental type's or a plain typedef's name as 2043 (a) says, because an existing verified
  test writes `cerastes::seq<std::vector<std::vector<int>>::size_type>{}` (counsel).
- **2161. A third existing `expect:` line of the kind of 2159** (no soundness content; found by the scan of all C++ tests: 13,888 runs, three differ, 2106's file, 2159's and this one). `tests/scalar/negative/reject_const_struct_copy_computed_member_wrong.cpp` expected `rejected cerastes-unsupported_expression @ L13` at
  `const S u = {(int)sizeof(std::string), 2};`. (a) The file goes; two tied tests in its place, and a new test for record 0084 C1 (e) with another value that the front end computes, if one reaches that rule (recommended); (b) the line changed, tied to libstdc++; (c) the line stays, and part S does not land.
  **The owner: "Follow recommendation"** (2026-12-29): (a).
- **2162. The front end lays out one kind of library class otherwise than every compiler** (**unsound if part S had landed so; `main` is not affected**; the plan's stop "the front end and a compiler differ over libstdc++"; found by the re-read of Audit S's repair). A `[[no_unique_address]]` member whose class ends in a
  bit-field: `sizeof(std::ranges::in_out_result<char, std::formatter<int>>)` is 20 for the front end and 16 for g++-16, g++-15 and clang++-21; 14 of 221 types that the auditor made, all with `std::formatter`. (a) Refuse every library class whose size leans on the unused tail bytes of such a member, whether the compilers agree or not; the
  front end's bug is written down for a fork session (recommended, fail closed); (b) mend the EDG fork first (a fork change, its suites, a pin move; part S waits; the refusal is needed for g++ against clang all the same); (c) part S does not land. **The owner: "A"** (2026-12-29).

## The C++ library row, session 4 (2026-12-30): 2163 and 2164, settled without the owner (they only refuse more), for his review

- **2163. What cerastes reads of a compiler's own configuration** (**unsound if part C had landed without it; `main` has no `--compiler=`**; found by Audit C, confirmed by runs of g++-16 and clang++-21). `--compiler=<program>` took the search list and the version from the compiler's answer and looked at nothing else in it. A Clang
  configuration file, a wrapper script or `CCC_OVERRIDE_OPTIONS` that sets `-D_GLIBCXX_DEBUG` or `-D_GLIBCXX_USE_CXX11_ABI=0` shows the switch in that very answer: a program that claims `sizeof(std::vector<int>) == 24` verified, and that compiler builds it with 56. An entry marked "(framework directory)", as macOS prints them, was left
  out wherever it stood, so a directory in front of the library that replaces its headers went unseen. (a) Refuse such an answer, by the closed list of switches of the check line (record 0083 item 6), and refuse an answer that lists a framework directory (on macOS, whose compiler always lists its own last, only one that stands elsewhere); (b) state both as limits on
  the page, as the switches on a build's command line are (2122). **Taken: (a)**, record 0083 item 3, "What the answer itself shows is read"; stated there: a configuration that sets a switch and takes it back, or sets it only under `-O`, is not seen.
- **2164. Where the build's check is accepted, and which switches it tests** (fails closed for cerastes's own verdicts; a line that passes in a build that it is there to stop is a promise not kept; found by Audit B, its re-read and counsel, by runs of g++-16 and clang++-21). As the plan had it, the line also passed (i) in a group on
  `__CERASTES__`, which no compiler reads, and (ii) in a program that itself defines or undefines what the line reads: `#undef _GLIBCXX_DEBUG`, `#define _GLIBCXX_USE_CXX11_ABI 1`, `#define static_assert(...)` in a skipped group; each program verified, and its build with the switch compiled and gave a wrong result.
  (a) cerastes refuses the line there, the program is right to be asked for another place (taken); (b) state it on the page. *The price of (a):* a header for C and C++ that holds `#ifndef __cplusplus` / `#define static_assert _Static_assert` / `#endif` makes the line refused; so does an own `#undef` behind the line. **Taken: (a)**, record 0083 item 6.
  *The list,* completed by measurement as 2136 asked: 5 names of libstdc++ and 28 of libc++. Left out: `_LIBCPP_ABI_ALTERNATE_STRING_LAYOUT`, which libc++ sets itself on Macs with Apple silicon, so that every ordinary build there would be refused; a build that sets it by hand elsewhere is not seen (no size changes; the page says so).

## M4.8, the last session (2026-12-31): 2350 and 2351 settled by the 15-minute rule, 2352 by `counsel`, 2353 by the 15-minute rule, for the owner's review; 2354 answered by the owner

- **2350. Is a member array reached through a pointer (`p->a`) refused in the new positions of `cerastes_forall` too?** (**Not fail-closed** if left open.) Found while his answer 2243 (c) was built. S19 opened positions for the quantifier (under `||` and in a `?:` arm of a loop invariant or a `check`, left of `||` in a contract, the invariant of a `do … while (0)`); 2243 (c) refuses there a pointer argument `p + c` and `cerastes_strlen` in an argument, because wrong programs with a dead pointer verified through them. `CERASTES_INVARIANT(c > 0 || cerastes_forall(f, lp->arr, 0))` with an `lp` whose object has ended verifies in the same way, and so do `(*lp).arr`, `lp->in.arr` and the form left of `||` in an `ensures` after `free(p)`; a `check` reports `lifetime`. The base refuses these positions as such and verifies the older ones (`internal/pending/m4.8/s3/edg-backend-Q-report-0.md`). (a) Refuse it there too: no test or example of the repository is refused, no program that verified before S19 is lost, a right program sets a pointer variable to the array before the clause (tried). (b) Leave it to the row S23, which asks for a live pointer in every annotation. Recommended (a); asked on 2026-12-31 at 01:07 New York (push and text), no answer in 15 minutes: **(a), built** with 2243 (c) (record 0086 item 8; `tests/memory/negative/forall_reject_member_array_dead.c`).
- **2351. What becomes of S19's two tests that use the form that 2243 (c) refuses?** (No soundness content; existing tests, so invariant 1.) `tests/memory/forall_strlen_argument_or.c` (`verified`) and `negative/forall_strlen_argument_or_false.c` (`error precondition @ L30`) held `cerastes_strlen(s)` as an argument left of `||` in a `requires` and under `||` in a loop invariant. (a) Both become rejections: two `expect:` lines change, his word needed. (b) The programs are rewritten to spellings that stay accepted (the plain condition first in the contract, the length in a variable before the loop), the `expect:` lines stay as they are, and new tests hold the refused spelling. Recommended (b); asked with 2350, no answer: **(b), built**; both report what their lines say, for the same reason at the same line.
- **2352. May three new self-tests of S21 have their expected row corrected?** (No soundness content: all three wrong programs are refused before and after.) The first run of the full check was red on `siteread_range_freed`; `siteread_owner_freed` and `siteread_order_after` had the same kind of fault. S21's Commit 2 (b8d488d616) wrote them, its reports say that the harness had not run them, so this was their first run. The first two named the row `q != NULL`, which holds on that path; the row that fails is the token that `free` took: the index moves by one (question 160 word for word). The third expected two errors, the row before the loop and the row at the end of the body; the first is an unconditional `assert false`, nothing behind it is reached (`Executor.scala`), so the second is never reported for this program: now only the first must fail, and both must still be in the map. This one **takes an expected error away**, which 160 does not name; `counsel` settled it as test mechanics (`internal/pending/m4.8/s3/reports/counsel-report-2.md`), because the C tests `loop_atom_read_order_iteration_freed.c` and its `_false_alarm` twin hold the body's row, and the self-test with the first row put away reports it. Each corrected test was seen to go red when its failing row is put away.
- **2353. How much of the full check runs again after 2352's correction?** (Neither answer lets a wrong program verify; (b) loosens the gate to `main`.) The correction changes the self-test program and one lint fixture; `cerastes` and `cerastes-fe` keep their sha256. (a) All ten parts at the new commit, about four hours. (b) Only the static part, the self-test stage of the seven tests parts, and the tests of parts 4 and 5, which had not run; the other results of `9c769c11c3` count: about two hours less, but the check then stands on two commits, which is a new rule. Recommended (a); asked on 2026-12-31 at 7:25 New York time, no answer in 15 minutes: **(a)**.
- **2354. Does the row S23 also close `!(p <= q)` over two null pointers?** (**Not fail-closed:** a false annotation is proved; older than all six rows, on `main` too.) In a `check` and in an `ensures` the negated ordering of two null pointers is reported as verified, although C++ makes `p <= q` true there. The same comparison in code is `pointer-comparison`, and no wrong executable program is known to verify through it (Audit D: `internal/pending/m4.8/s3/audit-D/p/a08*`, `d06*`; the Memory page states it). (a) S23, which reads the same clauses for his 2235 (b), closes it with one more condition: an ordering in an annotation asks that the two pointers are not both null; some annotations that verify today may then be refused. (b) It stays a stated gap. Recommended (a). **The owner, 2026-12-31: (a).**

## The planning of S10 and S23 (2026-12-31): 2400 to 2408 answered by the owner in the question dialog; 2409 to 2415 settled by the planner, for his review

The plan: `.claude/plans/s10-security-evaluation.md`. The surveys, probes and two cold reads behind the questions: `internal/pending/s10/planning/`, `internal/pending/s23/planning/`.

- **2400. Which rows does the plan cover beside S10?** (No soundness content.) His message read "S10 with S23, S22 or S24". (a) S10 and S23: S23 is the one known gap that is not fail-closed, and `plan.md`'s row says "with S10"; S24 and S22 keep plannings of their own. (b) S10, S23 and S24 as a second lane of the same plan. (c) S10 and S24. (d) S10 and S22. Recommended (a). **The owner: (a).**
- **2401. How much of the evaluation is the Mythos agent's?** (No soundness content; cost.) His words: "This plan should only use the Mythos agent when needed to help reduce costs. The preference is if it's a multi-session milestone that we only use the Mythos agent in the early session and then use the regular agents to fix it's findings." (a) Six areas, one fresh instance each (pointers and lifetimes; ownership at calls; loops; heap, aggregates, predicates and strings; where the joined rows meet; the rest of the application), and two in reserve: at most eight spawns, all in S10's first session. (b) Four areas, pointers and memory only; Opus takes the rest. (c) Nine areas, all Mythos. Recommended (a). **The owner: (a).**
- **2402. Probes during the planning (plan mode)?** (No soundness content.) (a) Run them now, one verifier run at a time, with the binaries of the worktree `m4.8` and files only in the scratchpad. (b) None: each unknown a Step 0 table. **The owner: (a).** Run: seventeen verifier runs and two direct Silicon runs; `internal/pending/s23/planning/probes/table.md`.
- **2403. How far does "remove files not needed for future planning" go?** (No soundness content.) (a) The protocol's cleanup, and the notes this plan supersedes: `internal/notes/s10.md` cut, the notes of closed rows that hold nothing but pointers deleted where nothing cites them. (b) The protocol's cleanup only. (c) A wider prune of `.claude/plans/` and `internal/pending/`. Recommended (a). **The owner: (a).** Done: `s10.md` cut to half; `internal/notes/s18.md` removed (only closed plans, old log entries and its own reports cite it; its one hint beyond pointers is in `done.md`, row 13); `s13.md` and `m4.8.md` stay, because live documents cite them.
- **2404. What does an ordering in an annotation do when exactly one of its pointers is null?** (**Not fail-closed today:** the tool reads the ordering as false, so `!(p <= q)` is proved; C leaves it undefined, C++ unspecified, and on real machines `NULL <= &x` is true. 2354 (a) left this to S23's planning.) (a) Neither may be null, wherever the tool decides an ordering's value (under a negation, in a `check`, as a value): one condition for one null and for two, fail closed; a program that verifies `!(p < q)` with a pointer that may be null is then reported, and the comparison of the whole tree lists such tests for his word. (b) Only "not both null", the letter of 2354 (a): one null stays as two unrelated objects are (record 0088 item 1e), stated. Recommended (a). **The owner: (a).** Built by S23, record 0090 item 5.
- **2405. Are the stop-gap refusals of record 0086 item 8 lifted by S23?** (Fail closed either way.) S19 and M4.8 refuse four forms in the opened positions of `cerastes_forall` "until 2235 (b) is decided" (2235 (c), 2239, 2243 (c), 2350). (a) Lift them, as S23's last part: about half a session more; the question named 24 `rejected` lines of three files that become `verified` and 6 lines of two files that become `error lifetime`. (b) Keep them refused (M8). Recommended (a). **The owner: (a).** *Said with the plan, not in the question:* the four forms are pinned by thirteen files, not five; the plan's §5.5 lists all thirteen and the built cases of `selftest_cases120.inc`, and he approved the plan with that list.
- **2406. How does S23 run against the evaluation?** (No soundness content.) By the survey S23 is no small addition. (a) At once, in a worktree of its own (`s23`): the two share no file. (b) In the evaluation's session, one orchestrator. (c) After the evaluation, as the first part of the fixes. Recommended (a). **The owner: (a).**
- **2407. Must a tie to an old value show that its pointer is alive?** (**Not fail-closed** either way it is left open; found by the first cold read, which showed that the planner's wider exemption, "an operand under `cerastes_old`", let `ENSURES(cerastes_old(p) != NULL)` after `free(p)` through.) `ENSURES(*pp == cerastes_old(*pp))`, the same place on both sides, says that a cell kept its value; verified tests write it and the encoder adds it for `not_invalidating`; contracts that run never execute it (`cerastes_run.h` l. 765). (a) Exempt exactly this tie; every other use of `cerastes_old` over a pointer is asked. (b) Ask it too: right programs whose function holds nothing for the target are refused, and the tool's own ties need the same evidence. Recommended (a). **The owner: (a).** Stated on the page as the one exemption (record 0090 item 1).
- **2408. What does S23 do with the `ensures` of a function without a body?** (**Not fail-closed** if left: nobody proves it in the file that declares it, so `void release(int *p) REQUIRES(cerastes_owns_block(p)) ENSURES(p != NULL);` tells its caller something about a pointer the function has ended. Nothing false follows in the model; with contracts that run the comparison is executed.) (a) Leave it, stated: a contract without a body is trusted whole, and the file that defines the function is where the check at the `return` catches it. (b) Ask for evidence in the contract: its own check refuses an `ensures` that uses a pointer unless an atom of the same `ensures` shows it alive; at least six verified tests change or are rewritten, for his word; about half a session more. Recommended (a). **The owner: (b).** Built by S23's Part D (record 0090 item 3f); the second cold read named the tests (`trusted_ptr_cmp_null.c`, `_input_reads_load.c`, `_input_member.c`, `_desig_not_ne.c`, `_order_weak.c`, `heap_call_results_many.c`), and S23's Step 0 puts the whole list to him in one question (the plan's table T-N).
- **2409. Is an ordering a use like any other?** (The stricter reading.) 2344 (a), settled by M4.8's first session for his review, lets a `check` order two members of a structure that has ended; 2235 (b), his own and later, asks that every annotation's pointer points to a live object. **Settled: an ordering asks for live operands** (record 0090 item 2), which reverses 2344 (a) and the passage "Objects that have ended" of record 0088. No test pins 2344's form (`ptr_order_member_dead.c` orders in code, while the structure lives).
- **2410. Does a pointer that an annotation reads from memory count as used?** (The stricter reading.) `check(n->next == NULL || n->next != NULL)` under `cerastes_owns(*n)` is `lifetime` today (probe b3), as the same comparison in code is. **Settled: yes** (record 0090 item 1).
- **2411. Pointer values read under a quantifier's binder** (`a[i] != NULL`, `a[i].next != NULL` for every `i`). **Settled: one quantified row asks them all** (record 0090 item 4); spiked by hand: Silicon proves it in 8.5 s on two live elements, and its twin with `== write` fails (`probes/vpr/q1b.vpr`, `q1c.vpr`). If the lowering cannot build it, that is a stop, not a refusal chosen in the session. *A limit it leaves, fail closed:* the elements of an array of pointers that a function receives have no evidence a user can write (the plan's §5.6).
- **2412. Do S10's fixes get a planning of their own?** (No soundness content.) **Settled: no;** the plan's §4 is a protocol (one part a cause, the holder by file, a must-fail test from the reproducer, the proof, one audit round, the lint as the next commit), and the list `internal/notes/s10-fixes.md` sorts each finding into it. A finding that needs a change of rule text is his question first; more than ten parts is said in the handoff with a question on order and cut.
- **2413. Which outside programs does the evaluation use?** (No soundness content.) **Settled:** CH2O's 26 `undefined` and 270 `undefined-ellison` tests, which the formalizations lane has on disk (read there, never copied into the tree), and at most 60 ports from Safe C's 605 attack programs, from a fresh shallow clone under `build/` (Apache-2.0 WITH LLVM-exception; ports keep their notice). A program that verifies and is wrong is a candidate finding. No other corpus.
- **2414. Where is a new row reported?** (No soundness content; found by the first cold read: "at the operand's line" would have put a callee's `requires` in a library header, where two calls cannot be told apart.) **Settled:** where today's row for the same clause is: an `ensures` at the `return` and a `requires` at the call, each with a note at the clause; an invariant as its own failure is; a function pointer's type as `function_type_rows` reports (record 0090 item 2).
- **2415. Does a call ask anything new of the callee's own parameters?** (Fails closed.) The call already draws the argument's row, and leaves it out on purpose for a callee that deallocates, so that a second `free` is `invalid-free` and not two errors (`lower.cpp` 26118 to 26121; up to 123 tests expect that). **Settled: nothing new;** item 3d asks only the uses of values that are not the callee's parameters (read from memory, globals).

## S10 session 1 (2027-01-01): 2416 to 2420, **all open, the owner's**; nothing was built, so no answer was taken for him

The evaluation's findings behind them: `internal/cerastes_bugs/`, the fix list `internal/notes/s10-fixes.md`, `counsel`'s two reports in `internal/pending/s10/s1/`. The recommended answers are the fail-closed ones; they are built by S10 session 2 only on his word (the plan's §3.7).

- **2416. What does `p != q` mean in a contract that is proved?** (**Not fail-closed:** a verified program's own `requires` can be false when it runs; no wrong behaviour of code is known through it. Bug 0010; found by A1's confirmation round.) In a contract `==` and `!=` of two pointers mean "the same object and place" (record 0037 item 12). In C a pointer one past the end
  of one object can equal a pointer to the next: `differ(&s.x + 1, &s.y)` is verified against `requires(p != q)`, and the program built with its contracts on stops there. A body's own comparison is checked. (a) Keep the meaning and name the program on two pages (`annotations.adoc` 219, `ordinary-compilers.adoc` about 309). (b) Ask code's one-past-the-end row at every `==` and `!=` of a
  contract: always reports `ensures(r, r == p || r == q)`, which is why record 0037 has no row. (c) Ask it only where a proved clause relies on two pointers being *different*: `!=` in a positive place, `==` under a negation, and both where the comparison is a value; at the call for a `requires`, at the `return` for an `ensures`, and in a `pure` function applied in either. Identity in the
  model implies C's equality, so a proved `==` is never false in the run. **Recommended: (c),** built after `git merge s23`, which changes the same comparisons; the number of tests it touches is measured and shown to him before code lands.
- **2417. May a program use the size of a type that a system or compiler header declares?** (**Unsound today, on macOS only;** bug 0009; found by A6.) `sizeof(va_list)` is 32 for the front end and 8 for both compilers on a Mac; `sizeof(max_align_t)` is 8 for the front end and clang and 32 for gcc. No record speaks of such a type in C; record 0083 item 7 refuses the size of a class of the
  C++ library when no measured row stands behind it. (a) Extend that rule: a size, an alignment or an offset of such a type is accepted only where a comparison with gcc and clang on this host stands behind it (`internal/pending/s10/eval/A6/ty.py` compared about 250 facts); these two types are refused first, in a commit of their own; what the general part would refuse of today's verified tests is
  measured before it lands. (b) Refuse only these two types and keep the comparison as a check. (c) Leave it and say so on the page (not fail-closed). **Recommended: (a).** Giving `va_list` its right size is a change in the EDG fork, so not this row's.
- **2418. Which of the evaluation's fixes have to land before M4 closes?** (Option (c) leaves known wrong verifications open.) 18 bugs: 15 let a wrong program verify, 11 of them on every platform (by reading; only this Mac was run), 3 on macOS only, 1 in a contract only (2416); 2 end in status 3 (fail closed); 1 verifies a text that is no valid program. That is 14 fixes; the plan has 1 (2) sessions, 3 (4) are more likely.
  (a) All 14, the unsound ones first; the two status-3 fixes come last and may go to M8 if the sessions run out. (b) The 12 others; the two status-3 bugs go to M8 now, pinned. Nothing unsound stays open; but 0006 hits right programs that use the very invariant that the Memory page recommends. (c) Only those not limited to macOS; the macOS fixes become a row beside M5: M4 then closes while the program
  built on a Mac can differ from the one that was verified, in ordinary code (`#if __MAC_OS_X_VERSION_MIN_REQUIRED >= 150000`). **Recommended: (a).** The macOS fixes need a Mac.
- **2419. May record 0026 item 2 change for uses of a pointer's value?** (**Unsound today,** with a run that shows it; bug 0013, form (1).) Where the exact order of an expression's checks gives no chain, the record uses smaller "base" sets, which put a check earlier; it calls that sound because an earlier check is no weaker. For the check that a pointer is alive it is weaker: `((free(p), p) < e) + 100 / (one(), d)` is verified. (a) A
  `lifetime` row always takes the exact set; where that gives no chain, the expression is refused (`unsequenced_calls`). (b) Refuse every expression that needs base sets and holds a call that can end an object: simpler, refuses more right programs. (c) Leave it. **Recommended: (a).** The number of verified tests that (a) would refuse is measured before code lands.
- **2420. Does the fix session build a generator of expressions whose oracle tries every order that C allows?** (No soundness content in itself; it adds runs that the plan's §6 does not list, and about a part's work.) Seven of the fourteen fixes lie in the rules for an open order and for uses of a pointer's value, and the class is not shown to be exhausted (A1 found one cause, R2 six more, R2's two auditors one each); no Mythos call is left. (a) Yes, before the sequencing
  fixes are designed, so that they cover what it finds; by regular agents. (b) Yes, after them, as their test. (c) No; the lane MF has the semantics as its unit U14. **Recommended: (a).** The compilers cannot be the oracle: none of those tried ever takes the harmful order of 0015.
