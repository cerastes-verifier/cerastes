# auditor-q report 1 (M4.6 session 9): question 668's fix in the lowering, one full round

Verdict: **PASS WITH SHOULD-FIX.** Blocking list: **empty** (no wrong program verified; no inhale/assume; no rule without a must-fail test).
Audited: `build/m4.6/s9/il-analyst-668b/q0.diff` as checked out in `build/m4.6/s9/wt-668`, binaries `build/m4.6/s9/frozen/q0/` (tip: `frozen/base/`).
[R] = read in code or produced by a command I ran this round; [I] = inferred. Line numbers of `lower.cpp` are those of `wt-668/src/vir/lower.cpp`.
Scratch and evidence (nothing written in the repository): `/tmp/claude-1000/s/477356763462/scratchpad/q/` (probes `*.c`, outputs `*.q0.out`, `*.base.out`, kept Viper `*.vpr`;
`id/` identification probes; `t/` the 98 tests on q0 in both modes; `st/` self-test output and Silicon runs; `mut/` hand mutants). The scratchpad can be cleared: copy what you want to keep.
Time used: about 40 of 100 minutes, 13:08Z to 13:48Z. No process of mine is running (the `lint_viper.py build/m4.6/s9/base/vpr` run under pid 4036992 is another agent's; I left it).

## 0. Integrity of what was audited [R]
- `git -C wt-668 diff -- src/` equals `q0.diff`'s `lower.cpp` and `selftest.cpp` hunks; `selftest_cases74.inc` equals the diff's new file (`cmp`).
- `frozen/q0`: `sha256sum -c SHA256SUMS` OK for the three binaries; `frozen/q0/cerastes` is byte-equal to `wt-668/build/cerastes`, which is newer than `wt-668/src/vir/lower.cpp`.

## 1. The five questions

### Q1 The soundness argument: holds [R]
- Every subtracted term is `ite(cond, S, none)` with `S` a positive constant: `write / (L + 1)` (13401-13404, 13651) or `write / 2` (13530-13533, 13639); built at 13667-13668 and 13695. No term can be negative, so the own amount is at most the plain `perm(..)` in every model.
- Everything after it is monotone: `min_perm`, `ite(count > 0, least, m)`, `literal_lend_cap` (a `min`), `ite(g, m, write)`, `/ (n + 1)` (19043-19074, 19112-19160). So the lent amount is never more than the tip's, whatever the identification says.
- No clamp anywhere (`min` only). `none < amount` is asserted for every plain site, unconditionally: 19162-19167, `add(nullptr, ...)` is `obl(.., "permission", ..)` (18627-18630); in the Viper it is the `assert none < (...)` before the call (`q/alias.vpr:180`). Probe `w7_no_atom.c` (no atom on `p`): `permission` at the call, exit 1.
- The amount is one argument expression of the call, evaluated once; the callee's `ensures` gives `amt` back (`q/alias.vpr:85, 186`).
- "A group's share counted that the caller does not hold" (a loop that does not carry the groups, a share lent away) only makes the amount smaller. "Two groups on one block": both terms are subtracted, both chunks are in `perm` (probes below).
- The cell range test is the group's rows' range exactly: `first <= off < first + count` (13689-13694) against the rows `o <= k < o + size` (13485-13490) and, for a read-only global, `0 <= k < count` (`q/w11_reads_int_ro_twice.c.q0.vpr:79-84` against its line 126).
- The lowering removes no check: `own_formal`, `bounded`, `own_live_cell`, `own_value_cells` only choose between the old and the new amount text (19017-19121). No inhale or assume: none in the diff, none in the 196 Viper files of the new tests (`il-analyst-668b/lend`), none in my probes' Viper.
- [I] The backstop is structural: every transfer is a Viper method call or a method's `ensures`, which Silicon exhales itself; the `perm`-based asserts only choose the user's message. Where they are fooled (provable alias, below) the result is exit 3, never "verified".

### Q2 Real aliases: no wrong program verified [R] (all on `frozen/q0`, c23, Silicon; `q/<name>.q0.out`)
| probe | what | result |
|---|---|---|
| `alias.c` (= `tests/memory/heldgroup_lend_alias_literal_reads_char.c`) | `h` passes `"abc"` to `f`, which holds two `"abc"` groups and lends `p` to `g`, which holds one | verified |
| `w9_alias_last_cell.c` | the same with `f(q + 3)` (the terminator, the last cell of the group's range) | verified |
| `w12_alias_local_copy.c` | the same through `const char *s = p; g(s)` (question 670's form) | verified |
| `w13_two_groups_char_alias.c` | `f` holds a `static const char K[4]` and a literal, `h` passes `q + 1` of another literal | verified |
| `w5_alias_vacuity.c` | `CERASTES_CHECK(0)` after the lend, and a wrong value check in `h` | `check` at both lines, exit 1 |
| `w1_alias_keep_reads.c` | real alias, the callee keeps the read share, `f` promises it back | `permission` at the return and an internal check, exit 3 (the record's listed limit) |
| `w6_two_lends_same_cell.c` | `keep2(p, p)` of a read `int` cell beside a `const int` array | `permission` and an internal check, exit 3 |
| `w3_owns_keep_ro_then_store.c` | `keep(p); *p = 3;` beside a `const` array | `permission` at the store, exit 1 |
| `w14_swap_same.c` | `swap(p, p)` (two `owns`) beside a literal | `permission` at the call, exit 1 |
| `w15_local_copy_after_keep.c` | `int *r = p; keep(p); set(r);` | `permission` at `set(r)`, exit 1 |
| `w8_provable_alias_wrong.c` | `if (p == q)` (`q` tied to a literal), `get(p)`, a wrong value check | `check`, exit 1 |
| `w8b_provable_alias_right.c` | the same with the right check | verified |
| `w8k_provable_alias_keep.c` | `if (p == q) keepr(p);`, `f` promises the read back | internal check only, exit 3 (see S1) |
| `p5_pred_alias.c`, `p6_pred_alias_keep.c`, `p7_pred_alias_vacuity.c` | `alias.c`, `w1`, `w5` in a program with a used predicate (Silicon runs with `--exhaleMode=2`, `src/driver/silicon.cpp:88-91`) | verified; `permission` and internal check, exit 3; `check` twice, exit 1 |
A write through a `reads` parameter that is really in the literal or the `const` array: `negative/heldgroup_lend_alias_literal_callee_writes.c` and `negative/heldgroup_lend_reads_cell_int_ro_callee_writes.c` give their one `permission` error (the 98-test run below).

### Q3 The positive identification [R]
Each of these keeps the tip's Viper byte for byte (`frozen/base` against `frozen/q0`, regeneration hook, `q/id/*.vpr`): an assigned parameter (`i01`), a local assigned after its initializer (`i02`), a local whose address is taken (`i03`),
a two-level local (`i04`), a parameter whose address is taken (`i06`), a local copied from one (`i15`), a stepped local (`i07`), `r += 0` (`i14`), a conditional initializer (`i08`), a local whose parameter is assigned later (`i12`),
declared then assigned (`i13`), a local initialized from a literal, from a `const` array element, from `q + 1` of a literal-tied local (`i20`), from a loaded pointer (`i21`), a by-value struct parameter's member (`i22`), a local's address (`i10`: only the `set(p)` line changes).
Taking the own amount (one changed line each): `set(p)` (`i00`), `int *r = p` (`i05`), `set(r + 0)` (`i17`), `int *r = p + 0` (`i18`), `&s->v[1]` and `&s->a` (`i25`). Rejected by the front end, so not reachable: a C++ reference to the parameter (`i23`, `i24`), a declaration before the first `case` (`i26`).
From the code: `collect_local_inits` (13724-13770) walks every statement kind that nests statements (If, While and its step, Switch, Block; compare `scan_assigned`, `vir.cpp:485-573`); `assigned_vars` counts `Assign` and `AssignE`, never a `Decl`; `fn_` is reset per function (33448);
`Formal` is the entry value and is taken only for an unassigned parameter (13795-13801). Self-test cases `mc_lend_local_assigned_lit`, `_two_level_lit`, `_addr_taken_lit` end at the call's precondition, `mc_lend_local_tied_literal` verifies (my Silicon runs, below).
**A place that is not the parameter's own cannot get a LARGER amount by any path (Q1), so the identification is a completeness condition, as the addendum says.** I found no path by which a group's own place (the form that would flip a verifying program to `permission`) qualifies:
a provable tie of a parameter to a literal needs a comparison, and the comparison needs an atom on the parameter (`q/r1a`, `r1b`: `pointer-comparison`; `r2a`-`r2d`, `r3a`, `r3b`: rejected), which gives the place its own chunk. [I] for "no other route".

### Q4 Byte identity
- [R] `python3 -I scripts/vprdiff.py build/m4.6/s9/base/vpr build/m4.6/s9/il-analyst-668b/regen --allow .../allow.txt`: "12376 identical, 4 differences", all four allowed (the two `old_loop_entry` tests, both modes), 94 only in the new tree, exit 0. I did not re-run the regeneration; I regenerated seven files with `frozen/q0` and compared: `heldgroup_loop_callee_keeps.c`, `negative/heldgroup_loop_consume.c`, `lit_reads_star_param_pointer_local.c`, `negative/const_array_string_arg_lend_conflict.c`, `main_args_loop_literal_callee_keeps.c` equal `base/vpr`; two controls equal the tip binary's output.
- [R] `il-analyst-668b/lend` against `lend_base`: 174 files differ, 22 are identical (exactly the 11 controls, both modes), and every changed line carries a `? (write / N) : none` term.
- [R] From the code: `place_live_snapshot` and `place_cell_snapshot` now delegate to `own_live_perm`/`own_cell_perm` with the same operands (13662-13702); the only other emission change is step 4 of `call_atoms`, and only where `own_formal >= 0`, which needs a held group (18995).
- **The record's sentence about it is not true outside the suite: S1.**

### Q5 The record's and the page's text: S1, S2, S3, S5.

## 2. Should-fix (none is a soundness defect; every case fails closed)

**S1. "The new text appears only where the call ended in the internal check; every lend that verified before keeps its Viper" (record 0075 item 9, lines 285-288; design 3.2) is false, and two wrong programs go from a verdict to a tool failure.** [R]
- A program whose Viper declares a predicate is verified with `--exhaleMode=2` (decision 0071 item 13). There the lend verified on the tip: `q/p1_pred_owns.c` (Audit D2's `owns(*p)` shape plus a used predicate) and `q/p2_pred_reads.c` (a `reads` `char` cell): **verified on `frozen/base` and on `frozen/q0`, Viper differs** (`diff p1_pred_owns.c.base.vpr p1_pred_owns.c.q0.vpr`: the one lend line). Neither the design, the addendum, 657's design nor Audit L1 mentions the exhale mode (`grep exhaleMode`: no hit); no `heldgroup_*` test declares a predicate.
- Also verified on both with changed Viper: `q/w4_dead_call.c` (the call under `if (c)` with `requires c == 0`), `q/w8b_provable_alias_right.c`.
- **Verdict changes on wrong programs, exit 1 on the tip, exit 3 on q0:** `q/p3_pred_reads_keep.c` (predicate program; the callee keeps a `reads` `char` cell): tip `p3...:34: error: permission: f does not give back the share of the string literal "abc"`, exit 1; q0 the internal check of `f`'s postcondition plus `permission` at the return, exit 3. `q/w8k_provable_alias_keep.c`: tip the same `permission`, exit 1; q0 the internal check ONLY, exit 3 (so the listed limit's "beside its own `permission` error" is not always so: record lines 292-294).
- The other direction also exists (q0 better): `q/p4_pred_owns_keep.c`: tip two errors at the return, q0 the one expected.
- What I suggest: reword the paragraph as 657's does for `k37_null_path` (the text changes for every such lend; verdicts unchanged in the suite); say that with a predicate the lends verified before; list the keeping callee of a read cell as exit 1 before and exit 3 now in a predicate program or under a provable alias. Whether the session's stop rule (a program's verdict changes) applies to programs outside the suite is the orchestrator's decision; the regeneration shows no suite program is touched. 657's snapshots may rest on the same unstated premise: not checked.

**S2. `bounded` does not ask that the caller's read site is on the lent parameter (19025-19042), so one shape the fix names still exits 3.** [R]
`q/b1_owns_range_to_reads_range_other_reads.c`: `f(int *p, int n, const int *q, int i)` with `owns_range(p, n) && reads(*q)` reads `K[i]` and calls `first(p, n)` (`reads_range`): the read site of `q` shares the field, `bounded` is true, the plain `perm(lvloc(..).lv)` stays (Viper equal to the tip's),
and q0 ends in `internal check: ... precondition of first ... lvloc(block_of(t__0)).lv`, exit 3; with the group removed (`q/b1n_nogroup.c`) it verifies. The amount of `q` does not bound `p`'s liveness chunk. The cell branch does test the parameter (`site_key(cs) == own_formal`, 19104-19107).
[R] A string parameter beside a buffer is the same: `q/b6_buf_and_string.c` (`owns_range(buf, n) && cerastes_string(s)`, a literal, `first(buf, n)`): exit 3 on q0, the same internal check; verified without the literal (`q/b6n_nogroup.c`). Fix: require the site to be on the lent parameter (then regenerate: the suite's bounded lends are same-parameter [I]), or list the limit. The record's "a `reads_range` site that no read amount of the caller bounds" does not say it.

**S3. A `cerastes_live(p)` site is not covered and not listed.** [R] The cell branch gives the own amount to `Owns` and `Reads` only (19084-19111); a `Live` site keeps `live_perm`.
`q/b2_live_site.c` (`f` owns `*p`, reads a literal, calls `same(p)` with `requires cerastes_live(p)`): Viper equal to the tip's, q0 exit 3 (`precondition of same ... lvloc(block_of(v_p__0)).lv`); without the literal (`q/b2n_nogroup.c`) verified. Extend it (the liveness term alone; the same argument) or list it in the record and the page.
(`cerastes_owns_block` carries no amount and verifies: `q/b3_owns_block_param.c`.)

**S4. In the suite the value and flag cell terms of a lend are pinned as text only: no test's verdict depends on them or on the bounds of the range test.** [R] (`q/mut/`)
- With every cell term removed from the lend (liveness term kept), all seven c23 positives that carry one still verify under Silicon: `alias_literal_reads_char`, `literal_local_and_param`, `loop_reads_char_lit`, `loop_reads_int_ro`, `owns_to_reads_char_lit`, `reads_cell_char_lit`, `reads_cell_int_ro` (`mut/*.nocell.vpr`, `mut/nc/`).
- On `reads_cell_char_lit`: the range narrowed by one at the top (`+ 4` to `+ 3`) verifies, the lower bound made strict verifies, the liveness term removed alone verifies; only the range widened by one fails (`none < amount`). The same two narrow mutants verify on a two-read-parameter probe (`mut/two_reads.c`).
- So the briefing's "cell range test off by one" is right by reading (Q1) but no test would notice it narrowed, and the design's statement that b7 and b5 need the cell terms is not shown by any test of the suite. The mutation lane will report these as survivors. [I] The value and flag cells of a group's field are quantified chunks, which Silicon's exhale draws across, so the call itself passes without the cell terms; what needs them is the group's give-back after a callee that keeps the share (next point).
- **A program that does need them (suggested test):** `q/n2_reads_char_keep_beside_int.c` (`f(const char *p, const int *r)` with `reads(*p) && reads(*r)`, `ensures reads(*r)`, reads a literal, calls `keepr(p)`, which keeps the read share): **verified on q0**, exit 3 on the tip. On its q0 Viper (`q/mut/nc2*.vpr`): cell terms removed, range narrowed at the top, lower bound made strict: each fails at the group's give-back row (`insufficient permission to access loc(block_of(LIT_1()), k).v_schar`); the liveness term removed alone still verifies. The `int` parameter gives the block more liveness than the `char` cell has, so only the cell terms keep the kept share out of the group's. Adding it (and a twin) makes the cell terms and both bounds of the range test load-bearing.

**S5. Wording.** [R unless marked]
- `doc/modules/ROOT/pages/memory.adoc:1791-1792`: "a pointer local initialized from it and never assigned" omits "whose address is not taken" (`id/i03`: tip's text; `mc_lend_local_addr_taken_lit` ends in the internal check).
- `memory.adoc:1794-1795`: "a pointer local that is assigned or initialized from anything else" reads as a tool failure for every other pointer local; a local initialized from a literal, a local's address or `malloc` lends and verifies (`mc_lend_local_tied_literal`, `mc_lend_local_cell_lit`, `mc_lend_heap_lit`: verified in my runs). The limit is a copy of a parameter's place that is assigned, address-taken, or copied from another local.
- `memory.adoc:1794` "a part of an array": the case is a struct with an array member lent whole (`q/b4_struct_array_member.c`: exit 3; verified without the literal); an element of a member array (`&s->v[1]`) is not a limit (`id/i25` takes the own amount). The page does not list the keeping callee of a read cell (exit 3), S2 or S3.
- Record lines 270-275: the code also needs the parameter copy's address not taken (13802-13804; `id/i06`) and excludes owning, uninitialized-reference, compound-literal and ghost locals (13819-13820).

## 3. Notes
- N1. Invariant 2 holds for the rule [R]: all 98 new tests match their `expect:` lines on `frozen/q0` in both modes (196 runs of `cerastes verify`, compared by `q/chk.py`: exit status, every (category, line), no internal check: "c23: 98 run, 40 verified-ok, 58 error-ok, 0 bad", the same for c++20). Not through `run_tests.py`.
- N2. Self-test [R]: `frozen/q0/cerastes-vir-selftest <scratch>`: "4793 lowering cases ..., 1381 rejection cases checked, 0 problems"; the 47 `mc_*` files under Silicon: each positive verifies, each failing case reports exactly one error at its expected line (`q/st/sil/`).
- N3. Tip behaviour reproduced [R]: five of the positives end in the internal check on `frozen/base` (`q/bt/`): `owns_cell_int_lit`, `reads_cell_char_lit`, `ptr_local_copy_lit`, `owns_cell_ro`, `alias_literal_reads_char`.
- N4. No new test runs under exhale mode 2 (no predicate in any of the 98); my seven `p*` probes are the only evidence for that regime.

## 4. Not checked
The lint (`lint_held_lends`, the fixtures, `lint_mutate.py`: auditor-ql's); `run_tests.py`, `viper_mutate.py`, `check.sh`, `format.sh --check`, the docs build; the regeneration itself (only its comparison and seven files); the test-mutator's ten `stay/` probes under Silicon (three of the forms through the self-test cases, the rest as text identity only);
question 663's checker rule; whether question 657's loop snapshots share S1's premise; Silicon's internals (every statement about how it consumes is [I], the outcomes are [R]).
