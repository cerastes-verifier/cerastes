# Consumer audit: the rest of M4.5e2 (Parts D, E, H1–H4) and M4.6's heap `char` buffer

Read-only. Nothing in the repository was edited, built or run. Tree: cerastes `main` at `2bd31a32` (Part C is built
but uncommitted, `plan.md:249`); VeriFast `~/Documents/verifast` branch `generic2`; vlibc `third_party/vlibc` at `6e41fbe`
(the working clone `~/Documents/cerastes/vlibc` is at the same commit and holds the same files).

Marks: **[R]** = read, with file:line. **[I]** = my inference, not run and not measured.

The rule as the coordinator corrected it. Consumer columns: **ports** (owed VeriFast ports); **acceptance** (M4's
acceptance list, `plan.md:305-311`); **later row** (a form that the scope sentence of the row of M4.5f1, f2, f3, M4.6,
M4.7 or M4.8 in `plan.md`, or that row's block in handoff §4.2/§4.3, says it needs, taken as written); **tutorial** (an
example that `plan.md` or the M4.5e2 plan says the tutorial gains); **owner 462** (the owner's answer to question 462:
"M4.5e2's close adds a sortedness-only quicksort and merge sort written for cerastes ... beside the insertion sort",
`internal/handoff.md:2461-2488`, answered "Follow recommendation"); **vlibc** (evidence). Each form gets two verdicts:
**approved** (every column counts) and **strict** (ports, acceptance and vlibc only).

---

## 0. Facts the table rests on

**The owed ports** (`internal/handoff.md:1079-1084, 1141-1191`; `internal/pending/m4-replan/d-port-sources.md`) [R]:
- M4.5e2: `insertion_sort.c`, "a linked list whose ghost machinery is not portable as written (an array insertion
  sort in M4.5e2 replaces it as a benchmark)" (`handoff.md:1081-1082`).
- M4.5f1: `cell.c`. M4.5f2: `stack.c`, `sum.c`, `popn.c`. M4.5f3: `reverse.c`, `sum_full.c`, `push_all.c`. M4.6: `strlen.c`,
  `memcpy.c`, `memcmp.c`. M4.7: `byref.c`, `functions.c`.
