# edg-backend report 0 (M4.7 s4): the plan for Part C's reader stands

Nothing under `src/` edited. The full plan (tables of positions and compare sites with file:line in this tree) is in
`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/edg-backend-state.md`. Probes: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/edg-backend/p/`. Two asks for the il-analyst are in `interface-notes.md`.

Design in two lines: `vtype` is not taught function types; each position opens a cell through `fn_type_of` (extended to any pointer depth), so
everything not named stays refused. K comes from declarations and VIR values; the IL expression type is checked for depth only.

## Probes [R]
- Static initializers (C23, `--il_display`, `init.c.il`): `initk_static`; scalar, member, designated member, `&inc`, `&g` are `ck_address`
  `abk_routine` constants of the destination's type with a source tree (`expr`); null is `ck_integer` 0 of pointer type. C++ (`init.cpp.il`) has the
  same `init_kind`s; its constants were not read node by node.
- Every secondary declaration of a variable carries `declared_type`, block-scope `extern` included (`redecl.c.il`); `il_query.cpp:247` drops it.
- No node at all for `int (**pp)(int) = &p;` with `first_fn *p`, nor for `pp == qq` of two `K **` (`pp.c.il`): the encoder must compare.
- Today NOT compared in the encoder: a direct call's `K **` argument, `return`, the arms of a `K **` `?:`.
- C++ `auto` (`auto.cpp.il`): `declared_type` is the placeholder, `v->type` the deduced chain; `auto w = q;`, `auto v = p->cb;`, `q ? q : inc`
  keep `first_fn *`; `auto x = inc;` is plain. `a_variable::declared_with_auto_type_specifier` identifies it.
- C23 structure declared twice (`dup.c`, `dup2.c`): refused today at the second definition ("a second definition of the struct tag"), so no use sees two.
- `extern enum e g;` defined elsewhere: refused today (`ext.c`). `enum e *p = malloc(sizeof *p)` and `enum e **`: accepted (`eh.c`, no rejection).
- `typedef int (*FP)(int); typedef first_fn *FP;` (either order): accepted, the FIRST declaration's type is read (`tdr.vpr`, `tdr2.vpr`), C23.

## Points where C1 to C8 are unclear or cannot be built as written (what I would do)
1. C's list has "an `extern` one of another file". A global defined elsewhere is refused for every type (`make_global`, `encode.cpp` 16970), so the
   enum model does not reach it. **Keep refused** (fail closed); `extern` declarations of a global defined here are built.
2. A function returning `K **` (with a body or not): a data pointer, not Part R's "function-pointer result"; the `rule-c/` tests need it.
   **Accept**; a `K` result of a body stays Part R.
3. "An array anywhere on the way": **refuse** arrays of `K`, of `K **` (and deeper) and of structures that hold K by value; **accept** an array of
   pointers to such structures (no cell is in the array; matches check.cpp's by-value rule).
4. **Refuse** every subscript, arithmetic and range over `K **` or over a pointer to a structure holding K, `pp[0]` and `s[0].cb` included.
5. List and tree nodes (and `owning` payloads) with a K member or K payload: cerastes writes predicates over them, C6 says no K in a predicate,
   but an enum member is accepted in a node and a list of handlers is a natural program. **Refuse in this commit** (M8 or 722 (b)'s commit).
   **This one is the orchestrator's or the owner's.**
6. "markers, `owning` on one": read as on a K. `owning` / `ref_to_uninit` on a `K **` (pointer to a cell) follows the `enum e **` path. **Accept.**
7. `const`: refuse `K *const *`'s pointee and a `const` K local/parameter whose address is taken or a `const` global/static/member (C6).
   Reading `p->cb` through `const struct s *p` stays accepted; `K **const *` follows the object-pointer rule.
8. A single heap cell (`K *p = malloc(sizeof *p)` as `first_fn **`): **accept** (K from the cast's written type, then compared with the destination).
   A block-scope `(K){f}` compound literal stays refused.
9. A K signature that takes or returns by value the structure it is a member of would be read from a half-built structure: **refuse** (M8).
10. Record "Not built" names ghost code, part-c C6 does not: **refuse** a K value read in ghost statements and ghost initializers too (check.cpp does).
11. Older than this commit (Part B's positions too): a second `typedef first_fn *FP;` after `typedef int (*FP)(int);` vanishes without a word, so
    a written contract is dropped. Every use reads one type, so no proof in the unit is wrong, but the user's `requires` is not asked of anyone.
    The IL keeps no second typedef declaration, so I cannot refuse it from here. **Not fixed; yours to record or ask** (a fork diagnostic would do it).
