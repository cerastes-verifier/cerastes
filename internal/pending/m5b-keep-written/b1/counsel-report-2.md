# Counsel report 2 (half B, session b1)

**Stop before Audit E: run the probes of finding 0 first. Of the five questions, 2, 3 and 5 are answered; 1 is answered but for its place (1), which waits for finding 0; 4 goes to the owner (2018).**
Lines are of S/dev/src/backend/encode.cpp unless a file is named. I ran nothing: finding 0 is by reading.

## Finding 0 (blocking; the brief does not raise it): an expression "stands behind", and nobody judges it
C1 (a) says the expression "is then what is judged". On two paths it is not, and the last gate does not make up for it: it walks the expression, but refuses there only marks, unwritten lengths, template arguments and `noexcept` (`gate_node`, 24823 to 24900), not a library class's size and not a call.
- **0a. A null pointer constant.** `constant_value` (18844 to 18849) returns null as soon as the folded value is 0, before the expression is read ("not encoded", its comment). Same at 31335, 21062, 21903 to 21913, 22207, `fn_source` 32805 and `heap_is_null` 39328. Libraries differ: 24 in libc++, 32 in libstdc++ (question 1615).
  `int* f() CERASTES_ENSURES(r, r == nullptr) { return (int*)(sizeof(std::string) - 24); }`: libstdc++'s binary returns `(int*)8`. Also `(&g + 1 == &h) ? &g : nullptr`: 20935's comment says such folds are not to be trusted.
- **0b. The folded list of a temporary or of a copied object.** `temporary_list` and `copied_object_list` (47189, 47146) ask only `meets_c1(list)`, true for a member with an expression; `vouch` then lets the folded numbers through, and that expression is never encoded.
  `int g() CERASTES_ENSURES(r, r == 24) { return S{(int)sizeof(std::string), 2}.x; }`; the same as `get(S{...})`, and as `S t = u;` with a `const S u = {(int)sizeof(std::string), 2};` (a global of the file, and one in a system header: `copied_object_list` does not ask for a verified file).
- **To run now, no prover** (does it end as a refusal?): these on frozen/base, frozen/tip and the present dev build (frozen/dev8); a prover and g++ only for one that is not refused.
- **If one is accepted:** unsound, and by the code older than this row (at the base `FrontEndsOwn` and the same null branch), so in `main`: **the owner at once**; neither you nor I accept it. What closes it fail closed, inside C1's text:
  0a: a null constant with an expression is accepted only if that expression, through parentheses and casts, ends in a constant that meets (b), (c) or (f), or names a pointer variable that is read as one; else refused.
  0b: every leaf of the judged list that has an expression is encoded too (result discarded), or refused; `copied_object_list` asks `in_verified_file`. The regeneration must stay equal; a verified test that falls is a stop.

## 1. The six places
1. **Not sound as built until 0b is closed.** After it: "Where a folded list stands for a temporary, `S()` or a copy of a `const` object of a verified file, the written list is judged, each member's expression included, the two are compared, and the folded list is read; a difference is an internal error."
2. **Fails closed; settled.** "`unfold_aggregate` does not open an `enk_temp_init`: three refused tests would verify (the owner's flip; M7)." Correct "Half B's duties", and `readers.md` (46173), which still says that it opens it.
3. **Fails closed; settled.** "Written: no predefined or command-line macro is invoked in the literal's range, at any depth (the macro invocation records); `#x` over the program's own text counts as written." A position cannot tell them apart, as C says.
4. **Sound; settled.** "The reference's `sizeof "ab"` is accepted in a bound only, for a string that meets C1 and that no predefined macro made." S15's Part Z may widen it: one owner, by counsel 1's 1f.
5. **Sound for values; settled.** "(g) passes the constant, not the node. The gate is then silent for a constant that the front end shares with it; every reader still asks C1." `dik_nonconstant_aggregate` recurses into C1 (e): right.
6. See 2.