- `array_of_struct.c` is **not owed**. It is listed as a candidate for M4.8's differential set
  (`.claude/plans/m4-5e2-...md:573-577`; `handoff.md:1846-1848`, question 462). The only place that names it as a need
  is the M4.5e2 plan's own scope table, row H2: "M4's goal (VeriFast's `array_of_struct.c`)" (`plan:108`).

**What the port sources contain** (each file read in full) [R]:
- **Allocation.** Every `malloc` in the ports allocates one object: `cell.c:16`; `stack.c:26,39`; `sum.c:26,76`;
  `popn.c:26,76`; `reverse.c:46,59`; `sum_full.c:46,94`; `push_all.c:26,164`; `byref.c:26,39`; `functions.c:54,68`.
  Every `free` releases one object. No port calls `calloc`, `realloc`, a sized or aligned form, or `malloc(n * …)`
  (also `d-port-sources.md:12-13`).
- **Pointer arithmetic in code.** None. The nearest forms are addresses of members through a load:
  `insertion_sort.c:155,183` (`pn = &((*pn)->next)`), `byref.c:75,96`.
- **Walking pointers.** None. The three string ports index: `strlen.c:11` `s[i]`, `memcpy.c:14,31` `dest[i] = src[i]`,
  `memcmp.c:15,18` `p1[i]`. In those files `s + i` and `dest + i` appear only in VeriFast's loop specifications
  (`strlen.c:7-8`, `memcpy.c:6-7`, `memcmp.c:7-8`).
- **`old` in loops.** `old_i` in `strlen.c:8`, `memcpy.c:7,24` and `memcmp.c:8` is VeriFast's loop-spec form, so it means
  the value at the start of *this iteration*. That is not a function's entry value, which is what `cerastes_old`
  means. The other ports refer to a **precondition ghost** inside a loop invariant:
  - `popn.c:105` `invariant stack(stack, count - i)`, where `count` is bound by `?count` at `:100`;
  - `push_all.c:94` `count - i` and `:142` `count0 - count1 - 1`, bound at `:84` and `:125`;
  - `reverse.c:132` `ints_reverse(values) == …`, bound at `:123`;
  - `insertion_sort.c:148,161` `?first`.
- **Globals and arrays.** No port has a global, so no global initializer of any kind. The only arrays in the ports
  are `memcpy.c:39-40`: `char buffer1[7] = "Hello!"; char buffer2[7];`, automatic arrays and no heap.

**`array_of_struct.c`** (not owed) [R]:
- `:34` `malloc(*count * sizeof(struct student))`, where `struct student` has a `char name[100]` member (`:6`).
  Record 0065 item 1 sends that shape to M4.8.
- `printf` and `scanf` at `:26-27, 43-46`. Variadic functions are M8.
- `main` (`:60-74`) is H2's shape with a constant count: `malloc(2 * sizeof(struct point))`, the writes
  `points[0].x = 10`, and `free((void *)points)`.

**vlibc** [R]:
- `src/` holds only the allocator: `alloc_core.c` (432 lines), `alloc_glue.h` and `alloc_glue_posix.c`. There is no
  string implementation yet: "The string functions' implementations come with M4.6" (vlibc `CLAUDE.md`, Status).
- The core makes pointers by `unsigned char *` arithmetic (`alloc_core.c:83, 88, 148, 206`) and casts them to
  `struct header *` and `struct large_hdr *` (`:83, 117`). `vlibc_realloc` calls `vlibc_malloc` (`:380`).
- The core is verified "after M4.6" (record 0048 line 77; record 0050 line 44; `handoff.md:414`). No M4 row schedules
  it, and `plan.md:419` (M7) keeps "character-type aliasing" rejected.
- `stdlib.h:83-86` declares `vlibc_realloc`, `vlibc_aligned_alloc`, `vlibc_free_sized` and `vlibc_free_aligned_sized`
  with no contract. A call to one is `call_without_contract`, fail closed (record 0050 item 6). The comment at
  `stdlib.h:40-41, 68-69` says "realloc gets its contract with cerastes's M4.5e2".
- No vlibc function returns an allocated array (the M4.5e2 plan's survey, `plan:528-531`).

**Later rows, as written** [R]:
- **M4.6** (`plan.md:211`): "… `char` buffers, vlibc's `<string.h>` (… verified implementations `vlibc_strlen`, …), …; a
  `char` buffer on the heap (`malloc(n)` and `calloc(n, 1)` for a character type, which M4.5e2 leaves rejected: its plan,
  record 0065 item 1)". Its Needs column reads "M4.5e2, M4.5f3". The handoff block (`handoff.md:1172-1186`) says the
  same: "**From M4.5e2's plan:** a `char` buffer on the heap … stays rejected there and is M4.6's"; "Ports: `strlen.c`,
  `memcpy.c`, `memcmp.c`". Neither text names a walking pointer, `cerastes_old`, a counted `malloc` of a non-`char`
  type, `realloc`, or a global initializer.
- **M4.8** (`plan.md:214`): "from M4.5e2's plan …: … heap arrays of structures with an array, `owning` or marked member,
  arrays of owning pointers with `owns_block` of an element's value, and a range atom written in a loop invariant if
  that plan's spike S52 (c) leaves it rejected". These are homes for deferred forms, not inputs M4.8 needs. The first
  two presuppose H2 and H1/H3.
- **M4.5f1, M4.5f2, M4.5f3 and M4.7** (`plan.md:250-252, 212`; `handoff.md:1141-1150, 1188-1189`): none names any form
  of D, E or H.

**Tutorial, as written** [R]:
- **"Pointer arithmetic":** "a walk over a range with a pointer, its invariant, its off-by-one twin" (Part D).
- **"An in-place loop":** "handoff's `inc_all`, kept in section 15" (Part D).
- **"An array on the heap":** in `tutorial/heap.adoc`, with H1. Its content is not specified beyond that title.
- Sources: `.claude/plans/m4-5e2-...md:113-114, 1153-1156`; `plan.md:298-303`.
- `inc_all` (`plan:1478-1503`) is an **index** loop over `owns_range(a, n)`. Its invariants are
  `cerastes_forall(added_one, a, i)` and `cerastes_forall(unchanged_from, a, n, i)`, whose `pure` bodies read
  `cerastes_old(a[k])`, and its measure is `decreases(n - i)`.
- The reference pages (`memory.adoc`, `annotations.adoc`) also list `owns_block(p, n)`, `owning(n)`, `realloc`, the sized
  forms and global initializers (`plan:1140-1149`). They are reference pages, not tutorial examples, so they are not
  counted.

**Termination** [R]: "Every loop needs a `decreases`" (record 0013 line 51). So a pointer walk needs a measure: either a
pointer difference (D5) or an integer counter.

---

## 1. The table

| Form | Ports | Acceptance | Later row (quoted) | Tutorial | Owner 462 (sorts) | vlibc | **Verdict (approved)** | **Verdict (strict)** |
|---|---|---|---|---|---|---|---|---|
| **D1** loop in a function that assigns its range parameter (`*p++` over a parameter, question 237) | none: string ports index (`strlen.c:11`, `memcpy.c:14`, `memcmp.c:15`) | none | none (`plan.md:211`, `handoff.md:1172-1186` name no stepped parameter) | none required: "a walk over a range with a pointer" (`plan:1153`) is met by a local copy (D2) [I] | none: all three sorts index [I] | no string code exists yet; the allocator core is not in M4 | **M8** | **M8** |
| **D2** walking pointer LOCAL over an array (`for (int *q = a; q < a + n; q++)`) | none | none | none | **"Pointer arithmetic": "a walk over a range with a pointer, its invariant, its off-by-one twin"** (`plan:1153-1154`) | none [I] | none in M4 | **KEEP, narrow** (§2) | **M8** |
| **D3** `cerastes_old` in a loop invariant, under a quantifier there | none in the form planned: the ports' need is a predicate ghost's entry value (`popn.c:105`, `push_all.c:142`, `reverse.c:132`), which cannot be spelled `cerastes_old(g(…))` (record 0062 line 187, P81 (f)) | none (swap's `old` is in an `ensures`, already built) | none | **"An in-place loop": `inc_all`** (`plan:1154`, `:1482-1497`) | none: sortedness only [I] | none | **KEEP, narrow** (§2) | **M8** (see note 3) |
| **D4** a range atom written in a loop invariant | none: VeriFast's loop-spec frames become cerastes's automatic range places | none | M4.8 lists it only as a home: "if … S52 (c) leaves it rejected" (`plan.md:214`) | none: S52 (c) found that for a local copied from a range parameter the atom "reduces to a containment check against the place" (record 0065 item 14) | none: automatic places (record 0065 item 19 for heap blocks) [I] | none | **M8** | **M8** |
| **D5** a loop measure with a pointer difference (`decreases(end - p)`) | none (ports use index loops) | none | none | met without it: the walk can carry a counter, `decreases(n - i)` [I] | none: index measures [I] | none | **M8** (KEEP-narrow only if the tutorial must show a counter-free walk) | **M8** |
| **D6** the array insertion sort (`tests/memory/insertion_sort_array.c`) | the stand-in for owed `insertion_sort.c` (`handoff.md:1081-1082`) | none (acceptance lists sum/max, not sort) | none | none | named: "beside the insertion sort" (`handoff.md:2482`) | none | **KEEP; needs none of D1–D5** | **KEEP as the port's stand-in; needs none of D1–D5** |
| **E** an address with an offset as a global or `static` initializer | none: no port has a global | none | none | none (only the reference page `memory.adoc`, `plan:1144`) | none | none: the core's statics have no offset initializers (`alloc_core.c:77`) | **M8** | **M8** |
| **H1** `malloc(n * sizeof(T))`, `calloc(n, sizeof(T))`, `free` of an n-slot block, loops over one | none: "no `malloc` with a product" (`d-port-sources.md:12-13`) | none | indirectly: M4.6's stated `char` buffer (`plan.md:211`) is built on H1's n-slot block [I] | **"An array on the heap"** (`plan:1155-1156`) | **merge sort** with a heap temporary (`handoff.md:2477-2478`) | none | **KEEP, narrow** (§2) | **M8** |
| **H2** heap arrays of structures | none: "no array of structures" (`d-port-sources.md:12-13`); `array_of_struct.c` is not owed, and its `struct student` (`:6`) is M4.8's shape anyway | none | none as a need; M4.8 extends it (`plan.md:214`) | none | none: `int` arrays | none | **M8** | **M8** |
| **H3** `owns_block(p, n)`; `owning(n)` on functions, locals, globals, members | none | none | none | none (reference page only, `plan:1146`) | none: the merge sort frees its temporary in the same function; a helper taking the temporary needs `owns_range`, not H3 [I] | none: no vlibc function returns an array (`plan:528-531`); vlibc's two-argument `cerastes_owns_block(__r, __size)` on `void *` is its own existing form (`stdlib.h:45`) | **M8** | **M8** |
| **H4** `realloc`, `free_sized`, `aligned_alloc`, `free_aligned_sized` | none | none | none | none (reference page only) | none | declared without a contract (`stdlib.h:83-86`); a call is `call_without_contract`, fail closed (record 0050 item 6); nothing cerastes verifies in M4 calls them | **M8** | **M8** |
| **M4.6's heap `char` buffer** (`malloc(n)`, `calloc(n, 1)`) | none: `strlen.c` uses a literal and `memcpy.c:39-40` stack buffers | none | **its own row's scope:** "a `char` buffer on the heap (`malloc(n)` and `calloc(n, 1)` …)" (`plan.md:211`; `handoff.md:1185`) | none (M4.6's chapter "strings" is unspecified) | none | none: the string functions allocate nothing; a future `vlibc_strdup` (record 0048 item 4) is not in M4 | **KEEP in M4.6** (its row says so as written); see note 2 | **M8** |

---

## 2. The narrowest shape of each KEEP (approved rule)

### D2: the walking local, for the tutorial's "Pointer arithmetic"

- **What to keep.** One pointer local initialized from a range parameter (`int *q = a;`), stepped only by `q++`,
  dereferenced as `*q` in the loop body. Its position is stated by the user's invariant. The loop condition is
  `q < a + n` (Part A, built), and the off-by-one twin uses `q <= a + n`.
- **Two ways to supply the fact that `*q` needs** (handoff question 460):
  - **(i) No new rule.** If the invariant is `q == a + i && 0 <= i && i <= n`, with a counter `i` stepped beside `q`
    and `decreases(n - i)`, question 460's option-3 paragraph says the fact comes from the model's axiom (`loc_inv`,
    `handoff.md:2533-2536`). This is unmeasured; S51 (c) measured only the ordering form. One probe settles it [I].
  - **(ii) Item 13's default, narrowed.** The owner's answer to 460 was "Follow recommendation", that is option 1: an
    automatic `WF(q)` conjunct only for a pointer the loop assigns by the new step forms (`handoff.md:2512-2519, 2547`).
    Narrowed further, it covers only a local copy of a range parameter stepped by `++` (and `+=` if wanted). With an
    ordering invariant (`a <= q && q <= a + n`) it then still needs a measure: a counter, or D5.
- **Not needed:**
  - D1 (the parameter is never assigned, so Flips D1 does not arise);
  - D4;
  - passing `q` to a function or returning it. That avoids the older false `lifetime` error and exit 3 of probes
    x24/x25 (`handoff.md:2541-2545`).

### D3: `cerastes_old`, for the tutorial's `inc_all`

- **What to keep.** Exactly `inc_all`'s form: `cerastes_old(a[k])` inside the `pure` function that a
  `cerastes_forall` in a **loop invariant** names. `a` is a pointer parameter with a `requires` range atom that the
  function never assigns and never takes the address of. The index is the bound variable (`plan:1482-1489`). The
  `ensures` form under the binder is already built (record 0061 item 8).
- **Not needed** by any counted consumer:
  - plain `cerastes_old(p[e])` or `cerastes_old(*p)` outside a binder in an invariant;
  - `cerastes_old(p)`, the parameter's own entry value, which was for D1's stepped parameter;
  - by-value parameters;
  - the `OLDFRAME` obligation line, which S52 (d) found redundant where the loop's frame rows assert the same range
    (record 0065 item 14 (d)) [R]; whether to keep it is a soundness-audit question, not a consumer question.
- **The off-by-one twin** fails once only if the function requires `n >= 1` (S52 (d)) [R].

### D6: the array insertion sort

- **It needs none of D1–D5** [I]: index loops over `owns_range(a, n)` (record 0060, built) and `cerastes_forall`
  sortedness with extra free scalar arguments. Both are already shown by `tests/memory/forall_sorted_loop.c` (a sorted
  prefix in a loop invariant) and `forall_search.c` (`cerastes_forall(le_at, a, i, j)`) [R].
- **The invariants.**
  - Outer loop: `cerastes_forall(sorted_at, a, i)`.
  - Inner shifting loop: the prefix `[0, j]` sorted; the shifted part `[j+1, i]` sorted and greater than `key`, via
    a free argument; the bridge `a[j] <= a[j+2]`.
  - Measures: `decreases(n - i)` and `decreases(j + 1)`.
  - No `cerastes_old`: a sortedness-only proof never mentions entry values. A permutation proof cannot use
    `cerastes_old` either, because the inner loop's frame is the outer iteration, not the function's entry.
- **A contradiction with `plan.md:271`** [I]. That line says "the insertion sort port … need[s] the first", the first
  being `cerastes_old` in loop invariants. As analysed above, it does not.
- **The weakest faithful version.** VeriFast's original proves memory safety only (`insertion_sort.c:1-4`), and its
  array analogue needs no quantifier at all.
- **When it can land.** D6 can be written now, against the built tree. It does not have to wait for Part D.

### H1: heap arrays, for "An array on the heap" and the merge sort

- **The calls.** `T *t = malloc(n * sizeof(T));` for one scalar `T` (`int` serves both consumers), then
  `if (t == NULL) abort();`, then `free(t)` of the n-slot block.
- **The size spelling.** `n * sizeof(T)` only. The `sizeof *p` spelling and the reversed product are conveniences.
- **The rules that come with it:**
  - the counted view (`len == n`, record 0065 item 16, the T3 and T4 traps);
  - the length-generic free rows under the "array-allocated" test (item 17);
  - the loop place over `[0, len)` (item 19), carrying init flags through a quantified invariant that reads the
    filled prefix, as record 0059 item 8 does for local arrays;
  - item 18's re-argument and the traps T1, T2, T5–T7. These are soundness obligations, not features, and are not
    optional once n-slot blocks exist.
- **Twins.** `free(p + 1)`, an index at `n`, a read before a write, a leak, a double free.
- **Not needed:** `calloc(n, sizeof(T))` with the zero line for a non-`char` `T`; pointer element types; H2; H3; H4.
- **The merge sort's narrowest shape** [I]: allocate the temporary, merge into it, copy back and free it, all in the
  function that merges. Two things this avoids:
  - Passing the heap block to a callee that takes `owns_range(t, n)`. That is VeriFast's own shape
    (`mergesort_and_binarysearch.c:265-378`: `merge_sort_core(pxs, pys, n)` and then `free(pys)`), and it would
    exercise heap blocks at range calls.
  - A pointer argument formed by arithmetic: `merge_sort(a + m, n - m)` can pass a local, `int *r = a + m;`, which
    keeps clear of the M4.8 internal error where "the call's argument is not a variable" (`plan.md:214`).

### M4.6's heap `char` buffer

- Approved, because M4.6's row names it as its own scope (`plan.md:211`). That row's text came from M4.5e2's deferral,
  not from a port.
- **The narrowest shape:** `char *b = malloc(n);` with `free(b)` and loops over it, on H1's n-slot core. `calloc(n, 1)`
  is the only stated user of a counted zero line, so if it stays, build the zero line there for `char` alone.

---

## 3. What each sort needs (owner 462; question asked by the coordinator)

All three are sortedness-only, over `int` arrays [I].

| Form | Insertion sort | Quicksort (sortedness only) | Merge sort (sortedness only) |
|---|---|---|---|
| D1 | no | no | no |
| D2 | no | no | no |
| D3 | no | no: bounds preserved through extra `int` parameters (`within(k, a, n, L, U)`), not `old` | no |
| D4 | no | no | no: item 19 gives the heap block an automatic place |
| D5 | no: `n - i`, `j + 1` | no: index measures; recursion `decreases(n)` | no |
| E | no | no | no |
| H1 | no | no | **yes**: `int *t = malloc(n * sizeof(int))`, a merge loop writing `t[k]`, a loop copying `t[k]` back, `free(t)`; no `calloc`, no structures, no `owning(n)`, no `owns_block(p, n)` |
| H2 | no | no | no |
| H3 | no | no | no |
| H4 | no | no | no |
| Already built | `owns_range(a, n)`, `forall` with free arguments | Part A (`a + p + 1` in code) and Part C (a range at an offset; built, **uncommitted**) or calls on `a + p + 1` with one atom `owns_range(a, n)` (no two atoms on one parameter) | Part A/C for `merge_sort(a + m, n - m)` |

**Not yet measured** [I]: whether a call `quicksort(a + p + 1, …)` or `merge_sort(r, …)` to a callee with a
`cerastes_forall` in its `requires` verifies today. The nearest pinned limit is M4.8's internal error at a call whose
argument "is not a variable" (`plan.md:214`). That one concerns a `pure` function with a quantified clause, but a
local such as `int *r = a + p + 1;` sidesteps it either way.

## 4. Question 460 and D1/D2

The owner's answer to 460 ("Follow recommendation", option 1: an automatic `WF(q)` only for a pointer the loop
assigns by the new step forms) **is D2's rule** (record 0065 item 13). It does not bear on D1.

- **If D2 goes to M8 (strict):** the answer has no work until D2 is built. Meanwhile a correct pointer walk keeps a
  false `permission` at `*q` (fail closed: `handoff.md:2508-2510`), and an older false `lifetime` with exit 3 when such a
  pointer is passed on or returned (x24/x25). The exit 3 should then get M4.8's internal-error home explicitly [I].
- **If D2 is KEPT (approved):** variant (i) in §2 may make the 460 rule unnecessary; one probe decides.

**D1's own current behaviour** [R]: question 237's pin `range_loop_pin_assigned_param.c` expects `error lifetime @ L17`, a
false alarm (fail closed). With Part B built, a stepped range parameter in a loop presumably reaches the same false
alarm [I]. If D1 goes to M8, a rejection with a diagnostic naming M8 would fit invariant 3 better than a misleading
`lifetime` row [I].

---

## 5. Surprises and notes

1. **The M4.5e2 plan's "M4.6 waits on them" is not grounded in M4.6's stated scope.**
   - The claim: "Not cut without the owner: Parts A, B, C and D's items 12 and 13 and `cerastes_old` in invariants
     (M4.6 waits on them)" (`plan:1068-1071`), and the table row "(a) … M4.6 needs it" (`plan.md:267`).
   - What M4.6's row and handoff block actually name (`plan.md:211`, `handoff.md:1172-1186`): no walking pointer and no
     `cerastes_old`. M4.6's ports index.
   - One loose reading would keep everything: M4.6's Needs column says "M4.5e2" as a whole (`plan.md:211`). That is a
     row-level dependency, not a form, and I did not count it.
2. **vlibc's string implementations do not exist yet.** Their shape is M4.6's choice.
   - If M4.6 writes them with indices, as VeriFast's tutorial solutions do, they need none of D1, D2 or D5.
   - A walking `strlen` (`const char *p = s; while (*p) p++; return p - s;`) would need D2, a pointer difference in
     code (Part A, built) and a measure over a string of unknown length. That measure is the "open point" M4.5f3 or
     M4.6 decides (`handoff.md:1176-1177`).
   - Recommendation: M4.6's planning picks the index form unless something else needs the walk [I].
3. **The predicate-based ports need entry values in loop invariants, but not D3's form.**
   - `popn.c:105`, `push_all.c:94,142` and `reverse.c:132` refer to a precondition ghost (`?count`, `?values`).
   - In cerastes that would be the entry value of a `pure` function over a predicate. `cerastes_old(g(…))` does not
     compile in either mode (record 0062 line 187, P81 (f)), so `old of an application` is not even writable today.
   - So M4.5f2 (popn) and M4.5f3 (reverse, push_all) must design a binding. It might reuse D3's lowering, Viper's
     unlabeled `old` in an invariant (S45 (g); record 0065 item 14). Under the strict rule this is why D3's place
     form goes to M8 while its lowering facts are worth keeping for M4.5f2's planning.
   - The ensures-side analogue (`stack_push` ensures `count + 1`, `stack.c:36`) has the same need in M4.5f2.
4. **`array_of_struct.c` is not portable in M4 even with H2.** It uses `printf` and `scanf` (variadic, M8),
   `char name[100]` in a heap array of structures (M4.8 by record 0065 item 1), `chars_` splitting and `close_struct`
   (char storage seen as a structure). Its `main` alone is H2 with a constant count (`2 * sizeof(struct point)`, which
   the front end folds to one constant, record 0065 item 16).
5. **M4.8 rows that depend on forms going to M8.**
   - `plan.md:214` lists "heap arrays of structures with an array, `owning` or marked member, arrays of owning pointers
     with `owns_block` of an element's value". If H2 and H3 go to M8, these extensions have no base. They should move
     to M8 with them (no consumer found for them either).
   - M4.8's "a range atom written in a loop invariant if … S52 (c) leaves it rejected" should be re-pointed to M8 with
     D4.
6. **Stale texts that name M4.5e2** if H4 goes to M8:
   - vlibc's `stdlib.h:40-41, 68-69` ("realloc gets its contract with cerastes's M4.5e2");
   - vlibc `CLAUDE.md` ("`realloc` gets its contract in cerastes's M4.5e2");
   - `plan.md:268`'s reason "vlibc's `realloc` and the four functions …".
   These are vlibc-repository edits for the owner.
7. **Earlier owner answers this rule overrides by itself:** 427 ("These both need to be handled", `handoff.md:1605`),
   449 ("All four now", `handoff.md:1751`), and 446's order. Each is an owner wish, not a consumer. H2, H3 and H4 rest on
   them alone.
8. **The allocator core is the only vlibc code that could need H-forms.** Its verification is unscheduled ("after
   M4.6") and needs character-type aliasing, which M7 still rejects (`plan.md:419`). It calls no counted `malloc`. So
   it is not an M4 consumer of anything audited here.
