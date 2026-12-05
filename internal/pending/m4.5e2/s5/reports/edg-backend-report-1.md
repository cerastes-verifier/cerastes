# edg-backend report 1 (session 5, M4.5e2)

## Task 1: the rejection baseline at HEAD 13720dfe
Ran (from the worktree): `flock build/m4.5e2/s5/run.lock python3 scripts/rejections.py -j8 build/m4.5e2/s5/base/rejected.txt > build/m4.5e2/s5/base/rejections.log 2>&1`
(started 02:14 UTC, uptime load 1.58). Result: exit 0, wall 19.3 s (user 1m03s), 2,816 runs, record
`build/m4.5e2/s5/base/rejected.txt` = 4,477 lines (log: `build/m4.5e2/s5/base/rejections.log`). No rebuild. The record holds
`file, mode, category, line` only: a changed message text is invisible to it (only a rejection that disappears or appears shows).
The five size pins are in it (reject_malloc_size_{variable,wrong_constant,zero,array}, reject_calloc_size_count, c23 and c++20, line 11).

## Task 2: the note is build/m4.5e2/s5/h1-design-edg.md (read only; no source edit)
One probe ran under the run lock (build/m4.5e2/s5/tmp/probe/h1.c, h1.cpp, `--il_display` in c23 and c++20; waited ~3 min for the lock
behind another agent; trees read with internal/pending/m4.5e2/s1/p86/ex.py). Summary:
1. Tree: `n * sizeof(int)` is `multiply(cast(var n){ulong:g}, const[4UL]{ulong})` in both modes (`size_t n`: no cast; `(size_t)n`: a written
   cast; `sizeof(int) * n` transposed; `n * 4` a cast of an int product; `2 * sizeof(int)` a folded constant 8UL; `sizeof *p` the same tree
   with `sizeof_info.is_type == FALSE`). Recognizer (new, before the loop at encode.cpp L22250, in `allocation_view` L22199): `size_params.size()==1`,
   not zeroed; `ops[at]` an `eok_multiply`; right operand a constant whose original is `enk_sizeof` over a TYPE identical (`f_identical_types`,
   typedefs skipped) to the cast's pointee; left operand non-constant and `first_effect`-free (soundness: it is read twice); pointee an integer kind
   in [ik_short .. ik_unsigned_long_long]. Each neighbour (bare variable, transposed, `sizeof *p`, `n*4`, other sizeof, literal count, calloc,
   char / pointer / structure / bool / enum pointee, effect in the count, vlibc_malloc) has its own M8 (or M4.6 / M4.8) text at the call's line.
2. T9: encoder builds the product through `binary_arith` (L13175) and the count through `conversion` (L17720); 0022 item 1 makes the explicit and the
   implicit conversion exact; negative `int n` -> `conversion`, unbounded `size_t n` -> `overflow`, both before the view call because the result is
   `comma(product, call(view, {count}))`. Pins to write: heap_array_count_negative.c, heap_array_count_overflow.c, bounded twin; the constant analogue
   heap_malloc_size_overflow.c exists and stays on the constant path.
3. T3: `HeapView` (L22073) gets `bool counted`; `heap_view` (L22106) a `counted` parameter and key; `free`'s view stays one per (routine, pointee);
   reason text "an array of T" for the counted view; a mis-keyed cache is a loud arity error (check.cpp L6357), not unsound.
4. T4: counted view takes `(n: size_t)`; proposed new VIR field `Function::block_count_param` (beside `deallocates`, vir.h L996), the ensures unchanged
   (`r == NULL || owns_block(r)`), the block part read by the lowering from the field; the call passes the SAME count `Expr*` as the product's left
   operand (vir.h: a DAG is fine). check.cpp L2302 (vlibc view: no parameter) stays if counted vlibc_malloc is refused (Q1).
5. Re-pointing: 30 occurrences of "M4.5e2" at 28 lines; LIVE texts: L22270 and L22297 (H1 changes them -> M8), L13396, L15180, L22565, L22653;
   DEAD (closed arms of constants that are true): L178-182, 2672, 8825, 8847, 8961/3, 13397, 16677/8, 20201; 12 comments. Homes in the note.
6. Exits of an n-slot block: nothing draws anything today (no n-slot block can exist); after H1 every exit except realloc / owning(n) / pointee-changing
   casts is reachable; `block_rows` "lengths of a block" and the owner value rows `len == 1` are `internal` today and must become item 17's user rows
   or rejections BEFORE the size check opens (the planned order does that).
7. Risks: fail closed except two unsound-if-missed items, both closed by design: effect in the count (read twice), and the view called before the
   product's rows (comma order).

## Questions (details and defaults in the note, section 7)
Q1 vlibc_malloc counted: refuse (M8)? Q2 effects in the count refused. Q3 written `(size_t)n * sizeof(T)` accepted? Q4 which integer kinds are
"characters" (default: only short/int/long/long long and unsigned forms accepted; one probe of wchar_t/char16_t by the implementer). Q5 L13396's text split
(M4.5f1 / M8)? Q6 item 18's `owns_block(&p[i])` texts not built as such (22565/22653 are the refusals, fail closed): write them in H1? Q7 free view's
reason text stays "one T". Also needed from il-analyst-2 before building: the VIR field name, whether check.cpp L2232-2306 is relaxed, whether `requires 0 <= n`.
Not done: il-analyst-2's note (build/m4.5e2/s5/h1-design-il.md) did not exist when I finished, so names are not reconciled.

State file: build/m4.5e2/s5/edg-backend-1-state.md. No process of mine is left running (the probe finished; no java, z3, cerastes).
