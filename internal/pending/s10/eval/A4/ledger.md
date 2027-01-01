# A4 ledger (Heap, aggregates, predicates, strings), S10 session 1

Target: frozen build `build/s10/frozen/eval/` (16b59a7724). Programs: `internal/pending/s10/eval/A4/programs/`.
Outcome: held (tool right; twin or Viper argument named), refuted (finding), known class, not reached, fail closed.
Rank: 1 = most likely broken. Each line was written before its program ran; outcomes are filled in afterwards.

| # | Rank | Hypothesis: "a program of shape X verifies although Y" | Rule | Outcome | Program |
|---|---|---|---|---|---|
| H01 | 1 | `malloc(n * sizeof(T))` whose product wraps (size_t) gets a view of `n` elements; `p[1]` verifies although the block has 4 bytes | 0047 i8, 0065, E:51449 `counted_allocation` | open | |
| H02 | 1 | the same with the product in a narrower type (`unsigned n; malloc(n * 4u)`, `int n`), or a count converted from a signed value | 0047, E:51449 | open | |
| H03 | 2 | `malloc(0)`/`malloc(0 * sizeof(T))`/`calloc(0, s)`: a non-null result is dereferenced | 0047 i8 | open | |
| H04 | 2 | `malloc` of a size that does not fit the cast's type (`long *p = malloc(sizeof(int))`, struct Big from sizeof(struct Small), `sizeof(p)` for `sizeof(*p)`) gets a full view | 0047 i2, E:51550 `allocation_view` | open | |
| H05 | 1 | a two-parameter predicate `P(c, n)` with a body conditional on `n`: a function that `ensures P(r, 0)` (empty) while it still holds `P(r, 1)` (the block): the predicate leak row exempts by pointer only | 0069 i7, L:31944 | open | |
| H06 | 1 | a loop whose only block source `loop_may_allocate` does not see (a call through a function pointer, a callee that returns an owning structure, `calloc`, a callee whose block site is through `**out`) leaks a block each iteration | 0047 i7/i10, L:41026, L:39546 | open | |
| H07 | 2 | a `noreturn` function that returns after all (falls off its end), so the caller's rest is unreachable for the tool | 0047 i7, L:31927 | open | |
| H08 | 2 | a program without any block site that `is_heap_program` does not count still gets a block (a callback type's `ensures`, a bodiless contract with `owns_block` result only) and leaks it with no `tok` row | L:10293 | open | |
| H09 | 1 | a program with a predicate (so `--exhaleMode=2`) and array/range rows: the must-fail twins of array, range, forall and heap tests still verify when a predicate is declared beside them | common.md 1, A4.md 7 | open | |
| H10 | 2 | a library routine outside vlibc's 36 (`realloc`, `strcat`, `memmove`, `strchr`, `strdup`, `aligned_alloc`) is accepted with no contract and misused | 0075 i14, L:43713 | open | |
| H11 | 2 | byte-range routines on a non-char object: `memset((char *)ints, 0, n)`, `memcpy` with `n` counted in elements; value facts of an `int` array after a partial `memset` | 0075 i12 | open | |
| H12 | 2 | `memcpy` / `strcpy` / `strncpy` with overlapping or same source and destination (`n == 0` edges, a destination inside the source string) | 0075 i13, i14 | open | |
| H13 | 1 | `strncpy(buf, src, n)` with `n <= strlen(src)` leaves no terminator; `strlen(buf)` afterwards verifies | 0075 i5-i7, i14 | open | |
| H14 | 2 | terminator overwritten: `buf[3] = 'x'` in `char buf[4] = "abc"`, through an alias, through `memset`/`memcpy`, `char buf[3] = "abc"` (C: no terminator) then a string call | 0075 i5-i7 | open | |
| H15 | 2 | a string literal is written (`char *s = "abc"; s[0] = 'x'`, through a call that `owns_string`, through `strcpy(lit, ..)`) | 0075 i8 | open | |
| H16 | 2 | a capped string result: callee returns `r` with `cerastes_string(r)` pointing one past the terminator, into a local, or into a block the caller then frees and still reads | 0075, 0078 i12, E:36974 | open | |
| H17 | 2 | `owns_string(s)`: the callee stores non-zero at `s[strlen(s)]` or writes past the terminator (`s[strlen(s)+1]`) and still ensures `string(s)` | 0075 i5 | open | |
| H18 | 1 | initialization flags through a structure copy: `struct S a; a.x = 1; struct S b = a; return b.y;`, by value at a call, returned by value, nested, with an array member, via compound assignment `*p = a` | 0043 i7, 0044 i5, 0019 | open | |
| H19 | 2 | a `malloc`ed structure or array partly written, then read whole (copy out `*p`, `p[i]` of an unwritten index, pass to a callee that needs values, `memcpy` from it) | 0047 i8, L:23725 | open | |
| H20 | 2 | array copy/aggregate init flags: `int a[4]; a[0] = 1; int b = a[1]`; struct with array member partly initialized then copied and read; array of structs partly written | 0019, 0059 | open | |
| H21 | 2 | `free` of an interior address, of `&s->first`, of `&a[0]` of a structure's array member, of a block another typed view or member pointer still uses (`int *ip = &s->x; free(s); *ip`), double free through an alias or a structure copy | 0047 i6, L:10990 | open | |
| H22 | 2 | allocator mix: `free(vlibc_malloc(..))`, `vlibc_free(malloc(..))` | 0050 i3 | open | |
| H23 | 2 | a structure with an `owning` member copied by value (`b = a`): both free, or one leaks; an owning local struct leaves scope holding a block; an owning member overwritten | 0055 i4 | open | |
| H24 | 1 | a `pure` function's false postcondition proves itself: the `ensures` names the function at the same arguments, or the recursion's measure does not bound it (Silicon #1045's shape) | 0062 i9, i10 | open | |
| H25 | 1 | termination of `pure` recursion: mutual recursion without a measure, a measure that is not bounded below (`decreases(x)` on `int` going negative), recursion through a `forall` helper, through a predicate's body or a getter | 0062 i10, E:22971 | open | |
| H26 | 2 | a pure function applied outside its `requires` inside a contract that nothing calls, or in a short-circuit whose guard is false; a pure body with UB (overflow, division) that is applied | 0062 i7, i9 | open | |
| H27 | 1 | ghost code changes the run: `CERASTES_GHOST` statement that assigns a real variable, returns, breaks, calls a function with effects, or a ghost loop that does not terminate | 0074 i18 | open | |
| H28 | 1 | a lemma proves `false`: recursion with a measure that does not decrease or is not bounded, mutual lemma recursion, a lemma calling itself through a pure function, a lemma with `requires` weaker at its call | 0074 i16, i18, i20 | open | |
| H29 | 2 | fold with a false body (value conjunct false, wrong parameter), unfold of an instance not held, fold twice, automatic fold inventing an instance at a call or return | 0069 i6, 0070, 0073 | open | |
| H30 | 2 | a recursive list predicate: dropping the tail after unfold (leak), freeing a node twice through two unfolds, a cyclic list folded, losing a node in a loop walk | 0070, 0071, 0073, L:31944 | open | |
| H31 | 2 | `forall` facts: a quantifier proved over `[0,n)` and used at `n`, an off-by-one via `p[i+1]`, a trigger-free body, the `forall` kept over a loop that writes the array, over a freed or reallocated array | 0061 i7, i9, 0082 | open | |
| H32 | 3 | sequence operations out of range (`seq_at(s, len)`, `take`/`drop` beyond) accepted in ghost code or a contract | 0074 i5 | open | |
| H33 | 2 | arrays of structures and member arrays: `a[i].b[j]` with `j` past the inner bound but inside the object; `p[n]` of a counted heap array; a member array read through a copy | 0059 i5, 0063, 0064 | open | |
| H34 | 3 | `f__wf` assumes two `owns` of one clause differ where they may be equal (an empty range beside a cell; conditional atoms), accepting an ill-formed contract | 0062 i8, L:46170 | open | |
| H35 | 2 | predicate beside string: an instance over a `char` buffer with a string atom or `strlen` in its body; a vlibc string routine on a buffer reached through an `owning` member or a predicate | A4.md 7 | open | |
| H36 | 2 | a block handed to a callee whose contract takes it (`requires owns_block(p)`, no `ensures`) and is used or freed again by the caller; a callee's `ensures` that hands back a block it freed | 0047 i4, i9 | open | |
| H37 | 3 | `calloc` zero facts: `calloc(n, sizeof(struct))` gives zeroed pointers members read as null and dereferenced is refused, but a `calloc` with wrapped product gives a zeroed view of n elements | 0047 i8 | open | |
| H38 | 2 | leak through an early exit: `return` inside nested scope/loop with a live block, `goto` past `free`, `break` out of a loop holding a block; a block stored only in a local array element or in a struct local member (not `owning`) that leaves scope | 0047 i7 | open | |
