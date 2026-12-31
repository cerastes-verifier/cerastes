# Audit W (S15 session 7, Part W, snapshot w4 = 835b5e0e7f): verdict PASS, with should-fix
A = S/audit-w. Judged: `git diff e02a6c4aa1 refs/tmp/s15-s7-w4 -- src`; W's src equals w4 now. Binaries S/frozen/{w4,base,old} (w4 matches its SHA256SUMS). No repository file edited.

## Blocking: none
**No wrong program verified** in 197 runs on w4 (46 verified, 148 refused, 3 exit 3), 35 on base, 4 on old. I read the intent of every verified program; each is right.
(23 of the 197 are the set `s`, repeated as `s2`: see "Limits".) No `inhale`/`assume` is added by the diff; none without a tag stands in any saved `.vpr`.

## Should fix
1. **Two checks of the new positive test prove nothing.** W/tests/memory/const_mem_loop_owns_array_only.c:32-33 (`CERASTES_CHECK(a.tag[1] == 2)`, `(b.tag[1] == 4)`) stand behind `return c->tag[0];` (line 31).
   Shown: with `a.tag[1] == 99` and `0 == 1` in their place the file is still verified (d1/dead_as_is_wrong.c). Moved above the `return` they hold (d1/dead_moved_up.c) and a wrong value is
   `check` (d1/dead_moved_up_wrong.c). Repair: move them up. The file came after w4 and is untracked.
2. **No must-fail test aims at the new liveness rule** (`written_array_roots`, lower.cpp 34506; invariant 2). The negative twin and the self-test's `bare_store` only store into a `const` element, which
   the value rows refuse. Ready: q/q14_plain_bodylocal_inner.c and q/q16_plain_guard_null_then_dead.c (c ends on a body local: `permission` at the back edge, "without `c` pointing to a live object"),
   right twins q15, q17. On base: q14, q15, q17 exit 3, q16 `permission`.
3. **internal/encoding.md does not state that rule** (no match for `written_array_roots`, "array members only", "carries the liveness"); record 0078 line 154 does.

## Notes (all fail closed)
4. `cerastes_live(c)` over an array-only local is still exit 3 on a right program (v/v08; wrong twin v07 too): base the same, no `const` needed, so older. `written_array_roots` leaves it out (`atom != Owns`).
   Not in m8.md's tail that I read; the record's sentence speaks of `owns` only.
5. n/z22_step_ok.c: a `const` array element is forgotten over a loop whose call **restates** it. The same without the clause on base and w4 (z22_noclause), so older; with the value in the invariant it
   verifies (d1/z22_inv). Record line 154 says "kept .. unless a call .. did not restate it": true of cells (s14), not here.
6. An invariant that reads `p->tag[0]` beside `owns(*p)` of a parameter's `owns_block(p)` is `permission` on right programs (u1, u2): the same on base, without `const` too.
7. `owns(*c) && owns(*d)` with two function results swapped in the body is `permission` (s09): the same on base without `const` for an array-only structure (q03); nc_s09 on old too.
8. w823 takes 187 s, its twin without `const` 194 s on w4 and 215 s on base: older.
9. The text `*&c->id` in a row (s22, s03) and `&c->k->x` (n3) is not C++ that the user wrote. Not compared with base.

## The liveness change (`holds_struct`, `written_array_roots`), read and run
- **Dropped liveness is always held elsewhere.** The guard is false only where the atom's liveness cell equals that of an `ArrayPlace` with `live`, and for each of those the loop states
  `acc(lv, kl)` without a guard, asks it at the back edge, and takes the whole amount at the entry. Static and global roots and arrays of structures are excluded.
- **No check is lost on a dead object.** The rows `live_perm >= al` stand without the new guard; only `al > none` is under it, and it stands again as soon as c names anything but such a local.
  Runs: q04 (used after its scope), q05 (returned), q14, q16, v05, v06 (freed in the body), v03 (`free` of the local): each refused.
- **Plain form against base** (q, v: 29 programs on both): 18 were exit 3 on base; on w4 the right ones verify, the wrong ones are refused by a user row, and v07, v08 stay. The 4 that base verifies (q01, v01,
  v02, v09) verify on w4: no regression found, also with c != local known only before the loop (q01, v01).
- An array of array-only structures inside a local (q09 right, q10 store) works too.

## The seven points of the brief
1. **Atom's own rows.** All 44 of p7b and 23 of the 45 of T/m ran. Every outcome is the table's row and C line except: g803 (exit 3), g813 and g818_h (`permission` on right programs, point 6), g817 (table: unclear; `permission` at the back edge, right: the
   guard is false at the entry, so the loop never took the object), w807 (`leak` first, then the expected row), w824 (note 6's row in place of the invariant's).
2. **More held than taken.** s01, s02, s04 (`break`), s05 (`return`), s06, s07 (nested), s10, s30 (`do`), s32 and w819 (guard false, null): refused. By reading: the invariant takes `perm(..)` as measured and the ghosts
   are never assigned in the loop, so more cannot come back.
3. **Values.** Cells, own rows: condition s13, step s16, inner loop s15, forgotten; restated s14 and by a pointer s24 kept, wrong value s24w refused. Array: z08, z10, z20, z21 forgotten; written by a callee z13,
   by a pointer z14, refused. A function type whose contract does not restate is refused by the front end, so "forgets by a pointer" cannot be written.
4. **Uneven slots.** z04, z18 (slot 1 less): `permission` at the entry. z05 (slot 0 less): the loop is entered, `free` behind it refused. z06, z17 (lost in the body): refused.
5. **Claimed twice.** s11 (every leaf `const`), s03 (`reads`), n3 (whole and member), q12, q13, w804, w814: the pair row. s12 (parameter's half and the atom): store refused. "Why no half plus half" holds: the
   invariant exhales the places' amounts and then the atom's whole amount, so a doubled cell cannot be entered. It fails as exit 3 where no row speaks first.
6. **Open points.** g321 verified and w321 `permission` at the store, C and C++; w321b, w321d refused. g803: nc_g803 is exit 3 on old, so older; g813 and g818_h: the same `permission` on old without `const`, older too.
   `loop_cell_rows`'s early return: not reachable, by reading only: encode.cpp 54376, check.cpp 16788-16827 and the carrier test at lower.cpp 35546 each shut it, and an atom in `by_ref` implies a cell.
7. **Loop forms.** `do` s17, s18, s30, k3.cpp; `for` with `continue` s16, k2.cpp; never entered s19, k4.cpp; measure s20, s21: right ones verify, wrong ones refused.

## Limits of this evidence
- My set `s` was at first void: an unused declaration of an allocator gave `c` a heap place. I stripped it and ran `s2`; in 22 of its 30 files the atom's `acc` stands with no guard. Rely on s2, not on s
  (s01, s02, s04 need the allocator and ran only in `s`: there the heap place's rows may decide).
- **The array part's own `acc` rows were never tried on a held object.** In every array program I built a place names the object (z: the heap place), as test-mutator found. I know of no program that reaches them.
- C++ has 6 programs of mine. No wrong program was compiled with gcc: none verified.

## Not run
The rest of T/m (22), the repository's tests, self-test, lint and mutants, the documentation build, `run_contracts.py`. The page and encoding text were read in the diff, not audited.
Commands: `A/run.sh <w4|base|old> <dir> <files>`, `A/sum.sh <dir>`. Programs A/{q,s,s2,z,x,v,u,n,d1,d2,m}; outputs and `.vpr` in A/<set>-<binary>, r1 to r4 for p7b and T/m.
