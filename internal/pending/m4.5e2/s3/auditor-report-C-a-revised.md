(Saved by the orchestrator from the auditor's second hand-back, extracted from the agent's transcript; it supersedes auditor-report-C-a.md. Probe sources: build/m4.5e2/audit-C-a/ here, and the lane's build/audit-C-a/ on the box.)

# Audit round C-a, revised after the box outage (supersedes my first hand-back)

Snapshot refs/tmp/e2-j40 (1f4baede), gate open. The box stopped answering at about 23:18 UTC and did not come back in a bounded retry; I stopped retrying. Everything below marked "ran" ran before that. The probe sources are also still on this workstation in `/tmp/claude-1000/s/074123931779/scratchpad/p/` (a tmpfs; it may be cleared), so every source behind a finding is inlined here.

**Result: no wrong program verified in 98 probes (both modes), but the snapshot should not be committed as it stands.** One form reaches exit 3, two forms the record refuses are accepted, and one annotation that is false in C verifies. Dropping the difference's overflow row (question 522) adds a second route to exit 3 and leaves the false alarm in place for the commonest idioms.

## 1. What ran, what was read, what did not run

Ran in lane `audit` (never rebuilt, never shipped):
- 98 probe files, each in c23 and c++20 where valid; box load 150 to 185; 6 to 18 s each; no timeout.
- The VIR self-test: "3765 lowering cases written, 691 rejection cases checked, 0 problems". The 7476 older case files are byte-identical to lane base's `e2s3-base/vir`; 54 are new.
- `scripts/regen_vpr.py` over tests/ and the doc examples: 7832 expected, 7832 written, 0 missing. `vprdiff.py` against the Step 0 baseline (`edg/build/e2s3-base-regen`, run-id 20261203T205222Z): 7832 identical, 0 differences.
- Copies of the session's 59 staged Part C tests through my own runner.

Read only: the whole `src/` diff; in lower.cpp `elem_addr`, `ptr_diff`, `ptr_order`, `ptr_order_statement`, `binary`, `unary`, `convert`, `apply_node`, `apply_row_meta`, the `Check` statement, `do_once`, the clause loop of `wf_method`, the loop's invariant and condition lowering, and all 35 `cmode_ =` sites; prelude.h; record 0065 items 1 to 11, 0037 items 7 and 12, 0028 items 2, 3 and 16; plan 5.2 and Part C's row; il-analyst reports 2 to 4; edg-backend report 3.

Did not run (box down): `scripts/rejections.py`, `q05_510_values.c`, the question 522 probe, and four single-line probes (section 6). Also never run by me: `run_tests.py` over tests/, `check.sh`, the lint, any mutation.

## 2. Outcome of every probe that ran

"both" means c23 and c++20 gave the same lines. `Lnn:x` is an error of category or tag x at line nn.

| Probe | Modes | Outcome |
|---|---|---|
| a01_leak_order.c | both | exit 1: `pointer-comparison` at L10, 16, 21, 26, 31, 37, 43, 50, 57, 64, 71, 77, 83, 94, 99 (plus L71 `overflow`) |
| a02_leak_contract.c | both | exit 1: `pointer-comparison` L8, 16, 23, 31, 38, 49; L9 `postcondition`; L31 `overflow` |
| a03_annot_positions.c | both | verified |
| a04_stmt_false.c | both | exit 1: `check` L8, 13, 18, 25, 31, 37, 58; `postcondition` L43, 49 |
| a05_bodiless_ens.c | both | verified |
| a06_guard_atom.c | both | exit 1: L21 `pointer-comparison` (the code's `==` row in my body) |
| a07_leak_index_c.c | c23 | exit 1: L6 `pointer-comparison` |
| b01_wf_rows.c | both | exit 1: `null-dereference` L6, 14, 20, 79; `out-of-bounds` L6, 10, 14, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70, 76; `overflow` L25, 65, 70; `lifetime` L7, 11, 62, 72 (my bodies) |
| b02_wf_ok_and_use.c | both | exit 1: L8 `check`, L15 `permission`, L54 `precondition`, L61 `permission`, L76 `postcondition` |
| b03_inv_check_rows.c | both | exit 1: L9 `overflow`, L10 and L20 `out-of-bounds`, L33 `check`, L41 `out-of-bounds`+`overflow`, L46 `lifetime`+`null-dereference`, L54 `out-of-bounds`, L62 `pointer-comparison` |
| b04_diff.c | both | exit 1: L6 and L17 `overflow`+`pointer-comparison`; `overflow` L11, 27, 29, 33, 35, 51; L35 `postcondition`; L42, 47 `pointer-comparison`; L57 `precondition` |
| b05_diff_more.c | both | exit 1: L5 `overflow`+`pointer-comparison`, L9 `check`, L23 `check`, L30 `precondition` |
| c01_rej_bases.c | both | exit 2: rejected at L9 to L25, L27, L28 (L18 twice); L26 rejected in c++20 only |
| c02_rej_positions.c | both | exit 2: rejected at L7, 9 to 17, 21, 28, 35 to 39, 41, 42, 45, 59 to 61, 63 to 69 |
| c03_rej_check_inv.c | c23 | exit 2: L7, 8, 9, 12, 16, 17, 19, 21, 26 to 32 |
| c03_rej_check_inv.c | c++20 | exit 2: L7, 8 (`char_subscripts`), 9, 12, 16, 17, 26 to 32 |
| d01_once_inv.c | both | exit 1: L5 `pointer-comparison`, L12 `out-of-bounds`+`overflow`, L24 `pointer-comparison` |
| e01_item9_reach.c | both | exit 2: L4 to 10, 13 to 15, 17 to 19 |
| e02_item9_loopatoms.c | both | exit 2: L5, 12, 19 |
| e03_item10_args.c, e03b.c, e03j.c, e03o.c | both | exit 2: rejected at L3 (the `pure` function's line) and at the quantifier's line |
| e03i.c | c23 / c++20 | exit 2: L3 and L7 / L7 only |
| e03c.c, e03h.c, e03l.c, e03p.c, e03r.c | both | exit 2: rejected at the application's line |
| **e03d.c, e03e.c, e03f.c, e03k.c, e03n.c** | both | **exit 3: L7 `internal_inconsistency`** |
| **e03m.c** | both | **exit 3: L8 `internal_inconsistency`** |
| **e03g.c** | c23 / c++20 | **exit 3 at L7** / exit 2 at L7 |
| e03q.c | both | verified |
| e04_decl_offset.c | both | exit 2: L4, L5 |
| g02_guard_more.c | both | exit 1: L15 `precondition`, L21 `check`, L37 `postcondition`, L46 `lifetime`, L47 `null-dereference`+`permission` |
| k07a.c, k07g.c, k09a.c | both | verified |
| k07b.c, k09b.c | both | exit 1: L5 `check` |
| k07c.c, k09c.c | c23 / c++20 | exit 2 at L5 / verified |
| k07d.c | both | exit 1: L5 `out-of-bounds` |
| k07e.c | c23 / c++20 | exit 2 at L6 / verified |
| k07f.c | both | exit 2: L5 |
| k11a.c | both | exit 1: L5 `check` |
| k11b.c, k11c.c, k11d.c, k11e.c | both | verified |
| k11f.c | both | exit 1: L5 `overflow` only (my body's `*p + *q`); the caller's precondition passes |
| k12a.c | both | verified |
| k13.c | both | exit 1: L5 `check`, L6 `pointer-comparison` |
| q01_510_ok.c | both | verified |
| q02_510_wrong.c | both | exit 1: L4, 5 `check`; L6 to 10, 13 `out-of-bounds`; L20 `invariant-entry` |
| q03_510_smuggle.c | both | exit 1: L14 `pointer-comparison`, L17 `out-of-bounds`, L25 `check`, L27 `pointer-comparison` (before I dropped them, L12 and L13 were rejected as pointer conversions and L22 as a folded or self comparison) |
| q04_510_contract.c | both | exit 2: L4 to 7 |
| r20.c, r20c.c | both | exit 1: L5 `lifetime` only (my body's `(void)q`) |
| r20b.c | both | exit 1: L5 `lifetime`+`out-of-bounds` |
| r20d.c, r20e.c | both | exit 2: L5 |
| r20f.c | both | exit 1: L5 `out-of-bounds` |
| r20g.c | both | exit 1: L5 `pointer-comparison` (my body), L7 `precondition` |
| r23.c, r25.c, r32.c, r33.c, r34.c | both | exit 2: L5 |
| r24.c, r26.c | both | exit 2: L5 (three and two diagnostics) |
| r27.c, r28.c | both | exit 2: L7 |
| r29.c | both | exit 1: L8 `check` |
| r35.c | both | verified |
| s01_struct_values.c, s02_struct_inv.c, s03_struct_check.c | both | exit 2: L6, L9, L12 |
| s03a.c | both | exit 1: L9 `out-of-bounds` |
| s03b.c | both | exit 1: L7, 8 `overflow`; L12 `overflow`+`pointer-comparison` |
| s04_ptrptr.c | both | exit 1: L10 `postcondition` |
| t01a.c, t01c.c, t01d.c | both | exit 2: L3 (decision 0040 item 2's text) |
| t01b.c, t01e.c | both | exit 1: L3 `overflow`+`pointer-comparison`; L4 `lifetime`+`pointer-comparison` (my body) |
| t02a.cpp to t02d.cpp | c++20 | exit 2: L3 `enk_temp_init` |
| z01.c | both | exit 1: L4 `out-of-bounds`+`permission` |
| z02.c | both | exit 2: L3 to L12 |
| z03.c | both | exit 2: L3 |

## 3. Verdict per item

1. **Partner guards: holds.**
   - Encoder: ran `z02.c` (ten wrong pairs), `z03.c`, `e04_decl_offset.c` and the staged `ptr_spec_reject_partner_offsets.c`; all rejected.
   - check.cpp: read (`atom_partners`, vir.cpp:2154 to 2185; its use at check.cpp:1918 to 1932); the `e2c0_partner_*` cases pass in the reproduced self-test. The mutation was not re-run.
   - Why no mismatched pair matches: `same_pure_expr` compares types, so a `long` 1 never equals an `int` 1; an absent offset equals only a constant 0; `1 - 1`, `n - n`, `(long)0`, `false` stay offsets and are refused (`e01` L14, 15, 17, 19).
   - Settled by code, not run alone: `p + 0u` is absent (the encoder's `offset_is_zero` strips unexplicit conversions and tests the constant's value only, encode.cpp near 14160).

2. **The ordering as a statement: holds for the named forms; does not hold for "one object" across member blocks (finding 2).**
   - Negation, `?:`, implication, mixed with `==`, a null variable, the result: every wrong twin fails (`a04`, `g02`).
   - Atom guards are the statement in every lowering (19 of 20 offset orderings in the kept Viper of `g02` carry the block equality; the 20th is the code comparison).
   - With a body the statement is asserted at the return (`a04` L43, L49; `g02` L37).
   - Bodiless: the caller assumes it (`a05` verifies `check(0 == 1)`): the ordinary hazard of a trusted `ensures`.

3. **No leak: holds.**
   - Ran: 15 code positions in `a01`, 6 in `a02`, 1 in `a07`.
   - Read: `annotation()` (lower.cpp:7192); `annot_` is set only at 17892 to 17901 and restored; no `cmode_` site lowers code; the loop condition is lowered outside those scopes (24646 to 24656).
   - Reverse: the invariant of `do … while (0)` takes the code's meaning (finding 5).

4. **The value forms' rows: holds** (`b01`, `b02`, `b03`; lower.cpp:30175 to 30189 and 30394). Not built for a pointer to structures (finding 6).

5. **The difference: holds on this snapshot** (`b04`, `b05`, `b03` L62, `r32`). Question 522 is section 5.

6. **Still rejected: does not hold in part.** Accepted against the record: findings 3 and 4. Exit 3: finding 1. Everything else I tried is rejected at its line. This rests on about 100 hand probes; the 2,758-run rejection corpus was not run. Not determined: C23 accepting `&*p + 1` (section 6).

7. **Question 510: the offset half holds as far as it ran; the integer-constant half does not (finding 3).** Value precision of the folded original is not determined: `q05` did not run. By code, the constant's byte offset is never read; only `x->type != t.t` is checked (encode.cpp:10708).

8. **Encoder sites: table in section 4.**

9. **Loud sites: holds for range atoms** (every atom with a non-zero offset is refused in the encoder; `finish_atoms` has no early return and one caller, encode.cpp:7832). **An item 10 argument reaches exit 3** (finding 1). The hook is finding 9.

10. **Removed and re-pointed cases: holds.** The re-pointed atom cases rest on generic atom texts.

11. **No old program changes: holds** (the regen and self-test comparisons ran; the four edits were read).

Two claims in my first report are now settled by code:
- **That `pick(p + 1, 0)` was a rejection before:** the base's `application()` rejected `eok_padd`, `eok_psubtract` and `&p[c]` unconditionally (the removed lines of the hunk at encode.cpp 8415 in the diff).
- **That `&q[1]` in a loop's `decreases` is old behaviour (`r35`):** the base's blanket refused only the Add and Sub forms (the removed `e.elem_form != ElemForm::Subscript && !pointer_arithmetic_position(ctx)`).

## 4. Findings, with the probes behind them

### Finding 1. Blocking for a commit of this snapshot without C4: exit 3 from C

A `pure` application whose callee does not read through its pointer argument, given `p + c`, `&p[c]`, `a + c` or `g + c`, ends in "internal inconsistency … an element address as the pointer argument of a `pure` application (apply_node) reached lowering". The encoder builds the top node (encode.cpp:8674 to 8790); only `no_elem_addr_argument` (lower.cpp:2825) stands behind it.

Every e03 file starts with these six lines (HDR-E03), so the probe line is line 7:
```c
// <one comment line>
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int pick(const int *a, int i) { return i; }
CERASTES_PURE long long sum_to(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n)) CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n) CERASTES_DECREASES(n) { return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1]; }
int g[8];
```
Then:
```c
// e03d.c
void f04(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n && pick(p + 1, 0) == 0) { (void)p; }
// e03e.c
void f05(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n && pick(&p[1], 0) == 0) { (void)p; }
// e03f.c
void f06(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n) { CERASTES_CHECK(pick(p + 1, 0) == 0); }
// e03g.c (exit 3 in c23; c++20 rejects "the array `a` used as a value")
void f07(void) { int a[3] = {1, 2, 3}; CERASTES_CHECK(pick(a + 1, 0) == 0); (void)a; }
// e03k.c
void f12(void) { CERASTES_CHECK(pick(g + 1, 0) == 0); }
// e03m.c (the invariant is line 8)
int f14(int n) CERASTES_REQUIRES(0 <= n) { int a[3] = {1, 2, 3}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && pick(a + 1, 0) == 0)
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
  return a[0]; }
// e03n.c (exit 3 reported at line 7 only)
void f16(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n && pick(p + 0, 0) == 0) { (void)p; }
void f17(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n && pick(&p[0], 0) == 0) { (void)p; }
```
`pick(&p[0], 0)` (e03n line 8) is not determined by a run. By code the loud site exempts a Subscript with constant 0, so it would be built as a value with its null and bound rows.

### Finding 2. Should-fix, owner's decision: an annotation that is false in C verifies

The statement's "one object" is one block of the model. No wrong program verifies, because code comparisons across member blocks are reported; but a `check`, an invariant or a contract clause that C makes false is accepted. The structure-member case is firm (C 6.5.8; record 0028 item 16 says so). The matrix-row and element-member cases rest on a less clear reading of C.

```c
// k11a.c: exit 1, the check fails although C makes it true
#include <cerastes.h>
#include <stddef.h>
int g[8]; int h[4]; struct G { int x; int y; } gs;
void k11(void) { CERASTES_CHECK(&gs.x < &gs.y); }

// k11b.c: verified (same four header lines; line 5:)
void k11(void) { CERASTES_CHECK(!(&gs.x < &gs.y)); }
```
The next four share this header (lines 2 to 4):
```c
#include <cerastes.h>
#include <stddef.h>
struct G { int x; int y; }; struct G gs; int gm[2][3];
```
```c
// k11c.c: verified
int k11(void) { struct G s = {1, 2}; int *p = &s.x; int *q = &s.y; CERASTES_CHECK(!(p < q)); CERASTES_CHECK(!(q < p) && !(p <= q) && !(q <= p)); return s.x + s.y; }
// k11d.c: verified
int k11(struct G *s) CERASTES_REQUIRES(cerastes_owns(*s)) CERASTES_ENSURES(r, cerastes_owns(*s)) { int *p = &s->x; int *q = &s->y; CERASTES_CHECK(!(p < q)); return *p + 0 * *q; }
// k11e.c: verified (both functions)
int k11(void) { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; int *p = &m[0][1]; int *q = &m[1][0]; CERASTES_CHECK(!(p < q)); return *p + *q; }
int k12(void) { struct G v[2] = {{1, 2}, {3, 4}}; int *p = &v[0].y; int *q = &v[1].x; CERASTES_CHECK(!(p < q)); return *p + *q; }
// k11f.c: the only error is `overflow` at L5 (my body); the caller's precondition passes
int both(int *p, int *q) CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && !(p < q) && !(q < p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*q)) { return *p + *q; }
int caller(void) { struct G s = {1, 2}; return both(&s.x, &s.y); }
```
Either define the meaning as one block on the page and in the record, or leave the statement undecided across member blocks of one enclosing object.

### Finding 3. Should-fix: forms the record says stay refused are accepted

Record item 7 says an integer constant folded from addresses stays refused and names `&g[1] < &g[2]`. On this snapshot the verdict depends on whether the front end folds. Sound (the twins fail), but two verdicts for one expression by position and by mode, and no pin. edg-backend report 3 lists n09 and n11 as "E … stay refused"; the text that stopped them was check.cpp's blanket, which C1 removed. That the IL is unfolded when written alone follows from the code: the encoder refuses an ordering or a difference inside any folded constant.

All share lines 2 to 4:
```c
#include <cerastes.h>
#include <stddef.h>
int g[8]; int h[4]; struct G { int x; int y; } gs;
```
```c
// k07a.c: verified in both modes
void k07(void) { CERASTES_CHECK(&g[1] < &g[2]); }
// k07b.c: check fails
void k07(void) { CERASTES_CHECK(&g[2] < &g[1]); }
// k07c.c: c23 rejected, c++20 verified
void k07(int i) CERASTES_REQUIRES(0 <= i) { CERASTES_CHECK(0 <= i && &g[1] < &g[2]); }
// k07d.c: out-of-bounds
void k07(void) { CERASTES_CHECK(&g[1] < &g[9]); }
// k07e.c: c23 rejected at L6, c++20 verified
void k07(int n) CERASTES_REQUIRES(0 <= n) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && &g[1] < &g[2])
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; } }
// k07g.c: verified
void k07(void) { CERASTES_CHECK(g + 1 < g + 2); }
// k09a.c: verified
void k09(void) { CERASTES_CHECK(&g[3] - g == 3); }
// k09b.c: check fails
void k09(void) { CERASTES_CHECK(&g[3] - g == 4); }
// k09c.c: c23 rejected, c++20 verified
void k09(int i) CERASTES_REQUIRES(0 <= i) { CERASTES_CHECK(0 <= i && &g[3] - g == 3); }
```

### Finding 4. Should-fix: `&p[e]` as a value escapes question 515

It is accepted inside an element's index and inside a quantifier's trailing argument of a contract, where `p + 1` is refused. `contract_element_value` (encode.cpp:1840) has no `no_read` test; `new_pointer_form` (check.cpp:5801) excludes the Subscript form. Not unsound in the probes: the bound row is asserted and the caller evaluates the same term. In a `pure` function's own contract and in a function's `decreases`, only the encoder refuses it; that check.cpp has no rule behind is read, not run.

```c
// r20.c: accepted (the only error is my body's lifetime row)
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
void r20(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && p[(&p[1] == q) ? 1 : 2] == 0) { (void)p; (void)q; }
// r20b.c: same header; out-of-bounds at L5, so the row is asserted
void r20(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && p[(&p[9] == q) ? 1 : 2] == 0) { (void)p; (void)q; }
// c02_rej_positions.c line 39, the refused twin
void r19(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && p[(p + 1 == q) ? 1 : 2] == 0) { (void)p; (void)q; }
```
The next four share lines 2 to 4:
```c
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same(int i, const int *a, int n, int t) { return !(0 <= i && i < n) || a[i] >= t; }
```
```c
// r20c.c: accepted
void r20(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 3 && cerastes_forall(same, p, n, (&p[1] == q) ? 1 : 2)) { (void)p; (void)q; }
// r20d.c: rejected (question 515's text)
void r20(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 3 && cerastes_forall(same, p, n, (p + 1 == q) ? 1 : 2)) { (void)p; (void)q; }
// r20f.c: out-of-bounds at L5
void r20(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 3 && cerastes_live(q) && cerastes_forall(same, p, n, (&p[9] == q) ? 1 : 2)) { }
// r20g.c: `caller` verifies, `caller_wrong` fails its precondition at L7
int rd(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 3 && cerastes_live(q) && p[(&p[1] == q) ? 1 : 2] == 5) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_live(q) && r == 5) { return q == p + 1 ? p[1] : p[2]; }
int caller(void) { int a[4] = {0, 5, 6, 0}; int x = rd(a, a + 1, 4); CERASTES_CHECK(x == 5); return x; }
int caller_wrong(void) { int a[4] = {0, 5, 6, 0}; return rd(a, a + 2, 4); }
// r34.c: rejected by the encoder
int r34(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3) CERASTES_DECREASES((&p[1] == q) ? 1 : 2) { (void)p; (void)q; return 0; }
```
And `c03_rej_check_inv.c` line 32, rejected by the encoder:
```c
CERASTES_PURE bool pb7(const int *p, const int *q) CERASTES_REQUIRES(cerastes_reads_range(p, 3) && cerastes_reads_range(q, 3) && &p[1] != q) { return true; }
```

### Finding 5. Should-fix, fail closed: the invariant of `do … while (0)` takes the code's meaning

`do_once` (lower.cpp:27636) lowers the invariant with no mode and `annot_` unset. A false alarm, never unsound.
```c
// d01_once_inv.c: errors at L5 (pointer-comparison), L12 (out-of-bounds, overflow), L24 (pointer-comparison); once_read verifies
#include <cerastes.h>
int once_order(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_INVARIANT(!(p < q))
  do { a[0] = 1; } while (0);
  CERASTES_CHECK(q <= p);
  return a[0] + b[0];
}
int once_add(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n) CERASTES_ENSURES(r, cerastes_owns_range(p, n)) {
  int *q = p;
  CERASTES_INVARIANT(q != p + (n + 1))
  do { q = p; } while (0);
  return 0;
}
int once_read(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n) CERASTES_ENSURES(r, cerastes_owns_range(p, n)) {
  int *q = p;
  CERASTES_INVARIANT(*(q + 1) == *(q + 1))
  do { q = p; } while (0);
  return 0;
}
int once_diff(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_INVARIANT(q - p != 77)
  do { a[0] = 1; } while (0);
  return a[0] + b[0];
}
```

### Finding 6. Should-fix or note, fail closed: the value form over a pointer to structures is refused in a contract and a loop invariant

The refusals are record 0064's rules in check.cpp ("the element of a pointer to a structure in a contract other than the read of one of its members, `p[e].x`"); the text does not name the construct. It works in a `check`. il-analyst report 4 does not list it as not built; the staged `ptr_spec_offset_struct.c` expects it to verify. A difference of structure pointers in a contract cannot be bounded and always fails its overflow row.
```c
// s01_struct_values.c: rejected at L6
#include <cerastes.h>
struct P { int x; int y; };
struct P *at(struct P *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + i)
{ (void)n; return p + i; }

// s02_struct_inv.c: rejected at L9
#include <cerastes.h>
struct P { int x; int y; };
int walk(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  struct P *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && q == p + i)
  CERASTES_DECREASES(n - i)
  while (i < n) { q++; i++; }
  return 0;
}

// s03a.c: only L9 fails (out-of-bounds), as it should
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
int chk(void) {
  struct P v[3] = {{0, 0}, {0, 0}, {0, 0}}; struct P *p = v; struct P *q = v + 1;
  CERASTES_CHECK(q == p + 1);
  CERASTES_CHECK(p < q && q - p == 1);
  CERASTES_CHECK(q != p + 4);
  return v[0].x;
}

// s03b.c: overflow at L7 and L8 although p <= q is stated; L12 overflow and pointer-comparison
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
long ord(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_live(q) && p <= q)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && cerastes_live(q) && r == q - p)
{ (void)n; return q - p; }
long ord_wrong(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_live(q) && !(q < p))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && cerastes_live(q))
{ (void)n; return q - p; }
```

### Finding 7. Note, fail closed: the overflow row of a difference under `live` atoms

`b04_diff.c` in full (its line numbers are the ones in section 2):
```c
// audit C-a item 5: the pointer difference in an annotation. Marked lines must fail
#include <cerastes.h>
#include <stddef.h>

void req_no_order(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && q - p == 1)
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{ (void)p; (void)q; }

void req_order(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && q - p == 1)
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  CERASTES_CHECK(p < q);
}
void req_neg_order(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && !(q < p) && q - p >= 0)
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{ (void)p; (void)q; }

long ens_diff_bodiless(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q))
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && r == q - p);

long ens_diff_body(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q)
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && r == q - p)
{
  return q - p;
}
long ens_diff_wrong(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q)
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && r == q - p)
{
  return p - q;
}
void null_operand(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p))
{
  int *z = NULL;
  CERASTES_CHECK(z - z == 0);
  CERASTES_CHECK(p - z != 7);
}
void two_objects_check(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_CHECK(q - p != 12345);
  (void)p; (void)q;
}
void cond_guard(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && (p <= q ? q - p <= 4 : 1))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{ (void)p; (void)q; }
void caller_of_req_order(void) {
  int a[3] = {0, 0, 0}; int b[2] = {0, 0};
  req_order(a, a + 1);
  req_order(a, b);
  req_order(a + 1, a);
}
```
- L11, L27, L33, L51 are the contract's overflow rows: the false alarm question 522 addresses.
- **L29 is the CODE row of `return q - p;`.** It fails for the same reason and question 522 does not touch it.
- With a range atom the row is provable. `b05_diff_more.c` lines 12 to 18 verify:
```c
int in_range(int *p, int *q, int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && p <= q && q <= p + n && q - p == k)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == k)
{
  CERASTES_CHECK(0 <= k && k <= n);
  return (int)(q - p);
}
```

### Finding 8. Note: decision 0040 item 2's qualifier rule is not applied to a difference

`r - p` over `int *` and `const int *` passes the encoder and the checker. It is stopped only because its one-object row cannot be proved without a comparison the rule refuses.
```c
// t01b.c: overflow and pointer-comparison at L3 (the contract); never verified
#include <cerastes.h>
int *unconst(const int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(r, cerastes_live(p) && r - p == 0);
int f(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*q)) { int *w = unconst(q); return w == q; }
// t01e.c: the same outcome
#include <cerastes.h>
int *unconst(const int *p, int c) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(r, cerastes_live(p) && (c ? r - p == 0 : 1));
int f(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*q)) { int *w = unconst(q, 1); return w == q; }
```

### Findings 9 to 12 (notes)

9. `Builder::set_test_range_offset` (vir.h:1486) is public on the production Builder; only the self-test calls it. Once C3 removes the loud sites and the final refusal, a set hook would shift every range atom silently.
10. The element atom at a constant zero is now accepted as a plain range of one, through the Builder's zero drop:
```c
// z01.c: only L4 fails (out-of-bounds, permission)
#include <cerastes.h>
void set0(int *p) CERASTES_REQUIRES(cerastes_owns(p[0])) CERASTES_ENSURES(cerastes_owns(p[0]) && p[0] == 7) { p[0] = 7; }
void set1(int *p) CERASTES_REQUIRES(cerastes_owns(p[0])) CERASTES_ENSURES(cerastes_owns(p[0])) { p[1] = 7; }
int caller(void) { int a[2] = {1, 2}; set0(a); CERASTES_CHECK(a[0] == 7 && a[1] == 2); return a[0]; }
```
11. The snapshot is `src/` only: no file under tests/ and no doc page for the newly accepted forms. The diff adds no inhale, assume or axiom.
12. In a `check`, value forms and differences draw the code's `lifetime` rows and an ordering draws none (`b03` L46). The bodiless `ensures` of item 2:
```c
// a05_bodiless_ens.c: verified
#include <cerastes.h>

void claim(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q) && p < q);

int caller(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0};
  claim(a, b);
  CERASTES_CHECK(0 == 1);
  return a[0] + b[0];
}
```

### Item 8: what stands behind each encoder refusal

| Refusal | Behind it now |
|---|---|
| base not a parameter, row pointer (contract) | check.cpp:4815 to 4826; lowering backstop at lower.cpp:14194 |
| measure and `decreases` (`p ± i`, difference, ordering) | check.cpp `in_measure_` |
| pure body and own contract (`p ± i`, difference, ordering) | check.cpp `new_form_rules` |
| pure contract or body, function `decreases`: `&p[e]` as a value | nothing (read) |
| count, offset, index, trailing argument (contract) | check.cpp `in_count_` for `p ± i`, difference, ordering; nothing for `&p[e]` |
| index in a `check` or invariant | encoder only; the lowering would build it as code |
| read through `p ± i` (contract, invariant) | the encoder builds it; check.cpp:4228 refuses at the C line |
| integer constant folded from addresses | encoder only, and only where folded |
| pointer argument `p + c` | check.cpp texts for readers; the loud site for non-readers |
| `p - c` and a negative constant as argument | encoder only |
| atom at an offset | the final refusal (encode.cpp:17305 to 17319), then the loud sites |
| null constant operand | encoder for an ordering; checker for a difference |

### Messages not in source terms

- A quantifier over `p + 1` reports first at the `pure` function's line, then "a quantifier whose body has no element read indexed by the bound variable".
- `cerastes_old(*(p + 1))` is called "`old` of a pointer value formed by arithmetic" (check.cpp:4074); that rule will also refuse the element read item 7 promises.
- `p + -1` is "forms the address of an element …", with no spelling.
- C++ prints "the index of "a" has type "char"" for a `bool` index.
- Homes such as "(record 0062 item 4: M4.5e2)" now surface from check.cpp and are stale.

## 5. Question 522: dropping the difference's overflow row in an annotation

**Nothing false about a real execution becomes provable by dropping it**, because dropping a row adds no assumption, and on the supported LP64 targets no object has more than PTRDIFF_MAX elements. But the lowering leans on "every integer-typed value lies in its type because its own row was asserted", and the difference would be the one node without that. What I think goes wrong, from the code (none of it run):

1. **A new route to exit 3: the difference as a `pure` application's argument.**
   - The callee's parameter range is an `internal` row at every application: "internal check: an argument of the application of `g` is a value of its parameter's type" (lower.cpp:29146 to 29150). It is asserted in f__wf, in a `check` and in an invariant (29323, 29424, 29494).
   - The comment at 29127 gives its premise: "they follow from the argument's own obligations". Today the difference's overflow row is asserted first and Silicon assumes it, so the internal row passes. Without it the internal row fails whenever nothing bounds the difference.
   - The encoder and the checker accept the form: `application()` encodes an integer argument with no `no_read` (encode.cpp:8770 to 8780), and check.cpp's `apply` has no rule on it.

2. **The false alarm only moves for the commonest idioms.**
   - `q - p == n` with a `size_t` (or any unsigned) `n`: C converts the difference to unsigned, and `convert` asserts `0 <= v <= ULONG_MAX` (lower.cpp:14662 to 14672). The upper bound is exactly what nothing proves.
   - `(q - p) + 1`, `(q - p) * k`: the result's own overflow row (14517 to 14532).
   - `(int)(q - p)`: the conversion row (14650 to 14657).
   - The code's row stays: `return q - p;` at `b04` L29 still fails, so the natural `long dist(p, q) requires(p <= q) ensures(r == q - p) { return q - p; }` still does not verify.

3. **Consumers with no check of their own pass an out-of-type value on silently.**
   - a conversion to a type that contains `long`, such as `(long long)(q - p)` (14636 to 14639: "every source value is a target value");
   - unary minus, whose row is only `a != LONG_MIN` (14349 to 14354);
   - `~` (no row, 14364 to 14375);
   - `/` and `%`, whose row is only `!(a == MIN && b == -1)` (14535 to 14551);
   - `>>` (no row on the left operand).

4. **`(q - p) & m` would wrap.** The prelude's `c_and_64` and its siblings "read the low N bits of their arguments" (prelude.h:24 to 31), while a constant mask is rewritten as an exact remainder (14606 to 14622). Two meanings for one operator, in a tool that does not wrap. Only in model states with an impossibly long block.

5. **Positions.** The invariant of `do … while (0)` is lowered as code (finding 5) and would keep the row; a `check` would drop it while `assert` keeps it.

6. **Expectations.** `e2c1_diff_unordered_fail` and the staged `ptr_spec_diff_no_order.c` family count the overflow row.

What I would do instead, in order of preference:
- **Tell the model the bound and keep the row everywhere.** State `len` at most PTRDIFF_MAX where a block is created or in the pointer's shape, with a decision record. The row then proves itself in annotations and in code (`b04` L29 too), the internal row keeps its premise, and items 2 to 4 do not arise.
- **If the row is dropped, drop it only where the difference is a direct operand of a comparison with a signed operand of the same or a wider type**; keep a user row (never an internal one) everywhere else.

## 6. Not determined (the box went down), with the exact probes

1. **The rejection corpus.** Run in lane audit: `python3 scripts/rejections.py build/audit-C-a/rej.txt`, then diff the result against `~/cerastes-e1e2/base/build/e2s3-rejected-base.txt` on the host. Every changed line should be a form item 7 lifts or finding 1's exit 3 (the script fails and lists the runs on any exit 3).
2. **Value precision of a folded original** (`q05_510_values.c`; `ok1` to `ok6` must verify, L12 to L17 must fail):
```c
// audit C-a item 7 (question 510): the VALUE read from a folded address constant's original expression
#include <cerastes.h>
int g[8];
int gm[2][3];
struct G { int x; int a[4]; int y; } gs;
int ok1(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q == &g[1] + 1); return 0; }
int ok2(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q == (g + 3) - 1); return 0; }
int ok3(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q == 1 + g + 1); return 0; }
int ok4(int i) CERASTES_REQUIRES(0 <= i) { int *r = &gm[1][1]; CERASTES_CHECK(0 <= i && r == gm[1] + 1); return 0; }
int ok5(int i) CERASTES_REQUIRES(0 <= i) { int *r = &gs.a[1]; CERASTES_CHECK(0 <= i && r == gs.a + 1); return 0; }
int ok6(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q - (g + 1) == 1 && g + 1 < q && !(q <= g + 1)); return 0; }
int w1(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q == &g[1] + 2); return 0; }
int w2(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q == (g + 3) - 2); return 0; }
int w3(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q == 1 + g + 2); return 0; }
int w4(int i) CERASTES_REQUIRES(0 <= i) { int *r = &gm[0][1]; CERASTES_CHECK(0 <= i && r == gm[1] + 1); return 0; }
int w5(int i) CERASTES_REQUIRES(0 <= i) { int *r = &gs.a[2]; CERASTES_CHECK(0 <= i && r == gs.a + 1); return 0; }
int w6(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q - (g + 1) == 2); return 0; }
```
3. **Question 522's shapes.** On this snapshot I expect a user `overflow` row at each contract and no exit 3; after 522, exit 3 at `f` and `g` unless handled, a `conversion` error at `h`, an `overflow` at `k`, and silence at `m`:
```c
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE long twice(long d) { return d; }
void f(int *p, int *q) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && twice(q - p) >= 0) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { }
void g(int *p, int *q) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { CERASTES_CHECK(twice(q - p) >= 0); }
void h(int *p, int *q, size_t n) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && q - p == n) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { (void)n; }
void k(int *p, int *q, long n) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && (q - p) + 1 == n) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { (void)n; }
void m(int *p, int *q, long n) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && -(q - p) <= n && ((q - p) & n) >= 0 && (q - p) / 2 <= n) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { (void)n; }
```
4. **Four single-line probes**, each after `#include <cerastes.h>`:
   - `pick(&p[0], 0)` alone (e03n line 8, with HDR-E03).
   - c23 on `int b18(int *p, int n, int *q) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2 && &*p + 1 != q) { (void)p; (void)q; return n; }` (inferred accepted: no rejection was listed at that line of `c01`).
   - `int g[8]; void k(int i) CERASTES_REQUIRES(0 <= i) { CERASTES_CHECK(&g[1] < &g[2] && 0 <= i); }` (the first-conjunct spelling of finding 3).
   - `void e(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 0u, n)) CERASTES_ENSURES(cerastes_owns_range(p, n)) { (void)p; }` (code says it pairs and verifies).
5. **The state of my interrupted cleanup** (below).

## 7. Staged tests that will fail for authoring reasons

- `ptr_spec_diff_value.c`: `overflow` at L10 and L18 (finding 7).
- `ptr_spec_order_check_no_leak_wrong.c`: no `pointer-comparison` at L17, because Silicon assumes the failed check before it; L30 reports.
- `ptr_spec_check_add_wrong.c`: C++ rejects `(void)a;` of an array.
- `ptr_spec_diff_no_order.c`: also prints `overflow` at L10 and `lifetime` at L15.
- `ptr_spec_check_index_diff*.c`: rejected, as the record's later text says.
- `ptr_spec_reject_global_null_c.c`: the tag is `array_address_null_test`.

## 8. Lane state and deviations

- **On the box** (`~/cerastes-e1e2/audit/build/audit-C-a/`): the 98 sources, `run.sh`, `runpc.sh`, outputs `out1` to `out7` and `outpc`, `partC/` and `vpr-mixed/`.
- **Stray files, cleaned:** my first two batches wrote 22 `.vpr`/`.map` files into the lane's root (`--keep-vpr` defaults to the working directory). I moved them to `vpr-mixed/`; `git status --short` was empty afterwards and after every later batch.
- **Interrupted cleanup, state unknown:** I started `rm -rf regen vir` in the probe directory (about 350 MB together) and the connection was reset. The trees may be gone or partial. They are reproduced by `python3 scripts/regen_vpr.py --out build/audit-C-a/regen` and `build/cerastes-vir-selftest build/audit-C-a/vir`.
- **Other lanes:** I read `edg/build/e2s3-base-regen` and `base/build/e2s3-base/vir` from the host, read-only.
- **Host temp file:** one in the box's `/tmp`, removed in the same command.
- Nothing was written to any worktree; no process of mine is left.

## 9. Not read

encode.cpp outside the diff and the functions named in this report (in particular `pointer_ordering`'s body, `count_expr_ok`, `invariant_atom`, and the rest of `forall_site`); the lowering's `call` and `ret` bodies, `obligation_clause`, `full_expr`, `mask_rewrite` and every range consumer (C-b's); check.cpp's `measure`, `forall_shape` and `pure_body_rules`; prelude.cpp's function bodies (only prelude.h's description); the bodies of the cases in `selftest_cases43.inc`; record 0065 from item 12 on; the earlier audit reports beyond a grep.

