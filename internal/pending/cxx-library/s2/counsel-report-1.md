# Counsel, report 1 (Opus), 2026-12-28 19:10Z. Part 1: PROCEED AFTER THE CHANGES. Part 2: C1 NOT YET; order agreed with conditions.
Three questions: 1a, 1b, 1c settled, nothing sent to the owner. Paths: W, S as in the brief; T = /tmp/claude-1000/s/835143633772/scratchpad/c1 (my probes). I read (6) as it stands after 2155, with the 13 `-O` names.

## Part 1
**1a. The names. Fails closed; settled, with four changes.**
1. **blocking: `_Bool`.** It is on kept-I because g++'s `<stdbool.h>` defines it in C++; in C it is a keyword and the compilers agree (no row in names-C.tsv). One flat list would refuse every C program that writes `_Bool`. "No existing test holds one" is false for it: il-analyst-2/work/scan.tsv has two_readings_native_unfolding.c, il/m3/p5_bool.c, matrix_row_truth_a.c and more (most are refused earlier for another reason, so perhaps no flip). Fix: each row has its language(s), from names-C.tsv and names-cpp.tsv.
2. **should fix: `__cpp_concepts` stays, but not for your reason.** Value 202002 for all; only the TYPE differs (`202002L` here and in g++, `202002` in clang), so no `#if` takes a wrong arm, and `#if __cpp_concepts >= 201907L` is an ordinary line. Refuse it in code alone, the mirror of the 13 names' "conditions alone". The other 18 of F differ in value or presence: keep. `__STDC_LIMIT_MACROS` stays (a `#define` of it is no read). `__STDCPP_DEFAULT_NEW_ALIGNMENT__` stays everywhere (16ul against 16 also changes `#if` arithmetic).
3. **should fix: ordinary names that reach a listed one.** By the front end's own macro listing, `LLONG_WIDTH`, `ULLONG_WIDTH`, `BOOL_WIDTH` (C) and the ten `ATOMIC_{BOOL,CHAR,CHAR16_T,CHAR32_T,WCHAR_T,SHORT,INT,LONG,LLONG,POINTER}_LOCK_FREE` (C, and C++ over libc++) expand to `__LLONG_WIDTH__`, `__BOOL_WIDTH__`, `__CLANG_ATOMIC_*`, so the reached-name and record routes refuse `#if ATOMIC_INT_LOCK_FREE == 2`. The measurement shows no differing value, type or spelling for them. Exempt these 13 by name, where the definition is outside the program, in both routes. If that is not cheap: leave them refused and say so in the record and on the page (sound either way).
4. Reached too, leave refused and state: `pthread_cleanup_push`, `HUGE_VAL_F32` and kin, `SNANF*`, every `<tgmath.h>` macro.

**1b. The paste rule. The text as written is UNSOUND (it leaves the hole open in one shape) and refuses ordinary code; option (b), made precise, is settled.**
- *A leak:* `#define HEX0(x) CAT(x, 0)`, `#define APPLY(f, x) f(x)`, `return APPLY(HEX0, SHRT_MAX) == 327670;` (T/ap.c). frozen/w2 accepts it (exit 3); gcc returns 0, clang 1. The called macro APPLY reaches no paste, so the text does not refuse it.
- *Ordinary code it refuses:* `#define DECL(n, v) int v_##n = v;` with `DECL(1, INT_MAX)`; and by name alone `WRAP(floor)`, `WRAP(exp)`, `WRAP(assert)` (spelling.txt has 100-odd function names that are macros only behind `<tgmath.h>` or `<stdatomic.h>`).
- *Your three shapes:* `assert(x < INT_MAX)` passes (assert and all CERASTES_* macros reach no paste, C and C++, both libraries). `MAX(x, INT_MAX)` passes. `INT64_C(INT_MAX)` builds nowhere (`INT_MAXL`), no loss.
- *The records do show it:* a macro expanded in an argument is a child of the call's record (il_def.h 17738; dumps T/r.il, T/s.il), also through APPLY, an object-like alias, and a call finished by the source text.
- *Measured:* random macro programs, records against gcc's real preprocessing, two seeds, 7,615 uses, 82 of them leaks: the rule below missed 0 and flagged 144 others. A narrower variant (skip a name written in a macro's own body) missed 4: do NOT add it. The fuzz covers exemption (i); (ii) and (iii) rest on reading only: give them to the C2 auditor by name.
- `#if CAT(SHRT_MAX, 0) == ...` is refused today (T/iff.c), as is `## __VA_OPT__` (T/vo.c).

**Text, in place of "**Rule:** a file of the program ... is such a call.":**
> **Rule**, read from the front end's macro invocation records, not from the text: take each record of a macro on the spelling list whose definition is outside the program, and the tree of its outermost invocation, where that lies in a file of the program or has no position. The program is refused, `config_macro_read`, at the outermost invocation, where the same tree holds an invocation of a macro whose replacement list has `##` or `%:%:`, other than (i) one that the listed name's record lies inside (such a macro pastes its arguments as written, before they are expanded; not exempt if its list holds `__VA_OPT__`), (ii) one inside the listed name's own expansion, (iii) a constant macro of the system, `p ## S` with S an integer suffix (`pp_suffix_paste`: `INT64_MAX` is one use of it). It refuses more than it must: a macro that pastes through a helper and also names `INT_MAX` or `assert` elsewhere. The message names both macros and says to write the number, or to paste in the macro itself. A tree that cannot be read is an internal error.

