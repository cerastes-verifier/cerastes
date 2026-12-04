# Audit round C-b, snapshot refs/tmp/e2-j41 (d8716ece), gates open

**Result: no wrong program that the record accepts verified, but the snapshot should not be committed as it stands.** One accepted family of programs ends in exit 3, one form the record says is refused at its C line is accepted (and its function verifies vacuously), and five mutations the session calls "needle only / unobserved" can each make a wrong contract verify.

Everything ran in the lane `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local`; all probe files are under its `build/audit-C-b/` (called `A/` below). Nothing was edited, committed, rebuilt or checked out; `git status --short` is empty in the lane and in the audit worktree; no process of mine is running (the java/z3 processes visible now belong to the session worktree's Silicon).

## 0. First: anything that verifies and should not

**W1. `owns_range(p + (0 - 1), n)` is accepted, and its function verifies whatever its body does.** Record item 1 says a constant negative offset in an atom's base is refused at its C line (question 512). Severity is the orchestrator's: the `requires` is unsatisfiable (the shape line states `0 <= 0 - 1`), every caller fails its shape row, and it is the same hazard as `requires(1 <= 0)`.

```c
// A/r/r50.c (the audit's 8-line header, then:)
void f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + (0 - 1), n) && 1 <= n) { p[5] = 1; CERASTES_CHECK(0 == 1); }  // no error
int cl(void) { int a[4] = {1, 2, 3, 4}; f(a + 1, 2); return a[0]; }  // L10: permission, "needs to own the range the pointer points to"
```
- `A/r/r18.c` (the function alone, empty body) exits 0 in both modes.
- Cause: `negative_constant_offset` (encode.cpp:14269 to 14293) tests a literal or a negated literal only; check.cpp:2084 tests a `Const` only. `p + (int)-1`, `p + (-1)` and `owns(p[-1])` are refused (r16, r17, r19).
- Not run: `&p[0 - 1]` and `owns(p[0 - 1])`.

No other probe verified against its expectation (about 330 files, each in c23 and c++20).

## 1. Findings

### F1. Blocking: exit 3 on programs the record accepts (a block site beside a range or element atom at an offset)

- **Sites:** lower.cpp:9315 (`block_call_rows`), 20190 (`block_entry_checks`), 20354 (`block_returns`). Each loops `o` over `atoms_of(...).sites`, which is every atom of the contract, and calls `site_root(o, false /* GUARD: an owns_block site is an OwnsBlock atom, never a range atom */, ...)`. The comment names the wrong variable: `o` is not the block site, and it can be a range atom on another parameter.
- **Reach:** any function or callee whose contract holds a block site (`owns_block` on a parameter or on the result, an owning result) together with a range or element atom at a non-zero offset. That is the shape Parts H1 to H3 will write.
- **Not reached:** `malloc`/`free` of a local in the body (b03), a block carried through a loop (b04), an `owning` parameter (b01, b09: same outcome as the zero-offset twin b02).

All give "a range permission atom at an offset reached site_root" and exit 3 in both modes (header: `<cerastes.h>`, `<stdlib.h>`, `struct N { int v; };`):
```c
// A/x/x19.c: exit 3 at L5 and L6
int g(struct N *b, int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_block(b) && cerastes_owns_range(p + 1, n))
{ p[1] = 0; b->v = 1; return 0; }
// A/x/x20.c: the same g declared only, called as g(b, p, 2): exit 3 at the callee's requires
// A/x/x22.c: the same with cerastes_owns(p[i]) in place of the range: exit 3
// A/x/x25.c: exit 3
int *f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && cerastes_owns_block(r)) { int *m = (int *)malloc(sizeof(int)); (void)p; (void)n; if (m == NULL) { abort(); } *m = 0; return m; }
// A/x/b07.c: the same with CERASTES_OWNING on the function instead of owns_block(r): exit 3
// A/x/b11.c: exit 3
void fr(int *b, int *p, int n) CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_owns_range(p + 1, n) && 1 <= n) CERASTES_ENSURES(cerastes_owns_range(p + 1, n)) { free(b); p[1] = 0; }
```
- Zero-offset twins verify: `A/x/x21.c`, `b10.c`, `b12.c`.
- The three rows compare `live_cell(...)` only, which names the block; passing `true` (as `entry_checks`' `root` lambda does) reads no offset and is right. Each needs a case.
- This refutes report 10's Group 3 and the consolidated table's row GD-readers for `block_*`. The marker rerun's "REFUTATIONS: none" holds only for its corpus, which has no block site beside a range atom on another parameter.

### F2. Should-fix: five mutations called "needle only / unobserved" change a verdict, and no Silicon case pins them

For M6, M7, R3, R4 and R5 the stated reason ("f__wf asserts nothing that consumes it", "no verdict reads it") is wrong: `f__wf` asserts the obligations of the `ensures` and of later clauses, and these ties and keys are assumptions there. The unmutated code is right on every probe below. Each mutant is a **text mutant of the emitted Viper, c23 only, run through the pinned Silicon directly; not a mutant build** (`A/mut/*.vpr`, outputs `*.sil.txt`).

| Mutation | Probe (reported error, unmutated, both modes) | Text mutant |
|---|---|---|
| M6, wf_method #3 tie | `A/p/c3_m6.c` L5 `overflow` | tie interval without the offset: the error disappears (2 errors become 1) |
| M7, wf_method #2 tie | `A/p/c3_m7.c` L6 `overflow` | same edit: Silicon verifies the file |
| R3, quantifier-ghost tie (b) | `A/p/c3_r3.c` L5 `overflow` | `offset_of(p) - 1` written `+ 1`: Silicon verifies the file |
| R5, sign class of the key | `A/p/c3_r5.c` L4 `overflow` | `hv_e1_pre` replaced by `hv_e0_pre`: the error disappears |
| R4, old and post one key | `A/p/c3_r5.c` L13 `overflow` | `hv_e0_post` replaced by `hv_e0_pre`: the error disappears |

```c
// M6: p[0] is q's cell, below the reads range; the body writes it
int w_m6(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && q == p && 1 <= n && n <= 100 && p[0] < 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && p[0] + 1 > -2147483647)
{ (void)p; (void)n; *q = 2147483647; return 0; }
// M7: the same over struct P { int x; int y; }, p[0].x and q->x
// R3 (lt100 is the usual `pure` bound function)
int w_r3(const int *p, const int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(q, 1) && p == q + 1 && cerastes_reads_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(lt100, p, n) && *(p - 1) + 1 > -2147483647)
    CERASTES_ENSURES(x, cerastes_reads_range(q, 1) && cerastes_reads_range(p, n)) { (void)p; (void)q; (void)n; return 0; }
// R5
int w_r5(const int *p, const int *r, int n)
    CERASTES_REQUIRES(cerastes_reads_range(r, n) && 6 <= n && n <= 100 && p == r + 2 && *(p - 1) < 100 && *(p + 1) + 1 > -2147483647)
    CERASTES_ENSURES(x, cerastes_reads_range(r, n)) { (void)p; (void)r; (void)n; return 0; }
// R4
int w_r4(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && *(p + 1) < 100)
    CERASTES_ENSURES(x, cerastes_owns_range(p, n) && *(p + 1) + 1 > -2147483647) { (void)n; p[1] = 2147483647; return 0; }
```
Each file also holds a positive twin (`ok_m7`, `ok_r3`, `ok_r5`, `ok_r4` verify; `ok_m6`'s overflow row passes and my own postcondition there is wrong).

### F3. Should-fix, test infrastructure: `CERASTES_SELFTEST_SKIP_TEXT`

selftest.cpp:1671 to 1678: with the variable set non-empty, every text check of every case is skipped and the summary still prints "0 problems". Fifteen rows of the mutation table rest on needles alone. Nothing in `scripts/` unsets or reports it (`grep -rn SKIP_TEXT src scripts`: only this site). The summary should say so, or `check.sh` should refuse the variable.

### F4. Note: a pair question 511 says is refused is matched

`requires(owns(p[i])) ensures(owns_range(&p[i], 1L))` and `requires(owns(p[0])) ensures(owns_range(p, 1L))` verify (`A/r/r39.c`, `r40.c`); with `1` they are refused with the "spelled differently" text (r38). encode.cpp:17105 to 17116 computes `respelled` but still sets the partner when `same_pure_expr` holds, and the element atom's count is a `long` 1. Harmless (one range), but against the record.

### F5. Notes
- **Bool offset.** `owns_range(p + true, n)` and `owns_range(p + b, n)` with a `bool` parameter verify in both modes (r49, r51) with offset 0 or 1; `p + false` is `p` (r07). An enumeration parameter is refused in both modes (r52); an enumerator is accepted in C and refused in C++ (r08, r09). Not determined whether the record's "bool follows the subscript's rule" wants the bool refused.
- **Question 528.** `(long long)(q - p) <= n` draws no overflow row (`A/p/c12a_five.c` L12 reports nothing): the same-width cast leaves the difference the direct operand. Within the rule's reason, but the record says a conversion is not peeled.
- **Vacuous symbolic forms** are as the record says: `p + (n - n + 1)` is an offset (r01); `p + (1 - 1)`, `p + (n - n)`, `p + -0` against a bare `p` are refused as another offset (r02, r03, r06); `p + 0u` pairs with `p` (r04).
- **Known false alarms met, not this session's:** a callee that keeps `owns(*q)` and returns `owns(*r)` (question 394; `A/p/c1a_given.c` L8 and L12); an owned range's values across a loop that writes another cell of its field (`A/p/c7b_loops2.c` L30; the zero-offset control `A/x/x38.c` L9 fails the same way).

## 2. The orchestrator's addendum

**(1) The kept-fraction program verifies, and that is right.** `A/p/cK_kept2.c`, with the pin's `keep_slot` (`requires(reads(*x)) ensures(live(x))`, with a body):

| Line | Program | Outcome (both modes) |
|---|---|---|
| L8 | the session's: `keep_slot(&p[2]); pk(p, p, 2)`, ranges p[2..4) and p[1..3) | verified |
| L11 | at an offset, p[1..3) twice | `permission`, "needs to read `p[1..3)`" |
| L14 | no offset in any contract: `keep_slot(&p[1]); pk0(p + 1, p, 2)`, ranges p[1..3) and p[0..2) | verified |
| L17 | the zero-offset pin's shape, p[0..2) twice | `permission` |
| L20 | kept slot 3, second slot of p[2..4) only | verified |
| L23 | slot 2 kept twice | `permission` |

- The difference is the shape, not the offset: each read range's amount is a third of the least of its **first** slot. In the session's program the kept slot is the first slot of p[2..4), so that range's amount is taken from the reduced holding: a/6 + a/3 = a/2, exactly what is held at slot 2. In the pin the kept slot is the first slot of neither range: a/3 + a/3 > a/2.
- The emitted text shows it: `t__7` reads `perm(loc(block_of(t__1), offset_of(t__1) + t__3))` with `t__3 := 2`; `t__8` reads `offset_of(t__4) + t__6` with `t__6 := 1`. A first slot taken at 0 would give amount zero and fail `none < amount`; one taken at 1 would give 2a/3 and fail.
- Silicon's own exhale of `pk`'s precondition is the judge behind the rows, and it passed.
- With a `keep_slot` that has no `ensures` (`A/p/cK_kept.c`) all six verify, because the liveness fraction is kept too and every amount shrinks.

**(2) Holds.** `range_atom_is_element` is read at `site_text` (lower.cpp:10074) and `range_call_text` (10153) in e2-j41, both after `site_array` returned. In e2-il70 (read by diff only, not built) `is_element_site` is read at two more string builders (`lm`, `every`). Nothing but message text reads either.

**(3) Per mutation: can a dropped offset change a verdict?**

| Rows | Verdict | Why |
|---|---|---|
| M6, M7, R3, R4, R5 | **Yes, to "verified" for a wrong contract** | F2 |
| X7 | Yes, but never to verified | Text mutant on control L11 (`A/mut/x7_mut.vpr`): the row passes and Silicon reports "The precondition of method f_pk_same__8 might not hold" at the call |
| X3a, X3b-1, X3b-2, X-flags, X-type, X-lens-member | Same structure as X7; not run | The callee's Viper precondition states the shape, permissions, flags and type's range over the offset interval (read in `A/vpr/c4a_owns_caller.c.c23.vpr`, method `f_scr__14`) |
| M4, G2b, RRS/RRL-like return sums | Same, with the method's postcondition behind; not run | |
| L-in-range | Same, with the invariant's exhale behind; not run | |
| GR, L-entry-split | No verdict can become wrong | A case split is the no-op `if (e) { }` (lowered.h:224) |

The driver side of "never verified" is read, not run: pipeline.cpp:64 to 106 prints "verified" only when Silicon's output is the success line with no error; an error with no map row is exit 3.

## 3. Verdict per item

1. **Consumer table against the code: does not hold at the three `block_*` sites (F1); holds elsewhere.**
   - Read: the whole `src/vir/lower.cpp` diff, every `site_root`/`site_ref`/`site_var` call (55), every `is_range_atom`, `site_is_range`, `range_count`, `range_offset*`, `AtomKind::*Range` line.
   - Read the offset: `range_atom_value`, `contract_read`, `call_atoms`, the call's interval, `atom_returns` #1 to #3, `range_returns`, `range_places` with `range_place_hit` and `range_row_amount`, `apply_frame`, `wf_keep_facts` #1, `wf_method` #1 to #4.
   - Read none and need none: `site_fields`, `memory_fields`, `ens_amount`, `exclusive_pair`, the loop's havoc set (field names only); `entry_checks`' `root` and the liveness rows (block only).
   - `given_result_splits`' `site_var(site, true)` is right: it feeds one case split on liveness cells and asserts nothing, so a result below the range cannot be "treated as inside". `A/p/c1a_given.c`: the three wrong twins fail (L17, L22, L28).
2. **Guards settled by reading: does not hold for `block_call_rows`, `block_entry_checks`, `block_returns`; holds for the rest.**
   - `atom`: the range returns at lower.cpp:10831; `o` is filtered to `AtomKind::Owns`.
   - `entry_checks`' `p(i)` and `result_splits`: after `site_takes_cell`.
   - `cov_of`, `leaf_cover_read`: `k` is an output at all five callers and `j` an implicit atom; an implicit array atom has no offset.
   - `entry_snapshots`: `s.via.empty()`, and check.cpp:2069 and 2107 hold a range atom to a bare parameter.
   - `given_result_splits`' `site_root`: an output atom. `site_cells(s, env)`: no caller. `block_ptr`: a block site.
   - `pf_atom_quants`, `apply_conjuncts`, `apply_inv`, `apply_check`, `wf_keep_facts` #2: check.cpp:6458; r33 to r35 are refused at their C line.
   - Defeat attempts with no exit 3: `A/x/x01` to `x16`, `x23`, `x24`, `x26` to `x39` (guards `?:` and `||`, structures, an array member, markers, an assigned and an address-taken parameter, a pointer result, a `static` local with an output atom, a global atom, a loaded place, `forall` and `pure` applications).
3. **Mutations no verdict catches:** section 2 (3).
4. **A caller's rows: holds.**
   - `A/p/c4a_owns_caller.c`: errors at L9, 12, 16, 19, 23, 27, 30, 33, 36, 39; the four positive functions are clean. Covers a derived base, `i++` as the offset argument, a call as the offset argument, a possibly negative `k`, one too long.
   - `A/p/c4b_reads_caller.c`: errors at L12, 16, 19, 22, 26, 29, 32.
   - Also `A/x/x13` to `x16`, `x28`, `x29`, `x31`, `x39`, `A/r/r11`, `r12`.
   - Emitted text of `scr(a, i++, 3)`: base, count and offset are bound (`t__7`, `t__8 := 3`, `t__9 := t__6`, the old `i`); every row is over `offset_of(t__7) + t__9`.
5. **Sequencing interval: holds**, scalar and leaf branches. `A/p/c5a_seq.c` (errors L12, 15, 18, 22, 28, 32, 36, 41); `A/p/c5b_seq_struct.c` (L16, 19, 22, 26, 30, 34, 38, 42, 46: structure accesses, two calls over structures, a cell-atom call, element-atom calls). Every positive twin is clean.
6. **Return side and f__wf: holds.** `A/p/c6a_return.c`: L8, 13 (gave an element away), 16, 20, 27 (contract reads below and past), 37, 44, 49. L35 is my own missing bound and L54 my own wrong postcondition. Partners as now: `atom_partners` and `same_range_offset` (vir.cpp:2150 to 2181), `finish_atoms` (encode.cpp:17093 to 17147); r38, r41 to r45, r54, r55; F4 is the one exception. An offset or count the function assigns: `A/p/c7b_loops2.c` L53 fails, `ok_k_assigned_ret` verifies.
7. **Loops: holds.** `A/p/c7a_loops.c`: L15, 22, 29, 36, 43, 56, 61, 67. L80 (the function assigns `p`) is a `lifetime` report: question 237's false alarm, fail closed. `A/p/c7b_loops2.c`: L9, 23, 37, 53, 61, 68. `A/x/x35` to `x37`. The place is lowered over `contract_env()` (lower.cpp:20974), so its bounds are the entry values.
8. **Markers: holds.** `A/p/c8a_markers.c`: L11, 16, 20, 25, 29, 32, 36, 43, 49, 56, 59, 65, 68; the `overflow` lines 27, 34, 41, 54 are my own sums.
9. **Element atom and element read: holds.** `A/x/x04`, `x06`, `x36`, `m01`, `A/r/r41`, `A/p/c5b_seq_struct.c`; reads in `A/p/c3_r5.c` (`*(p - 1)` in an `ensures` against `return p[-1]`, the caller at L33 and L41, one ghost for `p[1]`, `*(p + 1)`, `*(1 + p)`) and `A/x/x32` (`p[-1]` with `*(p - 1)`).
10. **Pure-application framers: holds.** `A/p/c10a_pure.c`: L9, 13, 27, 32, 40, 44, 56, 63; L44 is the kept fact over a written cell below the reads range. `A/x/x10` to `x12`, `x37`.
11. **Encoder: holds except W1 and F4.**
    - Refused at the C line: r13 to r17, r19 to r37, r42, r43, r46, r47, r56.
    - `kOffsetAtomsLowered` has one use (encode.cpp:17455).
    - `owning(n)` beside a range at an offset: the encoder refuses (r46, r47); check.cpp:1736 to 1757 stands behind (two range atoms on one parameter, a range beside `owns_block` of the same pointer).
    - "The two-homes literals": I could not identify what this names; not checked.
12. **C-a's fixes: holds.**
    - Rerun of all 98 C-a sources (`A/ca-out/`, summary `A/ca-summary.txt`): every changed outcome is a named fix or items 8 and 9 being built. `q05` (never run before): L6 to L11 verify, L12 to L17 fail.
    - Five-function probe `A/p/c12a_five.c`: a user `overflow` at L4 to L11, L13, L14 and at the code row L17; L15, L16 clean; no internal row.
    - C-a's one-liners: `A/p/c12b_one.c` verifies; `c12c_one.c` is accepted in C and refused in C++; `c12d_one.c` is refused in both.
    - Report 8's open point: over `struct P *`, the value forms in an index, a count and a measure are refused at their line (`A/s/s01` to `s03`, `s08`, `s09`, `s14`); a `pure` function or a quantifier's function cannot take a structure pointer (front-end `pure_function` / `forall_function`); `A/s/s15.c` verifies the positive and fails the twin.
13. **Marker rerun: holds within its limits.**
    - Limits of `marker_scan.py`: it skips any line that holds a 7777 (a line with one marked and one unmarked bound is invisible); call rows mostly escape it, because the offset is bound to a temp so the root never appears as `offset_of(X) + 7777`; it prints the top 60 templates only.
    - My two rescans of the session's `il/m/out` (`A/myscan.py`: per occurrence, temps bound to 7777 tracked, 253 files with call-bound markers; `A/myscan2.py`: every quantified row whose bounds carry no marker) found only: the pointer's own shape and WF lines, element slots at the user's index, the bound rows of accesses, the quantifier's index domain, item 7's value forms, global-array and member-array parts. No interval bound without the marker.
    - The "WF lines" allow-listed are `wf_expr` of the pointer value itself (the structure at `p`), not the range.
    - "666 lower" covers the 661 written files; the five unread cases stay unread.
14. **Still rejected, and no old program changes: holds except W1 and F4.**
    - Self-test reproduced: "3955 lowering cases written, 686 rejection cases checked, 0 problems"; the baseline's 7,476 files are byte-identical.
    - `scripts/regen_vpr.py` over tests/ and the doc examples: 7,832 written, `vprdiff.py` against `build/e2s3-base/regen`: 7,832 identical.
    - Rejection corpus (2,758 runs, through a tolerant copy `A/rej_copy.py`; record `A/rej.txt`, log `A/rej2.log`): 2,736 runs equal the baseline. Lifted by items 7 to 9: `array_reject_element_atom.c`, `range_reject_address_in_contract.c`, `reject_contract_pointer_add.c`, `reject_range_at_element_address.c`, `reject_range_at_offset.c`, three rows of `range_struct_reject_later.c`. **Changed tag or lines, an invariant 1 matter at the join:** `forall_reject_base_address.c`, `forall_reject_base_arithmetic.c`, `reject_pure_argument_address_in_check.c`, `reject_pure_argument_address_in_contract.c`. Exit 3: `ptr_arith_reject_pure_arg.c` (C4's named site).
    - The hook is gone: no `test_range_offset` under `src/`.
    - The 82 staged tests (160 runs, `A/st-out/`): the same 15 files as edg-backend report 11 do not match, all C4's; the rest match by category and line.
15. **Messages: no wrong element is spelled.** Wording only:
    - `owns(*(p + i))` is spelled `p[i]` (`A/x/m01.c` L6), not as written.
    - "every element of `p[i]`" for an element atom, in the `must_init` postcondition (L7) and in the `uninitialized` row at a call (L10, which also names the callee's `p[i]`, not `a[1]`).
    - Older than this session: `a[2]` for `p[n].a[2]` (m01 L14, at offset zero too); "in `h0(p, n)`: reads `p` without owning it" (c10a L27).

**Item 10 (not in this snapshot):** nothing reaches more than a rejection or the named `apply_node` exit 3. `pick(&p[0], 0)` verifies as `p`; a quantifier over a parameter `q` with `q == p + 1` stated verifies (`A/x/x11.c`), which is the bare-parameter form.

## 4. Not read, not run

- **Not read:** lint-owner-report-3 (named in the briefing); il-analyst reports 1 to 5; edg-backend reports other than 11; record 0065 from item 12 on; the bodies of the cases in `selftest_cases43.inc` (two read); encode.cpp outside the diff, `make_range_atom`, `offset_base_form`, `element_atom`, the pair test and the `owning` merge; check.cpp outside its diff, `range_atom_operands`, the partner rule and `pure_contract_rules`; in lower.cpp the bodies of `call`, `ret`, `cell_outside` and `atoms_disjoint` beyond the diff.
- **Not run:** `check.sh`, `run_tests.py` over tests/, the lint, any mutant build (every mutant here is a text edit of emitted Viper, c23 only), the C++ attribute spellings, `&p[0 - 1]`, text mutants for X3a, X3b, M4, G2b and L-in-range.
- e2-il70 was read by diff only; F1's three sites are untouched by it.
- No probe took over 40 s; none timed out.
