# Re-read EP2 (Opus): the pages after Audit EP, and the last change of the source
**Verdict: PASS with should-fix.** Nothing blocks: no wrong program verified, and the source change alters a comment and one refusal text only. Seven should-fix texts on the page (S1 to S7), one missing pair of tests (S8), five notes.
Tool: S/frozen/e2; pages, example and record live in W (pages and example are identical to S/e2-wt). Programs: S/audit-ep2/p/; outputs: out/; logs: log1..6.txt. Load was 58 to 80, so the times below are high.

## Blocking
None. (So "does the base verify it too" has no instance.)

## Should fix (file:line; the text I would write is in quotes)
**S1. memory.adoc:2396, "But a contract cannot name a member of an element (`p[i].count`)": the example right below does it.** `sell`'s contract reads `p[i].count` and `p[i].id`. Only an `owns` or `reads` of it is refused (d01: `unsupported_annotation`). "no loop invariant holds a range" is unclear too: a loop does carry the range by itself (d03's own message says so). Write:
> "But a contract cannot ask for one member of an element alone (`cerastes_owns(p[i].count)`), so a function that wants to name the members takes a pointer to one element; and a loop invariant cannot say `cerastes_owns_range`, since a loop carries the range by itself:"

**S2. memory.adoc:2409-2410, "the `ensures` of the called function must say of each of them that it was kept": untrue of the members that the call does not take.** "Them" includes "every other `const` member of type `int` that the function holds". g01 (`o.key == 7` in the invariant, `sell` says nothing of `o`) and g03 (`o.tag[1] == 8`) are verified; without the invariant g02 is `check`. As written it asks for something that `sell` cannot say. Write:
> "its invariant must state those that it needs, and of those in the range that it is given, the `ensures` of the called function must say that they were kept."

**S3. memory.adoc:2410, "with the clause that `a->number` kept its value, called with `&stock[i]`": an element of `stock` has no `number`.** `number` is the member of `struct account` further up; here it is `id`. Write "`a->id`".

**S4. memory.adoc:2410-2411: the same clause on `cerastes_owns(p[i])` does not help, and a user will try it.** i01: `cerastes_owns(p[i])` with `p[i].id == cerastes_old(p[i].id)`, called in a loop: `check`, the ids are forgotten; with the invariant (i02) verified. Line 2386 ("a call without such a clause forgets") suggests the contrary. Add after "needs no such invariant":
> "(written `cerastes_owns(*a)`: after a call that takes `cerastes_owns(p[i])` the loop forgets the `id`s, also with the clause)"

**S5. memory.adoc:776 and 1273, "a `const` member keeps its value" / "and so is a `const` member": too wide.** Both sentences speak of structure locals (or structures the function holds) too, and there a `const` array member is forgotten. h01: a loop that writes `stock[i].count` keeps `stock[2].id`, but `o.tag[1] == 8` of `struct pt { const int tag[2]; int n; } o` is `check` (a false alarm; the base has it too: h01b, the twin whose array has no `const`). A scalar `o.key` is kept (h02). Write at 776:
> "reached, and a `const` member of an element keeps its value (<<const-members>>)."

at 1273: "and so is a `const` member of an element (<<const-members>>)." And in <<const-members>>, after "unless its invariant states them.": "A `const` array member of a structure outside an array (`a->tag`) is also forgotten by a loop that writes an element or a member of its type; the invariant can state it."

**S6. memory.adoc:2426-2427, "each file that includes it is rejected at the contract": not the file that defines the function.** lib.c (includes the header, defines `sell`) is verified. Write: "each file that includes it and does not define the function is rejected at the contract, even if it never calls it."

**S7. memory.adoc:2410-2411, "with four or more arrays of structures": the number of members counts as much, and one array is enough.** Audit E: `m03_big_one.c`, one `struct big a[2]` with 8 members, inner ones counted, had no answer in 300 s at load 25 to 30 (124 s at load 12); its twin without `const` took 263 s on the base. Mine: four arrays of two members: 132 s with `const`, 57 s without, both verified. Write:
> "Keep the arrays of one function few and their structures small: with four or more arrays of structures in it, or with one whose structure has many members, with a `const` member or without, the verifier may reach its time limit, in which case nothing is reported as verified."

