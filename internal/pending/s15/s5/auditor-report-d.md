# Audit D (S15 session 5): the pages of Part M and the tutorial chapter "Constant objects"

Soundness-auditor (Opus), 2026-12-28, 19:07Z to 19:30Z. Binaries: `m1` = frozen/m1 (1a1fcee8..); `live` = 1d4c1541.. (il-analyst-l-c's bin2); `live2` = a8193e55.. (`build/cerastes` at 19:15Z, with the loop fix).
Probes `audit-d/p/` (73 files) and `audit-d/n/`; outputs `audit-d/out/`, `ex.out`, `sil.out`, `sil2.out`, `refuse.out`. [R] = run or read by me, [I] = inferred.
`memory.adoc`'s loop sentence was changed while I read ("A loop that holds a call without such a clause forgets ..."); I judged the new one.
A file marked "hook" was run without Silicon (`silicon_timeout`): it shows that a form is refused, or is not; it is no verdict.

## Verdict
**Nothing blocking. No sentence of the new texts leads to a wrong program being verified, but for one gap, point 1: what the page leaves unsaid lets a user write a contract for a C library function that makes a wrong program verify.**
The nine examples give their outcomes in both modes (17 runs, and the C-only one is refused in C++), and all four new `console` blocks (three in the chapter, one in `memory.adoc`) are the tool's words [R: `ex.out`].

## Should fix

**1. The trust that a `const` member adds is not said** (`memory.adoc` 2247, after "So a function without a body that sets such a member asks for `cerastes_owns_block(a)`").
True: with `void touch(struct account *a)` declared `cerastes_owns(*a)` in both lists and nothing else, the owner of a heap block still knows `a->number` after the call. `n/use.c` (`calloc`, `touch(a)`, `CERASTES_CHECK(k == 0)`) is `verified` (live2);
linked by gcc 15.2 with a `touch` that writes the member through a cast (legal C on a heap block) it exits 5 [R]. It is the record's trust boundary (item 10, "A contract that nothing checks"; Audit M note 6), and a C programmer reads `owns(*a)` as "may change all of it". Put after that sentence:
> cerastes cannot check this for a function whose body it never sees: if one writes the member under `cerastes_owns(*a)`, the owner of a block from `malloc` still counts on the old value, and a wrong program can be reported as verified. Where a function without a body may write such a member, write `cerastes_owns_block(a)`.

**2. The same rule holds for a contract on a function type, and the page says "a function without a body" only** (2247-2248). `typedef void change_fn(...)` with `a->number > 0` in the `ensures` is refused at that clause, both modes [R: `r13_type.c`]. Put: "So a function without a body, or a contract on a function type, ..."
Also unsaid, and met at once: `cerastes_owns_block(a)` asks that every member has a value, so `set(a, 1)` right after `malloc` is `uninitialized`, twice [R: `s05_heap.c` line 12], and `must_init` is refused; after `calloc` it verifies [R: `s13_heap_calloc.c`]. Put: "Such a function needs a block whose members have values already: write them first, or use `calloc`."

**3. `memory.adoc` 647, false now:** "Not supported yet, each rejected with a diagnostic: unions, bit-fields, `const`, `volatile` and `_Atomic` members". Put: "unions, bit-fields, `volatile` and `_Atomic` members (`const` ones are: <<const-members>>)".

**4. The jump rule covers these structures and no page says so.** A `goto` or a `case` label past `struct account a;` is `unsupported_statement` in C [R: `r38`, `r08`], and accepted without the `const` member [R, hook: `r37`].
- `memory.adoc` 2325: "the declaration of a `const` array or structure, **of a structure with a `const` member**, or of a `const` variable whose address the program takes".
- `verifying.adoc` 628: "(Not past a `const` array or structure, **or a structure with a `const` member**: ...)".

**5. "`cerastes_owns(*c)` over such a structure in a loop invariant" is listed as not supported, without the way out, and it is not rejected.** It is `permission` at the loop: "enters this loop without owning `a->number`, which its invariant needs" [R: `s03_loops.c` line 28]; under `cerastes_owns_block(a)` it verifies [R: `s15`].
Without any atom the same loop verifies, and so it does with the members named, both modes [R: `s03_loops.c`, `fill1`, `fill2`, `fill4`]. This is the first loop that a user writes. Take it out of the list and put before the list:
> A loop invariant does not say `cerastes_owns(*a)` of such a structure, unless the function holds the whole block: it is reported as `permission`. Leave it out, since a loop carries what the function holds, or name the members: `+cerastes_owns(a->balance) && cerastes_reads(a->number)+`.

**6. A function does not know the `const` member of a global, and the text invites the belief** ("gets its value from the initializer ..., and nothing may write it afterwards", some lines below "Every function that reads a member by name knows its value" of `const` structures).
With `struct account g = {7, 8};`, `check(g.number == 7)` in a function with `cerastes_reads(g)` fails, both modes; in C++ `main` does not know it either unless `g` is `static` [R: `s11_global.c` lines 5 and 10, `s02_values.c` line 21, `s16_static_cpp.c`]. Put after the sentence on loops:
> The `const` member of a global that is not `const` itself is known as the other members are: to `main` by the rules of <<globals>>, and to another function only when its contract says it (`g.number == 7`).

**7. C++ refuses a `const` object or member as an arm of `?:` beside a variable, and no page names it.** `return x < l->low ? l->low : x;` (the chapter's `clamp` as most would write it) and `k > 0 ? a.number : a.balance` are `unsupported_expression` in C++ [R: `r46_tern1`, `5`, `7`, `r43`] and not refused in C [R, hook]. It is older than Part M for `const` objects; `const` members make it common. Put in "`const` objects", beside the `goto` sentence:
> In pass:[C++] a `const` object or member is not supported yet as an arm of `?:` when the other arm is a variable of the same type that is not `const` (`x < l->low ? l->low : x`): copy the value into a variable first, or write an `if`.

**8. Tutorial, "A table that never changes":** "A contract states permissions for memory that somebody else might write; an object that never changes needs none." The next section's `clamp` says `cerastes_reads(*l)` for a `const` object, and a function on a `const struct plan *p` without it is `permission` [R: `s06_chapter.c` line 27]. Put:
> Neither function says `cerastes_reads(plans[k])`: a `const` object that a function names itself needs no permission. A function that reaches one through a pointer parameter does, since the pointer might point anywhere; the next section has one.

**9. Tutorial, "A function like `strchr`":** "the `const` in a parameter's type is a promise of the function, not a property of the object." The second half is right. The first is not: `void sly(const int *v)` with `cerastes_owns(*v)` writes `*v` behind a cast and verifies, and its caller loses the value [R: `s08_own_const_ptr.c`]. What binds a function is its contract. Put:
> the `const` in a parameter's type says how the function sees the object, not what the object is. What the function may do stands in its contract: `cerastes_string(s)` lets `find` read the string and not write it.
and begin the next sentence with "`strchr` does not change the string and returns ...".

**10. "an array of structures with a `const` member, unless the array itself is `const`":** the `const` array can be read by index and one element lent (`one(&t[1])`) [R: `a26`, `a28`], but `cerastes_reads_range(p, n)` over such elements is refused for it too [R: `r27`]. Put after "`const`": "; `cerastes_owns_range` and `cerastes_reads_range` over such structures, also of a `const` array".

## Notes
11. First sentence of "`const` members": "nothing may write it afterwards" is contradicted by the heap paragraph; say "in a local, a global or a parameter's copy". And in C a local without an initializer is accepted (a warning) and its `const` member never gets a value: reading it is `uninitialized` [R: `s09_noinit.c`].
12. "After a call that is lent a local or a global with `cerastes_owns(*a)`": it is so for a parameter that the caller itself holds by `cerastes_owns(*a)` too [R: `s01_lends.c` line 30]. Whole sentence, in plainer English:
   > When a function takes `cerastes_owns(*a)` of a local, a global or an object that the caller itself holds that way, the caller knows the `const` member afterwards only if the `ensures` says that it kept its value, as the one of `deposit` does. It is the same for every other member.
   The two sentences that follow it (the loop; a contract that names the members) are right [R: `s12`, `s14` both modes, `s15`; `s01` both modes, with and without a body].
13. `memory.adoc` 2355, false on the base already: "in C a constant index must be a plain number: `K[1 + 1]`, `K[N - 1]` and `*(K + 1)` are rejected". `K[N - 1]` and `K[sizeof K / sizeof K[0] - 1]` verify in C [R: `r45`]; `K[1 + 1]` is not refused [R, hook, base and m1: `r35`]. `*(K + 1)` is refused, in C++ too. Put: "(`*(K + 1)` is rejected: write `K[1]`)". I tried an `int` table and one of structures only; the table of callbacks (1971) not.
14. Tutorial, line 26: "so this `ensures` is wrong (line 19 of the whole file)": line 19 is the `return`, the `ensures` is line 17. Put: "so this `ensures` is wrong. The error is at the `return` (line 19 of the whole file), with a note at the `ensures`:".
15. Tutorial, first section: the table a C programmer tries next, `static const char *const names[] = {"a", "b"};`, is refused [R: `r31`], and a contract without a body cannot name a table [R: `r32`]. One sentence after "cerastes proves the bound from the three entries.": "(A table of string literals is not supported yet, and the contract of a function without a body cannot name a table: xref:memory.adoc#const-arrays[`const` arrays].)"
16. "`cerastes_owns(*p)` ... owns every member" (`memory.adoc` 395; `annotations.adoc` 1461; `tutorial/structures.adoc` 29): add at the first two "(a `const` one for reading only: xref `const-members`)". `annotations.adoc` 725, the list of what `ref_to_uninit` on a member refuses: "a pointer to a `const` or `volatile` object, or to a structure with a `const` member" [R: `r47`].
17. Record 0049 item 3 wants the fix beside each error; the chapter's three errors name none. One clause each does: "write `r >= 1`"; "take `const` away from `percent`, or widen a copy"; "search in an array that is not `const`, as `main` above does".
18. Words: no internal term in the new texts. The edits of `strings.adoc`, `index.adoc` and `nav.adoc` are right, and so is dropping "`const` members" from the last paragraph of "`const` arrays".

## Claims of the texts that I tried and that hold [R]
- Chapter: every function that names `plans` knows the entries, a wrong bound fails; `percent` is known behind a `clamp` without a body (`s06`, both modes); the write through `find`'s result fails for a `static const` array, a `const` local array and a literal (`constants_find_error.c`, `s07` in C); a structure's owner writes `balance` and not `number`.
- `const` members: read, copied, passed and returned by value, a `static` local; a write behind a cast fails in a copy and in a parameter's copy (`s02`); nested `const` structures (`s10`); a `const` callback member (`a32`); `cerastes_owns(a->number)` of a local is `permission` (`s11`).
- Heap in C: `malloc`, `calloc`, a tree whose nodes have a `const` member (`a31`; no list tried). In C++ `malloc`, `calloc`, `free`, `cerastes_owns_block`, `owning` are refused (`r14`, `r15`, `r24`, `a30`).
- A contract without a body: `== n`, `> 0` and `r == a->number` refused (`r10` to `r12`); `== cerastes_old(..)` and `r == cerastes_old(a->number)` accepted and used by the caller (`s01`).
- Every form of the "Not supported yet" list is refused with a diagnostic (`r01`, `r03` to `r06`, `r19` to `r21`, `r39`), but for point 5.

## Not run
`s07_find.c` in C++; the chapter's three `find` claims with a function of another shape; `scripts/build_docs.sh` and `check_doc_examples.py`; the proposed texts are not built (`<<globals>>` exists: `[#globals]` is linked from other pages as `memory.adoc#globals`). No probe was stopped or ran out of memory; no process is left.
