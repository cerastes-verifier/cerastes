# edg-backend-Q report 1 (final)

VERDICT: both items are built in .claude/worktrees/s19, uncommitted. Item 1 (with the member-array widening, your default for 2350) is frozen as
S/frozen/s19q. Waiting on your word only: questions 2350 and 2351. Not mine and still open: the docs page and record 0086's text for 2243 (c).

## Wording (category unsupported_annotation)
"<where> <what> (M8, record 0086 item 8: <way>)"
- where: "a quantifier on the left of `||`" (contract) | "a quantifier under `||`, in a `?:` arm or in the invariant of a `do ... while (0)`"
- what: "with a pointer argument that is `p + c`, `&p[c]` or an array member reached through a pointer (`p->a`)" | "with `cerastes_strlen` in an argument"
- way: "write the plain condition first, `g || cerastes_forall(...)`" (contract) | "give it a pointer variable set to that address before the clause"
  | "give it a variable that holds the length, set before the clause". All three tried: they verify.

## Behaviour
- Refused in the new positions only, also: `&a[1]`, `a + 1`, `g + 1` of named arrays (no dead-pointer risk there; refused by the answer's letter),
  `p + 0`, `&p[0]`, array parameter `ap + 1`, row `m[1]`. `p - 1` keeps its older refusal. A member array of a named object `s.a` is accepted.
- A few forms that were refused already now show the new text first (`p + n`, `&p[n]`, `m[1]`); no repository test is among them.
- Other spellings looked at: `st.p`, `v[0]`, `v[0] + 1` (pointer read from memory), `v[0].arr`, `pp[0]->arr`, `s.arr + 1`, `next(p)`, a nested `?:` with
  `p + 1`, a `pure` wrapper with strlen in its body or as the argument, C++ references: all refused already by older rules.
- Older positions unchanged, so the base's hole stays there (dead `p`, `lp->arr`, over zero elements): row S23.

## Proof (763 test and example files with cerastes_forall, plus tests/vlibc)
- Viper, tip against the final build: 3008 files, 0 differ. 4 programs newly refused: tests/memory/forall_strlen_argument_or.c and
  negative/forall_strlen_argument_or_false.c, both modes (question 2351; no expect line touched).
- 607 rejection runs: 0 differ in text, tag or line.
- Self-test cases (selftest_cases120.inc): 6299 lowering, 2067 rejections, 0 problems; the four new or moved must-verify cases verify and lint clean.
  One case moved: fqp_inv_string_length_argument pinned `g || forall(.., cerastes_strlen(s))` as verifying; it is now the plain conjunct, and the `||`
  form is among the new rejections.
- Audit programs: d_off0_inv.c and w_freed_off0.c verified at the tip, refused now. ii_check.c still verifies (a plain `check`, an older position).

## Item 2 (-Xss256m)
- c3_static8.c at 256m: c23 39.2 s, 3.88 GB; c++20 37.9 s, 3.75 GB; verified.
- 128m / 256m: string_src.c 76.2 / 75.7 s, 3.44 / 3.59 GB; forall_member_facts_wrong.c 21.7 / 21.5 s, 3.10 / 3.05 GB;
  static_local_ext_block_borrowed_content.c 11.6 / 12.0 s, 1.56 / 1.46 GB. No cost seen.
- Ran: build without warning; test_run_tests.py SiliconProverCapTests, SiliconExhaleModeTests, the driver's self-test (RealDriverTests),
  ClassifyRealSiliconTests: OK; format.sh --check clean. NOT run: the rest of test_run_tests.py, check.sh, test_viper_tokens.py.
- ViperTokens.java's comment changed, so its jar is stale until rebuilt (bootstrap.sh does it when the source is newer; s19's is rebuilt).
- S/frozen/s19q still has -Xss128m.

## Commits
1. (2243) src/backend/encode.cpp, src/vir/check.cpp, src/viper/selftest_cases120.inc (+ test-mutator-1's tests)
2. (2241) src/driver/silicon.cpp, silicon.h, selftest.cpp, scripts/run_tests.py, test_run_tests.py, viper_mutate.py, viper_tokens/token_check.py,
   viper_tokens/ViperTokens.java, internal/decisions/0011-verify-driver.md

## Side finding (older, on the base too, fails closed; not touched)
A loop invariant with `cerastes_forall(f, p->arr, 0)` while `cerastes_owns_block(p)` is held ends in exit 3 `internal_inconsistency`
("an array has no cell fields of its own", decision 0059 item 2): S/q/probes3/plain_live.c.

counsel: not called. Verifier runs: at most 4 of mine at a time. Nothing of mine is left running.