Code: beside `collect_name_reads` (macro_channel.cpp 1218 on: `Tree`, `root_of`, `seq_in_verified_file`, `place_of`); group records by root once.
Must fail: f1, f2, m7, m8, k4, T/ap.c, an alias `#define Q CAT`, `#define W1 SHRT_MAX` in `CAT(W1, 0)`, `#define BEGIN(x) CAT(x,` with `BEGIN(1) SHRT_MAX)`, one in C++. Must verify: `DECL(1, INT_MAX)`, `MAX(INT64_MAX, INT_MAX)`, `assert(x < INT_MAX)`, `WRAP(floor)`, the program's own `#define INT_MAX`. The owner's 2154 (a) covers this (a wider net for the same programs); log it. Any flip of an existing test is his.

**1c. A generated table: yes. No soundness content; settled, on these conditions.** Row = name, group, language(s), where (everywhere, conditions, code). The script makes it from the committed names-C.tsv and names-cpp.tsv, not from kept-*.txt, which carry no evidence; the names left off stand in the script, each with its reason. `_STDC_PREDEF_H` (kind 1b) and `ATOMIC_CHAR8_T_LOCK_FREE` are in neither .tsv: give them their rows from table.tsv. A `--check` in check.sh's static stage; the self-test checks order and duplicates over both tables together. `scripts/stdlib_macros.py` line 43 reads config_macros.cpp only: it must read the .inc too.

**Other text of (6), should fix:**
- Add to "Listed": "A name is refused in the language in which it was measured to differ." Replace "No existing test or documentation example holds one" by the result of the flip run.
- "Kept by a check" promises more than is built: the default run is C++20, standard headers, public names and `__cpp_*`; reserved names are not compared, and `--own-headers` is not in it. Build it or write what runs.
- State what W2b found and (6) omits: at `-O`, `NULL` and `LC_*` behind `<libintl.h>` alone in C.
- verifying.adoc (about 1742) tells users that `__cpp_constexpr` is not detected: change it in C2.

## Part 2
**One commit for the switch and the refusals: right.** They share files, and a split makes a tree nobody tested. The message lists the items, no Claude trailer (CLAUDE.md wins over the harness's default).
**Confirmed now:** src/ equals the audited snapshot dd1c0e93b8; no `expect:` line of an existing test or example is changed, added or removed; the ten `.libc++.golden` are byte-identical to the old goldens, the ten `.libstdc++.golden` are new with the plan's reason; no new inhale or assume in src/ or include/.
**Before C1, not on your list:**
1. **blocking:** W2b is NOT approved (finding 1, now 2155 and (7)) and W2a has not reported. (7) is new semantics: its diff, and W2a's fixes, need a re-read by an auditor, on the tree that is committed.
2. **blocking:** (6) must not be in C1: it would say that an open hole is closed. Stage 0011 in parts. C1's page and handoff say that 2040 and 2154 are open, unsound and older.
3. **blocking:** the plan's Commit 3 run: `tests/annotations tests/scalar tests/vlibc tests/il tests/edg-smoke` and the examples, both passes, with the prover (plan §6). I find only new and changed tests run with it; the 25,935 runs were front end only.
4. **blocking:** `run_selftests.py` whole on the final tree (plan §6). Never run: BootstrapGit, Hermetic, TreeScriptTwin, the lint and token suites, viper_mutate, vlibc_contracts, ci_rerun, check_paths. 2153's three rows green.
5. should fix: again on the final build: `shim_fingerprint.py --all`, `stdlib_macros.py`, `--selftest`, `format.sh --check`, `build_docs.sh`, `--check-headers`; and the flip run for (7).
6. note: `.codex/` and `AGENTS.md` (Dec 27) are untracked and not this session's: no `git add -A`.

**If C2 is not ready by 00:30Z: agreed,** send C1's tree, 2040 and 2154 stated as open. Three conditions: C2's audit round is not shortened for the hour; C2 then lands after the joint check, so a full check is owed for it and recorded as owed; if C2 will not land in this session, tell the owner at once, because his (a) said "this session". The same for C1: without 1 to 4, tell S15 "not tonight" by 01:00Z.
**After the merge** with the new EDG pin (9613577df0): also repeat the paste rule's tests, since they rest on the invocation records, and sl3b, wv, sz, w4, w5.

## Checked
Read: 0011 (1) to (7), 2040, 2153, 2154, both il-analyst-2 lists with table.tsv and scan.tsv, reports W1, W2b, A2, B2, test-mutator 1 to 3, plan §3, §5 to §7, handoff §4 and §8, the code named above. Ran: front-end listings and dumps, three verify runs without a prover, the fuzz (T/fuzz.py, T/analyse.py). From the brief, unverified: the native results of the older probes, the counts 1,765 and 365, the agreement of values for the 13 names of 1a.3 beyond their absence from the tables.
## Needs
W2a's report; the flip run of (6) over every test and example, both modes and both libraries, before C2; the prover run of point 3.
