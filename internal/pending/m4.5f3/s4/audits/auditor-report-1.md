# Audit G8 — soundness re-read of round 7 (the unchecked paste). Auditor report 1

Date 2026-12-14 ~14:00 UTC. Read-only. Audit worktree `…/m4.5f3-audit`, detached at `refs/tmp/f3-s4-snap-r7`
(HEAD `e738d62b`), frozen binaries `build/cerastes` sha256 `ff9a7457…`, `build/cerastes-fe` `a4be80d5…` —
both MATCH `build/m4.5f3/s4/frozen/r7/SHA256` [R]. `. build/env.sh` in that worktree.

## VERDICT: PASS for the round's threat model. No blocking or should-fix defect.
The round-7 rule as built faithfully implements record 0074 item 18 (Q1). Every one of the 20 shipped/changed
tests reproduces its exact verdict, line numbers and report count on the frozen r7 binary [R]. I could not
construct a wrong-verify through the `## p ##` / unterminated-literal channel: the empty-middle rule, round 6's
variadic/`__VA_OPT__` refusals, and the pre-existing char-literal / pp-number content scan together cover every
empty-operand and literal-relex route I attacked (Q2, Q3, Q4). The identifier-outer exception is sound.
- No **type-A** finding (rule diverges from record 0074): none found.
- No **type-B** finding (new relex route the rule misses that hides `_Pragma`/`__COUNTER__`): none found.
- One pre-existing, out-of-round-7-scope **native-acceptance divergence** noted below (NOTE 1), for the
  orchestrator to log; it is benign for this round's threat model.
- **Q5 (the "only these rows changed" proof) is NOT DETERMINED**: the implementer's report 2 was not written when
  I finished (state file: Task 3 in progress). I spot-checked over-refusal pins and glibc idioms only.

## What I reproduced [R]
- Shipped verdicts on frozen r7: `pp_paste_ident_outer_harmless.c` and `pp_paste_middle_unused/_digraph/
  _literal_outer/_param_outer` verify-or-reject exactly as their `expect:` headers say; `pp_paste_chain_params.c`
  → 2 reports at L9 (p and q); `pp_char_sep_harmless.c` → reject at L7; the lone/formed/dquote/nonlone/prefixed
  quote relex + alone pins reject at the exact lines/counts (lone_quote_relex.cpp → L10,L18,L22;
  formed_quote_relex.c → L8; the `*_relex.c` → L8+L15; the `*_alone.c` → L11); `pp_char_sep_relex.c/.cpp` →
  L9,L10,L11; `pp_counter_paste_three.c` → L10,L15; `pp_system_paste_middle.c` (ElfW→`_ElfW_1`) → reject at L9.
  The G7 wrong-verify (lone-quote re-split of an ordinary string) is now refused [R].
- EDG premise: `check_concatenations` defaults TRUE in the cerastes config (`third_party/edg/src/defines.h:1788`
  `DEFAULT_CHECK_CONCATENATIONS 1`) and the empty-middle leaves the second paste unrecorded exactly at
  `macro.c:8262-8277` (`prev_sect_len != 0` guard) as the record claims [R]. A checked paste that would hide live
  tokens fires #1665 and is refused — confirmed with a direct 2-operand `_Pragma`-in-char-literal paste (NOTE 1) [R].

## Q1 — does the rule do what the record says? YES [R]
`## p ##` in an own file or a reachable macro is refused (tag `preprocessor_state_change`), the exception is
exactly two identifier outer operands written in the replacement list, and an unterminated char/string literal
(any prefix, lone or not) is refused in own files and reachable replacement lists. Confirmed:
- exception spares `foo ## b ## bar` and the glibc idioms `__ ## f ## _alias`, `__ ## function ## ieee128` [R];
- refuses when either outer is a parameter (`pp_paste_middle_param_outer`), a pp-number
  (`pp_paste_middle_literal_outer`), or a stringized parameter `#x` (my probe `q_stringize_outer`) [R];
- digraph `%:%:` read as `##` (`pp_paste_middle_digraph`) [R];
- chain read middle-by-middle, two reports (`pp_paste_chain_params`); multi-middle with identifier neighbours
  (`pre ## p ## mid ## q`) correctly NOT flagged and safe [R];
- defined-but-unused own macro still refused (`pp_paste_middle_unused`); reachable system macro refused at the
  reaching own-file line (`pp_system_paste_middle`) [R];
- unterminated literal refused even inside a `#if 0` skipped group (my probe `q_skipped_quote`) [R].

## Q2 — identifier-outer exception: can two identifiers join into non-identifier text? NO [R/I]
When the token immediately left of the pair is an identifier (`Op::ident`), the accumulated left text ends in an
identifier character; joining onto an identifier right operand (starts with an identifier character) keeps the
junction identifier-char|identifier-char, which cannot open or re-split a literal and cannot introduce a quote.
A prefix merge (`u8`+string) cannot form across already-pasted tokens on rescan (the string is a separate
pp-token) and in any case does not hide live tokens. UCN/`$`/pp-number continuations stay single tokens. The
reader correctly refuses the moment either outer is a literal, number, stringize, `__VA_ARGS__`, `__VA_OPT__`
or a parameter, so only genuine identifier|identifier joins reach the exception [R probes + I reasoning].

