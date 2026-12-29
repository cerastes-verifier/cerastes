# Audit E (S15 session 6, Part E): arrays of structures with a const member

Snapshot 958e3150cc5b (S/e1-wt, S/frozen/e1/cerastes); base S/frozen/base (ff9789120b's build, code 647a0f9f3f). Diff read: encode.cpp, check.cpp, lower.cpp
(all of it); selftest_cases117.inc skimmed. Programs: S/audit-e/p (162 files), outputs S/audit-e/out (base: outb), Viper S/audit-e/vpr. 74 Silicon runs through memrun (4 of them on the base), the refusals without Silicon.

## Verdict: PASS with should-fix

No wrong program verified. Every store into a const leaf of an element that Silicon answered was refused; every form outside the record's positive
list that I tried was refused at the encoder. So the question "does the base verify it too" has no instance here.

## Blocking
None.

## Should-fix
1. **No answer within the default 300 s (exit 3, "Silicon did not finish within 300 seconds"), right and wrong programs alike. The base has it
   too, for the twin without `const`.**
   - Right program `p/s02_right_locals.c` (main only: globals `item g[2]`, `shelf gs`, `room gr`; locals `item a[2]`, `shelf s`, `room r`; no loop,
     no call): no answer in 300 s, and none in 840 s (`--timeout=840`, load 10 rising to 31). With one object fewer (`p/s08_globals_a_s.c`) it
     verifies in 79 s, with three (`p/s09_g_a_s.c`) in 10 s.
   - Wrong programs without an answer in 300 s: `p/e02_storages.c`, `p/e02m0.c` (main with three such locals and one store into
     `gs.stock[1].id`), `p/m01_mix.c`, `p/m01c_big_array.c`, `p/z01_two_members.c`. `p/m03_big_one.c` (one function, `struct big a[2]` with 9
     leaves, one store into a const leaf): no answer in 300 s at load 25 to 30, the expected `permission` error after 124 s at load 12
     (`--timeout=840`). `p/m01_bad1.c` (one function, a structure local with a member array of that element): the expected `permission` error
     after 541 s at load 35 to 55 (`--timeout=600`).
   - Whose it is: the twin without `const`, `p/s02nc_right_locals.c`, gives byte-identical Viper on e1 and on the base (`cmp vpr/.. vprb/..`), and
     neither answers in 300 s. `s08` (3 globals, 2 locals) with `const` on e1: 79 s; its twin without `const` on the base: 122 s. `m03nc` on the
     base: verified after 263 s. So the cost comes with the number of structure-array objects and leaves that one function holds, and the twin shows
     that the freeze and the exit rows are not needed for it (one measurement each, under a changing load: other sessions ran beside me). Nothing
     verifies: fail closed in every case. Brief item 10 asks for it as an item of its own, hence here.
2. **A value forgotten that cannot change** (`p/w01b_const_whole.c` L33, right program, `check` fails): a local `const struct all c[2]` (every leaf
   const) lent to `owns_range` and back; the caller no longer knows `c[0].id`. It follows from the record (a range cannot be restated), and it is
   fail closed, but it is the false alarm a user meets first with the form the record opens ("owns_range as far as every leaf is const"). Note-level.

## Notes
- N1. **No test in the snapshot.** `git diff 6240f3593b 958e3150cc5b -- tests` is empty, so invariant 2 (a must-verify and a must-fail test for each
  rule) cannot be judged here; of the six `tests/memory/negative/const_mem_reject_array_*` pins five no longer refuse in C on this build (the
  plan's approved flips; `_heap.c` still refuses, at its L17).
  The 49 drafts in S/drafts were not audited.
- N2. An unused bodyless function whose `requires` holds `owns(g)`, `owns(gs)` or `owns(gs.stock)` over such a global is not refused
  (`p/r05_1552_unused.c` reaches Silicon); the same atoms over a parameter are refused unused. Called, address-taken or in a table it is refused
  (`r03`, `r04`, `r06`). Harmless, only uneven.
- N3. Two atoms over all-const structures (two member arrays, two whole objects, two cells; `p/e09_two_member_arrays.c` L22, L28, L46): the callee
  does get "the first cells differ", but as a `requires` of its own method (`requires loc(..p_s..) != loc(..p_t..)`), so every caller proves it;
  `p/e10_cell_cell.c` shows the caller refused, on e1 and on the base with the same text. Not a fact from amounts. Range and element atoms give
  the callee nothing (`e05`, `e06`, `e09` L34, L40 fail as they must) and their callers are refused by an asserted row.
- N4. No `inhale`, no `assume` in any of the 75 Viper files written; the domain axioms equal those of the twin without `const`. `fz_carr_<E>` has
  a body. `program_start` (trusted) states `write / 2` for each const leaf and `write` for the others in all three shapes (read in `vpr/s01*`).
- N5. The common brief says `--c++20` gives C++: `cerastes verify` refuses that option (exit 2, "option \"--c++20\" is not supported"), so such a
  run reads as a refusal and tests nothing. My C++ runs are `.cpp` files.

## Tried and held (expected = got unless said)
| Attempt | Expected | Got |
|---|---|---|
| Store through a cast into a const leaf: local (first, last of 3 and of 8, symbolic index), member array of a structure local, depth two (`room`), by-value parameter (`shelf`, `room`), `static` local, global array via `owns(g)`, global structure via `owns(gs)` and `owns(gs.stock)`, depth two global, main on a global (e01, e02a to e, e08b, s01, s03) | permission | permission, each |
| The same under `owns_range`, offset range `p + 1`, symbolic `n`, element atom, guarded element atom, null guard, `owns(*s)`, `owns(s->stock)`, `owns(*r)` (e02d, e02e, o01b) | permission | permission |
| Element shapes: nested structure, `const` nested structure (both its leaves), `const int tag[2]`, `T *const`, enumeration, bool, char, unsigned long, array of pointers, function pointer, pointer to its own type; as locals and under `owns_range` (e03, k01, o01b); const through typedefs and `__typeof__` (n32 to n37: freeze present, n33 and n35 run) | permission | permission |
| Freeze paths: no initializer (store, and read of the leaf: `uninitialized`), partial, unsized, `{0}`, designated members, initializer with a call, loop body's local with `continue` and `break`, `switch` body with a `break` before the declaration, early `return` in nested blocks, `goto` out of the block, two member arrays of one element type (e04c, e07, g01, i01b, z02, z03) | permission at each store, right twins verify | so |
| Refused as before: `goto` past the declaration, backward `goto`, `case` past the declaration, array designator, brace elision | rejected | rejected |
| By-value result, structure copy, element copy, copy's values, call through a function pointer with a by-value `shelf` (b01, d01) | permission / check | so |
| Lending: `&a[1]` to `owns(*p)`, `a + 1` and `&a[0]` as ranges of one, `s.stock` as a range, a single structure as a range of one, a range too long; `(int *)&a[1].id` to `owns(*q)`, `(int *)a[1].tag` to an int range (b02, n46, n47) | permission / check / shape | so |
| `const` whole array lent to `owns_range` whose element has a mutable leaf: local, static (w01, w01b) | permission; rejected | so |
| Pointer constants: `a[i].fn()`, `g[i].fn()`, `p[0].fn()`, `gp[i].p == &x`, plain initializers (f01, f17); computed address or null in the initializer of a global array, a local array, a member array, a mutable pointer member (f10 to f16) | check fails; rejected | so |
| Values: global and member array in `main`, tentative then defined global, value after a call that writes `count`, a function with `owns(g)` (v01) | wrong checks fail | so |
| Rule 1552, bodyless: `owns_range`, typedef, element atom, `owns(g)`, `owns(gs)`, `owns(gs.stock)`, `owns(s->stock)`, `owns(*s)`, `owns(*r)`, `owns(r->sh)`, nested structure, guard, offset, no `ensures`, `p[0]`, array of one, `tag` element, beside `reads_range`, `r->sh.stock`, `struct item p[2]`, counted `owning`, contract type, header's contract, C++ (r01 to r06, hdr/use1, use2) | rejected | rejected (21 spellings with this rule's text, the counted `owning` by its own refusal, the rest by older ones) |
| Ways round 1552: predicate hiding the atom (p01, p02), `ensures`-only `owns_range` / `owns`, `reads` in and `owns` out, `owns(s->n)` in and `owns(*s)` out, a result's range (t01 to t09), a header's `inline` body (hdr/use4: the body is verified, its store refused) | rejected / error | so |
| Loops: stores into a const leaf inside a loop for a range, a local, a member array, a pointee, globals in `main` and under `owns(gs)` (l02, l03) | permission | permission |
| Loops, kept values across calls that take the half: range, element, member-array, whole-object, whole-array atoms, inner loop, a function owning its `static` local array or structure (l01, l04, l05); `count` after such loops (l02, l06) | right ones verify without an internal error; wrong `count` checks fail | so (l01's only error is my function-pointer type without a contract) |
| Heap block of one structure lent as a range of one, its owner writing `id` in a loop (hp01) | the owner's write accepted, the stale check fails | so |
| `cerastes_forall`: `count` fact across a loop, a call, a store; `id` fact across a store of `count`; wrong `id`; global in `main`; wrong `ensures` (h01, h02); over a member array (n50) | wrong fail, right holds; rejected | so |
| C++: local, member, by-value, range, global, `{}` (c01b); `new item[2]`, `new shelf`, references, class with a constructor, default member initializer, dynamic initialization (c02 to c06, c04b) | permission; rejected | so |
| Forms outside the list: const member array of structures (also by typedef), const member `shelf`, matrix, array of `shelf`, `owning` member, table of function pointers, rows member, nested structure with an array, VLA, compound literal, `&(struct shelf){..}`, `memset`, `memcpy`, `malloc(2 * ..)`, `calloc`, `realloc`, `malloc(sizeof(struct shelf))`, flexible member, union, pointer to array, `volatile`, bit-field, anonymous member, thread_local, `owns_block(p, 2)`, loop clause `owns_range`, `owns(p[1].id)`, `owns(p[1].count)`, `owns_range(g, 2)`, two ranges of one parameter, struct pointer casts, `pure` over structures, extern global (n01 to n50) | rejected | rejected |

## Claims reproduced, and not
Reproduced: the text of `fz_carr_<E>` (six clauses per const leaf, empty body) and its call with the allocation's count; the exit's all-cells row
`perm(..) == write / 2` and the leaf's own `exhale`; `program_start`'s amounts; two calls for two member arrays; "C++ heap forms stay refused";
"a caller may lend a const whole all-const local as `owns_range`".
Not determined (what would settle it): four of `m01_mix.c`'s five stores into `struct mix` (`m01_bad2`, `m01_bad5` are cut out and ready; the
first, `m01_bad1`, held after 541 s), `z01_two_members.c` as a whole (its two-array core held in `z02`, `z03`) and `m02_mix_global.c` (not run):
each shape alone held; a run of each at low load with `--timeout=900` settles them. Whether `s02_right_locals.c` ends at all: not within 840 s.
Not reached: `cerastes-vir-selftest` (117's cases not run), the lint and the pages (Audits EL, EP), Part W (not in this snapshot), mutation runs,
more than one translation unit, the dispatcher beyond `d01`.
