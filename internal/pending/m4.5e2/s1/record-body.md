**1. Scope.** In: the parts of the plan's section 1 table (A, B, X, C, D, E, H1 to H4). Rejected, each with a diagnostic naming its home and a pin:

| Construct | Home |
|---|---|
| two range atoms, or a range atom and a cell atom, on one parameter (so `owns(a[i]) && owns(a[j])`, `owns_range(p, k) && owns_range(p + k, n - k)`) | M4.8 (record 0060 item 1) |
| an element atom or a range whose base is the result, a global, a member or a loaded pointer; an atom on a member of an element (`owns(p[i].x)`); a base offset that reads memory | M8, theme (c), the rest |
| pointer arithmetic, a pointer difference or an ordering comparison inside a `pure` function's body, or in a function a quantifier names other than as the read's index (such a function is a `pure` function) | **M4.5f1** (the owner, 2026-12-02, question 451: "Decide in M4.5f1") |
| arithmetic or ordering on `void *`, on a function pointer, on a pointer to an array; a comparison of a pointer with an integer other than a null constant | M8 |
| `p + i` on a row pointer, unless P86 (d) shows it shares the row branch of `&a[i]` | M8 (theme (e)) |
| `malloc(n)` and `calloc(n, 1)` for a `char` type | M4.6 |
| a heap array of structures with an array member, an `owning` member or a marked member; a heap array of owning pointers; `owns_block` of an element's value (`owns_block(pp[i])`) | M4.8 |
| an `owning(n)` count that reads memory or names a local or an assigned parameter; `owning(n)` on a member or a global with a count that is not a constant | M8 |
| a non-constant alignment argument | M8 |
| the theme (d) and (e) forms of `plan.md`'s table | M8 (M4.5e4 for question 397) |

