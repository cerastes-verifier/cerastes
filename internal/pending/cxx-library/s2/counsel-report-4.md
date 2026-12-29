# Counsel, report 4 (Opus): the checkpoint before the close of session 2
PROCEED AFTER THE CHANGES. Reading only; nothing was built or run.
## Blocking
1. **third_party/edg is modified in W:** W's checkout is the OLD pin 27b2162025, HEAD pins 9613577df0. `git add -A`, `git add -u` or `commit -a` would put the old pin back after the full check. Stage by name, then `git diff --cached --submodule` must show no third_party. Leave `.codex/` and `AGENTS.md` out.
2. **verifying.adoc 1752: "`#ifdef FLT_ROUNDS` for both and not for cerastes" is false** (my report 3 led there: my mistake). spelling.tsv has it defined for the front end, `(__builtin_flt_rounds())`; clang 21's float.h line 100 defines it always; gcc's is 1. Only its value differs. Write instead: `#ifdef static_assert` behind `<assert.h>` in C is true for GCC only (Audit X3, 3).
3. **The handoff's §3 passage sends session 3 to things not on this branch:** the section "From M5b keep-written, half B, session b2" of cxx-library.md and question 2043 exist only at m5b-keep-written's tip (688bbb3d8e, not in 2206e614ad). Have S15 merge that tip, and say in the passage: "both arrive with m5b-keep-written's closing documents; if they are missing after the merge of `main`, read them there by `git show`".
## Should fix
4. handoff 9 and plan.md 215: "reads every program once more" is too strong. 0083 item 10: the build's reading runs only where the program reached a file of cerastes's shim directory.
5. handoff, this row's old state: title and line 5 (session 1, "the default is unchanged"); §1 Git and full check; pins 27b2162025; §3 "session 1 of 4 done"; §7 acceptance; 178 "2032 ... session 2's". If S15 rewrites them at the merge, tell it so by line.
6. questions.md 2040 and 2154 read as if this session closed them; 2154 ends "what stays off the list ... is in record 0011", which is not in the tree. Add to each: "Not built; see 2157; the text is on `cxx-library-rule6`."
7. .claude/plans/cxx-library.md has neither the names step of session 3 nor a session 5; the first message names that file. One line in its §3 pointing to the notes.
8. status, "Proof": the 12,758 C runs and the goldens ran on the join BEFORE a9f3546302 (join-J-report-1.md 7), only the C++ run, the self-test and the trait tables after it. Say so.
9. status and record: the reports compared the missed wrong programs with w3 and c2b, not with `main`; say "also verify without the rule". handoff: `noexcept(false)`, status: `noexcept(true)`: name both.
10. status: `counsel` is now four calls.
## Findings of audits that are on no list
- X4, B: whoever widens the closed list of pragmas must keep raw strings out (a raw string in a `#pragma` writes a line that `tokenize` takes for a marker: s1 to s4). Unsound then: m8.md.
- X7, ord7/c1.c: a program that declares `tolower` again with a contract verifies and does not compile at -O2: session 3's names step, cxx-library.md.
- X7: an own `enum { bit_DE = 1 }` without `<cpuid.h>` is refused by the names part: the same place.
- X5, note 2: noreturn_gnu_type_audit4_{noexcept_operand,requires,typeid}.cpp do not test rule (8); m5.md, beside its noreturn entry.
- W2b, note 5: `declared_in_system` reads `decl_position`, which a redeclaration moves (0084 C6): cxx-library.md, for part S.
- Fail closed or harmless, one line in handoff 177 or m8.md: X1 note 5 (own overload of cerastes_owns_range above `<string.h>`, exit 3); W3 notes 4, 5; W2b note 4; W1 note 7 (C program that reads `/usr/include/c++/15/stdlib.h`: no line, no refusal).
## Budgets
Status entry 18 lines, handoff 232 (limit 250): kept. plan.md 49.7 KB (45), plan 40.6 KB (40): for the next planning session.
## Checked
The diff; W1 to X7, H's and J's reports; the log. Traced: 13,172, 186, 8,892, 42, 18, 26,098, 25,957, 43,513, 257, 6,701, 6,365, 903, 13,433, 12,758, 2,284, 2,437, the 65 tests, the branch 1be48e4111 on 2206e614ad. The walker oracle and the 103 contracts that also run stand in the static logs (c1-static.log and its kin). Not checked: the text the owner saw for 2157; whatever rests on the full check.
