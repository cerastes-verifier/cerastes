# il-analyst report 13 (M4.5e2 session 3): tests and mutations for the C3 audit addendum; one wording edit; the consolidated table

All runs "local" (this workstation, at most 8 jobs; Silicon verdicts singly `-j 1` through `build/m4.5e2/il/b5/si13.sh`, mutation Silicon runs `-j 4` under build/m4.5e2/local-run.lock). Load at the times: `uptime` 23:55 load 23.4 (another tenant), 00:09 load 21.7, 00:24 load 8.4; every local time below is under that load. I touched only src/vir/lower.cpp, src/viper/selftest_cases43.inc, build/m4.5e2/il/c3-mutations.md and files under build/. No commit, no background job left (ps checked).

## 0. Snapshot
| ref | content |
|---|---|
| **refs/tmp/e2-il70 (d2039cc3)** | e2-il69 + item 6's wording + 19 verdict cases (`e2c3b5_*`, appended to define_e2c3b4_cases). src/vir and src/viper in the worktree are byte-identical to it (cmp of lower.cpp, selftest.cpp, selftest_cases43.inc). Next free name e2-il71. |

Only two source files changed against e2-il69: lower.cpp (the wording, a helper `is_element_site`) and selftest_cases43.inc (cases and needles). check.cpp, vir.*, selftest.cpp: unchanged.

## 1. The five conditions of e2-il70
(a) `flock build/m4.5e2/build.lock cmake --build build/cmake -j 8`: no error; `scripts/format.sh --check`: "99 files conform" (my two files formatted with the pinned clang-format-23.1.3).
(b) `build/cerastes-vir-selftest build/e2s13-j/vir`: "3974 lowering cases written, 686 rejection cases checked, 0 problems" (e2-il69: 3955/686/0; +19 cases).
(c) the 19 `e2c3b5_*` verdict files singly through Silicon on the final build (build/e2s13-si-j.log): 19 PASS, 0 FAIL. Earlier builds of the same text (build/e2s13-si-d.log, -g.log) gave the same verdicts; the .vpr files of the final build are byte-identical to those (cmp). Local times of one file: 5 to 10 s, `e2c3b5_seq_struct_two_calls_fail` 20 s (load 8 to 23).
(d) `diff -rq <local base>/build/e2s3-base/vir build/e2s13-j/vir` (base = /home/mborland/.../m4.5e2-s3-local/build/e2s3-base/vir, read only): **0 files differ, 0 missing** of the baseline's 7,476; 472 only-in-new (236 new cases). The zero form's text is unchanged by one byte. (The first version of the wording edit failed this condition: see item 6.)
(e) mutations: section 3 and build/m4.5e2/il/c3-mutations.md (build/e2s13-mut.log, build/e2s13-mut2.log; per-mutation directories build/e2s13-mut/<name>). lower.cpp was restored from build/m4.5e2/il/b5/final/lower.cpp (cmp equal) after every run and the binary rebuilt.

## 2. The items

### Item 1: given_result_splits' site_var (`true`)
Cases (e2c3b5_given_result_write_ok, _write_vacuity_fail, _below_fail): `int *mk(void) [declared only] ensures(owns(*result))`; `void g(int *p, int n) requires(1 <= n <= 100 && owns_range(p + 1, n)) ensures(owns_range(p + 1, n)) { int *x = mk(); *x = 5; p[1] = 6; check(*x == 5); }` verifies (and the vacuity twin with `check(false)` fails at the check); the same with `p[0] = 6` (one below the range) reports ONE `permission` at that store and nothing else (build/e2s13-si-d.log). Fail closed in both directions: nothing wrong is accepted.
**What the pair shows, and what it does not.** It shows the verdicts a split by block gives (the given cell is not p[1]; p[0] is not owned). It does NOT show that the split matters: the mutation that drops the split (`if (lvloc(block_of(t__0)) == lvloc(block_of(p_p__0))) { }` removed; GR) changes 5 files and all 5 still give the same Silicon verdict, so for these programs Silicon needs no split (why was not established). The split's presence is guarded by a text needle I added to all three cases (expected 1 of `== lvloc(block_of(p_p__0))) { }`; the mutant finds 0). So the claim "the offset is irrelevant at this site" rests on reading: the split compares `live_cell(root)` with `live_cell(site_var(site, true))`, and site_var returns the pointer variable `p` of the atom without reading the offset. State in the table: needle only.

