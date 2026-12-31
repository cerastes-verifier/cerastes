# il-analyst-P5: F5 (record 0087 item 4)
**F5 is built and the positives verify** (f5_pos, f5_pos_data: 20-29 s here, 70-102 s lane, C23 and C++20). No wrong program verified. Open: two pre-existing exit 3 shapes; two owners are very slow.

## Build and proof
Tree: check.cpp, lower.cpp, selftest.cpp, selftest_cases123.inc (new, add -N), _124.inc. Format clean (192). Frozen S/frozen/f5a (snapshot f2692a2a8c); tree now = refs/tmp/s21-s2-f5a2 (a39ea5a11c), differing only in two expects in cases123 (f5a's self-test binary has the old ones).
- Regeneration f5a vs S/b1/vpr: 39930 files, 0 differ, 0 missing. Self-test files vs S/b1/st: 0 of 12470 differ, 22 new.
- Self-test: 6246 lowering, 2021 rejection, 0 problems. Silicon on 10 lown_taken_ + ownsite_beside: all match their expect headers (13-125 s). lint_viper on replace/kept/goto: clean.
- Not run: check.sh, run_tests.py, tests/ refusals, mutants (the peer case is NOT shown to fail without the order-by-variable), C++ beyond f5 and outer_ok. No counsel call.

## Items 2 and 4 vs code
Every sentence is built, except: a longer path `v->next->data` is not refused "as before" when `next` and `data` are both owning: it has the closure atom's shape and gets the new text. Also: wfc_ is skipped with wef_/wea_. The written site still asks for a value in `*v->data` at every back edge, as for a plain owner.

## Refusal texts (exit 2, clause line)
New (+ usual suffix): "an `owns_block` atom of `v->data->x` in a loop invariant, where the address of `v` is taken (where `*v->data` has the `owning` member `x`, cerastes adds this atom by itself to `owns_block(v->data)`; do not take the address of `v`) (decision 0087 item 4)"
All other refusals keep the generic `owns_block` text.

## Programs (C23; lane unless "here"; base = exit 2 unless said)
Verified (s): c2m_ok 58, for_ok 62, goto_ok 30, gotoz_ok 49, held2_ok 37 (held across back edges), peer_ok 93, outer_ok 305 (91 here), second2_ok 155 here (both members named), two_small_ok 275, two_small2_ok 602, p3_calloc_to_malloc 44, p3 {held_ok,callee_pv,freed_before,two_members_both}_fill 46-92.
Wrong, all exit 1 at mapped rows: c2m_uninit; {do,doz,goto,gotoz}_{dfree,leak,uaf}; for_leak; held2_{leak,uaf}; outer_{dfree,leak 462}; peer_{dangling,dfree,leak}; second_{leak,freed}; second2_leak (354 here); two_small{,2}_dfree; all f5_*, f5d_* (both modes); p3 {callee_pv_dfree,dangling_before,held_dfree,held_leak}; p3_alias_spelling (permission).
Natively caught (ASan/LSan/MSan) except f5_dfree, f5_leak_data, f5_stale, f5_uaf_data, p3_callee_pv_dfree, two_small_dfree: wrong only for the invariant's abstraction.
Base-accepted (alias_spelling, nested_free_x_plain, two_members_other_freed_plain, pin_alias): Viper and map byte identical under f5a.

## Right but refused
| program | f5a | same without `&v`, on base |
|---|---|---|
| do_ok, doz_ok (`free(v)`, then do exit) | leak (with `&v` and no site, base: same leak) | **exit 3** |
| second_ok (frees unnamed `aux`) | invalid-free, leak | invalid-free |
| p3_two_members_one, _other_freed(_plain), nx_noown | uninitialized / invalid-free | refused too (one: nx_noown :33 invalid-free) |
| p3 held_ok, callee_pv, freed_before, two_members_both (unfilled `*data`) | uninitialized | held_ok, two_members: refused too; _fill verifies |

## Not measured: two owners
two_ok: not finished in 900 s lane, 1700 s here; **without `&v` the base verifies it in 561 s here**. two_leak, two_dfree, p3_two_owners_{ok,leak}: not finished in 900 s lane. Two sites work (two_small*), but cost much.

## Open points (all fail closed)
1. **Wrong program ending exit 3:** p3_held_unset (mapped uninitialized + permission lines, then "cerastes bug" from the `internal` pointer row of the back edge, reading an unset `v->data`). The base does the same for the plain owner (D/plain/). Recommend: pre-existing, m8.md; a fix changes other programs' Viper.
2. **Base bug:** plain do_ok is exit 3 ("if.failed ... position map does not explain"). Recommend: m8.md.
3. Recommend the long tier use one-owner programs; no two-owner positive beside them unless two_small_ok's cost is acceptable.

## For the lint-owner (only in loops with such a site; names lpb_<site>__<loop>)
    entry:      lpb_0__0 := <v's chain>;  lob_0__0 := guard && (p != null)
    invariant   lob_0__0 == (guard && p != null)
    invariant   lob_0__0 ==> (<v's chain> == lpb_0__0)
    body end, after v's site rows:  lpb_0__0 := t__15;  lob_0__0 := t__16 && (t__15 != null)
    places:     (lob_0__0 && loc(member(v..,0),0) == loc(member(lpb_0__0,0),0)) ? ... : null
No lpb_ where the loop cannot write `v`: epb_/eob_ as today.

Logs and programs: S/il-analyst-P5/{lane,local,plain,all}/, gen.py. No process of mine left here or on the lane.
