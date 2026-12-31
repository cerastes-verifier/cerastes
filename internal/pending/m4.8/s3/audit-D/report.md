# Audit D: the user pages of the joined tree

Pages at fd18dc90ea (HEAD c7c45aa791 changes no page). Joined build S/frozen/t; base W/build/m4.8/s1/frozen/base. Programs: S/audit-D/p/, raw output: S/audit-D/out/<file>.<t|base>.txt, runner S/audit-D/run.sh (memrun, --timeout=200).

**Verdict: not ready. Seven sentences are false on the joined tree (class 1); each is a text repair. None of them hides a wrong program: every one errs by saying "refused" or "fails" of what works, or by promising an answer where the tool gives none.** Class 4: no blocking finding. Item 5: 23 of 23.
"BLOCKING" below is the brief's class 1, not a soundness hole.

## BLOCKING (class 1)

| # | Page:line | What is wrong | Evidence | Proposed text |
|---|---|---|---|---|
| B1 | verifying.adoc:2326 | Lists a `forall` "on the left of `\|\|`" as rejected. annotations.adoc:1674 says it is accepted. | a01_left_or.c: joined verified, base exit 2 | "...rejected: a quantifier inside another, under `!` (except ...), in the condition of `?:`, in a measure, and an `E` ..." (strike "on the left of `\|\|`") |
| B2 | verifying.adoc:531 | "one of twenty-two names". error-messages.adoc:13 says twenty-three. | 23 sections counted | "one of twenty-three names" |
| B3 | verifying.adoc:1489-1493 | A static assertion that names a library variable or trait "is not checked by cerastes: the compiler checks it". In the body of a pure function that is read it is refused. | a12 (ordinary body): verified. a13 (pure body, `std::is_integral_v<int>`): exit 2, joined and base | Add: "In the body of a pure function that `cerastes verify` reads, a condition that names a variable of a system header (`std::is_integral_v<int>` is one) is rejected: write the assertion outside the function." |
| B4 | memory.adoc:4403 | "a loop that writes a member of a structure by name (... `t.n` beside `int a[4]`) cannot keep any array member of that element type unchanged". S20 lifted it; memory.adoc:2828 says the opposite. | a02 (same structure, another structure, a plain array): joined verifies all three, base three `postcondition` errors | Strike that clause up to the first semicolon. The other two clauses stay (a04 and the pin struct_array_reads_tie). |
| B5 | memory.adoc:2317 | Beside a literal, lending "a structure with an array member as a whole" ends in exit 3. | d01: joined verified, base exit 3. The two neighbours (loaded or global pointer d02, reassigned pointer local d03) are still exit 3 | Strike "a structure with an array member as a whole,". Run the rest of that list again first: S19 has four new verified tests beside a literal (call_lend_held_result_literal.c and three more), and only three of its forms were run here |
| B6 | memory.adoc:538 | For more than 256 values "pass a pointer", with trouble only "from about 2,000 values on". `cerastes_owns(*p)` of the whole structure fails far earlier. | One `int` member read under `cerastes_owns(*p)`: 25 members 15 s, 50 members 49 s, 100 and 300 members no verdict in 200 s, 500 members a crash (exit 139, no message; base too). With `cerastes_owns(p->m0)` alone 300 members verify in 76 s | "Own only the members that the function uses. `cerastes_owns(*p)` of a structure of about a hundred values may not finish within the time limit, and from about 450 values on it crashes `cerastes verify`; from about 2,000 values on, so does the ownership of a single member (known limits; no result is ever `verified` by this)." |
| B7 | verifying.adoc:679, 707, 740 | A jump may pass a declaration without an initializer; the exception at 740 leaves out an array of structures with a `const` member, and 679 and 707 name no exception. (The handoff's remark.) | a07 (`struct item v[2];`, `const int id`, before a `case`): exit 2, "a case label behind the declaration of the `const` object `v`" | 740: "(Not past a `const` array or structure, a structure with a `const` member, or an array of such structures: ...)". 679 and 707: add "with the exception of `const` objects (<<uninitialized>>)" |

## SHOULD-FIX

| # | Page:line | What is wrong | Evidence | Proposed text |
|---|---|---|---|---|
| S1 | memory.adoc:1851, 1861 | **An annotation that is false in C++ verifies, and no page says so:** `!(p <= q)` over two null pointers, where C++20 makes `p <= q` true. Older than the diff. 1851 says that a check reads the ordering "as in code", but the code form is an error. Also: m8.md's heading "From M4.8 session 1 (... all fail closed)" stands over this very entry, and m8-deferred.md says "All fail closed" and leaves it out. | a08 (check) and d06 (`ensures`): verified on joined AND base. `return p <= q;` over the same two pointers: `pointer-comparison` (d05), so I found no wrong executable program through it | At 1861: "An ordering in an annotation is false where a pointer is null, `+p <= q+` of two null pointers too, although C++ makes that one true: so `!(p <= q)` can be proved there. Write `p != NULL` beside it." Correct the heading and give it a row in the list, marked not fail closed |
| S2 | annotations.adoc:1648, 1690 | Question 2243 (c): when the refusal lands, both sentences are false for the new positions. | a11 (`z > 1 \|\| cerastes_forall(zero, a + 1, n - 1)`): verified on the frozen build | At 1690 add: "There, too, a pointer argument has no offset (`a + 1`, `&a[1]`), and no argument is `cerastes_strlen(..)`." **Match it to the positions that the code refuses**; a11 stands in a `requires`. 1697 (the known gap) stays true for the older positions |
| S3 | memory.adoc:2241, 1544 | Measured with the old stack (128 MB). s19.md records the eight-`static` file as verified in 49 s at 160 MB. | not run here | Measure again after `-Xss256m`, then write the sentence |
| S4 | memory.adoc, Loops (2828) | Not on a page: a loop that writes a global by name which the function holds only through a pointer parameter ends in exit 3 (question 2264). | c2_n1: exit 3, joined and base. `*q = i` in its place verifies (c2_way_out) | "A loop that writes a global by name, in a function that holds it only through a pointer parameter (`q == &g`), ends with exit status 3: write through the parameter, `*q = i`." |
| S5 | memory.adoc:2747 | Not on a page: a function that gets two results, hands one on and returns the other ends in exit 3 (question 2233). Ordinary code. | c1_o3c: exit 3, joined and base. Calling `get()` for the returned one after `put(h)` does not help (c1_way_out) | "A function that calls another twice for a result it owns, passes one on for good and returns the other ends with exit status 3 (a known limit)." I have no way out to offer |
| S6 | memory.adoc, Arrays of structures (738) or `const` arrays (2583) | Not on a page: a large constant table of structures. | `static const struct pair t[300]`: verified in 55 s; `t[1000]`: "Silicon did not produce a verdict", exit 3, joined and base | "A table of several hundred structures takes about a minute, and one of a thousand may end without a verdict (exit status 3)." Measure after S3's change |
| S7 | memory.adoc:2959 | Not on a page: what question 2314 leaves as exit 3 (an owner that is null under a true guard; a `reads` false at the first test and true later). | read in m8.md and the deferred list, not run | "An invariant whose condition holds while its owner is null, or whose `cerastes_reads` becomes true only in a later iteration, can end with exit status 3." |
| S8 | verifying.adoc:2343 | The gap of question 2041 is there, but in words that do not say what can go wrong. | read | End it with: "Built with the other library, the program can call another function than the verified one." |

## NOTE

- verifying.adoc:601: a loop without an invariant is verified "with only the facts the verifier derives automatically (that each variable the loop assigns stays in the range of its type)". It also keeps what no write reaches (memory.adoc:2828). Add "and that what the loop cannot write keeps its value (xref)".
- verifying.adoc:219 says that the body of an unread pure function is not verified; only annotations.adoc:1347 says that a `CERASTES_CHECK` in it is not proved. Add it at 219. (First of the three owed sentences. The second, C++ `inline`, is at verifying.adoc:1970; the third is B3.)
- annotations.adoc:1449 names `old<int>(x)` as a recognized spelling; line 285 and the tool refuse it in a contract (a09). Add "(`cerastes verify` refuses the list in a contract)".
- tutorial/arrays.adoc:206, "such a function cannot read a member of a structure yet", is still true (d07: exit 2).
- Too exotic for a page, in my judgement: E8, E14, F9, F11, F12, R7 to R10 of the deferred list. **E15** (a recursion with a heap-read atom, exit 3) is on no page, and I did not reproduce it.
- Record 0011's open point on `-I` of clang's header directory: with `<limits.h>` and `<stddef.h>` cerastes refuses the program (`program_file_read_as_system`, d08, d06). Whether another header of that directory still passes is not determined.

## Item 4, known gaps that are not fail-closed

What the handoffs' section 5 calls "on the page" is there. Found by reading: macros written differently and names that only an optimized build has (verifying 1819, 1839, 2339); reserved names (1819); library switches (488); `locale.h` and `.gch` (203, 210); libc++ and C functions (2343, see S8); the unread pure body (annotations 1347); a `static` in two files (2012, 2087); a header read two ways (2055); one structure with two definitions (1978); a function typedef written twice (annotations 438); recursion through another file (2163, 2170); a contract that cannot be met (2148); a pointer whose object has ended (annotations 1697).
On no page, and the handoff does not claim it: S1; that an ill-formed contract which nothing uses is not read although the file prints "verified"; that the list of forms refused because of the linker is not shown to be complete.

## Item 5

By script: the 23 category names of scripts/run_tests.py against error-messages.adoc. Each has its section, and each section includes an example whose `expect: error` names the category. 23 of 23.

## Not reached

- **Read in full:** verifying.adoc's prose. **In part:** memory.adoc (the paragraphs that the six rows changed, Comparing pointers, Pointer arithmetic, Loops, "What is not supported yet", and single limits elsewhere) and annotations.adoc (forall, orderings, loop invariants, measures, check). **Searched only for limits:** error-messages, integer-semantics, installation, ordinary-compilers, overview, the tutorial.
- So not read for class 1: most of memory.adoc's Structures, Ranges, `const` objects, Allocated memory, Owning locals, globals and fields, lists, Predicates; annotations.adoc's Predicates, Strings, Ghost sequences, Ghost code. A second reader should start there.
- Known limits that I took as they stand, without a run: memory.adoc 1063, 1103, 1443, 1458, 1539, 1583, 2454, 2747, 2959, 3541 to 3565, 4437 (several have pins that the suite runs).
- The deferred list's costs C2, C4 to C8, C12 to C15 were not run. For C1 (five or more `reads` parameters) and C5 (many calls by value over one list) I found no sentence on the pages with a few searches.
- a06 is no evidence: my program was ill-formed.

## Process

One of my commands began with `cd /tmp`, against the common rules; it was in no worktree and nothing was written there. The two runs of the 500-member program (one on each build) crashed the tool; the core went to apport.
