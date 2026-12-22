# edg-backend-683 (M4.6 session 11): question 683, five texts the front end evaluates otherwise than gcc and clang

The rule: decision 0011 item 4, the new sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers"
(`internal/decisions/0011-verify-driver.md`, uncommitted). The evidence: `$S/il-analyst-679-report-3.md`, A to E, probes under
`$S/il-analyst-679/probe/` (va.c, va2.cpp, ln.c ...). Same files, same tag (`ambiguous_source_text`) and the same function family as question
679; its own build (c3) on top of 679's c2, its own commit.
- (a) `, ## <variadic>`: the reader already sees this place (`was_paste_after_comma` with a variadic name; it is the exempted GNU form of
  `unchecked_pastes`): report it as a place of its own. Text: name `__VA_OPT__(,)` as the replacement.
- (b) `__LINE__` as an identifier token, `macro_operands` exempt (`#undef __LINE__` keeps today's `annotation`/macro error alone:
  tests/annotations/negative/macro_predefined_undef_line_after.cpp must not change), in a verified file (a skipped group too, as the other name rules)
  and a command-line body.
- (c), (d): the `#if`/`#elif` lines of a verified file and the replacement lists that the names on them reach (the closure over macro texts by raw
  runs that the paste gate has; share it). A constant in a macro no `#if` line reaches is fine.
- (e): `#pragma push_macro(...)`/`pop_macro(...)`: accepted only as `( "..." )` with one unprefixed ordinary string literal.
Self-test cases for each (a refusal and an accepted neighbour). Then the same proofs as before: probe table before/after, `format.sh --check`, the
driver self-test, freeze. **Pre-registered flips: `tests/annotations/pp_gnu_comma_paste.c` and
`tests/annotations/negative/pp_gnu_comma_paste_precondition.c` become `rejected cerastes-ambiguous_source_text` (the owner's question 683); no other
existing test changes.**

**You are a fresh instance** (role `edg-backend-683`; reports `$S/edg-backend-683-report-<k>.md`, state `$S/edg-backend-683-state.md`, scratch
`$S/edg-backend-683/`): read `$S/briefings/common.md`, then your predecessor's report `$S/edg-backend-679-report-1.md`, its state file, `src/backend/pp_scan.h` and the
new part of `pp_scan.cpp`. You own `src/backend`, `src/driver`, `internal/encoding.md`. Machine share: 1 hook run at a time, builds `-j 6` under the build
lock. c2's sources are saved in `$S/c2-src/` (679's commit is cut from them): **keep 683's changes apart from 679's in the diff** (`diff -ru $S/c2-src/src src`). An
audit of 679 runs now; if it finds something, you will be asked to fix it in both.
**The owner has not answered question 683 yet** (the recommended answer is built under his 15-minute rule); if he answers otherwise I stop you.
