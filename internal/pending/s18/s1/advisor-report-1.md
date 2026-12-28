**Proceed after the changes: file both sections once M1 to M5 are in the text of 0076; Part U needs only wording. 5 questions settled, 0 the owner's.**

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18. Nothing was run and no file was written (the brief says you save this to W/build/s18/s1/advisor-report-1.md).

## Must change before filing (0076, Part H)

**M1. Item 26 (N3): a header that ends in `}` can still be finished by the primary file (blocking; not run).**
- "So no declaration ... is finished by the primary file" is false for a header part that ends in `}` with balanced brackets.
- Candidate pair, on p6b's base (accepted today, W/build/s18/s1/il-analyst-report-2.md:41): `h.h` holds `static const int N;`, the contract `r == N`, and ends with `static const int N = sizeof (char){ 0 }`. `a.c` continues ` + 2;`, `b.c` ` + 3;`.
- Same shape: `(const struct { int a; int b; }){ 3, 4 }` continued by `.a;` or `.b;`. In C++, `= int{ 3 }` continued by ` + 1;` (that one is in the one-definition class).
- N1, N2 and N3 as drafted all pass it; item 8 passes it as it passes p6b.
- Text, fail closed whatever the probe gives: "the last one is `;`; or it is `}` and the next token of the output, in whatever file, is an identifier or a keyword that is no operator spelling (`and`, `or`, `xor`, `bitand`, `bitor`, `not_eq`, `and_eq`, `or_eq`, `xor_eq`), or `[` `[`, or there is none".

**M2. Item 26: the brackets include the digraphs, and "balanced" is nesting (blocking).**
- Pair: `h.h` holds `struct s;`, `void put(struct s *p) CERASTES_REQUIRES(cerastes_owns_block(p));` and ends `struct s <% int a;`. `a.c` continues `int b; %>;`.
- A count of `{}` alone sees balance and a last `;`. The structure's `decl_position` is in the header, so item 27 is silent too.
- Name `<%`, `%>`, `<:`, `:>` in the text; add a must-fail test.

**M3. Terms: "the last include" is defined by the spelling `#include` (blocking).**
- The front end also reads `#include_next` and `#import` (W/src/backend/pp_scan.cpp:211 and :226; 0074 item 18's table).
- With `#define N 3` above `#import "h.h"` as the only opener, there is no "last `#include` line", so the `#define` stands above nothing.
- Text: "the last line of the primary file through which the front end opens a user header (the output's return marker, checked against the source-file record); that line must be an `#include` directive, else it is refused there".
- Must-fail tests: `#import`, `#include_next`, `%:include` and a computed include as the last opener.

**M4. Item 27: a header predicate's body in C is not reached (blocking; cold-read-3's point, still open).**
- "the body of a specification function that item 8's walk enters" excludes it: W/src/backend/encode.cpp:11738-11741 enters a predicate or an instance getter only under `contract_of_inline_` (a C++ `inline` function's contract).
- Pair: `h.h` holds `struct s; struct wrap { struct s *in; };`, a predicate `pw(w)` with body `cerastes_owns_block(w) && cerastes_owns_block(w->in)`, and `void f(struct wrap *w) CERASTES_REQUIRES(pw(w));`. Each `.c` file defines `struct s`.
- No clause of item 27 fires: the application is over `struct wrap`, `in` has no marker, the body is not entered.
- Text: define the set by where the atom is written, not by the walk: "every permission atom, predicate application and `owning` marker written in a user header that the run reads: in a contract, in the body of any specification function reached (C predicates and getters over an instance included), on a member".
- Item 8's reason for staying out (a header's `static` names stay usable) does not apply to this test. Must-fail test with the pair.

**M5. Item 29: the premise and the "Still trusted" list (blocking; text only).**
- Premise: "opens the same files **under the same names**". `__FILE__` in a header is the name it was reached by (`"h.h"`, `"./h.h"`). No accepted route is known (report 3's string routes were all refused), but the claim should not rest on that.
- The list replaces item 8's, and does not name everything left. Add:
  - a contract that a `.c` file writes itself on a function of another file, whatever it speaks of (0011 item 6); the draft names only "its own `static`" and "a structure of its own";
  - a header's macro or template that the primary file instantiates over its own things (item 27's `OWNED(p)`);
  - a contract in a protected file (vlibc's, a library's) read under the primary file's own text; items 25 to 27 do not run there and 0011 item 4 guards macros only;
  - how a header is reached; a file that changes during the run; the old list's M6 note.

