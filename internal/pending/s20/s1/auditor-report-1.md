# Audit of Part 1 (record 0085 item 1): refs/tmp/s20-s1-p1 against 1a51161637, src/vir/lower.cpp only

**Verdict: PASS, no blocking item.** 61 probes on frozen/p1 (one at a time, through memrun; none killed, none exit 3): 28 wrong programs reached Silicon and all 28 fail, on the category and line expected; 23 right programs verify; 3 wrong ones are refused by the checker; 7 others do not verify for reasons that are not the diff's (N3).

## Questions
1. Verdict changes: none found. [R] A framing loop took `use_cell_type(struct)` and then `*t.int_type` of a structure (`cell_range_inv`, lower-p1.cpp:39913) for every value place, with no path around it, so the base ends in exit 3. **The claim "every program the condition reaches crashed before" is not exact:** a loop that touches no memory and has no exit reaches the condition too, and has a verdict on the base; `places.clear()` (`!frame`) drops the place. [R] 8 such probes (r01 r05 r08 r14 w10 w13 a2 a3): emitted Viper byte-identical on base and p1.
2. Wrong programs: none verifies. [R] Store by name, through `&gs.a[0]`, through a reassigned `struct s *`, through a parameter equal to the global, by a callee, by a nested loop, by a whole-structure store; write under `reads`; a callee that keeps the part (`permission` at the loop); `free(&gs)`; out of bounds; an unheld member; a false `check` after the loop; a measure that does not decrease. `owns(gs.a) && owns(gs.b)`, two globals, `live(p)` or `reads(p->a)` beside the part: right twins verify, `p != &gs` is not provable. One `kl_` row per global (a7).
   All of these crash on the base (exit 3) except w10, w13 and a3, which fail there the same way. No wrong program verifies on either build.
3. The liveness-only place read as a value: no. [R] Every reader of `pl.type`/`pl.suffix` tests `pl.value` first (8136, 8268, 8387, 33748, 34563, 35282, 36004, 36062, 36970), except the split at 36743, which compares a scalar suffix with `struct_<n>_..` and cannot match. `first_of_key` is always filled by the liveness branch; `token_site` is null for a global. `elem_st` is set on the place, its one reader (8268) tests `value`. Same shape as `live(p)` of a structure parameter.
4. Forms: `static` local structure (C and C++), structure in a structure, array of structures as a member, matrix member, `const` array member, `const` leaf of elements, conditional atom: right ones verify, wrong ones fail.

No inhale, assume or axiom in the diff; no untagged one in the emitted texts of p1 that I kept (grep).

## Should fix
- S1. The diff has no test (src only); invariant 2 wants a must-verify and a must-fail test in the same commit. Untracked ones are in the tree now (loop_global_array_part*.c, loop_static_struct_array*.c, five of them in negative/); I read only their `expect:` lines and ran none. None of them has a callee that keeps the part inside the loop (the liveness and permission row at the back edge): audit-p1/p/w05_call_keeps.c is that form (`permission`, line 16).

## Notes
- N1. Record 0085 item 1 says "Before, the loop gave the key one value cell .. and the tool crashed": true for a loop that touches memory or has an exit; add that condition.
- N2. lower.cpp, `if (vcells.empty()) { // only a `live` atom`: no longer the only case; the comment is stale.
- N3. Not verifying, not the diff: r01, r14 (overflow in my probe, same on base), r09 (pointer reassigned in the loop, no invariant on it; a4, the same with an `int` member, gives the same errors and the same text on both builds), b3 (needs an invariant), r17, c1 (refused forms).

## Not run / only read
Not run: predicate loops, a vlibc heap program, the corpus regeneration, tests. Only read: the claim that no path avoids the crash in a framing loop. Counsel calls: none. Files: build/s20/s1/audit-p1/{p,x,y,txt}.
