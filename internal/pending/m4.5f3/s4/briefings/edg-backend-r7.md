# edg-backend (a fresh instance, "edg-backend-r7"), M4.5f3 session 4: the baseline, then round 7 of the preprocessor channel

Read first: `build/m4.5f3/s4/briefings/common.md` (rules for every agent; they bind you). Then: record 0074 item 18,
"The preprocessor channel" (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`, lines 386 to 446: the rule,
"As built", "Open"); **Audit G7's report** `internal/pending/m4.5f3/s3/audits/auditor-report-10.md` (finding 1: the
lone-quote route; its fixes (a) to (d)); round 6's report `internal/pending/m4.5f3/s3/reports/edg-backend-p5-report-2.md`
and state `internal/pending/m4.5f3/s3/state/edg-backend-p5-state.md` (what the scan does and how its proofs were run);
`src/backend/pp_scan.cpp`, `src/backend/pp_scan.h`, and the preprocessor check in `src/backend/annotation_checks.cpp`
(around lines 1900 to 2450: `check_preprocessor_operators`, the fixpoint, `unchecked_pastes`). EDG's paste recording:
`third_party/edg/src/macro.c` 8235 to 8285 (read only).

**Your files:** `src/backend`, `src/driver`, the build, `internal/encoding.md`, and the session's copies of the attack
script and fuzzers (below). **Machine share:** 6 concurrent verifier runs (regen and rejections through `--jobs 6` /
`-j 6`). Report `build/m4.5f3/s4/edg-backend-r7-report-<k>.md`; state `build/m4.5f3/s4/edg-backend-r7-state.md`;
scratch `build/m4.5f3/s4/edg-backend-r7/`. **Never run `scripts/format.sh`** (format with `. build/env.sh;
"$CERASTES_CLANG_FORMAT" -i <files>`; then `scripts/format.sh --check` is fine). Builds through `flock
build/m4.5f3/build.lock cmake --build build/cmake`.

## Task 1: the session's baseline (now, before any edit)

`build/` holds the binaries of `c861c6dd` (= session 3's frozen `g7`: `build/cerastes` sha256 `4372e6a574f4…`,
`build/cerastes-fe` `4f6a025dbb6a…`); no `src/` change since. Confirm with a no-op build. Copy them, with
`build/cerastes-vir-selftest`, to `build/m4.5f3/s4/frozen/base/` and record their sha256. Then into
`build/m4.5f3/s4/base/`: `scripts/regen_vpr.py` (all `.vpr` and `.map`), the VIR self-test outputs, `scripts/rejections.py`
(its output file and the raw outputs of every rejection run, as `internal/pending/m4.5f3/s3/tools/pp/fuzz/rejtexts.py`
expects), the walker listings (`internal/pending/m4.5f3/s3/tools/cmpwalk.py`) and the front-end-only and walk-mode sweep
(`internal/pending/m4.5f3/s3/tools/pp/fe_diff6.py` or `fe_diff.py`, whichever round 6 used last; read its header).
Copy the attack script and the fuzzers (`internal/pending/m4.5f3/s3/tools/pp/attack.py`, `fuzz/`) to
`build/m4.5f3/s4/edg-backend-r7/tools/` and point them at this worktree and a scratch directory (attack.py: `ROOT`
and `D` at lines 4 and 5); run attack.py once on the base binaries (expected: 135 cases, 0 fail). Write report 1
(counts, times, sha256s) and go straight on to Task 2.

## Task 2: round 7 (the owner's decision Q-s4-1, 2026-12-14)

**The route** (Audit G7 finding 1, and the orchestrator's probes this morning, `build/m4.5f3/s4/probes/r7/`, run with
`scripts/cerastes-fe.sh -E`): EDG checks a paste for forming one valid token (#1665, an error under cerastes) only when
the operand section before it is not empty (`macro.c:8262`, `prev_sect_len != 0`); in `a ## b ## c` with `b` an empty
argument, the paste onto `c` is not checked, and the joined text of `a`'s last token and `c`'s first token is lexed
again. When `a` ends in an unterminated character or string literal, that re-lexing re-splits an ordinary string
literal into live tokens (the scan reads ordinary strings as one token and never looks inside them). Probe results:
`p0_control.c` (Audit G7's lone `'`): re-split; `p1_nopaste.c`, `p1b_nopaste_one.c` (the same tokens with no `##`): no
re-split (the paste is needed); `p2a_nonlone.c` (`'ab` at a line's end), `p2b_dquote.c` (a lone `"` against a string),
`p2d_u8.c` (`u8'`): re-split; `p3_formed.c`: a quote formed by an earlier unchecked paste (`CAT3(1, , 'a')` is the
pp-number `1'a` and a stray `'`), passed through `#define PASS(x, s) CAT3(x, , s)`, re-splits a string with no
unterminated literal written in any file. So refusing unterminated literals is not enough; the unchecked paste is the
root.

**Build (fail closed, positive identification):**
1. **Refuse the shape `## p ##`**: a `##` (or `%:%:`), then a macro parameter `p` of that macro (a named parameter;
   `__VA_ARGS__` and a named variadic parameter are refused already by round 6's `unchecked_pastes` when they follow a
   `##`), then another `##` (or `%:%:`), in a function-like macro's replacement list, **in an own file or in a macro the
   program can reach** (the same reachability round 6's fixpoint computes for `## __VA_OPT__`; every origin, as
   there), **except exactly when both outer operands are identifiers written in the replacement list itself** (the token
   before the first `##` and the token after the second `##` are each an identifier token of the replacement list, not a
   parameter, not a `#`-stringized parameter, not `__VA_ARGS__`, `__VA_OPT__` or a named variadic parameter, not a
   pp-number, literal or punctuator). Why the exception is sound: with `p` empty, the joined text of two identifiers is
   one identifier (identifier characters only: nothing re-splits), and the fixpoint's pool already covers a name formed
   by concatenating two pool tokens (record 0074 item 18 (b)(iii)); with `p` not empty, both pastes are checked
   (#1665). The exception keeps glibc's `__ ## f ## _alias` (`sys/cdefs.h`, `__glibc_fortify`) and `__ ## function ##
   ieee128` (`math.h`) unrefused. A chain of several middles (`a ## p ## q ## c`) is refused when ANY middle parameter
   has a non-identifier or parameter neighbour across its two pastes; say in your report how you read a chain, and
   refuse anything you cannot classify. Check whether `p` can be a parameter that is ALSO used elsewhere (irrelevant to
   the rule: still `## p ##`).
2. **Where it is reported:** at the `## p ##` site's own position (the parameter token), in the own file that holds the
   definition; for a reachable macro defined outside the own files, at the earliest own-file place that makes it
   reachable, as round 6 does for `## __VA_OPT__` (one rejection per site; no duplicate when one site is reached twice).
   Tag `preprocessor_state_change`, with its own message text naming the reason (an empty argument between two `##`
   makes the front end skip its check that the paste forms one token; then what it joins is lexed again). Keep every
   existing message as it is.
3. **Also refuse an unterminated character or string literal token** (any encoding prefix; lone or not: `'`, `'ab`,
   `u8'`, `"`, `L"x`) in an own file or in a reachable macro's replacement list, tag `preprocessor_state_change`, its own
   text (a second guard, Audit G7 fix (b); no existing test or doc example should hold one: measure). A quote in a
   skipped group (`#if 0`) or on an `#error`/`#warning` line counts as the scan counts skipped groups today: report
   whether any test, doc example or pinned system header (glibc, libc++ 21, the clang 21 resource headers, vlibc) holds
   one; if a system header or an existing test does, STOP that part and report the places (do not refuse them).
4. **Correct the stale claims** that an ordinary string literal is never re-split: `src/backend/annotation_checks.cpp`
   around line 1943 ("probed, Audit G6's t05"), `src/backend/pp_scan.cpp` lines 9 to 10, `src/backend/pp_scan.h` line 7,
   and `internal/encoding.md` wherever it says the same. Send the corrected "As built" and "Open" text for record 0074
   item 18 in your report (the orchestrator edits the record).
5. **Extend the attack script and the fuzzers** with a lone-quote family (Audit G7: today's families start the left
   operand with a pp-number or an identifier only): every unterminated-literal left operand of the probes above, the
   formed-quote route (`p3_formed.c`), each of `'`, `"` and the prefixes, with live targets (`_Pragma`, `__COUNTER__`, a
   tainted libc++ macro in C++), plus must-pass controls with identifier outer operands.

## Task 3: proofs (on a frozen build)

When the change is done and formatted, build once, copy the binaries to `build/m4.5f3/s4/frozen/r7/` with their
sha256, write them in your state file and tell the orchestrator (SendMessage is not needed: write report 2 and hand
back if you must wait). Then, against `build/m4.5f3/s4/base/`, into `build/m4.5f3/s4/r7/`:
- the probes `build/m4.5f3/s4/probes/r7/*.c` through the front end (`scripts/cerastes-fe.sh`, default options and
  `--cerastes_walk`) and Audit G7's `internal/pending/m4.5f3/s3/probes.tar.gz` members `audit-g7/y02.cpp` (walk),
  `y03_lone_quote_verify.cpp` (`build/cerastes verify --std=c++20`): all refused; every earlier audit probe still
  refused, the must-pass ones still passing (round 6's list);
- `scripts/regen_vpr.py` and `scripts/vprdiff.py` against the base: every `.vpr` and `.map` identical; a program the
  base wrote and r7 does not is listed with its reason (expected: only `tests/annotations/pp_char_sep_harmless.c`, which
  the owner moved to rejected);
- `scripts/rejections.py --base` and `rejtexts.py`: the only changed rows are the four files Q-s4-1 names
  (`pp_char_sep_harmless.c` and `negative/pp_char_sep_relex.c`, `.cpp`, `pp_counter_paste_three.c`; give each one's new
  lines exactly) and the test-mutator's new pins; **any other changed row is a STOP**;
- the VIR self-test identical to the base; the walker listings (`cmpwalk.py`) and the front-end-only and walk sweep:
  no difference outside `negative/pp_*` and the four files;
- `python3 scripts/run_tests.py --check-headers`; `scripts/format.sh --check`; attack.py (all cases, 0 fail) and the
  fuzzers (the new family: 0 misses; the base binaries miss the lone-quote family: the control).
Write report 2 with every count and the record text, and hand back. Stop every process you started.
