# Audit P (Opus): M4.5e3 session 5, the user pages against the tool

**Verdict: nothing blocking. No sentence was found that promises a guarantee that does not hold. 8 should-fix open (2 false or stale sentences that refuse what is accepted, 1 sentence that asks too little of an `ensures`, 5 limits that no page names, all fail closed), 1 found and closed by the orchestrator while I ran (S2), 7 notes.**

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3, S = W/build/m4.5e3/s5, A = S/auditor-p. Pages: W/doc/modules/ROOT/pages (working tree). memory.adoc changed at 23:07Z, during the audit; line numbers are those of the file at 23:25Z, and the changed passages were read and run again.
Tool: S/frozen/asm/cerastes. Runner: `A/run.sh A/p/<program>` (one at a time, through memrun); output A/out/<program>.txt, Viper beside it. The programs are cut from the bundles A/b1.txt to A/b10.txt by A/split.py.
Each program below is named by its file in A/p.

## Should fix

**S1. memory.adoc 1564-1566: the bound in an `ensures` is also needed where the count does NOT change.**
"state that before it (`0 <= s->top && s->top <= 4`), also in an `ensures` that comes after a change of the count". With `cerastes_owns(*s)` and a body that only reads, the `ensures` quantifier is reported without the bound:
c_unchanged.c, `c_unchanged.c:12: error: permission: in `nonneg`: the contract of `peek` reads `a[i]` without owning it`. With `cerastes_reads(*s)` the same contract verifies (c_unchanged_reads.c); with `owns` and `s->top == cerastes_old(s->top)` it verifies (e_keeps_owns.c, .cpp).
Write: "state that before it (`+0 <= s->top && s->top <= 4+`). An `ensures` needs it again in a function that owns the structure, also when its body does not change the count: a contract is read without the body. `s->top == cerastes_old(s->top)` is enough there, and with `cerastes_reads(*s)` nothing is needed."

**S2. CLOSED during the audit (memory.adoc 1886-1889 and 642-645).** The old text said that a contract cannot pass a global array, or an array member, to a quantifier or a `pure` function; d_global_contract.c, m_contract.c/.cpp and m_pure_call.c/.cpp verify.
The new text holds: arrays of `bool`, enumerations and pointers as members too, for a quantifier (t_members.c, .cpp) and for a `pure` function (t_members_pure.c, .cpp, t_members_pure_ptr.c).

**S3. memory.adoc 1415-1416: stale. "Not supported yet, each rejected with a diagnostic: ... arrays of more than one dimension and of owning pointers".**
d_matrix.c (`int m[2][2]`, read of `m[1][1]`): verified; the section "Arrays of arrays" (818) describes them. What is refused is the quantifier over a row (d_matrix_q.c, exit 2). Write: "arrays of owning pointers; ... and in a `forall`, the cells of an array of arrays, ...".

**S4. annotations.adoc 1647 ("and so is a `const` array as the argument"), memory.adoc 1378 ("and so are a `const` array, everywhere, ..."), memory.adoc 4186-4187: false for a `const` array that is a local variable.**
e_const_local.c and .cpp (`const int k[3]` in a `check` and in an invariant, `const struct pos q[2]` in a `check`): verified. Refused, as the pages say: a file-scope one (a_const_arr.c, .cpp) and a `static` local one (e_const_static_local.c). The array of a `const` structure is refused for a local too (m_r8b.c), as memory.adoc 1534 says.
Write: "a `const` array with static storage (a `const` local array is accepted)" in the three places.

**S5. memory.adoc 1535-1536: the refused call in a `check` is listed for arrays in a structure only; over a plain array or a pointer the tool stops with an internal error, and no page says so.**
"in a `check`, a call of a function whose quantified `requires` reads an element that the quantified variable does not name (`a[0]`)", under "each rejected with a diagnostic". m_r11.c (member array): refused by name, true. The same call over `int s[4]` (m_r11b.c), a pointer parameter (h_first_ptr.c) or a global array (n_first_global.c): exit 3, "an internal inconsistency: a read the bound variable does not index in a quantifier of a `check` reached lowering (the program was not checked)". Fails closed, older (the session 4 binary does the same for m_r11b.c), known in internal/notes/m4.8.md ("From M4.5e3 session 4"), which says that a global is refused by name in a `check`: it is not (n_first_global.c). A user reads the message as a crash.
Write, in `[#quantifiers]` beside the limits of a `check` (after line 1406): "A `check` cannot call a pure function whose quantified `requires` reads an element at another index than the quantified one (`a[0]`): for an array in a structure the call is rejected, for any other argument the tool stops with an internal error (exit status 3) and checks nothing. In a contract and in a loop invariant such a call is accepted." (n_first_contract.c: both verify.)