### Item 2: X3b
Two programs reach the two `range_covers_cell` sum sites, both with a range over structures at an offset beside a read atom, the caller holding the whole range (`owns_range(q, n)`, n >= 6):
- `kx(struct W *w, int *c, int n) requires(1 <= n <= 100 && reads_range(w + 2, n) && reads(*c)) ensures(same)`, `struct W { struct P p; int z; }`, called `kx(q, &q[3].p.x, 3)` (cell inside q[2..5)) and `&q[1].p.x` (below): e2c3b5_x3b_cell_inside_ok, _below_ok. Site: call_atoms part 5.
- `kr(struct W *w, struct P *r, int n) requires(... reads_range(w + 2, n) && reads_range(r, 1))`, called `kr(q, &q[3].p, 3)` and `&q[1].p`: e2c3b5_x3b_range_inside_ok, _below_ok. Site: call_atoms 4b leaf amount.
Both pass in Silicon (also on the final build). Mutations X3b-1 (leaf amount) and X3b-2 (cell sum), the offset dropped at each site separately: the text of the _inside and _below files changes in both, the **Silicon verdicts are unchanged (2 passed, 0 failed each)**: the caller holds full ownership, so a different sum is still held (read, not shown). A needle I added fails each: expected 2 of `(offset_of(t__0) + t__2) <= offset_of(parent_of(block_of(parent_of(block_of(loc(member(loc(block_of(t__3), k), 0), 0)` / `...loc(member(loc(member(loc(block_of(v_q__0), offset_of(v_q__0) + 3)`, found 0. Verdict: **needle only** for both.
Bonus (not asked, same cases): the bodies of kx and kr check the callee's own return rows. The mutation `offj` -> `E()` at the per-leaf return amount (range_returns, RRL) FAILS both kr files in Silicon, and `loj` at the return sum (range_returns, RRS) fails both kept files: those two range_returns sites had no row; they have one now. Silicon.

### Item 3: a structure access beside a call over structures (the leaf branches)
`fs(struct P *p, int k, int n) requires(... owns_range(p + k, n))` over `struct P { int x; int y; }`, caller `cs(struct P *q, int n) requires(6 <= n <= 100 && owns_range(q, n))`:
- `fs(q, 2, 3) < q[IDX].x` (cell_outside, leaf branch): IDX 1 and 5 verify (seq_struct_below_ok, _above_ok); IDX 3 and 2 report `unsequenced` at the read (_inside_fail, _first_fail: Silicon stops at the first of the two rows, so `fail_only(.., 2, 0)`).
- `fs(q, 2, 3) < gc(&q[IDX].x)` (the mixed branch of atoms_disjoint, a call over structures against a plain cell): IDX 1 verifies, IDX 3 `unsequenced` at the second call.
- `fs(q, 0, 2) < fs(q, 2, 3)` verifies, `fs(q, 1, 2) < fs(q, 2, 3)` `unsequenced` (leaf_ranges_disjoint; 4 rows, the first fails).
Mutations (offset -> `E()` at each): S1 cell_outside: _below_ok (a false `unsequenced`) and _inside_fail (a lost error) fail in Silicon; S2 mixed branch: both cases fail; S3 leaf_ranges_disjoint: _two_calls_ok fails (false alarm). **Silicon** for all three. (An initial `+` made the first run fail on an unrelated overflow row of the sum; I switched to `<`.)

