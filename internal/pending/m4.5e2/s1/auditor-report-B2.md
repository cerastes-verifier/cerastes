# Audit round B2 (short read): M4.5e2 before Part B's commit. Snapshot refs/tmp/e2-a03 (54578a0aa3)

(Saved by the orchestrator from the auditor's final message, 2026-12-02 ~23:27 UTC; the probe sources and outputs are
in build/m4.5e2/audit-B2/, copied from its scratchpad: top level, split/, clean/, copy/, a2/, out/.)

## Summary
- **Nothing blocks.** 177 `cerastes verify` runs; no wrong program verified. Only exit 3s: two driver timeouts at the
  default 300 s on probes too large to finish (`ml.c` whole file, `cp_wrong.c`), not internal errors. No `inhale` or
  `assume` in any kept `.vpr`.
- Item 1 (the loop probe for round B's finding 3) **holds**, for a different reason than the records give. Item 2:
  check.cpp's refusal is not reachable; lint-refused Viper is still reachable through a comma in C. Item 3 **holds,
  reproduced by running**. 4 should-fix findings, 8 notes.
- Lane `audit` at 54578a0aa3, built 21:28:54 UTC, clean; one runner at a time, inside the window; the lane left idle.

## Item 1: an alias store or step of an interior value into an owning global or member, then a loop, then no free
**Verdict: holds. No missed leak.** Discriminating pairs (the wrong probe fails only at the owner, hand-back or leak
row; the twin verifies; one function per file):
| Probe pair | Shape | Wrong: row | Twin | Modes |
|---|---|---|---|---|
| clean/cm3_wrong.c / cm3_ok.c | `main`, owning global; owner holds `in = start + 1` at entry and every back edge (`*pp = in`, invariant `*pp == in`); the loop allocates and frees a scratch block | `leak` at main's end, L37 only | verified | both |
| clean/cg3_wrong.c / cg3_ok.c | same, a function with `ensures owns(g)` | `permission` at L38 only ("returns while owning global `g` does not hold its block") | verified | both |
| clean/cp3_wrong.c / cp3_ok.c | same, `p->q` of a parameter with `owns(*p)` | `permission` at L38 only | verified | wrong both; twin C23 only |
| cm_null_wrong.c / cm_null_ok.c | `*pp = NULL` in a loop that does not name `g`, no free | `leak` at L33 | verified | both |
| mn_null_wrong.c / mn_null_ok.c | the loop names `g`; `*pp = NULL`, no free, no allocating call | `permission` at L26 (the back-edge held row) | verified | both |
| gl2__gb_wrong / gb_ok, gb_last_wrong, gbrk_b_wrong / gbrk_b_ok, gfresh_b_interior_wrong | global named in the loop | entry rows, back-edge rows, or the hand-back at L32 | verified | both |
| gsl__gs_b_wrong / gs_b_ok, gs_a_wrong, gs_brk_wrong, gs_fresh_b_wrong | `&gs.q`, a member of a structure global | back edge L34; hand-back L33, L36; back-edge `leak` + `permission` L30 | verified | both |
| ml2__ma_wrong / ma_ok, md_wrong / md_ok | `p->q` of a parameter | hand-back L31; written-invariant back edge L32 | verified | both |
| mg_a / mg_a_ok, mg_d / mg_d_ok | `main`; `mg_d` with a written `*pp == NULL \|\| owns_block(*pp)`, interior value, then `break` | main's end `leak` L25 / L29 | verified | both |
| sl.c sa, sc | `&s.q`, member of a local structure | scope end L30; back edge L76 | verified | both |
| ml__hb_wrong | heap structure `b->q` | `permission` at the `buf_destroy` call, L43 | `hb_ok` shows no `permission` at L43, only `uninitialized` (probe left `*b->q` unset) | both |

Reported but not discriminating (fail closed; the twin fails too): (c) the loop reaches the cell only through `*pp` and
steps it (gl.c gc/gbrk, mg_c/mg_c_ok, mg_brk: `lifetime`, `null-dereference`, `out-of-bounds` at the step, then the
end `leak`); fresh `malloc` through the alias, wrong versions, each reported by the back-edge `leak` (gfresh_alias_wrong
L234, mg_fresh L19, mg_fresh_int L24/L26, sfresh_alias_wrong L143, mg_d2b L22, gs_fresh_b_wrong L30,
ml2__mfresh_b_wrong L28); the brief's "correct" variant (free, then fresh `malloc` through the alias) false-alarms in
every shape (notes 1, 2); `p->q` loops that name the member or allocate (ml2__mb2_wrong, ml2__mfresh_b_ok): the twins
fail too (the loop does not carry a borrowed structure's owning field's block: M4.8, question 201); the cell "member,
fresh malloc" is therefore not determined; its wrong program is reported.

**Why it holds (read, plus kept Viper lines).** Each offset-less term in `loop_token_exemption` (lower.cpp
25940-25988) exempts exactly the token the loop invariant carries, under the same guard and slot: owners
`carrier_guard && t == tok_slot(v)` against `owner_invariants`' `g ==> acc(tok_slot(p).tok)` (about 27107); written
sites `wblock_on && t == tok_slot(b.p)` against `wblock_invariants`' `on ==> acc(tok_slot(b.p).tok)` (26389ff); places
`pl.gt && kt > none && t == tok_slot(pl.lroot)` against `pl.gt ==> acc(..., kt)` (23896-23901). Kept
`cm3_wrong.c.c23.vpr`: invariants at lines 257-266 against the back-edge row at 362 (which has `v_in__2`, an interior
holder, in it). So these terms never drop a token; they only carry it. Every row where a token leaves the function's
accounting carries `offset_of == 0`: `leak_exemption` (19576-19641: `ensures` sites, main's `held_g && offset_of(g) ==
0`, `exempt_owned_fields` 19560), the hand-back by `ensures` (block_conj), the synthetic and written sites' entry and
back-edge rows (gl.c vpr 1483, 1556), `owner_invariants`' `offset_of(v) == 0`. Consequence: 0059 item 10's premise
("reached only through owners whose updates already require `offset_of == 0`") is false as built; its conclusion
stands for the reason above. The held ghosts go stale: an alias store never reaches `global_owner_after` or the leaf
ghost update (Store path lower.cpp 7627-7660; `owner_alias_rows` 4497-4517 covers address-taken owning locals only).
A stale `held_g` is only ever read conjoined with the offset and value test, so a stale true can exempt only a block
that `g`'s current value starts (correct); a stale false only adds false alarms (gfresh_b_ok L28, mg_d2_ok2 L25); a
stale true is also the row that caught mn_null_wrong (read, not run).

## Item 2: the encoder's guard change (e2-edg10 -> e2-edg11)
check.cpp's refusal is not reachable (holds): the guard (encode.cpp 23404-23446) walks MemberAddr, ReportAt and
ElemAddr(Subscript) from the source place, which covers everything `stable()` (23343-23400) looks through; none of the
72 copy and macro runs printed check.cpp's text or exited 3. edg11's change reproduced: round A2's c16_macro_source.c
and c19_macro_subexpr.c rejected at L8 with the copy text in both modes; c22 and c23 still verify; the guard's
MemberAddr step is unreachable from C today (k10, k15, k16 `(o - 1)->in` stop first at record 0064's element rule).
Lint-refused Viper still reachable (finding 2). Lint harness controls: copy/kc_sub_ok.c (`p[-1]`) lint clean;
copy/kc20_ptr_local.c (round A2's c20) lint-refused, as before.

## Item 3: the lowering's change (e2-il16 -> e2-il18)
Holds, reproduced by running: only message text changed (`span_words` inside two `meta` strings; the arguments of
`obl` and `outside` unchanged; `arith` false for a Subscript). Re-emitted 46 of round B's programs without Silicon and
compared with round B's e2-jb1 files: 46 of 46 `.vpr` byte-identical; 282 `.map` lines changed, every one exactly "
beyond one past the end of " -> " before the start or beyond one past the end of " (258 with a quoted `X ± k`, 24 update
forms spelled "the address of an element"); 220 `forms `&x[i]` beyond one past the end` lines unchanged.

## Findings
1. **Should fix:** record 0065 item 18 and record 0059 item 10 rest on a false premise: restate the argument as in item
   1 (each offset-less loop term is paired with the invariant's `acc`; every exit row carries the offset); record the
   stale held ghosts; add pins (invariant 2): cm3_wrong/cm3_ok (about 20 s each), cg3_wrong/cg3_ok (about 75 s),
   mn_null_wrong/mn_null_ok (about 17 s), ml2__md_wrong/md_ok.
2. **Should fix:** question 480's guard is not total for value wrappers: copy/k02_comma.c, `struct Q t = *((void)0, p
   - 1);` (C23 only; C++ rejects it with `comma_without_effect`) is accepted and verifies (its twin k02_comma_bad
   fails); the lint refuses its Viper (`v_copy_base__4 := loc(block_of(v_p__2), offset_of(v_p__2) - 1)`, vpr line 175,
   then `t__11` bound to `loc(member(v_copy_base__4,0),0)`). Conditional sources are accepted too (k01 `*(c ? p - 1 :
   &v[0])`, k09 in a macro, k13 through a pointer local, k08 an assignment, k14 a destination): they verify, their
   wrong twins fail, and they are lint clean only because `copy_base := t__9` is opaque to the lint. Fix: list them
   with round A2's 1(b) for S9 and question 442, or reject a `Cond`/`Comma` root in the guard.
3. **Should fix:** committed expectations were changed: the six cases e2a_a3_add_named_past_fail,
   e2a_a3_sub_named_before_fail, e2a_a3_add_param_beyond_fail, e2a_a3_sub_param_before_fail,
   e2a_a2c_return_sum_beyond_fail and e2a_a2c_return_difference_before_fail are in committed
   `fbe80ecf:src/viper/selftest_cases40.inc` (lines 394, 406, 428, 440, 1340, 1347) with the old words; the change is
   text only (same category, line and count), but its reason needs recording. In the snapshot, five part_a `.vpr.map`
   goldens, doc error-messages.adoc:757 and record 0065 line 79 still carry the old words (updated, uncommitted, in the
   session worktree): the commit must carry them.
4. **Should fix:** invariant 2 for the comma and conditional copy shapes: pin them (rejected, or accepted and listed).

## Notes
1. Stale held ghost false alarms (fail closed): a correct free-then-`malloc` through the alias is refused in every
   shape (gfresh_alias_ok, mg_fresh_ok, sfresh_alias_ok L163, gfresh_b_ok L28, mg_d2_ok2 L25).
2. More false alarms (fail closed): shape (c), and `p->q` in loops (question 201); cm_ok and cg_ok fail because the
   loop havocs `*pp` when no invariant names it.
3. ol_ok is not a twin: stepping an owning local through an alias is reported at the step by design (`leak` L20/L21),
   which confirms `owner_alias_rows`.
4. The loop entry row is at the `while` line in C (L25) and the `CERASTES_INVARIANT` line in C++ (L23).
5. `unsequenced_calls` wording: `*--p`, `*(p -= 1)`, `*(r = p - 1)` and `*p--` as copy sources, and `*--p = t`, are
   rejected with a message about calls ("C may call either of them first"), although no call is involved.
6. Timeouts: ml.c (14 functions) and cp_wrong.c hit the driver's 300 s default (exit 3); cp3 supersedes cp_wrong.
7. Fallback wording for update forms: "forms the address of an element ..." where the operand is a call.
8. k02 in C++ also draws "a constant that is not an integer or a bool" for `(void)0`.

## Not run or read
Not probed: `static` owning locals; heap arrays. Never run (whole-file timeout or cut): ml__ma*, ml__mb*, ml__mc*,
ml__mbrk_wrong, ml__md_wrong, ml__mfresh_alias_*, ml__mfresh_interior_wrong, ml2__mb_ok, ml2__mb2_ok (interrupted),
ml2__mbrk_b_wrong, ml2__mfresh_b_interior_wrong, ml2__mname_ok, cp_ok, cp_brk_wrong, cp_null_*, ol__hl_ok. C23 only:
gl.c's (c)-shape functions and its uninitialised originals, mg_c, mg_c_ok, mg_fresh_ok, mg_d2, mg_d2_ok, mg_d2_ok2,
cm_ok, all cg_* except cg3, cp3_ok, ml2__mfresh_b_ok, ol__ol_ok, ol__hl_*. Not reproduced: the full check, regen /
rejections.py over the corpus, the self-test. Not read: the doc pages; check.cpp beyond the ArrayCopy backstop.
