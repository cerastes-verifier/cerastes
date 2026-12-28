# Audit O (Opus): Part A2, `cerastes_old` of a member in a loop invariant; snapshot o1 (f7c620e5475a), 2026-12-27 16:00 to 16:35 EST

Verdict: **no wrong program verified; no blocking issue.** Diff read: `git diff fc6b3a5aa2 f7c620e5475a -- src` (encode.cpp, check.cpp, lower.cpp, selftest_cases110.inc).
No inhale, assume or axiom is added; the Viper I looked at (p/w1_shift.vpr) holds none.
Programs: S/auditor-o/p (mine), S/auditor-o/t (drafts and existing tests), S/auditor-o/st-o1 (self-test output). Runner S/auditor-o/v.sh, 200 s per Silicon run.

## Why it holds (from the text and the emitted Viper)
- The value is `old(hit ? loc(member(loc(block_of(v_p), q), m), 0).v : 0)`: the slot is taken at the local copy's CURRENT value, the hit tests at the formals. It is the entry value only while `v_p` holds the entry
  pointer. That condition is tested in check.cpp `old_in_invariant` (12632) and again in lower.cpp `entry_root` (17829, internal error).
- `old` cannot turn into the current read: `fq_old_` must be consumed by `fq_loop_read`, else internal error (lower.cpp 17811 ff).
- An unframed entry read has the dummy value 0, so its framing row carries the soundness. That row is always emitted for a loop invariant (`loop` pushes a framing for every recorded read) and is never answered by a loop place (`inv_framing_any`, r.entry first).

## Attacks (V verified, F failed at the right line, R refused, T no verdict in 200 s)
1. Roots. R: `p` moved in a `for` step, a condition, after the loop, through a macro (r4*, r5c); 16 statements in both modes (p/as: ++, +=, chained, swap, switch, if, comma/void cast, do-while(0), goto, `(p = q)->x`, `*(&p)`;
   three of them, `p = p`, `p[(p = q, 0)]` and `n > 2 && (p = q)`, are refused by another rule before this one); `struct P **pp = &p` (r5_addr); `p + 1` (r5b); a local copy (q3); an equal parameter without a range (q2); a shadowing
   local (w7); a global array (q4). C++ `P *&` as local or parameter is an unsupported type (r1 to r3).
2. Places. F: entry value of p claimed from q, one type (n5) and two types of one layout (g5); element held at entry by `owns(*q)`, q == p, only: `permission` (g8); `n` raised or `lo` lowered by the body: `permission` (q5, x6);
   scalar range beside a structure range (w4 bad; w4 good V); two ranges on one block (g7 and w6 bad; both good twins V); range under a guard (g2 V). R: a range only in `ensures` (g6), a range beside a cell atom of the same parameter (g4).
3. State. F: inner loop after the outer wrote y, second loop after a first that wrote y (n1); write or call before the loop, `do ... while`, call in the loop (n3); `break` and `return` after a write, at the `ensures` (n2);
   `bad` in k4 (y written after the inner loop), m11 (a callee that changes y), w5; false postcondition after a loop that carries the clause (q6 `f`; `g` V); `n` counted down (m1b). V: nested loop (k4 good), callee that keeps y (m11 good).
4. Leaves. V/F twins: sibling and nested leaf (k2, k3), `bool` read as an entry guard (k1), C++ `enum class` and `unsigned short` (k5), `unsigned char` under a `size_t` binder (x5), element copy (m12 F), write through `int *` (q7 F),
   prototype and definition naming the parameters crosswise (m8 F). Never-initialized entry value: `uninitialized` (m4).
5. Refused as before: pointer leaf, `p[k + 1].m`, `p[0].m`, `p->m`, `cerastes_old(p[k]).m`, `p[r].m`, `p[k].v[0]`, `(p + k)->m`, `(*(p + k)).m`, `(&p[k])->m`, `p[k + 0].m`, nested `old`, a loaded pointer (s1 to s17); in a `check` (m5b) and in `requires` (m3).
   `k[p].m` is accepted and is the same element (s10).
6. Scalar form: not looser. My self-test run: 5940 / 1860, 0 problems; all 11,734 base files byte for byte equal. 20 scalar entry-value tests regenerated in both modes: 40 of 40 equal to S/base/vpr. The 11 `old_loop_forall_reject_*`
   and the 2 A2 reject drafts keep tag and line in both modes.

## Issues
BLOCKING: none.

SHOULD-FIX (for the commit that lands A2; none is a soundness fault)
1. The user pages deny the form (invariant 8): doc/modules/ROOT/pages/annotations.adoc:1602-1603 and 2530-2537, memory.adoc:3936, tutorial/arrays.adoc:331 ("Any other use in a loop invariant is rejected"), error-messages.adoc:739.
2. The lint refuses every accepted A2 program ("stands in a loop's invariant with Part A2 alone"; p/n6, q8, w1, s10). Fails closed, but lint-owner's rule (d) must land in the same commit or check.sh is red.
3. The C tests are drafts, not in tests/. The four drafts lack: an inner loop and a second loop after a write (n1), a call before the loop (n3), `break`/`return` and the `ensures` (n2), the entry read through another parameter (n5),
   the framing row by itself (q5: the clause's value is the dummy 0, so ONLY that row fails), a never-initialized entry value (m4). q5 and n1 matter most: each pins a row or state that no draft pins at C level.

NOTES
4. Two slot classes: `p[k + 1].m == cerastes_old(p[k].m)` IS accepted, unlike my briefing's item 5. It is sound (w1 V, w2 F, scalar twin w3 F). Refused is a guard that reads memory beside two classes (q1). Worth a test pair and a word in 0082 item 9.
5. Slowness (question 1982, fails closed): the wrong copy loop w8a (structures of 2 members, `p[k].y == cerastes_old(q[k].x)`, q under `reads_range`, the body copies q's y), also with n == 2 (w8c): no verdict in 200 s, exit status 3; its right twin w8b verifies in 24 s. fqm_old_two_types_outside took 138 s here (load about 60).
6. internal/notes/m4.8.md:641 has a left-over line `@@MEASURED@@` (outside src).
7. Not A2: the lint refuses the range rows of a structure with a pointer to its own type (p/s10_swap.vpr:92, 136, 198); base-wt's lint does too.
8. The briefing's S/frozen/o1/env.sh does not exist; I used S/o1-wt/build/env.sh, which names the frozen o1 binaries (SHA256SUMS checked).

## Claims reproduced
Self-test counts and base comparison; both drafts forall_struct_old_loop{,_wrong}.c in c++20 (verified; exactly L33, L47, L61, L75, L89); 7 of the 22 fqm_old_* on Silicon (two_types_outside 4 errors, offset_outside 4, alone_past 2,
uninitialized 1, keep 0, sibling_nofact 1, current_claim 1: as their report says).
## Not reproduced, not covered
The other 15 fqm_old_* on Silicon; the 1434-file regeneration (only my 40); the drafts in c23; native runs (`native-ok`). No VIR built by hand: the checker's gate alone was read, and its 11 rejection cases pass in the self-test. C++ member functions,
templates, base classes and unions are unsupported declarations, so nothing reaches A2 through them. Lint rule (d) does not exist yet.

## My lapse
At 16:12 I ran `cerastes-vir-selftest --list`; it takes the word as an output directory and wrote 11,880 files into W/--list, outside my directory. I checked that all were from that command and none was tracked, and moved the directory
to S/auditor-o/st-o1 at once. il-analyst-v2 met the same trap with `--help`: the binary should refuse an argument that starts with `-`.