## Q3 — other empty-operand or unchecked-paste sources? All covered [R]
The only way an operand *section* is empty (so `prev_sect_len==0` and the next paste is unchecked) is an empty
macro argument (`## p ##` → rule 1), an empty `__VA_ARGS__`/named variadic, or an empty `__VA_OPT__`. The last two
are refused by round 6 — confirmed: `## __VA_ARGS__` middle, `## __VA_OPT__(z)` middle, and `## args` (named
variadic) middle each refused [R]. `## ##` (two adjacent pastes) keeps `prev_sect_len` non-zero so EDG DOES check
it — `pre ## ## post` verifies correctly [R]. An object-like macro has no parameters, and `##` operands are not
expanded, so `a ## EMPTY ## c` (EMPTY an object-like macro) is a checked paste of literal text, not an empty
middle. No uncovered empty-section source found.

## Q4 — empty right operand followed by text? Safe [R]
`pre ## mid ## c` (c empty) and `pre ## p ## mid ## q` (p,q empty) verify: the trailing-empty paste joins nothing,
and any preceding checked paste of two identifiers is valid. No re-lex.

## Q5 — the proofs ("only these rows changed", over-refusals complete): NOT DETERMINED
`build/m4.5f3/s4/edg-backend-r7-report-2.md` did not exist when I finished; the state file shows Task 3 (base vs
r7 over the corpus) still running. I could not reproduce the differential. Independent spot-checks are consistent
with the record: the four re-expected files and the over-refusal pins (`pp_paste_middle_unused`,
`pp_char_sep_harmless`, `pp_system_paste_middle`) behave as documented, and the glibc identifier-outer idioms are
spared [R]. WHAT WOULD SETTLE IT: report 2's `fe_diff7.py` capture/compare over the 10,403 regen + 484
front-end-only + 13,884 walk runs plus `attack.py`/`rejtexts`, showing exactly the 20 intended files change
verdict and the over-refusals matching the record's named set. Flag this for a check when report 2 lands.

## NOTE 1 (severity: note; pre-existing; out of round-7 scope) — cerastes verifies `0x1 ## 'a'` → `0x1'a'`, which gcc, clang and EDG's own direct lexer reject
A **checked** (non-empty-operand) paste `#define CAT(a,c) a ## c` / `CAT(0x1,'a')` expands to `int x = 0x1'a';`,
which cerastes VERIFIES. gcc-16 ("pasting '0x1' and ''a'' does not give a valid preprocessing token") and clang-21
("pasting formed '0x1'a'', an invalid preprocessing token") both reject it; the same text written directly in
source is rejected by cerastes itself (EDG #2629 "digit separator cannot appear here") [R]. EDG's paste-rescan
accepts `0x1'a'` as a single pp-number (trailing `'` absorbed) and so #1665 never fires.
- This is **benign for round 7's threat model**: the result is a single token with nothing hidden; the moment a
  paste result would carry live tokens (a real `_Pragma`) it becomes >1 token and #1665 DOES fire and cerastes
  refuses — confirmed with a direct `CAT(0x1, 'a _Pragma("push_macro(\"N\")") Q \'x')` probe (error #1665-D) [R].
- It is **not introduced by round 7**: the diff touches only `empty_middle`/`unterminated` detection, not
  EDG, pp-number lexing or #1665 handling [I, from the diff].
- It IS a case where cerastes verifies a program no native compiler (or EDG's direct lexer) accepts — a
  "strictest-reading"/native-ok divergence. Recommendation: the orchestrator decides whether to log it under
  Q-s3-8 or as a separate native-ok pin; no action is needed inside round 7.

## NOTE 2 (severity: note; process; already flagged by the implementer) — frozen base binary hash deviation
`edg-backend-r7-report-1.md` records that the frozen/base binaries were rebuilt (damaged ninja log forces a
~19-step rebuild per invocation) and now hash `016a2626…`/`086df47f…`, NOT session 3's g7 values; `git diff
c861c6dd HEAD -- src include CMakeLists.txt third_party` is empty, so same source. Consequence: report 2's base
side of the "only these rows changed" proof will be computed on a rebuilt base, not a byte-identical g7 base.
Acceptable given the empty source diff, but it weakens byte-level reproducibility. The frozen/r7 binaries I
audited DO match frozen/r7/SHA256 [R].

## NOTE 3 (severity: note) — GCC15 fix glance (commit eced8001, the audit base)
`src/vir/check.cpp` and `src/vir/lower.cpp` each gain one `return` after an exhaustive `Stmt::Kind` switch
(`check.cpp` returns `false` = "not a step"; `lower.cpp` returns `true` = "touches memory", conservative). Both
documented as never reached; benign, a GCC-vs-clang `-Werror=return-type` difference [R].

## Process
No blocking permission denials. No background jobs; no Silicon/z3/cerastes processes left running (checked `ps`).
Probes under `build/m4.5f3/s4/audit-g8/probes/` (q3a/q3b/q3c/q3d, q4, q_allparams, q_ident_outer_ok,
q_stringize_outer, q_glibc_alias, q_multimid, q_skipped_quote, q_unterm_raw, q_direct_pragma_charlit,
raw_checked, q_ppnum_direct, q_checked_invalid).
