# edg-backend-C3, report 1 (M5b keep-written half B, b1): Commit 2, final build frozen/dev20

**Outcome.** Briefing items 1, 2, 4, 6 and your three added points are done; item 5 is undone; item 3 keeps the plain message. The whole proof on dev20 is clean. `S/drafts/commit2.diff` and `commit2-generic.diff` are written against 3ee6c2b8fa, apply, and are format-clean.

- **2025.** Wider than Audit E: program macros alone gave a verified wrong program (`sizeof(XS(+EMPTY +))`, 3 against both binaries' 4; also on base). Rule: a macro of a system or library header in the string's range refuses; a string that `#` made counts only as `#param` in a macro the program's text invokes, or through an unbranched chain of `next(param)` links (XS to S_) with no other invocation. 390 C + 402 C++ texts: 219 + 227 accepted, each length equal in the front end, gcc 16 and clang 21. Record C3 (ii) needs this rule.
- **Refused though correct (fail closed):** a `#` behind an object-like alias; `#__VA_ARGS__`; `sizeof #x` without parentheses beside other invocations; `sizeof(PRId64)`, `XS(NULL)`.
- **2027.** Ten names in group D; `stdint.h`'s `int_fast16_t` stays accepted; self-test 223 and 35 (2028) in commit2-generic.diff. Comparison: S/orch/auditE/predefined-compare.{sh,txt}.
- **`sizeof(S::m)`:** still refused, plain message (the constant holds nothing that identifies it). **`written_expr`:** in both checks. **`std::array<char,5>` alias:** refused with the template-argument message.
- **Item 5 undone:** it refused `<filesystem>`/`<condition_variable>` (a landed test). Narrow form not built; which caller fires was not determined.
- **The copy (`neg.c`):** accepted again, so is the `constexpr` form. Automatic sources: none needs holding (jumps past a declaration are already refused). Tests: S/edg-backend-C3/tests/ `memory_copy_of_const_automatic.c` (verify), `..._library_leaf.cpp` (fail).
- **Counsel's count note:** 23 programs on base and dev17, none differs; only 2026's operand type can.

**Proof on dev20** (S/edg-backend-C3/proof-dev20): self-tests (VIR; driver 1391); regeneration 17,923 written, 0 missing, equal to Commit 1's (28 files of new tests checked against c1); record and texts 6,720 + 22 new: the one difference and the new runs are all identical on c1 (step0/c1 predates a test's last text). 62 wrong, file-bound, f0: refused. Audit E: q1-q3, q8 refused; q4-q7, q9 accepted (2026). Drafts: as on dev17 (only Commit 3's files differ).
**Not run:** Silicon beyond five single-program runs and the self-test, run_tests.py, run_selftests.py, check.sh, lint, docs. Counsel: 0 of 3.