### Item 4: the one kept-fraction attempt
`f(int *p, int n) requires(2 < n <= 100 && reads_range(p + 1, n)) { keep_slot(&p[2]); pk(p, p, 2); }`, `keep_slot(int *x) requires(reads(*x)) ensures(live(x))`, `pk(int *p, int *q, int n) requires(1 <= n <= 100 && reads_range(p + 2, n) && reads_range(q + 1, n)) ensures(the two atoms)`: the two ranges p[2..4) and p[1..3) meet at slot 2, the slot keep_slot lowered. I expected the zero-offset pin's error (rngc_reads_meet_kept: one permission at the call, row 10 of 18). **The program VERIFIES** (e2c3b5_kept_two_reads_meet_ok, Silicon PASS; its twin e2c3b5_kept_outside_ok, keep_slot(&p[4]), also verifies). I made no second attempt and did not run the zero-offset control; why this program does not meet the pin's error (the ranges differ here and are identical in the pin; the amounts the call chooses) is not established. I changed the case from a `_fail` to an `_ok` with the doc saying so. It is not a missed error by my reading (the callee's amounts fit in what the caller holds), but I did not prove that; the auditor should read it.
The four mutants against the program:
- X3a (sum term of a reads cell): no e2c3b5 file changes: the program has no reads cell. Still needle only, on e2c3b2_reads_cell_inside_ok (re-run: expected 2 of ..., found 0).
- X7 (marked-row sum form, `loj`): two kept files change text; **Silicon unchanged (2 passed)**; the needle I added to the case fails (expected 2 of `((offset_of(t__4) + t__6) <= k)) && ...`, found 0). Needle only, because the program verifies with either sum (the caller holds enough).
- M6, M7 (wf_method ties): no e2c3b5 file changes: pk's contract holds no element read, so f__wf has no tie. Still needle only, on e2c3b1_reads_ok and e2c3b1_struct_reads_ok (re-run: they fail by needle).
So the program gives X7 a text but no verdict; X3a, M6, M7 no result at all.

### Item 5: the unobserved branches
- G2's member-array-of-structures branch (atom_returns #2, row G2b): the existing case reaches it (e2c3g1_struct_array_part_beside_reads_range_ok) and passes under the mutation; **unobserved (reason read, not run)**: I did not build a program with a range at an offset inside a member array of structures; no case written.
- instance 11's `in_range`/`leaf_in_range` branch of the loop's sum form and the entry split of a structure place's first cell beside a local array: **unobserved (reason read, not run)** (instance 11's reasons stand: two cell types never alias; no loop in a case holds a range of structures at an offset beside a local array). No case written.

### Item 6: the wording
lower.cpp (call_atoms, the message of the marked rows `lm` and the flag message `every`): for an element atom over a structure the text is now "(the member `x` of the element)" and "of the element of", for a range "every element" unchanged. The helper `is_element_site(site)` is `site_is_range && !site_array && range_atom_is_element(*atom)`. **First version failed (d):** with `range_atom_is_element` alone, 72 older `.vpr.map` files (e1e2c2_garr_*, e1e2e_*, e1e2w_*) changed to "of the element": a global array's whole-array atom `owns(g)` has a text that also begins `owns(`. Fixed with `!site_array`; (d) is 0 after it. Cases e2c3b5_msg_struct_element_fail (set_at(q, 3) with `owns(p[i])` over struct P held as `reads_range(q, 4)`: message needle `(the member `x` of the element)`, 3 rows, the first fails: Silicon PASS) and e2c3b5_msg_struct_range_fail (`(the member `x` of every element)`). Mutation W1 (always "every"): the element case finds 0 of 3 matching rows: needle. Note: in my Kit program the message reads "which needs to own the range the pointer points to" (the argument has no spelling there), not "`q[n]`"; the briefing's text with `q[n]` comes from a real C call. The wording part is what the needles pin. The must_init postcondition message (line `returns without initializing the member ... of every element of`) is NOT changed (not named in the briefing).

### Item 7: the consolidated table
build/m4.5e2/il/c3-mutations.md (generator build/m4.5e2/il/b5/mktable.py; the old sections: build/m4.5e2/il/b5/c3-mutations-before-13.md). 62 rows. By state:
- Silicon: 34
- needle only: 15
- guard (shown: <case>): 4
- guard (read, not shown): 2
- unobserved (reason read, not run): 7
Sites reconciled by grep (build/m4.5e2/il/b5/sites.py over lower.cpp): the two range_returns sites with no row before (the sum between two read ranges, the per-leaf amount) now have RRS and RRL; call_atoms' five `range_quant` sites at the flags row, the type's range row and the length-fact rows had instance 9's "not mutated" and have rows X-flags, X-type, X-lens-rows (2 sites, guard read), X-lens-member (unobserved, not mutated). No site is without a row; but 7 rows are "unobserved" and I list them: R3 (a quantifier ghost tie, mutation run, no case caught it), X-flags, X-type, X-lens-member (no mutation run), G2b, L-in-range, L-entry-split.