**S6. annotations.adoc 1607-1609 and 1618-1621: that the left side of `&&` is a "condition" is not said, and the natural way to compare two members at two offsets is refused by it.**
"its conditions read no memory" / "three members of `p[i]` compared with three of `p[i + 1]` are nine, and rejected; split such a fact into two functions". A reader concludes that two members with two are accepted. e_two_members.c (`p[i].x <= p[i + 1].x && p[i].y <= p[i + 1].y`), e_two_arrays_and.c (`p[i] >= 0 && p[i] <= q[i]`): exit 2, "a guard that reads memory, beside reads of several classes". a_three3.c, the page's own example written with `&&`, is refused for this reason and not for the count; the count's refusal needs a sum (e_two_members_arith.c). With `&` it is refused too (h_bitand.c). Two functions verify (h_two_split.c, .cpp).
Add after "and its conditions read no memory": "(the left side of `&&` and of `||` is a condition: `+p[i].x <= p[i + 1].x && p[i].y <= p[i + 1].y+` is rejected; state each comparison with a function and a `forall` of its own)".

**S7. memory.adoc 1568-1578: the count of a range still reads no memory, and this section is where a user meets it.**
"Every argument whose parameter is not a pointer may read memory in this way: ... `*n`". With `*n` a user writes `cerastes_reads_range(a, *n) && cerastes_forall(nonneg, a, *n)`: k_range_count.c, c_forms.c, .cpp: exit 2, "`cerastes_reads_range` with a count that reads memory (M8 ...)". Only line 1015, in "Ranges in contracts", says it. With ranges of a constant count all four forms of the sentence verify (d_forms.c, .cpp).
Add to the list of what is not accepted: "a range whose count is read from memory (`cerastes_reads_range(a, *n)`, <<ranges>>): make the count a parameter, `n == *len`, and use it in both".

