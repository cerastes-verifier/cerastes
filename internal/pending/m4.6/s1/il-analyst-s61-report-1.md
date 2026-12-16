# il-analyst-s61 report 1: spikes S61 (a) to (e), Silicon in emitted form

Date 2026-12-15 (run.sh prints UTC). Everything is under `build/m4.6/s1/s61/`; the fixtures for the test-mutator are
`s61/fixtures/s61_*.vpr` (72 finished files, `// expect:` lines patched from the runs; no `inhale`/`assume`; every
function has a `decreases`), the generators (`lib.py gen_a.py gen_a2.py gen_b.py gen_c.py gen_c2.py gen_d.py gen_e.py`,
`gen_all.sh` regenerates all), `finalize.py` (runs every fixture, patches the expect lines), `results.json` (verdict and
wall time of the last full pass), `runs.log` (every run), `str_fz.vpr` / `str_fz_uchar.vpr`. [R]

**Commands run [R].** One Silicon at a time, the briefing's pinned tools of the MAIN checkout read-only: `java17 -Xss128m -jar
<main>/third_party/silicon/target/scala-2.13/silicon.jar --z3Exe <main>/build/tools/z3-4.16.0-x64-glibc-2.39/bin/z3
--numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 file.vpr` (`s61/run.sh`; no fixture declares a predicate, so no
`--exhaleMode=2`). Wall times include JVM start (about 2.3 s of the 2.5 to 3 s of the small ones). Machine load average at the
runs: 0.8 to 3.6 (the EDG build ran at the start; one burst at 7). Emitted-style reference: the worktree's own
`build/cerastes` through the `silicon_timeout` hook (`s61/emit.sh`, files in `s61/emit2/`); for every shape I compared, today's
build prints the same Viper as the main checkout's Dec 6 binary (rd.c, up.c, heap.c, gr.c, mi.c: byte-identical to `emit/`). The
fixtures are HAND-EMITTED in that style (the encoder cannot print the string atom yet): not produced by the tool, not run
through `lint_viper.py` (no position maps), like the S45/S46 fixtures.

## Outcome in one paragraph

(a) PASS, within twice the spike's times; (b) PASS, 256 bytes in 17 s with plain per-cell value rows, no quantified-sequence
fallback needed; (c) PASS for strlen, memcpy, memset, strcpy, strcmp, memcmp and the callers, **but only with a form the plan did not
foresee for the recursive helper** (below: the helper carries its own two-way `ensures`; the lemma route of item 16 and the
loop-invariant route do NOT finish: > 590 s and > 110 s); (d) PASS; (e) **OUTSIDE THE TABLE, STOP**: item 17's rows verify the
loop only if the load row of a pointer read from memory is changed; as written, `argv[i] != NULL` fails at
`(t != null) ==> perm(lvloc(block_of(t)).lv) > none` (permission). One variant that does verify is given (`ARGV_LIVE`); the
orchestrator decides. Four things the record text needs (section "Findings that change the rules").

## S61 (a): the atoms [R]

| fixture | outcome | s | table row |
|---|---|---|---|
| s61_a_strlen (index form, bound row, `res == sl`) | verified | 2.9 (spike s2a_callee 3.0) | items 3, 5 |
| s61_a_strlen_uchar (v_uchar, 0..255) | verified | 2.9 | item 5 (unsigned char) |
| s61_a_callers (pass-through (ii), `p + i` (ii), local array (iii), range parameter + offset (iii), 5 methods) | verified | 5.5 (s2a_all 3.9, s2ap_all 4.4) | item 6, 7 |
| s61_a_callers_uchar (+ `str_fz_uchar`) | verified | 4.5 | item 7 per field |
| s61_a_upcase (owned atom, two loop invariants, restated rows) | verified | 3.0 (s2a_upcase 2.7) | item 3/5 owned atom: built (583's first option stands) |
| s61_a_upcase_caller (`upcase(buf)`; then `buf[3] == 0` and `strlen(buf) == 3` from the restated rows alone) | verified | 5.2 | owned atom at a call |
| twins (each fails at the mapped row): `_strlen_vacuity_fail` L104, `_strlen_wronglen_fail` (`res == sl+1`) L103, `_upcase_zero_fail` (stored zero: invariant not preserved) L78, `_upcase_term_fail` (moved terminator: restated `s[sl]==0`) L127, `_caller_noterm_fail` (no terminator: the exists row) L176, `_caller_wronglen_fail` L194, `_caller_wrongghost_fail` (ghost forced to 2: terminator row) L190, `_caller_offset_past_fail` (`i <= sl` row, alone) L150, `_caller_range_m1_fail` (m >= 1: exists row) L161, `_caller_vacuity_fail` (4 `assert false`), `_upcase_vacuity_fail`, `_upcase_caller_wronglen_fail`, `_upcase_caller_vacuity_fail` | each 1 error except the 4-fold vacuity | 2.8 to 5.3 | items 3 to 7: twins fail at mapped rows |

Verdict row of the plan: "verify within twice the spike's times, twins fail at mapped rows -> items 3 to 7" holds. The owned atom is
NOT the failing one: it verifies. [R]

**Exact texts the encoder prints (copy from `fixtures/s61_a_strlen.vpr` lines 33 to 60, `s61_a_callers.vpr` lines 282 ff.):**
- Signature: `method f_strlen__0(p_s__0: Ref, sl_s__0: Int, amt_0: Perm) returns (res: Int)`: real parameters, then the ghost
  formals `sl_<param>__<k>` in parameter order, then the amounts.
- `requires` (read atom, in this order): amount row `(none < amt_0) && (amt_0 < write)`; the pointer parameter's shape row
  `(p == null) || (...)`; **bound row** `(0 <= sl_s__0) && ((sl_s__0 + 1) <= 18446744073709551615)`; then the range atom of count
  `(sl_s__0 + 1)` exactly as an `owns/reads_range` atom prints with a count term: `p != null`, the shape row again, `0 <= (sl_s__0 + 1)`,
  `(offset_of(p) + (sl_s__0 + 1)) <= len(block_of(p))`, the quantified `acc(v_schar, amt_0)`, `acc(d_schar, amt_0)`, flag, type range
  (`-128 .. 127`), `acc(lvloc(block_of(p)).lv, amt_0)`; then the two value rows
  `loc(block_of(p), offset_of(p) + sl_s__0).v_schar == 0` and
  `forall k: Int :: { loc(block_of(p), k) } ((offset_of(p) <= k) && (k < (offset_of(p) + sl_s__0))) ==> loc(block_of(p), k).v_schar != 0`.
- `ensures` (read atom): result range, then the same range atom rows WITHOUT the bound row and WITHOUT the two value rows. The owned atom:
  cells whole (no amount), liveness `acc(lvloc(...).lv, amt_0)`, and the two value rows restated (`s61_a_upcase.vpr`).
- Loop of an index read: `while (true)` with the break form the emitted `rd.c` has; frame rows exactly `rd.vpr`'s (type-range row of the
  counter, `kl` liveness row, the two `acc` rows at the amount, `old[lh_0](d) ==> d`, `d ==> range`, `v == old[lh_0](v)`), the user's
  `((i <= sl) ? 1 : 0) != 0` and the measure row `... ==> (!(((sl - i) < 0) || (SIZE_MAX < (sl - i))))`, `decreases sl_s__0 - v_i__1`.
  The owned atom's loop (upcase) has no `v == old` row; the user's two invariants are `forall k in [off, off+i): v != 0` and
  `forall k in [off+i, off+sl+1): v == old(v)` (unlabeled `old`, 0065 item 14).
- **The call rows** (case (iii), local array, `s61_a_callers.vpr` lines 325 to 343), in order:
  `assert exists k: Int :: { loc(block_of(t__4), k) } (offset_of(t__4) <= k) && (k < 4) && (loc(block_of(t__4), k).v_schar == 0)`;
  `t__5 := str_fz(block_of(t__4), offset_of(t__4), 4) - offset_of(t__4)` (`4` = that object's end; for a range parameter
  `offset_of(p_buf__0) + p_m__1`; for a heap block `len(block_of(t))`); then `assert (0 <= t__5) && ((t__5 + 1) <= 18446744073709551615)`,
  the range rows over `(t__5 + 1)` as for any range call (wf conjunction, perm-none row, liveness row, `t__6 := <min of the first cell's two
  permissions and the liveness> / 2`, `none < t__6`, `t__6 < write`, the quantified `acc` rows at `t__6`, the flag row, the `d ==> range` row,
  `perm(lv) >= t__6`), then the two value rows over the ghost `t__5` (`... .v_schar == 0` at `offset + t__5`, and the non-zero forall), then
  `t__7 := f_strlen__0(t__4, t__5, t__6)`. Case (ii): `t__1 := sl_s__0` (pass-through) or, at an offset, `assert (0 <= v_i__1) && (v_i__1 <= sl_s__0)`
  then `t__1 := sl_s__0 - v_i__1`, after the pointer-arithmetic row `!(((offset_of(v_s) + v_i) < 0) || (len(block_of(v_s)) < (offset_of(v_s) + v_i)))`.
  Owned atom at a call (`call_rows_owned`, `lib.py`): lent liveness `perm(lvloc(block_of(t)).lv) / 2`, cells asserted whole.
- **`str_fz`**: `build/m4.6/s1/s61/str_fz.vpr` (alone, 12 lines; the spike's `fz` renamed, field `v_schar`). **Per field**: its text depends on
  the cell field (`v_schar` for plain `char` and `signed char`, `v_uchar` for `unsigned char`). I propose one fixed block per field, printed only
  when a case (iii) call on that field exists: `str_fz` (v_schar) and `str_fz_uchar` (`str_fz_uchar.vpr`, identical but `v_uchar`; recursive call
  and `decreases` renamed). (`str_fz_schar` would be the more systematic name; the fixtures use `str_fz`, say if the owner wants the other.)

## S61 (b): read-only static storage [R]

| fixture | outcome | s | table row |
|---|---|---|---|
| s61_b_chain (`"Hello, world!"` 13+1 bytes, main -> f -> g, g reads `p[1]`, strlen ghost 13) | verified | 4.1 | items 8 to 10 |
| s61_b_scale16 / scale64 / scale256 (same program, 16, 64, 256 bytes + terminator, per-cell value rows) | verified | 4.1 / 5.2 / **16.6** | 64 bytes within 30 s: items 8 to 10 as written; no fallback; 256 bytes in 17 s, so no "listed limit" |
| s61_b_index (`h(i) = "Hello, world!"[i]`, `0 <= i < 13`, `ensures r > 0`, bound row `0 <= i && i < 14`) | verified (Z3 does the case split over 13 rows) | 4.1 | item 10 |
| s61_b_highbyte (bytes 195 169 99 97 102 233: cell values -61 -87 99 97 102 -23) | verified | 3.7 | P93 note: byte b >= 128 is the cell value b - 256 |
| s61_b_overlap (`"abc"` beside `"bc"`, `write / 3` each, both read) | verified | 3.1 | item 8 |
| s61_b_overlap_eq_fail (`p + 1 == q`) L115, s61_b_overlap_ne_fail (`p + 1 != q`) L115 | **both fail**, as required | 3.2 | neither proved nor refuted |
| s61_b_write_fail (`p[0] = 'x'`: the row `perm(v) == write && perm(d) == write` fails: permission) | fails L115 | 3.4 | item 8 |
| s61_b_table (`static const int T[8]`, `get(i)` at a variable index, `1 <= r <= 9`; GB block at `write / 2`) | verified | 2.5 | item 11 (b) |
| twins: `_chain_vacuity_fail`, `_chain_wronglen_fail`, `_chain_embedded_zero_fail` (zero at byte 5: the non-zero row at the call), `_scale64_zero_fail` (zero at 40), `_index_loose_fail` (`i < 14`: reads the terminator), `_overlap_vacuity_fail`, `_highbyte_vacuity_fail`, `_table_vacuity_fail`, `_table_claim_fail` (`2 <= r` is false for T[1]), `_table_loose_fail` (`i < 9`: bound row of the block) | 1 error each | 2.6 to 5.0 | |

All rows of the plan's (b) row hold: no quantified-sequence fallback and no bodiless per-block method is needed. [R]

**Exact texts** (`fixtures/s61_b_chain.vpr`):
- Declaration, inside `domain Block`, no axiom: `function LIT_1(): Ref` (line 21; `s61_b_table` also has `unique function GB_T__0(): Block`).
- Facts (one pure row, the first `ensures` of `program_start` and the first `requires` of every holder, before the amount rows):
  `((LIT_1() == loc(block_of(LIT_1()), offset_of(LIT_1()))) && (0 <= offset_of(LIT_1()))) && (((offset_of(LIT_1()) + 14) <= len(block_of(LIT_1()))) && (lvloc(block_of(LIT_1())) == loc(block_of(LIT_1()), (-2))))`.
- The implicit read atom (identical in `program_start`'s `ensures`, and in each holder's `requires` and `ensures`): quantified
  `acc(loc(block_of(LIT_1()), k).v_schar, write / 2)`, the same for `d_schar`, the flag row `loc(...).d_schar`, then ONE row per byte,
  `loc(block_of(LIT_1()), offset_of(LIT_1()) + j).v_schar == <signed byte>` for j = 0 .. 13 (the terminator `== 0` last), then
  `acc(lvloc(block_of(LIT_1())).lv, write / 2)`. The share is `write / (L + 1)`, L = number of literal blocks (`write / 3` with two).
- `program_start()` stays a bodiless trusted method (`// cerastes:trusted-contract ...`); `main` calls it first and, before each call into a
  holder, asserts the shares (`assert forall ... acc(..., write / 2)` x2 and `assert perm(lvloc(block_of(LIT_1())).lv) >= write / 2`).