## Should change

- **S1. Item 27 as what is accepted** (1720's lesson). "Only compared, copied or passed on" is the remainder of a refused list that ends in "needs its complete type in another way". Write instead: a type that is such a structure, or holds one by value (member, base, element, template argument), may stand in a user header's annotations only as the pointee of a pointer that is compared with `==` or `!=`, copied, or passed to a function the same rule judges. Everything else is refused: `sizeof`, `alignof`, a member, arithmetic, `cerastes_old(*p)`, `cerastes_whole`, a cast.
- **S2. Item 25 (i): name the scan and which way it errs.**
  - For protected files `pp_identifiers` is exact only under a verified file's refusals (W/src/backend/pp_scan.h:188-191). Use the raw runs there (`pp_raw_scan`, :176-186) and say that a word in a comment or literal counts.
  - Say that the directive scan leans on `ambiguous_source_text` (0074 item 18).
  - Cross-check: every macro entry of the IL placed in the primary file above the last include is a line `pp_directives` returned, else exit 3. A `#define` the scan misses leaves no token and no record.
- **S3. Item 25 (ii) and N2.** A start that is not known counts as in another file (as 0011:121-124). A record that starts on a directive line ends on it: N2 (i) exempts those lines.
- **S4. The two builtins are refused by text only.** For a pasted `__BASE_FILE__`, add "or an invocation record of it", or pin that the string rules refuse it. A pasted `__INCLUDE_LEVEL__` is harmless (the level follows from the same files in the same order plus "read once"); say so.
- **S5. Wording.** N1 does not count the primary file's `#` lines (the accepted pragmas print). N3: "or there is no token". An `#embed` resource is no user header.
- **S6. Item 28.** The driver step runs unconditionally behind `check_unlisted_pragmas`, which calls `readings.stop()` (W/src/driver/verify_main.cpp:919-932): hold the output before it, and a missing output is exit 3. The files of the output and of the IL's records are one set, else exit 3 (they come from two front-end runs).
- **S7. Item 30** gains `cerastes_live` and M1's next-token rule, with their ways out. Add pointers in 0011 item 4 and in 0076's section on question 745.
- **S8. 0073 item 19:** see question 4.

## Notes

- **Tests the additions owe** (invariant 2).
  - Must-fail: the primary file opened again (by itself, by a header, by a link); both builtins; p6a, p6b, p6c; M1's and M2's pairs; r5, r10, x, y, p4b, p5, p5b; `__has_warning(` and `__has_cpp_attribute(` over an include. All twelve operators are predefined macros (W/third_party/edg/src/macro.c:13245-13332); seven were probed.
  - Must-verify: `lemma_own.h`; a define-only last header; a last header that ends in a function body, in `extern "C" }` or in a namespace, followed by a declaration that begins with `[[`.
- **Change (c) stands.** A second net over raw lines would refuse `#if 0` text above includes and buys nothing once those operators are pinned.
- **State log.** W/build/s18/s1/orchestrator-state.md:23 reads as if this call was refused; correct it for the status entry.
- **Deviation 1.** `src/driver` is edited and half B edits `two_readings.cpp`; it goes into the status entry.
- **Record table.** It cites `internal/pending/s18/s1/`; the reports are still under `build/`.
- **Question 1721.** The owner hears at the close that `-D_GNU_SOURCE` is refused.

## Questions

**1. A pair inside item 29's claim.**
- Soundness first: unsound as drafted at M1 to M4; each has a fail-closed text.
- Ruling: settled. File with M1 to M5.
- Why:
  - N1 to N3 and the crossing probes hold, with S3 added.
  - File names are safe by identity, with S6 added.
  - What the output does not show is carried by the directive scan (S2) and the records.
  - (i) and (ii): I found no way through. Every read of a macro is a token, a record, or a paste into `defined` (0011).
  - Below the include: a redeclaration, a default argument and an explicit specialization fall to item 8 or to the compiler; an enumeration needs nothing; the attribute behind `}` is M1's class.
- The alternative: file as drafted and leave it to Audit H. That puts four known candidates into filed rule text.
- Agrees with the caller's recommendation: yes, with changes. The caller missed M1 to M4.

**2. Item 27.**
- Soundness first: fails closed.
- Ruling: settled.
  - `cerastes_live` is in. It goes beyond 1718's words and §2 H's list: log it, put it in item 30, home M8.
  - "Only compared, copied or passed on" is not safe as written: S1 and M4.
  - `decl_position` is enough for a structure, union, class and explicit specialization (report 2).
  - An enumeration needs none: a fixed one takes its underlying range (W/src/backend/encode.cpp:52654-52658), an unfixed incomplete one is refused (:52544-52548).
  - Not shown: a member class defined outside its class, and `box<s>` (its position is the template's).
- The alternative: accept `cerastes_live`. That is sound only if its encoding is free of the layout, which is not established.
- Agrees with the caller's recommendation: yes on `cerastes_live`; no on the wording. If the opaque-type must-verify test needs liveness for a comparison, its way out is the private header.

**3. Item 28's order.**
- Soundness first: fails closed.
- Ruling: settled. No run ends verified with an item unreported.
- Why: every gate that reports ends the run with exit 2 (verify_main.cpp:834-932; encode.cpp:12156 and 54695-54737), and a run with no function is exit 2 (verify_main.cpp:851-858). S6's conditions apply.
- The alternative: none needed.
- Agrees with the caller's recommendation: yes.

**4. Part U, item 19.**
- Soundness first: no soundness content.
- Ruling: settled. File it with two wordings.
- Why:
  - `C` is weaker than or equal to what a guarded read needs, by the range rule.
  - Wrong either way, it fails closed: a read without its `unfold` is `permission`; there is no row and no `inhale`.
  - The range rule holds for item 18's forms (0073:359 has no loop condition).
  - No class makes a wrong program verify.
  - One class of correct programs is missed: item 18 opens for "reads or writes ... or passes" (0073:359), and item 19 says "read". `(a && n->next->v > 0) || (n->next->v = 1)` would lose its opening.
- Wordings: use item 18's words for the places. "Plain" means automatic, bound to no reference, not captured; a ghost assignment is a write (`writes_local` lacks it, cold-read-1).
- The alternative: none.
- Agrees with the caller's recommendation: yes.

**5. Forgotten or claimed too much.**
- Soundness first: no soundness content beyond question 1; this is the wording of claims.
- Ruling: settled, by M1 to M5 and S1 to S5.
- Why, the sentences that claim too much: item 26's "So no declaration ..." (M1) and item 29's "nothing of either file's own text can reach it" (true only with item 27 and M1).
- The alternative: none.
- Agrees with the caller's recommendation: yes, with those changes.

## Checked

- Read: both drafts; the plan's Context and §1 to §3; 0076 item 8; 0011 items 2, 4 and 7 and its amendment; 0073 item 18; 0074 item 18's rule; the three cold reads; both surveys; il-analyst reports 1 to 3 and the probes p6b, r10, u1, bx to z; the state log.
- Read in code: `two_readings.cpp` `tokenize` (361-448); `verify_main.cpp` 796-982; `encode.cpp` 11718-11761, 12152-12314, 52530-52703 and 54642-54737; `pp_scan.h`; `macro_channel.cpp` 40-99.
- Confirmed: `-D_GNU_SOURCE` is refused (0011:22-24).
- Taken from the brief and the log, not verified: the owner's "A" to question 1730; every "accepted" or "refused" outcome of the probes; T-H1's counts.

## Needs

Runs for you to assign, with `--cerastes_verify_selftest=silicon_timeout`. None blocks Commit R if the fail-closed texts are taken; all come before Commit 1's and Commit 2's code is frozen.

- (a) M1's pair and its `.a;` variant: accepted today?
- (b) `stream_check.py` with M1's next-token rule over the 39 verified and `error` files. A flip is the plan's stop.
- (c) `#define N 3` above `#import "h.h"`, and above `#include_next "h.h"`.
- (d) `import "h.h";` in C++20. Expected: refused.
- (e) The IL position of `struct outer::inner` defined in the `.cpp` file and of `box<s>`, and whether an atom over `box<s>` is accepted.
- (f) M4's pair on the base.