**S8. memory.adoc 1378-1379 and 1531-1534: the contract of a function type (a callback's typedef) is missing beside "the contract of a `pure` function".**
A global array (g_fntype_global_used.c, .cpp) and an array member (d_fntype_ok.c) are refused there, exit 2 at the clause; annotations.adoc 419 tells the reader that such a contract may hold a quantifier. The third argument of the row, a count that reads memory (g_fntype_count_used.c, .cpp), is named since 23:07Z (line 1577), and so is `CERASTES_KEEPS` (refused: tests/memory/negative/forall_argument_reads_reject_forms.c, L167).
Write in both places: "in the contract of a `pure` function or of a function type (xref:annotations.adoc#function-types[Contracts on function types])", and in line 1577 "of a function type" with the same link: "a function pointer's type" is no term of the pages.

**S9. No page names the false alarm of a read on return beside a quantified `requires` (handoff section 5 has it).**
h_post_read.c: `requires(reads_range(a, 4) && forall(positive, a, 4))`, `ensures(r, reads_range(a, 4) && r == 100 / a[0])`: `h_post_read.c:10: error: division-by-zero: the divisor may be zero`, although the program is correct. It verifies with `cerastes_old(a[0])` (h_post_read_old.c) and with the quantifier repeated in the `ensures` (k_post_read_ens.c).
Add after memory.adoc 1410: "In an `ensures`, a read outside the quantifier is not related to a quantified `requires`: `r == 100 / a[0]` is reported as `division-by-zero` although the `requires` says that every element is positive. Write `cerastes_old(a[0])`, or repeat the quantifier in the `ensures` before it (a known limit)."

## Notes

- **N1.** annotations.adoc 1634-1636 says that an argument may read memory with two exceptions; the restriction by place (not in a `pure` function's contract, r_pure.c, .cpp; not in a function type's) stands only behind the link. Add "in the contract of an ordinary function, a loop invariant and a `check`".
- **N2.** tutorial/arrays.adoc 407: the reader sees `} // <- kept` at the end of the wrong `push` (examples/tutorial/arrays_stack_error.c, line 25), a mark of ours. The wrong twin above it in the chapter says `// BUG: the value is not kept`. Take the mark out, or write at line 23 `// BUG: v may be negative` (line numbers do not move, so `expect:` stays).
- **N3.** annotations.adoc 1608 "may compare the two reads but not compute with both": in a contract `a[i] / 2 <= a[i + 1] / 2` verifies (a_two_plus1.c); refused is one computation over both (a_two_sum.c). Write "but not combine the two in one computation (`a[i] + a[i + 1]`)".
- **N4.** dev/soundness.adoc 83-86 is stale: "ghost functions (one per pointer parameter and state)". The tool writes one per member read too (`..._m0_post`, `..._m1_pre`, `..._m1_post` for one parameter: A/out/s_types_kept.c.vpr 182-185) and for a global (`..._GB_config__0_r1_pre`: A/out/m_contract.c.vpr 520), and record 0082 item 5 is not named beside 0061. Outside the briefing's pages; read only, the "four shapes" were not checked against the text.
- **N5.** Many counts are `size_t`: `cerastes_forall(nonneg, s->items, s->len)` with an `int` parameter is `cerastes-forall_argument_mismatch` (d_sizet_cast.c). A cast or a function over `size_t` verifies (d_sizet.c, .cpp). One sentence in the section would help: "the count has the parameter's type: write `(int)s->len`, or give `f` a `size_t` parameter".
- **N6.** memory.adoc 1576 (a member or an element of a `const` object with static storage) names no way out; the diagnostic does ("write the value or a named constant"), and it is true: `static const int N = 4;` as the argument verifies (q_const_scalar.c, .cpp, q_const_scalar_check.c, .cpp).
- **N7.** Not a page's fault: the contract of a function type that nothing uses is not judged, so a refused form in it gives "verified" (g_fntype_unused.c, e_fntype_count.c, e_fntype_global.c: exit 0; used, each is refused). No verdict rests on it; the like of Audit C's note 3. An array member in an unused type is refused (d_fntype.c), so the gates differ.

## Reproduced
- **The count section, C and C++:** the bound before the quantifier (c_pop_nobound.c, .cpp and c_pop_after.c: `permission`), the count in a loop and a `check` (c_loop.c, .cpp), another count after a write (d_wrongcount.c: `check`), unheld (c_unheld.c, d_loop_unheld.c: `permission`), no value (c_uninit.c, h_uninit_loop.c: `uninitialized`), a caller (k_count_caller.c), a function without a body (e_decl_only.c, .cpp; e_decl_only_wrong.c fails). Each item of its list is refused at its line. Both ways out of the loaded count verify (w_loaded_param.c, .cpp, w_loaded_code.c, .cpp).
- **An array in a structure:** every accepted form of the text and each item of "Not accepted yet" once (m_r1.c to m_r11.c, m_ptr_addr.c), the two false `permission`s (m_fa1.c, m_fa2.c), past the count (m_past_check.c `out-of-bounds`, m_past_contract.c `permission`). `cerastes_old(a[k])` in a loop invariant over a member array is refused at the line of `f`, not at the invariant (m_r10.c).
- **Structures in an array:** the guard in a loop and in a `check` (s_loop_guard.c, s_check_guard.c), a pointer variable (s_ptrvar_loop.c refused, s_ptrvar_check.c verified), global arrays of structures (k_global_items.c, .cpp), callers (k_callers.c).
- **Facts about every element:** the double report (d_skip.c), the mention of `q[2]` (d_two_nomention.c, d_two_mention.c), a contract without the atom (d_global_unfr.c), the refused offsets and the global in a `pure` contract (a_glob_off.c, d_global_pure.c), a designator (d_designator.c).
- **annotations.adoc `[[forall]]`:** 51 programs a_* (two of them, a_noread.c and a_unused_over.c, broken by my own second statement) and h_pure_neg.c, .cpp; each rule as written but for S4, S6, N3.
- **The tutorial:** all 23 console blocks of arrays.adoc that follow an example are the tool's text (A/console.py: 23 SAME; warnings left out of the comparison). Without the second invariant the `ensures` is reported (e_items_noinv.c); a member of another type is kept without being named (s_types_kept.c).
- **Examples:** `run_tests.py` collects doc/modules/ROOT/examples; every example that the sections include has `expect:` lines.

## Not reproduced, not covered
- memory.adoc 1492-1494 (about eight members, exit status 3): not run, it costs the time limit. The speed claims: not judged.
- A VLA and a `restrict` parameter of `f` (only `[static N]`: k_vla_param.c), a member function, a template or a variadic `f`, a cast, a comma, a `?:` or a function pointer as `f`, assignments in `E`: not run. The lambda section: not read against the tool.
- Most refusals were run in C only; in C++ 37 of the 203 programs.
- A predicate with a count that reads memory: not run. `CERASTES_KEEPS`: by the suite's own test only (my q_keeps.c was refused by the front end for its place).
- The memory.adoc items of 1412-1424 on ranges in invariants, a variable length and an initializer that reads its own array: not run.
- run_tests.py itself was not run (one runner a session); the doc build was not run.
