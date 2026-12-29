# edg-backend-F, report 1: the merge and the X2 fix (second commit = D's comparison + rule (8))
Outcome: W is ready for the candidate. src/ = HEAD + d.diff + noreturn-c1c.diff + the X2 fix; e.diff is taken out again (scripts/ and
internal/encoding.md equal HEAD). Nothing committed, no expect: line changed. edg-backend-F/commit2-src.diff = `git diff HEAD -- src`.

## Merge (all three, before e.diff came out)
git apply, no conflict. Build OK; --selftest 2865 = 1750 + 37 (D) + 44 (B) + 1034 (E); format --check, table --check, shellcheck OK;
stdlib_macros.py 1436 units, 4374 runs, 0 differences; test_stdlib_macros 33 OK; test_check_parts NOT finished (600 s limit hit under
load, the rerun stopped when e.diff came out). New tests 79/0, libc++ 21/0/6 skipped. 467 probes: joined driver = each instance's own
binary except nm/all.cpp (rule (6) reports first, the comparison is last: as designed). No test's line is taken by another rule.

## X2 fix (edg-backend-F/x2-fix.diff, against HEAD + D + B)
Token part: only operands behind decltype/__decltype/typeof spellings, sizeof/alignof spellings (also without parentheses), noexcept,
typeid, the front end's trait builtins (__is_*, __has_*, __reference_*, __builtin_is_*, __remove_*, __add_*, __underlying_type, ...,
__builtin_constant_p), and requires-expressions. There every such name is refused but `name(` not behind `. -> & * bitand`.
The excuses and their data (NoreturnFacts others/static_members, the IL counting, is_keyword) are gone. IL part: one new refusal, the
attribute on a name with a character outside ASCII. late_checks, verify_config.h, two_readings.{h,cpp}, selftest.
- Refused: y1 y2 y4 w1 w2 w6 w7 w9 v1 v2 v6 v7 t6 e1 e2. Accepted: z1 z2 z3 z5 m7 m10.
- --selftest 1842 = 1750 + 37 + 55; format --check OK; new tests 79/0, libc++ 21/0/6 skipped; no noreturn test needed changing.
- Flips of rule (8) alone (clang4, default library, W against W without rule (8), 26,089 runs): none (57 vlibc fixture rows differed by
  the compiled-in directory; rerun each in its own tree: none).
- Probes of other positions (static_assert, alignas, enumerator, bit-field, explicit, if constexpr, __builtin_constant_p, typedef of a
  library template argument): all refused by the IL part or an older rule. Program templates and concepts are refused as templates.

## For the record's text and the auditor
- The double report through `#define DIE ex` + `decltype(&DIE)` is NOT gone: inside decltype both parts see it, on two lines (IL: the
  #define line; token: the use). Fails closed; joining them needs the macro invocation records.
- "Refused though right" also: a trailing `requires (..)` clause followed by the body is read as a requires-expression (the body is
  refused such names); a template-id call `die<int>(0)` under an operand; `sizeof err`.
- Trait list beyond the text's words: __builtin_constant_p, __datasizeof, __bases, __direct_bases, __integer_pack, __edg_is_deducible.

## Seen, older, not mine
A program that `#undef`s VLIBC_STDLIB_H and includes <stdlib.h> again gets exit 3 internal_inconsistency (`malloc` contract over several
declarations; audit-w2 u2 u4 u6 u2.cpp), also on the w3 base. Fails closed.

## State
merged-three-parts.diff (HEAD + D + B + fix + e.diff; applies to HEAD) for the next instance. Scratch: S/edg-backend-F/. My clang4 trees
are removed. Nothing of mine runs. Counsel calls: none.

## X4 fix (22:03Z-22:26Z), edg-backend-F/x4-fix.diff (on W with x1-fix; two_readings.{h,cpp}, selftest)
Outcome: stands in W. Every `<` behind a name, `template` or an operator's name, in a program file, opens a dropped place up to its `>`
(groups passed over, `>>` closes two), and behind_operand uses the same scan. The `>` is matched by depth; where the list does not match
before its group's end or `;` (`A<N < 3, &ex>`), the last `>` of the group is taken (departs from "no closing `>`: comparison", which
would open nothing there). A `>` that is an operator's name (`operator>`) closes nothing.
- --selftest 1889 = 1863 + 26; format OK; new tests (71 files) 119/0 default (libc++ pass not rerun).
- Refused: d1 d5 u4 u10 u11, all X2's; l1-l4 refused by older rules. Accepted: z1 z2 z3 z5 m7 m10, `i < err`, `if (err < 0)`,
  `x < err && y != 0`. Refused though right: `a < err && b > c` (so also `x < err && y > 0`), `f(i < err, j > 0)`.
- Flips of rule (8) alone (clang4, default, 16 workers, 26,098 runs, old = the same tree with noreturn_functions returning at once):
  none (57 fixture rows differed by the compiled-in directory; rerun each in its own tree: none).
My clang4 trees are removed again. merged-three-parts.diff predates x1 and x4: the next instance takes commit2-src.diff as D + B.
