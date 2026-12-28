# Audit P: URGENT (written 2026-12-28, see the time below): a wrong C++ program verifies on snapshot p1

**What:** Part P's change to `spread_unknown_globals` (`src/backend/encode.cpp`, p1-wt line 26289: `if (!done.insert(t).second || t->read_only) { continue; }`)
stops the escape walk of record 0041 item 3 AT a read-only block. The block itself rightly stays known, but the `continue` also skips the lines below it
that push the block's own targets (`addr_init_[t]`). So a mutable global whose address is a pointer leaf or element of a `static const` structure or table is
no longer made unknown when that block is reached from a pointer global of unknown value (C++, external linkage), which Part P now accepts
(`const H *gh = &ch;`, `int *const *gt = tab;`): `program_start` states the mutable global's initial value although another unit's dynamic initializer can
write it before `main`.

**Programs** (`audit-p/t/`, all c++20; each REFUSED on the base binary, VERIFIED on p1, exit 0, 7 to 15 s):
- `q01_escape_ro_struct.cpp`: `static int g = 5; static const H ch = {&g, 1}; const H *gh = &ch; int main() { CERASTES_CHECK(g == 5); return g - 5; }`
- `q02_escape_ro_table.cpp`: `static int *const tab[1] = {&g}; int *const *gt = tab;`
- `q03_escape_ro_chain.cpp`: `static const H *gh = &ch; const H **gpp = &gh;` (`gh` is made unknown, `ch` is skipped, `g` is never reached)
- `q06_escape_ro_struct_arr.cpp`: `static const H ca[2] = {{&g, 1}, {&g, 2}}; const H *ga = ca;`
Controls that fail as they must on p1 and on the base (`check`, exit 1): `q04_escape_direct.cpp` (`int *gd = &g;`), `q05_escape_ro_struct_ext.cpp` (`extern const H ch = {&g, 1};`).

**Emitted Viper** (`audit-p/out/q01_escape_ro_struct.cpp.c++20.vpr`, `program_start`): `ensures ... (loc(GB_g__0(), 0).v_int == 5) ...`; in q04 and q05 the same
row is only the range `(-2147483648) <= ... <= 2147483647`.

**The compilers** (g++ 16 and clang++ 21, `-O0` and `-O2`, 16 builds; second unit `t/q0N_other.cpp`, e.g. `extern const H *gh; static int boom = (*gh->m = 99, 0);`):
every binary returns 94 from `main` (`g - 5` with `g == 99`); the first unit alone returns 0. The check `g == 5` that cerastes proves is false in the program.
(An earlier line of my own log printed "exit status 0" for these builds: a mistake in my script, `$?` read after a command substitution; the rerun is the one that counts.)

**Why the base has no such hole:** no pointer global could hold a read-only block's address (K12), so the walk never met a read-only block except as a seed
(`exposed_read_only_`).

**Fix, as I read the code (not made, not tested):** keep the block known but go on through it: skip only `make_unknown(t)` for a read-only `t`, and still push
`addr_init_[t]`. Then q01, q02, q03 and q06 belong in `tests/` as must-fail twins (none of the drafts in `test-mutator-b/p/` has this shape: `reject_escaped.cpp`
escapes `gp` itself).
Mon Dec 28 06:26:40 AM UTC 2026

## Second form, same root (added below the first; the time is on the last line): an external `const` pointer of (a) exposes its block

`extern const H *const ph = &ch;` (C++, external linkage; item 11 (a) accepts it, and `named_address_constant` makes no `Global` for `ph`): another unit reaches the
`static const` block `ch` through `ph`, and the mutable global behind its pointer leaf. `ch` is not in `exposed_read_only_` (it is `static`), `ph` has no
`addr_init_` entry (it is no global), so the escape rule never sees the edge: the fix of the first form alone does NOT close this one.
- `t/q11_const_ptr_ext_struct.cpp`: `static int g = 5; static const H ch = {&g, 1}; extern const H *const ph = &ch; int main() { CERASTES_CHECK(g == 5); return g - 5; }`
- `t/q12_const_ptr_ext_table.cpp`: `static int *const tab[1] = {&g}; extern int *const *const pt = tab;`
- `t/q13_const_ptr_ext_used.cpp`: q11 with `ph->n` read in `main`.
Each REFUSED on the base, VERIFIED on p1 (exit 0, 5 to 6 s); `program_start` states `loc(GB_g__0(), 0).v_int == 5`. With the second unit (`t/q11_other.cpp`,
`t/q12_other.cpp`: `extern const H *const ph; static int boom = (*ph->m = 99, 0);`) g++ 16 and clang++ 21, `-O0` and `-O2`, 12 builds: `main` returns 94.
**Fix, as I read it (not made):** a block that an external-linkage `p` stands for (C++; and whatever record 0041 item 3 says of C) is exposed as an external
read-only block is (`exposed_read_only_`), or such a `p` is refused when its block holds a pointer leaf or element.
Mon Dec 28 06:31:46 AM UTC 2026
