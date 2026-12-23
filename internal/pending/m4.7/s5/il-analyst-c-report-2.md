# il-analyst-c report 2 (M4.7 s5): Part N1's interface notes

**Outcome.** Written: `build/m4.7/s5/interface-notes-n.md` (IL shapes, VIR forms, encoder, `check.cpp` and `lower.cpp`
sites by function on `n1-wt` at `3e427fa6`, who answers each N6 refusal, self-test cases, what the lint needs). Nothing
was built or edited in `n1-wt` or `$W`. [R]

Three things to carry into the build:
1. **The place is identified on the IL**: `eok_indirect` over `enk_param_ref`. `nodes(n[0])` is `eok_subscript`,
   `*(n+0)` is `eok_indirect(eok_padd(..))`, `*&*n` is folded to `*n`, a `node *&` is `eok_ref_indirect` (and refused
   today as a type). [R] (`il-analyst-c/probe/`)
2. **`contract_instances_of` (encoder) skips any argument that is not a bare parameter**, so a place instance would be
   invisible to it; its callers must split by a `place` flag (notes section 3). [R]
3. **Open decision** (report 1): two instances in one contract: open with counted rows, or refuse. Notes section 6 has
   both branches; the rest of the build does not wait on it.

Self-test file: `selftest_cases85.inc` (84 is Part R's question 749).
