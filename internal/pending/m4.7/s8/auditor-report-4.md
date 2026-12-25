# Audit D (M4.7 session 8, soundness-auditor, Opus): the pages of M4.7

Audited: `W` at 88dc72af (pages), runs on `S/frozen/cq3` and, for the draft of 841, `S/frozen/q841`. Probes `S/audit-d/{p,d,r,nat}`, outputs `out/`. 2026-12-25 01:23Z to 01:40Z.
[R] = read or run by me; [I] = inferred. Pages under `W/doc/modules/ROOT/pages/`: M = memory.adoc, A = annotations.adoc, V = verifying.adoc, E = error-messages.adoc, T = tutorial/function-pointers.adoc.

## Verdict
Two blocking items: one on HEAD's pages, one on the draft of 841 only. Everything else is fail closed, a contradiction or a missing sentence.

## Blocking

**B1. A:423 (and M:1933-1934): an unsound case that no page states, although `internal/handoff.md` §5 lists it as "stated on the pages".** [R]
A function typedef declared twice whose two spellings differ only in the element type of a table parameter keeps the first spelling, silently. Two files that write them in the other order each verify, and a proved fact is false. `p/e1_unit_a.c`, `p/e1_unit_b.c` (Audit T's pair, `ensures(r, true)` added to `go`): both `verified` in C23 (both emitted in C++20 too); linked, `go()` returns -1 where `im` proves `r >= 0` (gcc 16, clang 21, -O0 and -O2: `nat/`). M:1933 speaks only of a typedef of a function *pointer*. A:423 reads as if every difference were compared.
Write at A:423, after "repeats the contract.":
> One difference is not noticed: where the two declarations differ only in the function type of a table's elements (`+typedef void run_fn(step_fn **t)+`, then `+typedef void run_fn(int (**t)(int))+`), cerastes and the compilers read the first. Two files that write them in a different order read two contracts, and a wrong program can be reported as verified. Declare such a typedef once, in one header. The same holds for a typedef of a function _pointer_ (xref:memory.adoc#callback-rules[The rules for callbacks]).

(M:1923 needs the anchor `[#callback-rules]`.)

**B2. The draft of 841 (`pages/pages_841.py`), last two sentences: the gap that stays open is not called one.** [R] Blocks 841's commit, not HEAD.
"It is then a promise about this file's own object, which no other file's verification checks" does not tell a user that a wrong program verifies. `d/d05_own.c` and `d/d05_other.c`, each with its own `static int counter` and the same contract of `next`: both `verified`, `CERASTES_CHECK(counter == 1)` included; the binary has `counter == 0` (both compilers, -O0 and -O2). Write in place of "It is then a promise ... `-D` options.":
> *This is a known gap: a wrong program can be reported as verified.* If another `.c` file has a `static` of the same name and the same contract, each file proves the contract for its own object, and nothing compares the two. So do not copy such a contract into another file, and do not build one file twice with different `-D` options.

Until 841's commit lands, HEAD's pages say nothing of the header form, which is unsound today (`cq3` accepts `d/d06_ext_body.c` and `d/d10_designator.c`; `q841` refuses both). The commit and its paragraph must reach the owner's push together with commits 17 to 19.

## Should fix

**The draft of 841**
- **S1. "Declare the variable `extern` and define it in one file" is a repair that cerastes refuses.** [R] Every file that only includes such a header is rejected at the `extern` line, whether or not it uses the variable (`d/d01_use.c`, `d/d01_nouse.c`: "a global variable defined in another translation unit (M8)"); M:1709 says so. The new message in `encode.cpp` gives the same advice. Write:
  > Pass the object's address to the function instead (`void tick(int *counter)`), which every file can verify. (The usual C, `extern` in the header and one definition, is not supported yet in the files that only declare the variable: xref:memory.adoc#globals[Global variables].) For a function, give it external linkage and define it in one file.
- **S2. "an element of a `const` array of integers [is] accepted" is false for a function without a body.** [R] `d/d02_arr.c` is refused ("a read of a `const` array in the contract of a function with no body"), as M:2036-2038 says; with a body it is accepted (`d/d13_arr_body.c`). And "mean the same in every file" contradicts V:1739-1742 (a constant may have another value in another file). Write:
  > A named constant and a pure function stand for their values and are accepted (keep both in the header that every file includes); so is an element of a `const` array of integers in the contract of a function with a body. A pure function whose body is in the `.c` file may not be named by a contract of a header.

  The last sentence is record 0076 item 8's refusal; not run.

**Contradictions between pages** [R]
- **S3. M:647-648** (Structures, "Not supported yet"): "members that are `void *` or pointers to functions". False since Part C (M:1796). Write: "members that are `void *`,", and at M:383 "integers, `bool`, enumerations, pointers, function pointers (<<function-pointers>>) and other such structures".
- **S4. M:3687-3688**: "pointers to unions, to functions and to structures that are not supported". Write: "and pointers to unions and to structures that are not supported (function pointers: <<function-pointers>>);".
- **S5. A:1271-1272**: no predicate or pure function, "read or not, may use ... a function that is neither pure nor a predicate". False since commits 18 and 19: `p/f05_unread_getter.c` and `p/a01_unread_pred.c` are accepted, `p/f06_unread_call.c` is refused. After "neither pure nor a predicate" write: "(but for the name that a callback is compared with, `p->cb == add_one`, in a predicate or a getter)".
- **S6. A:137-140**: "Of the variables outside the function, `cerastes verify` accepts only constants". False: `p/b01_global_contract.c` verifies, and M:1606 and M:1760 build on it. Write: "Of the variables outside the function it may name constants (xref:verifying.adoc#constants[named constants]) and the file's global variables (xref:memory.adoc#globals[Global variables]); the same holds for ...". Older than this row.
- **S7. M:1696-1698**: "A `const` global array [is] not supported yet". False: `p/b02_const_global.c` verifies; M:2018-2028. Write: "A `const` global array is read-only (<<const-arrays>>); a global initialized with `&table[2]` is not supported yet;". Older.
- **S8. A:1135-1136** ("A loop's `decreases` may be a getter's value over an instance of its invariant") against M:3537-3538 and M:3553-3554. Refused for a list held by reference (`p/c05_measure_head.c`). Add: "(not over a list held by reference: count with an integer)". The same reading at M:3482, "and may be the measure": write "and may be the function's measure".

**A limit or a trust that no page has where a user would look**
- **S9. Two functions have two addresses** (record 0076 item 2). [I] for the effect: no linker with the option is on this machine. No page says it, and `p->cb != f` in predicates now makes it a fact that contracts rest on. Write at V:1691, after the paragraph:
  > cerastes takes two functions to have two addresses, as C says. A linker option that merges functions with the same code (`--icf=all`, `/OPT:ICF`) breaks this: a proved `p->cb != f` can then be false. Do not link a verified program with it.
- **S10. No `static` local beside a predicate instance.** [R] Only T:173 has it, and only for callbacks. `p/c08_instance_static.c` has no callback at all and is refused, and so is `p/c11_instance_bodiless.c` (a call of a function without a body, beside an unrelated exported function with a `static` local). The message ("an atom beside an instance in the contract of 'stamp'") names nothing that the user wrote. Write at A:997, after "is rejected (...).":
  > A function whose contract holds an instance may not reach a `static` local: its own, one of a function that it calls, or, where it calls a function defined elsewhere or through a function pointer, one of any function that other files can call or that became a function pointer. cerastes rejects it at the function (`cerastes-unsupported_expression`, "an atom beside an instance"). Declare the other function `static`, or pass the value in as an argument.
- **S11. A function whose contract holds an instance cannot become a callback.** [R] A:409 says it of the type only. `p/b03_instance_cb.c`: `function-type: ... [permission] calls `clear`, which needs `cell(the argument)``. Add at A:409: "So a function whose own contract holds an instance satisfies no function type (`function-type`, with `permission` or `leak` in the brackets)."
- **S12. Many calls on one list do not end.** [R] The tutorial's program with ten `push(&head, i)` in place of three: "Silicon did not finish within 300 seconds", exit 3 (`p/c06_push10.c`; two other runs beside it part of the time). Write at M:3511, after "has no list yet.":
  > Each call that takes `&head` makes the next one slower to verify: in one function, up to six take seconds, eight about a minute, and ten do not finish within the default time limit (exit status 3, no verdict). Write a loop, or split the function.

  (Six and eight are il-analyst-2's figures: 9.1 s and 48 to 69 s.)
- **S13. Exit 3 on a correct getter.** [R] `p/a10_dead_arm.c`: "Silicon's output is not a banner and one verdict", without a line of the program. Write at M:3470, at the end:
  > A getter must not read memory in a branch that the predicate rules out (`w->on_click == NULL ? 0 : w->count` where the predicate says `w->on_click == NULL`): `cerastes verify` then ends with exit status 3, a tool failure and never a verification. Leave the branch out.
- **S14. Exit 3 on a correct program with a `static` local.** [R] `p/i2_long_ok.c`: a local `long` array lent through a pointer while a `static int` is in play, "cerastes bug". M:2004's list is about literals only. Add a rule after M:1950:
  > * A call through a pointer that is lent a local array, in a function that has or reaches a `static` local of another type, can end in a tool failure ("cerastes bug", exit status 3) although the program is correct. Move the `static` variable to file scope.

  The remedy is [I]: not run.
- **S15. The counter that nobody hands out** (question 825). [R] M:1773 speaks of a function that "hands out the address of its `static` local"; `p/b06_counter.c` is refused for `static int n` in a function that returns `n`. Write at M:1782, before "Otherwise declare":
  > cerastes judges this by types: where some function of the file returns an `+int *+` under a permission, it may hand out any `static int` that it can reach, so a counter whose address nobody takes is rejected too.
- **S16. Two lists given up at once.** [R] M:3540-3543 lets a reader combine "gives one up" with "two lists"; `p/c09_two_given_up.c` is refused, `p/c10_two_empty.c` verifies. Add at M:3543, after "both may be empty.": "A function that gives up two lists by reference keeps both instances and says that they are empty (`*a == NULL && *b == NULL`)."
- **S17. V:1714**, "or make the variable a file-scope one that the contracts name": the file that only declares it is refused (`d/d11_use.c`). Add: "(the other file, which can only declare it `extern`, cannot be verified yet)".

**The callback clauses and the getters (Part Q)** [R]
- **S18. E:1419-1424** (`fold`) knows value clauses over a getter only, and M:3408 sends a reader there for a callback. Add after E:1424's block:
  > A clause over a callback is checked in the same way: "folds `armed(w)` while `w->on_click != NULL` may not hold", or "... while `w->on_click == positive_part` may not hold". Set the callback before the `fold`, or test it.
- **S19. E:1452**, "(an argument, an initializer, an assignment)": leaves out a `return` and a comparison, where commit 18 puts the error (`p/a02_read_pred.c`: at the predicate's line). Write "(an argument, an initializer, an assignment, a `return`, a comparison with its name, in a contract or a predicate too)".
- **S20. M:3466**: "A getter of type `int`": say "(in C not `bool`)". `p/a09_bool_getter.c` is refused in C23 and verifies in C++20.
- **S21. M:3467-3468**: say what such an `ensures` may be: "It may say `r != NULL` or `r == NULL` and nothing else (not `r == positive_part`)." (`p/a08_getter_ens_f.c`.)
- **S22. A:1285-1287** can be read as if a getter took a callback as a parameter ("parameters of those types"). It is refused (`p/a07_getter_cb_param.c`). Write "and takes parameters of those types (no callback) or pointers to them".
- **S23. A:1247-1248**, "a read of a pointer member as a value": add "(but a callback, in a getter)".
- **S24. M:3428**: `[[maybe_unused]]` stands before the macro only (`p/f03_mu_first.c`, `p/f04_mu_after.c`), against A:946's "Write the macro first". Write "(and `[[maybe_unused]]` in front of the macro, `[[maybe_unused]] CERASTES_PREDICATE static bool ...`, ...)".

**The tutorial** [R]
- **S25. T:177-203 rests on a contract that the chapter never shows.** `push` by reference is in neither block (tags `list`, `filter`, `main`); the lists chapter has `list_push` by value. The reader cannot see why `nodes_count(head) == i` holds again after `++i`, and the note at line 53 points at a clause he has not seen. Show `push` before T:182 (a tag in `fnptr_build_loop.c`), with:
  > `push` takes the link as `filter` does. It asks for a list shorter than `INT_MAX` and promises one that is longer by one, so after `push` and `++i` the count is `i` again.

**Milestone names on user pages** [R]: A:544 (M6), A:1132, A:1237 (M8), A:2020 (M7), M:2990, M:3035 (M4.8), M:3037, M:3039, M:3040, M:3112, M:3116, M:3123 (M8), M:3109 (S14). A:1132 and A:1237 are in the audited sections. E:682 quotes a real message: leave it. The messages themselves say "M8, record 0076" (older practice).

**Overview** [R]: "What it verifies today" does not name function pointers, lists or strings. One bullet: "*Function pointers:* a contract on a function type, callbacks in structures and tables (xref:memory.adoc#function-pointers[Function pointers])."

## Ten claims that I trusted little and that hold
| Claim | Run | Result |
|---|---|---|
| M:3429 a predicate that nothing uses is not read | a01, a02 | true |
| M:3424-3427 `== f` gives a call without a test, `!= f` does not | a04, a05 | true |
| M:3438 a getter in a loop's invariant, across a call, against a name | a04 | true |
| M:3468 without the `ensures` a caller does not know | a06 | true |
| M:3553 a loop that does not use `n` asks for neither | c04 | true |
| T:173-175 the limit and its repair | c01, c02, c03 | true |
| V:1789 `set_hook(again); fire();` verifies | b05 | true |
| V:1707-1712 the gap of a handed-out `static` local, both directions | g01, g02 | true: the wrong facts are proved |
| M:1768-1787 the addresses that are accepted and refused | l15 to l21 | true, all seven |
| M:1933 a pointer typedef declared twice | l22 | true |

Also: 17 forms that the pages list as not supported (M:1886-1948, M:3470, V:1851-1860; `r/l01` to `l13`, `l23` to `l25`, `l27`), encoder only: each refused as the page says. `r/l28` was a wrong probe of mine (parameter order) and says nothing.
Console texts: the 16 blocks of the audited sections, compared by script with a run (`console.py`): identical.

## Trusts and gaps of record 0076 that are on a page, in words a user can follow [R]
726 in both directions (V:1704), 824 and 828 (M:1773-1787), 832, 833, 836, 838, 839 (V:1955-1964), 834 (A:1271, but S5), 835 (V:1846, V:1682), 837 (M:3538, but S8), 744 (M:1933), the recursion through another file and the external `const` table (V:1777-1791), a write through a kept address (V:1721), the trusted function of a type (V:1686, A:401), many `static` locals (M:1949). V:1722's "A `static const` array is not covered by this rejection" is terse; no wrong `check` through one is known to me.

## Not done
- C++20 through Silicon, but for one probe (a09); the encoder probes `a01` to `c05`, `e1` and `f01` to `f04` in both modes, all others in C23 only.
- S9's effect in a binary; S14's remedy; the last sentence of S2.
- 841's rule itself: only its draft page against `frozen/q841`, 16 encoder runs.
- The sections of M, A, V and E outside the briefing's list were searched for statements on callbacks, not read whole.

Runs: 49 verifier runs through memrun, at most 3 at a time, none killed for memory; one reached the time limit (S12). No process left. Nothing written outside `S/audit-d`.
