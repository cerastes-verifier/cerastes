# il-analyst-R1: a written atom's own reads (record 0087, new item 6)

**Built; freeze `r2` (36363c7bf7) is what to audit.** The dropped-atom hole is closed: all 13 programs of audit B1 are now `permission` errors (exit 1) at the clause's line. The STOP-class cases through an owner's own site verify again. Two right programs the base verifies are still refused (below): for you to decide.

## Rule, as the code has it
1. A user's `owns`/`reads`/`owns_block` atom lowers its pointer and guards over the places before it, which now include the loop's arrays, ranges and heap arrays. Encoder-made sites are unchanged.
2. **An existing loop gets a row more exactly when** a user atom's own read has a framing term over those places (`inv_framing_any`) that is not the same term (`same_expr`) as over all the loop's places. The row is `prior && earlier guards of the atom ==> that earlier term`, category `permission`, at entry and end of iteration: "this loop invariant reads `X` for `ATOM`, which the loop does not hold before that atom". It speaks of the read only, never the atom's kind or amount (safe for S15's `av`/`ad`). The earlier term is the right one: the site's value is built from it.
3. An owner's own encoder-made site (address-taken local, global, owning leaf) is moved before the first user atom that reads through the owner, only when a trial resolution shows that atom would get a row (`order_read_through_sites`). The moved-before atom's ghosts and splits then stand after the entry rows (`wblock_dependent`).
4. Not ordered, stays `permission`: an `owns`/`reads` atom (resolved before all block sites); user-written sites in the wrong order or in a cycle.

Synthetic sites can read the default too (`long/.../chain_cell_write_false_alarm`, `a.b->x`): the site is off and carries nothing; it claims nothing of the user's (fail closed).

## Lost (base verifies, r2 refuses). Fails closed.
| program (S/il-analyst-R1/m) | base | r2 | the user's way out |
|---|---|---|---|
| order.c: `(w->n == 0 \|\| ..owns_block(q)) && owns_block(w)` | verified | permission :17 | write `owns_block(w)` first |
| written_owns.c: `w->n == 0 \|\| .. owns(*q)`, `w` address-taken owner | verified | permission :18 | `owns_block(q)`, or write `owns_block(w)` first (by reading; not run) |
**Recommend: accept.** The base verified them only by dropping the atom; a further mechanism would reorder `resolve_written`.

## Programs
| set | base | r2 |
|---|---|---|
| 7 base twins (g9, g8 plain v, g5 base, g6 plain, k8b, k8d, k8e) | verified | exit 1 (r1; g5, g6 also on r2) |
| k3r, k3m, k5, k7, g8 freed, g6 guard freed (+g4 false, g10, g7) | exit 2 | exit 1 |
| g4_true, h1, k1, k3_block_pvdata | exit 2 | verified |
| adr_w_true, glob, leaf (true claim, later owner) | verified | verified (r1 refused) |
| ptr_ok (pointer read through global owner) | verified | verified |
| claim_false twins (adr, glob, leaf, ptr) | exit 1 only at a later double free: the false claim passes | permission at the invariant |
| dangling twins (same four) | exit 1 | exit 1, no exit 3 |
| cycle (two global owners) | exit 1 | exit 1 |
| adr_field, adr_w_true_use | exit 1 | exit 1 |
| x/: g9 right, claim used after loop, global-leaf guard, guard behind guard, earlier atom's block, nested, `do`, `owns` half (right + false each) | several false ones verified, several right ones refused | all right ones verified, all false exit 1 (r1; Viper same on r2), C23+C++20 |
Not expressible (refused before lowering, exit 2): a call in a guard (`pure`), `owns_block` of a range element's member or slot.
P5's programs on r1: 82 of 83 the same outcome and errors; second2_leak not measured (900 s limit, as on P5's lane run). r2 emits byte-identical Viper to r1 for all 71 sources.
The 48 files of test-mutator-T5's list: Viper, map and exit byte-identical f5a vs r2.

## Proof
- Regeneration, r1 and r2 each vs b1/vpr: 12 of 39930 differ (+160 new files): `written_atom_member{,_entry,_gives_away}.c`, one assert at entry and back edge each (a later atom holds `p->q` too). On the lane (r1): same outcomes and lines. r2 vs r1 differs only in 3 tests T5 edited between the snapshots.
- Refusals base vs r1: changed 0, only-r1 18 (new tests), mismatches with headers 0; raw texts differ only in worktree paths. Not rerun on r2 (only message texts in check.cpp differ).
- Self-test (tree): 6252 lowering, 2021 rejection, 0 problems. Silicon: 10 lown_taken_ + ownsite_beside as expected (r1; files identical after the reorder); 6 siteread_* as expected.
- format --check clean.

## Changed
- lower.cpp: SiteRead, SiteScope, site_read_framings, order_read_through_sites, framing_condition with a given term.
- check.cpp: S2 refusal now at the other atom ("no other permission through `v` may stand beside the `owns_block` .."); `v->data->x` text says "cerastes also adds".
- selftest_cases125.inc (new, add -N): siteread_{range,order,owner} pairs; selftest.cpp; cases124 (two expected texts).
- After the r2 freeze only the `siteread_owner` pair was added: ref refs/tmp/s21-s2-r3 (not frozen).

## Not run
check.sh, run_tests.py (so no native runs), mutants, lint of the new rows and of the moved-site shape, rejections on r2, T5's tests on Silicon.

No counsel call. One `cd /` of mine before a lane call, against the rule, no effect.