## 2. Invariant 2
- **Soundness:** no wrong program by itself; the invariant is not yet met.
- **(b) is not yours to build: settled no.** The hook names are a closed list in `src/driver/verify_main.cpp` 139, a third driver file; 2016 opened two. It would be a stop and a question, for a net.
- **What satisfies it: advice.** The rule accepts a value, so its must-fail is a false claim about that value. `constant_written_forms_wrong.cpp` has one false claim, for (e). Give (a), (b), (c), (d), (f), C3 (i) to (iii) one each, in the C and C++ twins (new files, no owner's word). For the refusing half (c): keep the throwaway builds' output, named in the record.
- **Programs that both agents may have missed** (run without a prover):
  - (d), (f): `enum class G : unsigned char { A = true, B };` at file scope, `B` on its own line, and a `return` of `G::A`. M5's carry names integer and character literals, not `true`; if the carry takes it, nothing is gained.
  - C3 (i): C, file scope, never read: `static __typeof__("abc") s = "xyz";`.
  - C3 (iv), the template arm, C6, each behind a null constant, which no older reader enters today: `(int*)(sizeof(__func__) - 2)` in a C function `f`; `(int*)(sizeof(std::array<int, 1>) - 4)`; `(int*)(long)!noexcept(std::string_view("a").find('a'))`.
  - (c): none. Its refusal needs a wrong mark, that is, a bug of the fork.
- **C6's `noexcept` arm: keep it.** The last program should reach it, and until 0a is closed it is the only thing that refuses it. After 0a's fix an older reader may come first again: then the record says so (0020 item 5) and names the run made before the fix.

## 3. Readers that take the folded value under clause (a)
**No, it is not true today, and it was not before.** For Audit E, in this order:
1. Null constants (0a), `fn_source` and global and structure leaves included.
2. Vouched lists (0b).
3. `heap_is_null` in contracts (13290, 39386): the shape is matched and the zero's expression is never read.
4. `lone_zero_chain` (5463): no leaf is written, so the zero's expression is not read. C only, so no library; lower.
5. `global_of_address_constant` and `global_member_of_address_constant` (26560, 26610): the folded target is taken, an index in the expression is not read.
- **Judged or harmless, by reading:** `do ... while` (51041: the condition is encoded after); `case` values (50614, then `constant_value`); `folded_const_element` and `fn_table_element` (they demand no expression); `constant_int128` and `same_pure_expr` (they only choose diagnostics); address constants with an expression (encoded, 20960).
- **Note:** `gate_visit` records an entry as seen before it asks whether it is the root (24659). A global met first inside a function would never be walked. `enk_variable` does not lead there (walk_entry.h 1790), so I know no program; ask for the root first anyway.

## 4. `sizeof` of a call: the owner's (2018)
- **Soundness:** (b) and (c) are sound under the same conditions; today's refusal fails closed. The operand is not evaluated and the value is the size of the callee's type, *if*:
  no type in the operand is variably modified (C evaluates `sizeof(*fp())` when `fp` returns a pointer to such a type; a function itself cannot return one); every callee is direct and declared in a verified file; nothing in the operand names a library function or class (`names_library_function` does this: it covers a return type or an overload that the library decides); any other effect (`x++`, also as an argument) stays refused.
- **(b) in bounds only:** a branch under `BoundRead` and one in `bound_form`; moves no `expect:` line; C4 needs an exception sentence.
- **(c) everywhere:** the same test in `effect_in_unevaluated`; C4 stands as written; amends 0020 item 5 and 0024 (line 91). Of the 8 files with the category (none in doc/) it moves **one, by reading**: `static_assert_near_sizeof_call.c` L11 (`sizeof(g())`). The three `reject_assert_glibc_*` stay (a system callee, or `x++`), `reject_lambda_called` L32 and `reject_noexcept_effect` stay (`noexcept`), the two `reject_sizeof_*effect` stay (`x++`).
- **Recommend (b).** It is what he answered in 2002 (a) and what the acceptance names; C4 as filed took it back without asking. Offer (c) with its one line: it is the consistent rule, and the compilers are silent. Without an answer: keep the refusal, Commit 3 lands without j32, the acceptance item stays open.

## 5. The order of the commits
- **No soundness content. Settled: (c), with one change: do not wait for the owner's word to land.** An `expect:` line always waits, so (c) as you wrote it can stall the pin. The plan has the rule: "only those tests wait" (§4).
- So: Commit 1, then Commit 2 with it, the nine files untouched, red, and named in both messages; one question with the lines measured on the final build; the lines in a commit of their own after his word. The self-test's flip goes into the same question.
- State in Commit 1's message that each of the nine is still refused (Step 0: nothing verifies at the tip that the base refuses). No split point and no merge to `main` while they are red.
- (a) alone leaves a red split point; (b) asks him twice for the same files.

## Before Commit 1 and Commit 2 (what the sources show as open)
- Blocking for Commit 1: Step 0 is not closed (edg-backend-B's log ends with probes, readings, golden and oracle to run), and I found Audit C's briefing but no report.
- Blocking for Commit 2: finding 0; then the regeneration, the rejection texts and T-W again, since C edited after its last full runs and 0's fix comes on top.

## Checked
Read: the brief, state log, C's report and state, commit2.diff and commit2-generic.diff, readers.md, B2's report and corrections, the rule and flip tables, record 0084, plan §0 to §7, 0020's amendment, questions 2000 to 2017, the 8 tests, the fork's walk_entry.h and il_walk.c. From the brief, unverified: compiler silence on `sizeof(f(1))`, the 62 refusals, the equal regeneration.
## Needs
The results of finding 0's programs and of question 2's probes; the nine tests' lines on the final build.