**S8. No test in the tree holds the way out that the page and the refusal now name.** One element taken as `cerastes_owns(*a)` with the clause and called with `&stock[i]`: among the `const_mem_arr*` tests only `negative/const_mem_arr_local_vacuity.c` has it, with a body and outside a loop. None calls it in a loop (where the kept-value row stays only because the clause is read) and none without a body. The tool does it right (on e2: main_one verified; b06, without the clause, `check`; on e1 also EP's b04 and b07). Add EP's two/main_one.c with one.h in one file as must-verify, and p/b06_loop_deposit_noclause.c as must-fail.

## Notes
N1. verifying.adoc:666, "(Not past a `const` array or structure, or a structure with a `const` member: ...)": EP's N3 was taken over in memory.adoc only. Add "or an array of such structures" (f11, f23 refused on e2).
N2. Record 0078 item 10, "Loops, automatic places": the changed words are right in substance (i01 and i03 forget with a restatement by element and by `cerastes_forall`; b04 of EP keeps; code: `unsaid_const_fields`, lower.cpp:13888). But "unless a call may take that leaf's half (whatever its `ensures` restates ...)" also covers `owns(*a)` called with `&a[i]`, which takes the half and keeps the row. Suggested: "unless a call of the loop may take that leaf's half by a range, element (`p[i]`), whole-array or member-array atom, whatever its `ensures` restates (one element, or by `cerastes_forall` all of them), or by a whole-object atom `owns(*a)` that does not restate the leaf; the invariant states what is needed".
N3. The record on the word of `alloc_arr_<E>` agrees with the code. The comment at lower.cpp:1040 does not name `fz_carr_<E>`, which carries the word too (it was so in e1).
N4. The refusal's new text (encode.cpp:16882) is true: e01 and e11 (restated by element, by `cerastes_forall`) are refused, and the way out works without a body (main_one, run again on e2) and as a function type (j01, verified). For an element with a `const` array member `cerastes_owns(*p)` cannot be restated, and the user meets a second refusal; the page says it (2424).
N5. For `cerastes_owns(p[0])` (e02) the text proposes `cerastes_reads_range(p, n)`, though the function has no `n`. Older, unchanged by e2.

## The source between e1 and e2
| Check | Result |
|---|---|
| e1 against e2, Viper, without Silicon: 894 of the 1504 `*const*` tests and examples (C mode; cut by my time limit), and Audit E's 100 programs | 64 differ, each only in the head line of `alloc_arr_<E>`: ` // cerastes:const-leaves <E>=...` added. Every `.map` is identical |
| the base against e2, the same files | 738 lowered by both: all byte-identical. No file that the base lowers got the word |
| can the comment change a verdict? | no: it is a Viper comment; in the source `head_comment` is read by the emitter and by this function only |
| e2's lint over the 29 tests and examples that changed | clean |
| e2's lint over Audit E's 35 changed programs | 169 problems (e1's lint on e1's output: 175); 164 are "type witness entry names `E`, which no `alloc_E` method declares". Older: the base's lint gives it for the twin of v01_values.c without `const` (12 problems). Tests only, no verdict |
| "a program without such a type changes by no byte" | held in all of the above |

## Tried
| Sentence | Program: result |
|---|---|
| a loop with a call forgets other structures' `const int` | g02: `check`; g01, g03, g04 with the invariant: verified |
| a loop that only writes keeps each `id` | h01 (line 12), h02: hold |
| `cerastes_forall` in the `ensures`, no invariant | i03: `check`, as the page says |
| `static inline` with its body in the header | main_inl.cpp verified (EP: C) |
| one element through a function type | j01: verified |
| a store into `a->id` behind a cast, wrong program | i04: `permission` at line 7 |
| each refused form without a body or as a function type | e01 to e05, e08, e11: `unsupported_annotation` at the atom |
| "Not supported yet", the array items | f01, f14, f30, f31, f32, f35: refused; also f10 (`must_init`) |
| "not together with a `const` member yet" (961) | f31: refused |
| annotations.adoc:1501, `const` member for reading only | EP's a01 (`permission`) covers it; reads well |

## Not reached
The other 610 `*const*` files and every C++ mode of the comparison (the whole-tree comparison covers them); the page's timing at low load, and three arrays (k03 did not get its turn); a build of the docs (it writes into build/); Part W's sentences (Commit 11).
