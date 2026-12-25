# Table T-A's evidence (session 2; il-analyst-i, from S15 session 1, at `cac04e8c37`)

Method as in `table-t-i.md`. Probes `il-analyst-i/probes/ta.c`, `ta.cpp`, `ta2.c`, `ta2.cpp`; dumps in `il-analyst-i/out/`.

## Answers

1. **`address_taken` is set by code and by initializers, not by contracts.** [R]
   - code `use(&K)` (C, C++), `use(&sk2)` (`static const` local), a local initializer `lp = &g.x` (marks `g`): TRUE;
   - a static-storage initializer `gp = &M`, `static const int *gq = &N`, `gr[1] = {&O}` (C): TRUE;
   - **`requires(p == &A)`, `ensures(r == &B)`, `CERASTES_CHECK(p != &C)`, `ensures(r == &e.y)`: the variable's `address_taken`
     stays unset** (`ta2.c.il`: A, B, C, `e` unset, only `D` of `return &D;` set; C++ `ta2.cpp.il`: A, B unset).
   - The expressions are in the IL all the same: an `attribute-arg` of kind `expression` whose `expr` holds the
     `eok_address_of` (5 such nodes in `ta2.c.il`), so a scan of our own could see them. By the plan's rule ("a site that
     does not set it stays refused") an address taken only in a contract stays refused, or the reader marks it itself.
2. **Scalar named constants are folded everywhere** (C and C++): `const[int 3 {expr=K}]`, a `static const` local too;
   `&K` in code is `const[addr abk_variable {expr=eok_address_of(K)}]`.
3. **A member of a `const` structure global is folded only in C++ `constexpr`.** C: `g.x`, `g.y` stay `eok_dot_field(g, x)`
   in code, in an initializer and in `ensures(r == g.x)`. C++: `const S g` `g.x` stays `eok_dot_field`; `constexpr S h` `h.y`
   is `const[int 4 {expr=eok_dot_field(h, y)}]` (`ta.cpp.il`, the `return` of `code`).

## Today (no Silicon; `cerastes verify` through the regeneration hook)

`&A` in `requires`, `&B` in `ensures`, `&D` in code, `&C` in `check`: "the address of a `const` object (const objects as
cells: S15, decision 0041 item 2)"; `&e.y` in `ensures`: "taking an address in a contract ..."; a `const` structure global:
"(a `const` struct global: const objects: S15, decision 0044 item 8)"; a `static const` scalar local: its 0041 item 2
refusal; `const int *const gr[1] = {&O};`: "a `const` array of pointers".

| Site | C | C++ | Sets `address_taken` |
|---|---|---|---|
| function body | probed | probed | yes |
| static-storage initializer | probed | `gp = &M` probed | yes |
| local initializer | probed | not probed | yes |
| `requires` / `ensures` / `check` attribute | probed | `requires`, `check` probed | **no** |
| loop invariant, reference binding, `extern const`, a header's `static const` | not probed | not probed | ? |