- A literal read: `v_p__0 := LIT_1()`, the load row `(v_p != null) ==> ((perm(lv) > none) || (lvloc(block_of(v_p)) == lvloc(block_of(LIT_1()))))`
  (the literal block's disjunct, as a global's `|| lvloc(...) == lvloc(GB_g())`), the place rows, then the bound row `0 <= i && i < 14`
  for a variable index.
- Case (i) call: `t__1 := 13` (constant), then the call rows above; the value rows become provable from the byte rows (Z3 enumerates).

## S61 (c): the library [R]

Bodies in index form over plain char (signed cell), contracts exactly item 14, `void *` read as `char *`. Quantified rows are the two-binder
form of 0061 item 6 (`forall q0, q1 :: { loc(block_of(a), q0), loc(block_of(b), q1) } (...q1 == off_b + (q0 - off_a)) ==> a[q0] == b[q1]`).

| fixture | outcome | s | note |
|---|---|---|---|
| s61_c_memcpy (must_init dest, `byte_same` ensures, `r == dest`; loop invariant `forall(byte_same, dest, src, i)` plus the FLAG row of 0042) | verified | 4.5 | the FLAG row `forall k in [off, off+i): d` is needed after `i <= n` in the invariant list (before it: "contract not well-formed") |
| s61_c_memset (`-128 <= c <= 255`; byte = `c_rem(c, 256)`, +256 if negative, -256 if > 127; `forall k: s[k] == (c > 127 ? c - 256 : c)`) | verified for every c in range | 3.6 | symbolic c: the whole range -128 .. 255 at once |
| s61_c_memset_range_fail (without the requires) | fails L126 | 4.1 | c = -129 |
| s61_c_strcpy (`string(src)`, `owns_range(dst, sl + 1)` must_init; `forall(byte_same, dst, src, sl+1)`, `r == dst`) | verified | 5.9 | |
| s61_c_memcmp (loop, unsigned order by arithmetic, `(r == 0) == pf___vlibc_bytes_equal__0(s1, s2, 0, n)`) | verified | 13.5 | **helper with its own two-way ensures** |
| s61_c_strcmp (both strings, the conjunction `sl1 == sl2 && bytes_equal(..., sl1)`) | verified | 17.2 | the helper's second range is well formed under the left conjunct: the guarded clause IS well formed; the helper does NOT need both lengths |
| s61_c_memcpy_test (ports.md `test()`: `buffer1[7] = "Hello!"`, `memcpy(buffer2, buffer1, 7)`, `buffer2[5] == '!'`) | verified | 7.0 | |
| s61_c_strcpy_strlen (`strcpy(dst, src)` then `strlen(dst) == 3`, with the user's `CERASTES_CHECK(dst[3] == 0)`) | verified | 16.8 | needs the check, see findings |
| twins: `_memcpy_zero_fail` (stores 0) L112, `_memset_off_fail` L102, `_strcpy_nonzero_fail` (terminator store of 1) L167, `_memcmp_noeq_fail` (loop does not stop at a difference) L141, `_strcmp_noeq_fail` (2 errors L143, L144), `_memcpy_test_wrong_fail`, `_strcpy_strlen_wrong_fail` 22.2 s, `_strcpy_strlen_nohint_fail` **46.2 s**, vacuity twins (`_memcpy`, `_memset`, `_strcpy`, `_memcmp`, `_memcpy_test`, `_strcpy_strlen`) and `_strcmp_vacuity_fail` **96.9 s** | each fails at its row | 3.5 to 97 | the two slow failing twins are listed so the test-mutator can give them a timeout line or drop them |

`strlen` is S61 (a)'s fixture; `strlen` after `strcpy` is above.

**The helper `__vlibc_bytes_equal` (finding, not in the plan).** Item 14 makes it recursive from the front. What I measured [R]:
1. The helper alone (a `pf_` function, minimal shape, wildcard reads): verifies, 3 s. One application in an `ensures`: 3 s.
2. Record 0074 item 16's lemma route: lemma `bytes_equal_all` (all equal => helper) and lemma `bytes_differ` (a differing index => not helper)
   each verify in about 7 s (`scratch/l1.vpr`, `scratch/l3.vpr`) **only if the recursive call lends HALF the amounts** (`amt_0 / 2`): with the full
   amounts the callee's ensures give back permissions without values and the induction loses the cell values (hang or "might not hold").
   A single `iff` lemma (`helper == forall`) did not finish in 195 s (scratch/lem1.vpr, killed). **memcmp with the two lemma calls: not finished
   in 590 s** (scratch/memcmp_long.log); with the loop split into a helper method: not finished in 180 s; without the final `be` relation
   the same bodies take 31 to 35 s: the cost is the helper's value in the postcondition after loops/calls (snapshots).
3. The loop-invariant route `be(0,n) == be(i,n)` (one-step unfolding, no lemma): the invariant alone takes 52 s (`scratch/mci_nobe.vpr`), the
   full memcmp did not finish in 110 s.
4. **What works: the helper carries its own two-way ensures**, proved by its own recursion in 2.8 s:
   `ensures result ==> forall(byte_same, a, b)` over `[i, n)` and `ensures forall(...) ==> result` (`scratch/hens.vpr`, `gen_c.helpers_ens`).
   With these, memcmp (13.5 s) and strcmp (17.2 s) verify with **no lemma and no ghost call**. In C that is two `CERASTES_ENSURES` clauses of the
   `pure` helper with `cerastes_forall` as an operand of `==>`: record 0062 item 3 says a `cerastes_forall` may stand in a `pure` function's
   ensures; whether it may be an operand of `==>` is UNCLEAR (not tested through the encoder).
   Consequence for item 14's text: the helper needs those two ensures (plain `ensures` clauses in the shim header); item 15's `src/string.c` needs no lemma.

## S61 (d): the heap [R]

| fixture | outcome | s |
|---|---|---|
| s61_d_calloc_strlen (`calloc(n, 1)` n-slot block with the zero row, `strlen(p)` via `str_fz(block, off, len(block)) - off`, result 0, `free(p)`) | verified | 3.7 |
| s61_d_malloc_strlen_fail (same without the zero line: 3 errors: the exists row L170, the flag row L181, the result L188) | fails | 4.0 |
| `_wrong_fail`, `_vacuity_fail` | fail | 3.4, 3.7 |

Outcome row: verifies -> item 16 (calloc's zero line stays in the plan; question 582's first option). The trusted `calloc` view is today's
emitted `malloc` view with `v_int -> v_schar`, type range -128..127, plus ONE `ensures` row
`(!(res == null)) ==> (forall k: Int :: { loc(block_of(res), k) } ((0 <= k) && (k < p_n__0)) ==> (loc(block_of(res), k).d_schar && (loc(block_of(res), k).v_schar == 0)))`
(`fixtures/s61_d_calloc_strlen.vpr`, `f_calloc__2`). `free`'s length-generic view as emitted today. Note: today's build still refuses
`calloc` of a count (`unsupported_expression ... M8`), so the view is hand-adapted from `malloc(n * sizeof(int))`. [R]

## S61 (e): the entry [R] -- OUTSIDE THE TABLE: STOP

| fixture | outcome | s |
|---|---|---|
| s61_e_main_loadrow_fail (item 17's rows exactly; loop counting non-null `argv[i]`, invariant `count == i`) | **FAILS** at L89: `Assertion t__0 != null ==> perm(lvloc(block_of(t__0)).lv) > none` (the load row of a pointer read from memory; permission) | 2.8 |
| s61_e_main_argvlive (variant) | verified | 2.9 |
| s61_e_main_argvlive_read_fail (`argv[0][0]` under `if (argc > 0)`) | fails L112..L114: the liveness row, the bound row and `perm(cell.v) > none` of `argv[0][0]` (3 errors; permission) | 2.9 |
| s61_e_main_argvlive_nonnull_fail (program_start without the non-null row) L81 / `_vacuity_fail` L105 | fail | 3.0, 2.9 |

The plan's row: "the loop verifies and the read fails permission -> item 17; else stop and ask". The read fails; **the loop does not**, because the
encoder's load rule demands the liveness of whatever a loaded non-null pointer points to, and item 17 says nothing is held about it.
Without that one row (my scratch `s61_e_main_nolive_row`, not shipped: unsound as a rule) the loop verifies in 2.6 s. Options, for the orchestrator:
- **A (tested, verifies).** A pure domain function `function ARGV_LIVE(b: Block): Bool` (no body, no axiom, in `domain Block`), one more
  `ensures` row of `program_start`: `forall k: Int :: { loc(block_of(argv), k) } ((offset_of(argv) <= k) && (k < (offset_of(argv) + argc))) ==> ARGV_LIVE(block_of(loc(block_of(argv), k).v_ptr_schar))`,
  carried as a loop invariant like any value row, and the load row of a loaded pointer gains the disjunct
  `|| ARGV_LIVE(block_of(t))` (as a global's block has `|| lvloc(block_of(t)) == lvloc(GB_g())`). Pure: it grants no cell permission, so
  `argv[i][0]` still fails permission. Needs a lint rule for the new domain function and the disjunct.
- B (tested, fails): `program_start` hands `write / (argc + 1)` of the liveness cell of each `argv[i]`'s block (the literals' device) as a
  quantified `acc`: Silicon refuses: "Quantified resource lvloc(block_of(loc(block_of(p_argv__1), k).v_ptr_schar)).lv might not be injective"
  (distinct argv[i] may share a block). Not usable.
- C: waive the load row for a pointer used only in a null comparison (an encoder rule change for all loads: not mine to judge).
- D: refuse a loop that loads `argv[i]` (then item 17's loop is not a test).
Other rows of item 17 verify as written: `0 <= argc`, the `write / 2` read share of `argv[0 .. argc]` with flags (`v_ptr_schar/d_ptr_schar`, the
`(v == null) || wf(v)` row per cell), liveness, `argv[argc] == null`, each `argv[i]` below argc non-null (the check `count == argc` fails without
that row). Exact rows: `fixtures/s61_e_main_argvlive.vpr` lines 33 to 48 (`program_start(p_argc__0: Int, p_argv__1: Ref)`, trusted, bodiless).

## Findings that change the rules (for record 0075)

1. **Item 14's helper needs its own two-way `ensures`** (section S61 (c)); lemma and invariant routes are impractically slow here.
   Lemma calls must lend half (any recursive lemma on ranges): the full-amount lend loses the values.
2. **Item 6 case (iii)'s existential row** (`exists k in [off, end): e[k] == 0`) is proved by Silicon only if a ground term of the witness cell
   exists in the proof (a store, a read, an assertion that mentions it). It holds for a local array filled by stores, for a `calloc` block with the
   zero line (s61_d: verified), for a range parameter with `buf[m-1] == 0`. It FAILS (46 s) when the zero is known only through a quantified fact
   (after `strcpy`, `memset`): the user must write `CERASTES_CHECK(dst[3] == 0)` (or any read of the cell). So the message "the buffer passed as a
   string is not shown to hold a terminator" is the right text, and the tutorial/test for `strlen` after `strcpy` needs the check
   (`s61_c_strcpy_strlen`, `_nohint_fail`). [R]
3. **Item 17**: the load row (section (e)).
4. **Plain char literal bytes**: value rows of bytes >= 128 are `b - 256` (s61_b_highbyte).
5. Item 3/5 as written are sound for the read atom's missing restated rows: the callee's `ensures` carries only permissions, the caller keeps
   `1 - amt/2` of every cell, and every caller I wrote (including the owned-atom caller and `memcpy_test`) learned the values it needed. [R]

## Not done / not checked

- `__wf` methods of the string functions (only `tail`'s), the encoder's real map and lint: not run. The `cerastes_forall` quantifiers are
  hand-written two-binder rows; the emitted ones also carry the class rows of 0061 item 6 (extra rows would cost more time than I measured).
- A `const char` global array decaying to a string parameter (item 11 + case (iii)), strlen of a literal at a constant offset (`"abc" + 1`),
  more than two literals, `unsigned char` literals and `memcmp`/`memset` over `unsigned char`: not run.
- The `iff` lemma with halved lends, lemma-based memcmp with a longer timeout than 590 s, `--exhaleMode` variants beyond one probe
  (exhaleMode=2 on mci_nobe: 46 s against 52 s): not run.
- The lemma-form fixtures are not shipped (they do not finish); their generators (`gen_c.lemma_eq_all`, `lemma_differ`) and the verified lemma files
  `scratch/l1.vpr`, `scratch/l3.vpr` are kept. memcmp_split and `s61_c_memcmp_inv` are scratch only.
- macOS and the C++ spellings: nothing here depends on them (Viper only).

## Fixture list (each header comment says what it shows; `// expect:` lines patched from the runs and re-checked for three multi-error files)

(a) s61_a_strlen, _strlen_uchar, _strlen_vacuity_fail, _strlen_wronglen_fail, _callers, _callers_uchar, _caller_noterm_fail, _caller_wronglen_fail,
_caller_wrongghost_fail, _caller_offset_past_fail, _caller_range_m1_fail, _caller_vacuity_fail, _upcase, _upcase_vacuity_fail, _upcase_zero_fail,
_upcase_term_fail, _upcase_caller, _upcase_caller_wronglen_fail, _upcase_caller_vacuity_fail.
(b) s61_b_chain, _chain_vacuity_fail, _chain_wronglen_fail, _chain_embedded_zero_fail, _scale16, _scale64, _scale256, _scale64_zero_fail, _index,
_index_loose_fail, _highbyte, _highbyte_vacuity_fail, _overlap, _overlap_eq_fail, _overlap_ne_fail, _overlap_vacuity_fail, _write_fail, _table,
_table_vacuity_fail, _table_loose_fail, _table_claim_fail.
(c) s61_c_memcpy (+ _vacuity_fail, _zero_fail), _memset (+ _vacuity_fail, _off_fail, _range_fail), _strcpy (+ _vacuity_fail, _nonzero_fail),
_memcmp (+ _vacuity_fail, _noeq_fail), _strcmp (+ _vacuity_fail, _noeq_fail), _memcpy_test (+ _wrong_fail, _vacuity_fail), _strcpy_strlen
(+ _wrong_fail, _vacuity_fail, _nohint_fail).
(d) s61_d_calloc_strlen, _calloc_strlen_wrong_fail, _calloc_strlen_vacuity_fail, _malloc_strlen_fail.
(e) s61_e_main_loadrow_fail, s61_e_main_argvlive (+ _read_fail, _nonnull_fail, _vacuity_fail).
Preludes alone: `s61/str_fz.vpr`, `s61/str_fz_uchar.vpr`. Test-mutator note: the first line of each file is the `// expect:` line(s); `.vpr` bodies contain no
`// twin:`/`// mode:` text. The fixtures mix a domain function `LIT_k` / `ARGV_LIVE` / `GB_` (lint-owner: pinned shapes) and, in `s61_c_*`, the prelude
function `c_rem` (verbatim from the emitted text) and a `pf___vlibc_bytes_equal__0` function with `acc(..., wildcard)` (0062 item 6 form Min).

## Processes

None left running (checked `ps` for silicon/z3/finalize). Files changed: only under `build/m4.6/s1/s61/`, this report, `il-analyst-s61-state.md`.
