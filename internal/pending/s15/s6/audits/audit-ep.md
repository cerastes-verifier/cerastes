# Audit EP (Opus): the page against the built tool, Part E
**Verdict: PASS with should-fix.** No blocking item: no wrong program verified, and no sentence promises a check that the tool does not make. Six should-fix texts, eight notes.
Tool: S/frozen/e1 (958e3150cc5b); page: `memory.adoc` live in W, lines as of 12:36. Programs: S/audit-ep/p/ and two/; outputs: out/e1/<name>.txt; front-end answers: rej1..3.txt, rejcpp.txt. C (default), and `.cpp` copies where said.

## Should fix (the text I would write is in quotes)
**S1. memory.adoc:2404-2405, "a loop that holds a call like `sell` forgets them, unless its invariant states those that it needs": the way out does not work with the page's own `sell`.** b02: `sell(stock, 3, i)` in a loop with `stock[2].id == 12` in the invariant is `invariant-preserved`, because `sell` speaks of `p[i].id` alone. b03: the same loop with a `cerastes_forall` over every `id` in the `ensures` is verified. b05: one fixed index is verified. b04, b07: `deposit(&stock[i])` (`cerastes_owns(*a)` with the clause) in the loop needs no invariant for the ids.
**S2. memory.adoc:2403, `main` "knows an `id` after the call": only that of the element the `ensures` names.** a03: `stock[0].id == 10` after `sell(stock, 3, 1)` is `check`; a04 (forall) verified. For S1 and S2 replace 2403-2405:
> "`cerastes_owns_range(p, n)` lets `sell` write the `count` of every item and the `id` of none. After the call `main` knows `stock[1].id`, because the `ensures` says that it kept its value, and nothing of the other items: to keep them all, say it of every item with `cerastes_forall` and `cerastes_old` (<<quantifiers>>). With `cerastes_reads_range(p, n)`, which promises that nothing is written, the caller keeps every value. The loop writes a `count` in every element and still knows each `id`. A loop that holds a call like `sell` forgets the `id` of every element, and every other `const` member of type `int` that the function holds; its invariant must state those that it needs, and the `ensures` of the called function must say of each of them that it was kept. A function that takes one element (`cerastes_owns(*a)` with the clause that `a->id` kept its value, called with `&stock[i]`) needs no such invariant."

**S3. memory.adoc:2387, "forgets the values of the `const` members of that type": reads as the structure's type; it is the member's type.** x08, b08: a loop that calls `sell(stock, ..)` forgets `o.key` of another `struct other { const int key; .. }`; x10: a `const long key` is kept. x09: the same for one structure, on the base too (older). Write: "forgets the values of all `const` members of the same type as that one (`int` here), in other structures too, unless its invariant states them."
**S4. memory.adoc:2420-2422, "can be called in its own file only": true, but it is worse than said, and the way out is missing.** two/main2.c, two/main3.c: a file that only *includes* a header with `sell`'s contract, and never calls it, is refused at the header's line. two/main_plain.c: a prototype without the contract is `call_without_contract` at the call. What works: main_inl.c (`static inline` with its body in the header) and main_one.c (a function without a body that takes one element, `cerastes_owns(*a)` with the clause, called in a loop over the array): both verified. "`cerastes_owns` of an element" also reads as if the latter were refused. Replace from "For an array of such structures" to "function without a body.":
> "For an array of such structures there is no such clause, not even with `cerastes_forall`: a function without a body, or a contract on a function type, may ask for `cerastes_reads_range(p, n)`, but not for `cerastes_owns_range(p, n)`, `cerastes_owns(p[i])`, or `cerastes_owns` of a global array, of a member array or of a structure that holds one. So a header cannot declare a function like `sell` for other files: each file that includes it is rejected at the contract, also if it never calls the function. Put the function with its body into the header, as `static inline`, or let it take one element, `cerastes_owns(*a)` with the clause above, and pass `&stock[i]`."

**S5. memory.adoc:2396, "all of this is true of each element": not of the two ways out just above it.** d01: `cerastes_owns(p[i].count) && cerastes_reads(p[i].id)` is `unsupported_annotation` (as for every element). d02: the same through `struct item *a` and `f(&stock[i])` is verified, in a loop too. d03: `cerastes_owns_range` in a loop invariant is refused, not `permission`. Write: "An array may hold such structures, as a local, a global or a member, and each element is treated as above; but a contract cannot name a member of an element (`p[i].count`), so a function that wants to name the members takes a pointer to one element, and no loop invariant holds a range:"
**S6. memory.adoc:2427, "Not supported yet" leaves out what a user meets.** f31, f32: an element structure with a `const` member and a matrix member (`int m[2][2]`), or an array of function pointers, is refused, while the same local array without the `const` is verified (f31b, f32b); memory.adoc:961 invites the first. f30: a `const` member structure that *holds* an array of structures is refused, the page names only the array itself. Write:
> "Not supported yet: a `const` member that is an array of structures or a structure that holds one; an array of structures with a `const` member and a matrix member, or an array of function pointers; `cerastes::owning(n)` over such structures; a local or a global ..." (the rest as it is)

and after the first sentence of memory.adoc:961: "(not together with a `const` member yet)".