**2. `p + i`, `i + p`, `p - i` in code** (0028 item 2). VIR's `ElemAddr` gains a form (`Subscript`, `Add`,
`Sub`) that says how the offset is computed and how the place is spelled; no other node is added for them.
The value is `loc(block_of(p), offset_of(p) + i)` (`- i` for `Sub`: exact subtraction, never a negation).
It is accepted exactly where `&p[i]` is accepted as a value, with the same rows in the same order: for a
base that is not a named array, `null-dereference` ("adds to `p`, which may be null"), `lifetime`, then
`out-of-bounds` with one past the end allowed ("forms `p + i` beyond one past the end of the object `p`
points into"). `a + i` on a named array is built over the array's address and draws the bound row only. The
integer operand is any integer type, its value the offset (no conversion; a plain `char` operand is not
`char_subscripts`: no compiler warns); an enumeration or `bool` operand follows the subscript's rule. **C++'s
`null + 0`** (0028 item 2) is S51 (b)'s row: built as 0028 says if the conditional value costs nothing
measurable; otherwise both modes require a non-null pointer and the limit is listed. The text and rows of an
existing `&p[i]` do not change in either mode.

**3. `*(p ± i)`** is `p[±i]`: one node, the place rows of record 0059 item 4 (`out-of-bounds` with `len <=
off`), spelled as written. **A plain `*p` keeps its rows** (the owner, 447): one past the end it is
`permission`, and the message of that row gains "…, or `p` may be one past the end of its object" (Flips P).

**4. `p - q`** (0028 items 2 and 3). A new VIR node, `PtrDiff`, of the IL's result type. Both operands have
one pointer type. Rows: `lifetime` for each operand; `pointer-comparison`, "subtracts `q` from `p`, which
may not point into one object" (`p != null && q != null && block_of(p) == block_of(q)`); `overflow` for the
result type. Value `offset_of(p) - offset_of(q)`. C++'s `null - null` follows item 2's branch.

**5. Ordering** (`<`, `<=`, `>`, `>=`; 0028 item 3). In code: `lifetime` for each operand; `pointer-comparison`,
"compares `p` and `q` for order, which may not point into one object" (both non-null, one block); value the
comparison of the offsets. An ordering against a null constant is rejected. `&s.x < &s.y` is reported
(members are different blocks: 0028 item 16's listed gap). `==` and `!=` are unchanged.

**6. Updates** (0039 items 3 and 5). `p++`, `++p`, `p--`, `--p`, `p += i`, `p -= i` on a pointer that is a
Viper local, a parameter's copy or a cell (an address-taken pointer, `*pp`, `s->p`, a global pointer, an
element of an array of pointers) are the assignment of item 2's value, built as `Assign`, `AssignE`, `Store`
or `StoreE` and nothing else; the postfix value is the old pointer. Sequencing is the integer forms': `*p++
= v` is accepted (the address is the old value), `*p++ = *p` is rejected or reported as the compilers and
record 0039 item 3 say for the integer analogue (the compiler cells decide the rejected set). **An owning
pointer cannot be stepped:** the update reaches the owner's value row and is `permission` ("owning `v`
receives a pointer that is not the start of a block the function holds"). A `ref_to_uninit` or `must_init`
parameter that is stepped and then passed on is `uninit_ref_initialized` under `--strict-init`.

**7. Annotations: values.** In a `requires`, an `ensures`, a loop invariant, a `check` and a measure:
- `p ± i` and `&p[e]` as values are item 2's term, with **the null and bound rows as obligations of the
  position**: rows of `f__wf` under the clauses before them for a contract (as a conversion's row is), an
  obligation line for an invariant ("this loop invariant forms `p + i` beyond …"), check rows for a `check`.
  No liveness row (a contract has no heap: 0037 item 7).
- **An ordering comparison in an annotation is a statement, not a check:** `p < q` means "both non-null, in
  one object, and `p` before `q`", and draws no row. So `p <= q && q <= p + n` says that `q` points into
  `p`'s range, **and `!(p < q)` does not give `q <= p`** (a must-fail test and a sentence on the page say so).
  `==` stays identity (0037 item 12).
- `p - q` in an annotation is the offsets' difference with the one-object row as an obligation of the
  position (`pointer-comparison`), so `q - p == k` is written after `p <= q`.
- Rejected in a `pure` function's body and in the function a quantifier names (item 1; home M4.5f1, question 451).

**8. Annotations: a range based at an offset.** `owns_range(p + k, n)`, `owns_range(&p[k], n)` and the
`reads_range` forms, `p` a pointer parameter and `k` an expression that reads no memory, in the positions of
record 0060 item 3. Meaning: record 0060 item 4 with the bounds `offset_of(p) + k` and `offset_of(p) + k +
n` and the trigger unchanged (`loc(block_of(p), slot)`); the shape line gains `0 <= k`. One range atom per
parameter stays (item 1): the key is the parameter. Partners need the same `k` and `n`. Call rows, return
rows, `f__wf` framing, the loop's range place (bounds at their entry values) and markers follow the bounds.

**9. Annotations: an atom on one element.** `owns(p[i])`, `reads(p[i])`, `owns(*(p + i))` are
`owns_range(&p[i], 1)` and `reads_range(&p[i], 1)`: the range of one element, under item 8's rules, with the
place spelled as written in every message. For a pointer to structures it is a range over one structure
(record 0064 item 7). It is accepted exactly where item 8's atom is.

**10. Quantifier and pure-application bases.** The pointer argument of `cerastes_forall` and of a `pure`
application may be `&a[c]`, `&p[c]`, `a + c`, `p + c` over a base the position already accepts, `c` reading
no memory; the read class's base is the root and the offset joins `i = q0 − offset_of(base) − c`.

**11. Question 343: the explicit row** (the owner, 448; 0028 item 11). Before a call, for each argument of
structure-pointer type, and before a `return` of a structure pointer: `permission`, "passes `&p[n]`, which
may point outside the structures this function holds" ("returns …"), asserting the `WF_S` that the callee's
`requires` (the function's `ensures`) states. **Uniform form first.** The narrow form (the row only in a
function whose body forms a structure pointer by an `ElemAddr` in value position) is built instead if the
uniform trial changes an existing test's outcome or takes one past 120 s (Flips X's table).

**12. A function that assigns its range parameter** (question 237; the owner, 467). Every `requires` range
atom of a pointer parameter is a range place, assigned or not: its base is the formal, which never moves. A
read or write through the moved copy is framed by the interval test and by nothing else. **This changes the
Viper of existing programs** whose function assigns a range parameter and has a loop (they verify today
when the loop does not use the parameter): Flips D1, its own commit. The narrow form (a range place for an
assigned parameter only in a function with a loop that reads or writes through that parameter's copy) is
built instead if the uniform trial changes an existing test's outcome or takes one past 120 s.

**13. A walking pointer.** *(Open with the owner: question 460 is re-asked in full with S51 (c)'s facts; the
rule below is the planner's default and is not built before the answer, Part D.)* A pointer local or parameter copy that a loop steps is related to its range by
the user's invariant (`a <= q && q <= a + n`; `cerastes_old(p) <= p && …` for a stepped parameter). What a
dereference `*q` then needs beyond that invariant (that `q` is the cell at its block and offset) comes from
the place S51 (c) names, **without changing the Viper of any existing loop**: by default a `WF` conjunct in
the automatic invariant for a pointer the loop assigns through item 2's or item 6's forms (the heap-only
conjunct of record 0047 item 10 already covers heap programs).

**14. `cerastes_old` in a loop invariant, and a range atom written in one.**
- `cerastes_old` (question 260): record 0061 item 12's design as written: a place `old` accepts in an
  `ensures`, rooted in a pointer parameter the function never assigns and never takes the address of, or a
  by-value parameter (its entry value, the pointer parameter's own entry value included: `cerastes_old(p)`);
  lowered as Viper's unlabeled `old(…)`; its framing an obligation line (`permission`: "this loop invariant
  reads the entry value of `p[i]`, which the function's `requires` does not own"); under a quantifier's
  binder inside the function the quantifier names; not in a measure, not in a `check`; each refused shape
  with a message of its own. As a quantifier's *argument* it stays rejected (M8, question 443 (b)).
- A written range atom (`owns_range(q, m)`, `reads_range(q, m)`, an element atom) in a `CERASTES_INVARIANT`,
  `q` a pointer local, a parameter copy or item 8's base: S52 (c)'s row. Expected branch: the conjuncts of a
  range place under the atom's guard (the `WArr` shape), the amount taken from the first slot at loop entry,
  an empty range holding the liveness fraction only. **Fallback, by the table:** it stays rejected, its text
  re-pointed to M4.8 with question 79's written atoms on moved pointers.

**15. Global initializers with an offset.** A pointer global, `static` local, array element or structure
leaf may be initialized with `&g[k]`, `g + k`, `&s.a[k]` or the decay of a member array, `k` a constant with
`0 <= k <= N`; `program_start` states the cell's value as `loc(B, k)` of the target's block (the member's
block for a member array). The byte offset is converted by the element size the front end reports, and an
offset that is not a multiple of it is rejected.

**16. Heap arrays: the size and the view** (amends 0047 items 2 and 11). *(The `calloc` sentence on structures of at
most 24 values is open with the owner: question 453 is re-asked in full; Part H1.)*
- **Accepted sizes** for a `T *` target (`T` not a character type): a product of exactly two factors, one of
  them the element size (`sizeof(T)`, `sizeof *p`, or a constant equal to it) and the other the count, in
  either order, each encoded through its original expression with every existing check kept; `calloc(n,
  sizeof(T))` and `calloc(sizeof(T), n)`; and today's one-object forms. The count is any integer expression
  whose value is non-negative; its conversion to `size_t` and the product keep record 0022's checks (P86 (g)
  names the row a negative count draws). Still rejected: a bare constant that is not `sizeof(T)`, a bare
  variable, a count of more than one factor, a size that is not syntactically a multiple of the element
  size.
- **The view** of a counted call takes the count: `(n: Int) returns (res: Ref)`, `requires 0 <= n`, and its
  block part states `len(block_of(res)) == n`, the token, the liveness cell and, **quantified over `0 <= k <
  n`**, each cell's permissions and `flag ==> range`; `malloc`'s flags stay unknown; `calloc`'s add **the
  quantified zero line** (flag set and value zero over the same range), which lifts the limit of 24 values
  (question 354) for a counted view and for an array member above the cap. A structure accepted today with
  at most 24 values keeps its per-element clauses (no existing Viper changes: question 453). The view's
  reason text says "an array of `T`", and the cache key tells a counted view from a one-object view. A count
  of zero gives a block of length zero (C23 7.24.3: null, or a pointer that is not used to access an object).
- **Sound because** the model of 0028 item 2 interprets a fresh block of `len` n; the count is the
  mathematical value of the count expression, and a wrapped product was an error before the view was called.

**17. `free` of an array block, and the rows that become reachable** (amends 0047 items 4 and 6). *("Array-allocated
 per type" against one length-generic form for every heap program is open with the owner: question 454 is
 re-asked in full; Part H1.)*
- **A pointee type is array-allocated in a unit** when the unit holds a counted view call, a `realloc` or
  an aligned form for it, or a counted block site of it, called or not; the test is on the VIR type that
  names the value fields (record 0032: `long` and `long long` share one). For such a type, in that unit, the
  deallocation view and the free rows are **length-generic**: the token and offset rows as today, then one
  marked range row per field over `[0, len(block_of(p)))` ("frees `p` without owning all of it",
  `invalid-free`) in place of `len == 1` and the per-cell rows. **Every other program keeps its Viper byte
  for byte.**
- An uncounted `owns_block(p)` keeps meaning one object. In a unit where the type is array-allocated, the
  rows that state `len == 1` for it are user rows: at a call or a return through an uncounted block site,
  `permission`, "passes `p`, which may be an array of objects, where one object is owned"; at a store into
  an uncounted owner, `permission`, "owning `v` receives the start of an array; write `owning(n)`".
- **Sequencing** beside a call that holds an array block uses the range form of 0028 item 13. **Leaks** are
  unchanged (one token per block). **`free(p + 1)`** is `invalid-free` at the offset row, with its C test.

**18. An owner never holds an interior pointer** (re-argues 0059 item 10). The three owner value rows are the
rule: a value stored into an owning local, global or member is null or the start of a block whose token the
function holds. The record lists every write path to an owner (an assignment, an initializer, a compound
assignment and `++`/`--` of item 6, a store through a cell, an assignment inside an expression, a call
result, `p = realloc(p, …)`, a structure copy) and names the function in which each reaches a value row;
the audit round checks the list against the code. On that rule the loop exemption terms without an offset
conjunct, `flag_follows`' premise and the ending leak rows stay as they are, each with a C test that an
interior value is refused at the store. **`owns_block(&p[i])` and `owns_block(p + i)` are rejected at the
annotation** ("an element is never the start of an allocation").

**19. Loops over an array block.** *(Follows item 17's open question 454.)* A loop that touches memory takes a block the function holds through a
pointer local or an owner as a range place over `[0, len)` of the block at the holder's loop-entry value,
with record 0059 item 8's rows (the marked entry rows, the conjuncts, the back-edge rows) beside the token
and liveness carriers of 0047 item 10. **Whether a holder holds one object or an array is not known
statically, so in a unit where the type is array-allocated every holder of that type takes the
length-generic place** (item 17's test); elsewhere the one-cell place stays as it is. S53 (e) is its row.

**20. Heap arrays of structures.** `malloc(n * sizeof(struct S))` and `calloc(n, sizeof(struct S))` for a
structure whose leaves are scalars and pointers: the block part quantifies each leaf over the slots, with
the member-length facts per slot (the shape of `alloc_arr_<struct>`, with the token, `0 <= n` and the flags
of the routine). A structure with an array member, an `owning` member or a marked member is rejected (M4.8).

**21. `owns_block(p, n)`** (a counted block site). In user code the two-argument form names a whole
allocation of `n` objects of `p`'s pointee type (in vlibc's own contracts, on `void *`, the second argument
stays a size in bytes). Positions and rules are 0047 item 4's; its block part is item 16's with `len ==
n`; `n` reads no memory. An uncounted and a counted site never partner.

**22. `owning(n)` beyond parameters** (amends 0060 item 13, 0052 item 3). On a function: `ensures(result ==
NULL || owns_block(result, n))`, `n` over the parameters' entry values. On a local, a `static` local, a
global and a member: the owner holds `owns_block(v, n)`; `n` is a constant, or for a local a parameter the
function never assigns. The owner's value row gains `len(block_of(nv)) == n` (`permission`). P86 (i) names
where the front end keeps the argument for each target; a target for which it keeps none stays rejected.

**23. `realloc`** (amends 0047 items 1 and 2; question 120). A third shape, **(R)**: a `void *` result, a
`void *` parameter and an integer parameter, `requires(S != 0 && (P == NULL || owns_block(P)))`, and one
`ensures` that is either the old block untouched with a null result, or `owns_block(B, S) && resized(B,
P)`. `cerastes_resized` is a spec function for library contracts only, as `cerastes_zeroed` is. The typed
view takes the pointer and the count; a null result leaves the old block as it was; otherwise the old block
is consumed (any later use of the old pointer is `lifetime`), the new block has `len == n`, the cells below
the lesser of the two lengths keep their values and flags, and the rest are as `malloc` leaves them. The
result's type is its argument's (0028 item 1). `realloc(p, 0)` is `precondition` (C23 makes it undefined);
`vlibc_realloc` carries the contract token for token, so it is `precondition` there too although vlibc
defines it (listed). S54 (a) is its row.

**24. The sized and aligned forms** (the owner, 449; amends 0050 item 6).
- **The alignment fact.** In a unit that uses `aligned_alloc`, `free_sized` or `free_aligned_sized` (or
  their `vlibc_` twins), called or not, every block part carries a ghost cell beside the token holding the
  alignment the block was requested with: 0 from `malloc`, `calloc` and `realloc`, the argument from
  `aligned_alloc`. No other program's Viper changes.
- **`aligned_alloc(a, S)`**: shape (A) with `aligned(B, A)` (a library-only spec function). The alignment
  argument is a constant power of two not below `_Alignof(T)`, or the call is rejected.
- **`free_sized(p, S)`**: a deallocation with a size: `requires(P == NULL || owns_block(P, S))`; its rows
  add `invalid-free`, "frees `p` with a size that may not be the size it was allocated with" (the size
  against `len * sizeof(T)`), and "… which may have been allocated by `aligned_alloc`" (the alignment fact
  is 0). **`free_aligned_sized(p, a, S)`** the same with the alignment equal to the block's.
- The `vlibc_` twins carry the contracts token for token (0048 item 2). S54 (b) is their row.
- **Listed limit, fail closed:** a block that reaches a function through a user's `owns_block` has no known
  alignment fact (no annotation states one), so `free_sized` and `free_aligned_sized` of it are reported
  (`invalid-free`); plain `free` takes it. An annotation for the fact is an M8 entry.
- **The push order** (for the owner; handoff §2 of the session that lands H4): vlibc's header then uses
  `cerastes_resized` and `cerastes_aligned`, which exist only in the cerastes commit that declares them in
  `<cerastes.h>`. cerastes is pushed first; then vlibc's CI moves its `CERASTES_COMMIT` to that commit and
  vlibc is pushed; until then the pin is reported `NOT YET PUSHED` through the `local` remote.

**25. The lint.** New admitted shapes, each pinned exactly with twins and its mutation classes: the rows of
items 4, 5 and 11; an offset in a range atom's bounds; `program_start`'s pointer facts with a slot; the
counted view and its quantified lines; the length-generic free rows; the counted block site; `realloc`'s
view; the alignment cell. The offset-zero rules and the loop-carry exemption are not loosened.

**26. Categories:** none new. `pointer-comparison` gains the ordering and difference messages,
`out-of-bounds` the arithmetic messages, `invalid-free` the array, size and alignment messages,
`permission` the rows of items 11, 17 and 22. **Tags:** none new unless a compiler cell needs one.
**Facts:** P86, S51 to S54.

**The probe and the spikes** (il-analyst; every claim cites the file and an excerpt it produced; anything
outside a table goes to the orchestrator and is not built on).

| P86 (front end only, both modes) | Expected | Otherwise |
|---|---|---|
| (a) `p += i`, `p -= i`, `p++`, `++p`, `p--`, `--p` on a local, a parameter, `*pp`, `s->p`, a global pointer, an element of a pointer array: node kinds, operand order, result type | `eok_padd_assign`/`eok_psubtract_assign` and the four increment kinds, the target first | the form whose IL differs is rejected with a pin and its own text; the advisor |
| (b) `i + p`, `p - i` with `unsigned`, `long`, `char` and enumeration `i`: conversions on `i` | none inserted | the encoder strips exactly the conversions the probe shows, each named in the record |
| (c) `*(p + i)`, `*(i + p)`, `(p + i)[j]`, `&*(p + i)`, `&p[i] + j`, `a + i` on a named array, a member array, a row | no folding; a decay under the `padd` | a folded form is encoded from its original expression, or rejected |
| (d) `p + i` on a row pointer and on a pointer to structures | the base reaches `subscript_address`'s row and pointer branches unchanged | row pointers are rejected (item 1) |
| (e) `p < q` with a decay, `&a[n]`, a cast, a null constant | `eok_lt` and its kin over two pointer operands | the operand shape is rejected |
| (f) `p - q`: result type, its conversion to `int` | `eok_pdiff` of type `long` | the record names the type the probe shows |
| (g) `malloc(n * sizeof(T))`, `sizeof(T) * n`, `(size_t)n * sizeof *p`, `2 * sizeof(int)`, `calloc(n, sizeof(T))` and transposed, `realloc`, `aligned_alloc`, `free_sized`, `free_aligned_sized`: the argument trees; a negative `int` count | `multiply(cast(n), const)` keeping `constant.expr`; the cast draws record 0022's row | item 16's table lists exactly the spellings the probe shows a tree for; a count with no existing row gets an explicit `0 <= n` row (`overflow`) |
| (h) global initializers `&g[k]`, `g + k`, `&s.a[k]`, `&g[N]`, in C and C++ | a `ck_address` with a byte offset and a non-null subobject path | a form with no recoverable target stays rejected |
| (i) `owning(n)` on a function, a local, a global, a member: where the argument is kept, which names resolve | on the entity's attribute list, as for a parameter (P52) | a target with no argument kept stays rejected (M8) |
| (j) `p + 1` and `p < q` in each annotation position | the code's kinds, parameters as `enk_param_ref` in contracts and `enk_variable` in loop clauses | the position is rejected with a pin |

| S51 (Silicon; on the kept Viper of `array_sum_two.c`, `range_loop_search.c` and their kin) | Expected | Otherwise |
|---|---|---|
| (a) item 4's and item 5's rows: positives verify, each twin fails at its one row | as written | the row order that gives one error per twin is taken; the advisor if none does |
| (b) C++'s conditional value for `null + 0` | verifies, no time difference above 10% on three programs | non-null in both modes, listed (question 458) |
| (c) a walking-pointer loop over a parameter's range with `a <= q && q <= a + n` in item 7's meaning: what `*q` needs | the `WF(q)` conjunct of item 13; under 30 s alone | if the comparison's own meaning must carry it, item 7's meaning gains `q == loc(block_of(q), offset_of(q))` for both operands; if neither verifies: the advisor, and Part D's walking loops are specified by an index (`q == a + i`) |
| (d) the same loop over a stepped parameter with its range place present and `old(p)` in the invariant | verifies; a twin whose pointer leaves the range fails at the access | item 12 is built with the exclusion kept for cell places; the advisor |

| S52 (Silicon; on the kept Viper of `range_call_*.c` and `forall_*.c` tests) | Expected | Otherwise |
|---|---|---|
| (a) a range atom with the bounds `offset_of(p) + k`: callee, caller, return, `f__wf`, a loop place | verify; each twin one error | the advisor; the default is to bind the offset base to a ghost formal |
| (b) an element atom as a range of one: call rows, a read `p[i]` in the same clause, time against a cell atom | within twice the cell atom's time | if slower, the element atom is still the range of one and the time is listed |
| (c) a written range atom in an invariant (the `WArr` shape): entry, back edge, an empty range, a stepped base | verifies; twins fail at marked rows, never at Silicon's own invariant check | it stays rejected (item 14's fallback); the advisor |
| (d) `old(…)` under a quantifier in an invariant, on as-built text (the tutorial's `inc_all`) | verifies; the off-by-one twin fails at `invariant-entry` | the advisor |
| (e) a quantifier whose base has an offset | verifies with the trigger over the root | the base is bound to a ghost formal; the advisor |

| S53 (before H1; on the kept Viper of `heap_*.c` tests) | Expected | Otherwise |
|---|---|---|
| (a) a counted view and the length-generic free rows; a one-object block of the same type freed in the same unit | verify; double free, `free(p + 1)`, a partly owned block and use after free each fail at one row | the advisor; nothing of H1's gate opens |
| (b) vacuity: `assert false` after each trusted call and at each method's start and end | each is reported | the trusted text is wrong: stop, the owner |
| (c) `calloc`'s quantified zero line at a symbolic `n`, and for an array member above 24 values; the `__wf` stack overflow that set the cap | verifies; no overflow at `n` symbolic and at 1,000 | the line is restated until it does; if none does, the cap stays for array members and the owner is asked |
| (d) sequencing beside `free` in the range form | the `unsequenced` twin fails at its row | the advisor |
| (e) a loop over an array block held through a local and through an owner | verifies under 30 s; the leak twin and the kept-element twin fail at marked rows | the loop place is listed as a false alarm with a pin (M4.8) only by the advisor's word |
| (f) heap arrays of two-leaf structures (for H2) | verify under 60 s | H2 is specified by the cost-shaped subset the spike shows; the advisor |

| S54 (before H4) | Expected | Otherwise |
|---|---|---|
| (a) `realloc`'s view: grow, shrink, a null result, `p = realloc(p, …)` into a local and into an owner, a use of the old pointer | verify; the use of the old pointer is `lifetime`; vacuity runs reported | the advisor; a contract the auditor does not accept is the owner's |
| (b) the alignment cell: `aligned_alloc` then `free`, `free_aligned_sized`, `free_sized` (must fail), a `malloc` block to `free_aligned_sized` (must fail) | as written, one row each | the advisor |

