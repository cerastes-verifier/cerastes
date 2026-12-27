# il-analyst-v-b, report 1: Part G2 in `check.cpp`

**Outcome: done, in the shared tree `g2-wt` (`src/vir/check.cpp`, comment of `Global::read_only` in `src/vir/vir.h`; `vir.cpp` unchanged). Not committed. `$W/src` not touched.** No counsel call. No decision needed.

## What check_program accepts now (positive identification) [R: `git -C g2-wt diff -- src/vir`]
- **K1** (`ro_k1_struct`, `ro_array_member_problem`): a structure of the program; `init_kind` Value, `value` "0", `init`/`target` null, `elems` empty, `rest` Zero, no marker; exactly one `GlobalLeaf` per `struct_object_leaves` leaf and at least one; no `owning`/`ref_to_uninit` member; no `Unknown`, no `rest = Unknown`, no nested `leaves`. Leaf: bool/integer/enum/function pointer = `Value`, valid for its type (a function pointer not range-checked, as G1); data pointer = `Null` without target or `Addr` with one, `init` null; array = one dimension of integer or character type, listed prefix `Value` in range. Refused, each with its own text: matrix/rows, array of structures, of `bool`, of enumerations, of pointers, of function pointers. A target that is a read-only block is K12 (unchanged).
- **K2** (`M(S)` = one or more `MemberAddr` over `GlobalAddr(S)`, only `ReportAt` between): `Deref(M(S))` of a bool/integer/pointer member; `ElemAddr(M(S) of an array member, e)`, `Subscript`/`Add`, under a `Deref` or as argument/pointer local; bare `S` or `M(S)` as call argument or value of a non-cell non-ghost pointer local; `==`/`!=` Null on `S`/`M(S)` in code; `M(S)` of an array member as `ArrayCopy`'s source (new `RoAllow::CopySrc`). `Deref(S)`, `Deref` of a struct/array member, `ElemAddr` over `S` or a scalar member, `Sub` form: refused, with a new text for structure blocks. Contract restrictions unchanged (`old`, quantifier, `pure` argument, `decreases`, bodiless, `main`, `pure`/predicate/lemma). String root: arrays only.
- Arrays' and scalars' conditions and texts: unchanged [R: every older rejection case passes].
- `M(S)` of an array member as a *value* is accepted by K2 but the older expression rule allows a pointer to an array only as a row parameter's [R self-test diagnostic], so in practice `g.a` reaches a call as `ElemAddr(M(S), 0)`.

## K5
`AtomKind` that hands out `write`: `Owns`, `OwnsRange` (`cerastes_owns_string` is this with `string_atom`), `OwnsBlock`; all three are matched, the subject read through `MemberAddr`/`ElemAddr` to the formal (G1's peel; stops at a load, which is another object). `Reads`, `ReadsRange`, `Live` hand out no `write`. A predicate instance's contents are not looked into [I: the lowering's permission row fails at the call; fail closed].

## A pointer member's value
A holder knows the leaf's value (`== loc(GB_h(), 0)` or null) from the group's value row, holds the leaf cell at `write / 2`, and knows nothing of `h`'s permission. `ro_root` stops at a `Deref`, so `*S.p` is an ordinary place: it needs `h`'s own permission. [R] `rosg2_pointee` (with `owns(h)`) verified, 6.1 s; `rosg2_pointee_wrong` (without) 1 error at the store's row (`il-analyst-v-b/sil-rosg2_pointee*.log`).

## Checks
- [R] `g2-wt` build of `cerastes` and `cerastes-vir-selftest`: rc 0 (one earlier attempt failed in `lower.cpp` mid-edit). Its self-test, with il-analyst-l-b's integration of my cases (their `rosg2` text is identical to mine) and lowering: 5561 lowering cases written, 1792 rejection cases checked, 0 problems.
- [R] Silicon: the two files above only, one at a time through `memrun`. **The other 25 `rosg2_*` files: not run by me.** `run_tests.py`, lint, `const_stat_*`: not run.
- Both my files are clang-format clean [R].

## For others
- il-analyst-L: cases in `il-analyst-v-b/selftest-g2.md` (already in `g2-wt`'s `selftest_cases106.inc`).
- edg-backend: K1 would report an internal error for a structure with no leaf (C++ `struct E {}`), so the encoder must refuse or never make such a block [I: not probed].
- Escape rule (record 0041 item 5) for a read-only structure that another unit can name: already handled in `g2-wt`'s `encode.cpp` (`exposed_read_only_`, `spread_unknown_globals`) [R]; Audit G should have a test of `static int h; extern const struct T g = {&h};` (C++): `h` unknown in `main`.

## Left on disk
`il-analyst-v-b/`: `selftest-g2.md`, `rosg2.inc`, `g2.py`, `g2.patch` (stale, superseded by the tree), build scripts, logs, `probe/` (the base's escape behaviour: `esc.cpp`, its Viper has no `== 3` for `h`). Scratch objects and the 5561 case files removed. No process of mine is running.