## 3. Mutations run (all "local"; one rebuild each; lower.cpp restored)
Silicon runner `python3 build/m4.5e2/il/b5/mut.py <names>` (self-test with CERASTES_SELFTEST_SKIP_TEXT=1, then Silicon over the changed e2c3b5 files `-j 4`); needle runs `NEEDLE=1 python3 build/m4.5e2/il/b5/mut.py <names>` (self-test with its text checks). Results in build/e2s13-mut.log (GR, X3b1, X3b2, X3a, X7, M6, M7, S1, S2, S3; a W1 pattern error there) and build/e2s13-mut2.log (needle runs GR, X3b1, X3b2, X7, W1, X3a, M6, M7; Silicon runs RRS, RRL). Table in section 2 and in c3-mutations.md.

## 4. Every run, with its command (local)
- builds: `flock build/m4.5e2/build.lock cmake --build build/cmake -j 8` (about 10 times, `timeout 110`).
- self-tests: `build/cerastes-vir-selftest build/e2s13-{a,b,c,d,e,f,g,h,i,j}/vir` (j is the final).
- Silicon: `flock build/m4.5e2/local-run.lock bash build/m4.5e2/il/b5/si13.sh <vir dir> <prefix>...` (singly, `CERASTES_JOBS=1 python3 scripts/run_tests.py -v -j 1 <file>`): logs build/e2s13-si-{a,b,d,g,j}.log.
- (d): `diff -rq <local base>/build/e2s3-base/vir build/e2s13-j/vir > build/e2s13-d2.diff`.
- mutations: `build/m4.5e2/il/b5/runall.sh` (-> build/e2s13-mut.log, once killed and restarted after the wording fix) and `build/m4.5e2/il/b5/runall2.sh` (-> build/e2s13-mut2.log).
- snapshot: `. build/m4.5e2/box.env && scripts/box_lane.sh snap e2-il70 HEAD -- src/vir src/viper` (no box needed).
I killed the first mutation run by PID after finding the wording defect (72 changed maps); lower.cpp was restored from build/m4.5e2/il/b5/final/ (cmp equal) before I edited it.

## 5. Questions (none blocks; the first is fail-closed-or-unsound unknown)
1. (unknown: fail closed or a missed error) the kept-fraction program of item 4 verifies where the zero-offset pin errors. The difference of the two programs (the ranges are p[2..4) and p[1..3) here, identical in the pin) may explain it; I did not run the zero-offset control with these ranges nor the offset version with identical ranges (a second attempt, not allowed). Say if the auditor should have one.
2. (fail closed) three mutations (X3b-1, X3b-2, X7) and GR are needle only because the callers in my programs hold full ownership and the program verifies with a wider or narrower sum; a Silicon verdict would need a caller holding only a fraction. Not attempted.
3. (message only) the must_init postcondition message and the flag-row message at a call for an element atom: the second is changed with `lm`; the first (line `returns without initializing every element...` at range_returns) is not.

## 6. Files
Edited: src/vir/lower.cpp (is_element_site, two texts), src/viper/selftest_cases43.inc (define_e2c3b4_cases: `e2c3b5_*` cases and needles appended), build/m4.5e2/il/c3-mutations.md. Not edited: check.cpp, vir.h, vir.cpp, selftest.cpp, src/backend, tests, scripts. Build files: build/m4.5e2/il/b5/{cases_b5a.inc, cases_b5b.inc, cases_b5c.inc (drafts, inserted once), mut.py, runall.sh, runall2.sh, si13.sh, sites.py, mktable.py, final/}. Final copies: build/m4.5e2/il/b5/final/{lower.cpp, selftest_cases43.inc}. Tokens: roughly 330k by my estimate.