## Notes
N1. annotations.adoc:1500: "the function may read and write the `n` elements" is untrue of a `const` member; the row of `owns(*p)` (1474) has the exception. Add: "(a `const` member of a structure for reading only: xref:memory.adoc#const-members[`const` members])". memory.adoc:1228 deserves the same half sentence.
N2. memory.adoc:771-776 and 1270-1273 say that a loop that writes an `int` member forgets every other `int` member. A `const` member of an element is now kept (example, c01, c02, c04, c05, f37; mutable twin x06 forgets, base too). Add: "A `const` member keeps its value (<<const-members>>)."
N3. memory.adoc:2503 and verifying.adoc:666 (jumps): add "or of an array of such structures" (f11 `goto`, f23 `case`: both refused).
N4. f40: for one structure outside an array, a loop that writes its `int count` forgets its `const int tag[2]`; for elements it is kept (f39). A false alarm, listed as such in the record; the page does not say it.
N5. memory.adoc:2407 follows the arrays directly: say "a block from `malloc` that holds one structure (an array of structures on the heap is not supported yet: <<heap-arrays>>)". f35 refused, as without the `const` (f35b). f02: the text for `malloc(3 * sizeof *p)` advises `n * sizeof(T)`, which is refused next; an older text, for every structure.
N6. f24, f41: a `const` member of a `static` local is unknown in its own function, for an array and for one structure. It follows from <<static-locals>>, but this section names locals and globals only. Possible sentence: "Of a `static` local nothing is known, its `const` members included."
N7. The refusal's text (encode.cpp, "no `ensures` says of each element that the value was kept") is given also where an `ensures` does say it with a forall (e11). "no `ensures` can say ..., yet" would be true; it could name the one-element way out.
N8. memory.adoc:2420 is a line broken in the middle ("So a function that asks for").

## Tried
| Sentence | Program: result | Page |
|---|---|---|
| the example verifies | x01: verified, C and C++; false checks after the call and in the loop (x02, x03): `check` | true |
| nothing may write the member: local, member, nested, `const` array member, global, range | c07, c06, f07, f18, c03, a01, a07 (lent cell): `permission` at the line, each | true |
| without an initializer it has no value (C) | d05: `uninitialized`; C++: the front end's error #369 | true |
| `owns_range` without the clause: the caller does not know it | a02, x07 (`owns(*s)`), x04 (one element lent): `check`; the other elements are kept in x04 | true |
| `reads_range`: the caller keeps everything; also without a body, in a loop, for a function type | a05, e09, e10: verified; a cast store in such a body, a06: `permission` | true |
| the loop keeps each `id`: local, parameter range, global, member, pointee, through `&stock[i]` | x01, c01, c02, c04, c05, f37: verified | true |
| a loop with `sell` forgets; the invariant is the way out | b01: `check`; b02: `invariant-preserved`; b03, b05: verified | misleading (S1) |
| the caller knows after `sell` | a03: `check`; a04: verified | incomplete (S2) |
| a loop with a call without the clause forgets | b06, x08, x09, b08: `check`; x10: verified | ambiguous (S3) |
| the `const` member of a global: `main` knows it, another function by its contract | c02, f26, f29: verified; c03: `check` | true |
| naming the members needs no clause | d01: refused; d02: verified | untrue of `p[i]` (S5) |
| no body, or a function type: each `owns` form refused | e01 to e05, e08, e11: `unsupported_annotation` at the atom | true |
| no body: `reads` forms, and `owns(s->n) && reads(s->stock)` | a05, e12, e06: verified | true |
| no body: `owns(*a)` with the clause, called with `&stock[1]` | e07, main_one: verified | silent (S4) |
| "its own file only" | main.c, main2.c, main3.c refused; lib.c accepted by the front end; plain.c, main_inl.c verified | incomplete (S4) |
| a function with a body needs none of this, also with a heap block of one lent as a range | d04, f20, f27, f28: verified | true |
| by value, `struct shelf` by value, nested `const`, pointer and function pointer members, `[]` with designators, a search | d06, f17, f06, f04, f19, f34, f38: verified | not promised, works |
| a `const` array to `reads_range`, now off the list | f08: verified, `static const` and local, C and C++; to `owns_range`: f09 refused, x05 `permission` | true |
| Not supported yet: each item about arrays | f01, f14, f10, f12: refused with a text that fits | true, incomplete (S6) |
| annotations.adoc:1474, memory.adoc:395 and 648, constants.adoc:70 | read against d02, a01 | true |

The front end's answer in C++ (every program of p/ made at that time, as `.cpp`) differs from C in d05, e10 and f20 only (no initializer; `calloc` of a `const` member), as the page says. Silicon in C++: x01, a04, b04, c04, f08 verified; c03 the same two errors as in C.

## Not reached
`cerastes::ref_to_uninit` over a range, the compound literal's address and an `owning` member beside the `const` one were not run again as sentences of the old list (f15 has an `owning` member in an array: refused); `dev/` pages only by grep (architecture.adoc:116, "an automatic local array, in code; every other array of structures is rejected", was untrue before this session). Base runs: x06 and x09 only, since no wrong program verified. No native runs, for the same reason. Part W's sentence (2390, `owns(*a)` in a loop invariant) is Commit 11's and was not judged.
