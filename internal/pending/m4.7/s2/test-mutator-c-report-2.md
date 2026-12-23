# test-mutator-c report 2 (M4.7 session 2, Part X): the four repairs. 04:47Z 22 Dec

## Outcome
[R] All four are done in `build/m4.7/s2/part-x-tests/` (nothing in `$W/tests`): now **118 files** (49 positives, 58
`error`, 11 `rejected`). Every file that is new or changed since report 1 was run singly in both modes with
`build/cerastes` of 23:06 local and gives its expected line (logs `test-mutator-c/vrun.log`, `vrun-hidden.log`,
`vrun-other.log`). `test-mutator-c/check.sh`: 468 gcc and clang compiles, 0 failures; headers and twin rules on the
mirror, 0 problems. The other files were not re-run by me (edg-backend-c's run). Hashes: `test-mutator-c/report2.sha256`.
No process of mine is left.

## 1. The two `_two` pairs
`*a = 1;` now stands before the second allocation. 4 files, both modes, expected lines, 20 to 31 s each.

## 2. `static_local_ext_set.c`
`requires(0 <= x)` and `check(0 <= x)`; the twin checks `x == 0`. Both as expected, 5 to 8 s.

## 3. The slow pair: the shape, not Part X's code, but Part X makes users meet it
Two mistakes of mine were in it too: `s.data` was never written (an `uninitialized` error), and it had two owned blocks.
With the block written it verifies in no variant faster than these (each one run, `--std=c23`, `--timeout=180`; load
average 16 to 33 on 16 cores from other agents' runs, so read them as upper values) [R]:

| Program | Owned `static` blocks | Calls of declared-only functions | Result |
|---|---|---|---|
| the pair, block written | 2 | 2, each returning `owns(*r)` | **no answer in 180 s** |
| one call removed | 2 | 1 with output | verified, 131 s |
| the structure removed | 1 | 2 with output | verified, 33 s |
| the pointer local removed | 1 | 2 with output | 55 s (block not yet written: an error) |
| one of each | 1 | 1 with output | verified, 8 s |
| two `fire()` without outputs | 2 | 2 without output | verified, 173 s |
| **base binary `frozen/base`, the same by hand**: two `owning` file-scope variables, `owns(a) && owns(b)` and `a == old(a) && b == old(b)` on the callees, outputs | 2 | 2 with output | **no answer in 180 s** |
| base binary, by hand, without outputs | 2 | 2 without output | verified, 50 s |

- **It is the shape itself**: two owned blocks over two calls of declared-only functions that return an owned object is
  already past 180 s on the base with hand-written contracts. [R]
- **It is also a user's problem of Part X**: the atoms are now implicit, so a function with two `static` locals that own
  heap memory meets it without writing anything about them. Without outputs the implicit form took 3.5 times as long as the
  hand-written one (173 against 50 s, one run each). [I] The cause: the implicit clauses carry no `a == old(a)` (0076 item 8), so each
  call gives a new unknown block address for each local.
- **For the notes / the docs**: a limit to state, with the way out (fewer owning `static` locals in one function; file
  scope helps only the no-output case). Whether 300 s (the driver's default) suffices for the first row is not measured.
- **The narrower pins** (same rule, the type test): `static_local_ext_owning_other_type.c` (one `static` structure, one
  `get()` of another structure; 20 s) and the new `static_local_ext_owning_other_pointer.c` (one `int*`, one
  `long**` output; 13 to 18 s), each with a `_dropped` twin (`leak`; 14 to 16 s).
  `reject_owning_cover_pointer.c`'s twin is now the pointer one.
- No other file of mine was seen near 120 s, but I did not time the files edg-backend-c ran.

## 4. Shape (B), a local that brings no block
`negative/static_local_ext_reject_hidden_block.c`: `static int* last` under `get()` with `owns(*r) && (*r == NULL ||
owns_block(*r))`: `rejected unsupported_declaration`, as expected. Twins: `static_local_ext_hidden_block_other_type.c`
(`static long*`, verified) with `_leak`.
- **My first form was wrong and verified** [R]: `static int* last` beside a structure output with an owning `int*`
  member. A pointer local cannot be a whole structure output, so nothing is covered and nothing hidden. It is now the
  boundary pin `static_local_ext_hidden_block_struct_output.c` with `_leak` (the member's block is still handed over:
  not freed, it is reported).
- **Record 0076 item 8 (B)** says "(`owns(*r) && owns_block(*r)`, or an owning field of `*r`)". For a local that brings
  no block only the first can occur: an owning field needs a structure output, which only a local of that structure can
  be, and it brings the block. The sentence covers both kinds of local, so it is not wrong; it is worth knowing when
  the pages are written.

## Moving in (unchanged from report 1)
Copy `part-x-tests/tests/**` over the tree (one overwrite, `owning_field_cover_fresh_leak.c`), `git rm` the five
flipped pins in `tests/memory/negative/`. Do not re-run `gen.py` after that.
