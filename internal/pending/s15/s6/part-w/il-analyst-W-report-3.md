# il-analyst-W, report 3 (S15 session 6): the root word of a loop's written atom

Outcome: done. The lowering writes the root word on the method head; the patched lint is clean over every program
named in the briefing (74 files). Two new probe forms outside that set are refused by the patched lint (fail
closed, open item 1). No Silicon run; no wrong program seen; no counsel call.

## Changes
- `S/w-wt/src/vir/lower.cpp`: `aw_note_leaf_root` (strips `MemberAddr`/`ElemAddr` from the atom's pointer, then
  `fq_note_leaf_root`'s test; suffix from the local's declared pointee), called where an `owns` entry is `is_const`
  and where an array part is; `const_leaf_words` appends `<local>:<suffix>` after the type words and puts the
  local's type word on that head. Example: `// cerastes:const-leaves struct_0_item=0:int v_c__1:struct_0_item`.
- `S/w-wt` also now holds W's current `check.cpp`, `encode.cpp`, `lower.cpp`, self-test files (it was older), so
  `S/part-w.diff` is against W's working tree: `lower.cpp`, `selftest.cpp`, `selftest_cases118.inc`; `git apply --check` passes.
- `S/lint-w.diff` rebuilt (git format, against W's scripts, applies): only the five `cm_aw_*` fixtures changed, now
  the tool's self-test output. Three were already byte-identical; `param` and `reads` differ in the order of the
  two head words only.

## Run
- Build of the three binaries in `w-wt` (exit 0); `format.sh --check`: 190 files conform.
- Self-test: 6228 lowering cases, 2012 rejections, 0 problems. Against `S/frozen/base`'s output (6201 cases):
  no file differs and none is missing; the only new files are Part E's and `const_mem_written_*`.
- Item-8 `.vpr` regenerated (5 of 5) against `S/base/vpr`: block 8 lines new / 6 old, no head change (`p` is a
  parameter's copy); `..owns_param` (2 modes) 8/6, the same; `..owns_local` (2 modes) 9/7: the head now carries
  `v_c__2:struct_0_item`. **T-W item 8's "6 replaced, 2 added" is 7 and 2 for the two `owns_local` files.**
- Lint (patched copy `S/il-analyst-W/r3/lc`): 74 files clean (14 `const_mem_written_*`, 5 item-8, 55 of the 56
  probes of `hand-w`, `n2`, `n3`, `p1`-`p7`; `hand-w/w9_walk_block.c` does not compile and left no `.vpr`).
  With the root word deleted from the `owns_local` c23 file the lint refuses it (7 problems).
- `ConstWrittenAtomTests` 6, `CmAwClassTests`, `CmClassTests`, `CmCarrClassTests`: green.
- Extra probes in `S/il-analyst-W/r3/x`: `owns(c->in)` (word `v_c__1:struct_2_out`, the outer type), two locals
  at once, `const struct item *c`, a `malloc` block: word present, lint clean. `owns(c->a)` of a `const` member
  array: no word and no amount (a whole-object atom of a `const` object asks `write`), lint clean.

## Open
1. **The patched lint refuses two right forms** (lint only; the verifier is not concerned, and no test of the tree
   has them): `owns(*s->p)` (`x/loaded.c`) and `owns(*c)` with `c` address-taken (`x/addr.c`, `x/addr2.c`), "a leaf
   that no `cerastes:const-leaves` word names" (`r3/lintx.log`). The pointer is loaded, and its `Ref` in the Viper
   is a chain `(g ? X.v_ptr_struct_0_item : .. : null)`; `CONST_PTR_ROOT_RE` (`lint_viper.py:12391`) types only a
   text that ends in `.v_ptr_<S>`. So the record's "its cell's suffix types it" is true of the Viper and not yet of
   the lint. Proposed: `const_root_types.type_of` types such a chain where every value arm is `.v_ptr_<S>` of one
   `S` or `null`, with one fixture from `x/loaded.c`. I did not change a lint rule (not asked). For `addr` the
   lowering writes a word (the test is `Local`), naming the cell of `c`; the lint does not use it.
2. **`owns(c[i])` cannot be written in a loop clause**: the checker rejects it ("`cerastes_owns` of a place other
   than `*P` of a pointer variable ..", `x/idx.c` for a local, `x/pidx.c` for a parameter). The record's
   "`owns(c->inner)` and `owns(c[i])` are covered" holds for the first; for the second there is no such atom today.
3. Not run: Silicon; a whole-tree regeneration (a word is added only where an `is_const` flag is set, so only in
   methods Part W already changes); the full lint suites; `lint_mutate` over the new probes; `run_selftests.py`;
   `check.sh`.
