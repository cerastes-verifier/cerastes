Proceed after the changes. 5 questions answered; 1 further matter sent back (an existing hole beside rule (f), item 6: the owner's).

Lines: AC = src/backend/annotation_checks.cpp, PP = src/backend/pp_scan.cpp (both at HEAD), REC = internal/decisions/0011-verify-driver.md (your worktree).

MAIN FINDING. As written, the text accepts lists that are refused today and that the front end evaluates otherwise than GCC and Clang, if a system header holds them: `#define N IMAX_C(18446744073709551615)` with `IMAX_C(v) (v ## L)`. A cheap closed form removes that and the two other trusts (questions 2 and 3), keeps Apple's lists and keeps every "accepted" shape of the new fixture header.

**Proposed form ("the known constant").** N is accepted when `system_reach(N)` holds and every definition of N is object-like and either `pp_parenthesized` (as today) or exactly `M(n)`, n one plain number, where every definition of M
 (1) is function-like with ONE plain parameter p: `d->definition` begins with `M(p) ` (a variadic one is written `p...` or `...`, so it fails);
 (2) has the list exactly `p ## S` or `(p ## S)`, S one or more of `u U l L`;
 (3) gives `integer_kind(n + S) == IntegerKind::none` (PP 219; (d)'s own classifier).
N then leaves `nS` or `(nS)`, one integer constant that (d) itself passes. `system_constant_maker` is not needed for M. Apple's published Libc has `UINTMAX_C(v) (v ## UL)`, `INTMAX_C(v) (v ## L)` (`ULL`/`LL` without `__LP64__`), `UINTMAX_MAX UINTMAX_C(18446744073709551615)`, `INTMAX_MAX INTMAX_C(9223372036854775807)` (apple-oss-distributions/Libc, include/stdint.h 72-77, 160-161; read today, not the Xcode 27 SDK's copy).

1. **Equivalence. Soundness first: not complete as argued. Advice: use the known constant, which needs no equivalence argument.** Where N and a written `M(n)` differ:
 - The number: a written one passes (d), the list's does not (AC 2250-2259). The one difference that matters; see 3.
 - `defined N`: N is not expanded; `defined M(n)` reads M. No paste, and (h) keeps its own rule. Harmless.
 - N as another macro's argument: that macro is a root of its own, so any that pastes is refused (AC 5643-5667). With `#x` the strings differ, but a string is an error in a condition. Harmless.
 - Expansion again: "cannot show" is wrong. M's list may name N; then N stays unexpanded inside N's expansion and is expanded after a written `M(n)`. If M's expansion ends in a function-like name that takes `(N)` from the line, the standard leaves open whether N is expanded. Only with odd headers; (2) excludes both.
 - N followed by `(`: see 2.
 - Several definitions, `#undef`: covered. All definitions of a name count at any place (`all_of`, AC 5603; `pp_reached_macros`, AC 2401); a program's or `-D` one fails `system_reach`. M undefined at the use leaves `M(n)`, an error everywhere.
 - Comments, splices: not in the list (4). Digraph paste: the IL writes every paste as ` ## `.
 - A second route you do not mention: AC 5878 passes a PROGRAM macro's `raw_body` to `refused_paste`, so `#define P UINTMAX_MAX` that a system header's condition expands becomes accepted too. The record says that route has no `NAME(number)` form (REC, after your text). Fine with the known constant, but say it.
 - `#define P UINTMAX_MAX` with `#if P > 0` in the program stays refused, as with glibc (P is the root and reaches the paste).

2. **Parentheses. Soundness first: opens what the parenthesized form closes, for an odd header only.** Before the name: nothing new (`-N`, `F N`, `ID(F N)` behave as with glibc's list or a written `M(n)`; a pasting F is a root and refused). After it: if M's list ends in a function-like macro's name, that macro takes its argument from the program's line, any argument, not one number. "No more than the first form" is true, but it is more than the second form allows and rests on trust. (2) closes it: a number is no macro name.

3. **Rule (d). Soundness first: the text as written widens the trust.** glibc's shape has the same trust today, so it is "the same kind", but lists refused now become accepted with it. If M pastes no `u`, `18446744073709551615L` reaches the condition: `signedness` by PP 270-273, the class of Audit A's N1 (`-1 < 9223372036854775808` false here, true there). Yes, I would ask more of the new shape: condition (3), one call. Leave the parenthesized shape alone here (item 6). If M pastes nothing, (f) never refused the line and 1703 changes nothing there.

4. **Building it. No soundness content. Advice:**
 - `d->list` is the right text: the IL's string after the name and parameters, blanks trimmed (AC 2244-2246), built from tokens (EDG macro.c 8833, `make_definition_string`: a paste is ` ## `; pp_scan.h says it holds no comment and no newline). Skip blanks between tokens. A `__LINE__`-like macro has an empty list and fails.
 - Identifier: `is_plain_id_char`, not starting with a digit (as `pp_one_identifier`, PP 2461); `$`, UCNs and non-ASCII then fail closed.
 - `plain_number_call` returns only a bool and does not say where `)` is: the new function must check that `)` is the last character and return the name AND the number.
 - Two pure functions in pp_scan (list -> name and number; definition -> suffix S), with rows beside `pp_parenthesized`'s in src/driver/selftest.cpp 2102-2107. `integer_kind` is local to pp_scan.cpp: wrap it as `pp_above_u64` does (PP 2515).
 - `system_constant` is used only at AC 5646 and 5653, both in `refused_paste`; its callers are AC 5850 (condition lines) and 5878 (see 1). Correct the comments at AC 5600 and pp_scan.h 200-206, and internal/encoding.md's **(f)** bullet ("by two routes").
 - Refused rows to add to the fixture tests: `IMAX_C(18446744073709551615)` with `(v ## L)`; `IMAX_C(9223372036854775808)`; M ending in a function-like name (`v ## L + TAKES`); M with two parameters. The fixture's refused rows stay refused.

5. **Wording to change** (REC, your text):
 a. "where the name is a macro that the first form accepts with a number" -> conditions (1) to (3).
 b. "Why it adds nothing ... cannot show" -> "Why: the name leaves exactly one integer constant on the line, `nS`, in parentheses or not, and that constant passes (d)'s own test; nothing after it can become an argument, and no name is formed."
 c. Delete "What the first form leaves open ... function-like macro's name)" and "the constant macro's own conditions are the first form's (...)".
 d. "because such a list gives it a suffix by a paste" states what the code does not check. -> "on the assumption that ...; not checked for the parenthesized shape; the new shape is checked by (3)". Drop "is trusted of system headers in both".
 e. "an unsuffixed decimal from 2^63" is too narrow: the code skips every constant that starts with a digit and is not above 2^64 - 1, so also `9223372036854775808wb` or `...z` (AC 2254).
 f. "is not this form" -> add: a chain is not either. Apple's `PTRDIFF_MAX` is `INTMAX_MAX` and `PTRDIFF_MIN` is `INTMAX_MIN` (Libc 166-167): both stay refused in a condition on macOS, while glibc's are accepted. Outside the approved form; list it as a stated over-refusal and tell the owner, since a user will meet it.
 g. Add the AC 5878 route (1).
 h. doc verifying.adoc's (f) bullet needs no new promise; "a system constant such as `UINT64_MAX` or `SIZE_MAX`" stays true.

6. **To the orchestrator, for the owner at once. Soundness first: unsound as I read the code; NOT run.** Independent of 1703 and older than it (2e0ad03014). A system header's `#define BIG 9223372036854775808` with `#if -1 < BIG` in the program: no paste, so (f) is silent; AC 2250-2259 leaves `constant` empty, so AC 5809 is silent. The front end should take the other branch than GCC and Clang (Audit A's N1, there on a written constant). `(__INT64_C(18446744073709551615))` is the same through a paste. It needs a header read as a system one (`-isystem`) that writes such a constant; no toolchain header is known to. I found it only as a parenthesis in internal/encoding.md ("(c), (d)": "its unsuffixed decimals are paste arguments") and in the code comment, not as a listed limit. Probe: that header in the system fixture, one program, `cerastes verify` against gcc and clang. Closing it fail closed: count such a decimal unless it is the argument of a known constant macro by (1) to (3); glibc's `(__UINT64_C(...))` must keep passing. Not in this session's scope without the owner's word.

**The alternative not taken:** your text as it stands (same trust for both shapes). It works for Apple and glibc, but newly accepts the lists of 3 and leaves 2 to trust. The known constant only narrows inside 1703 (a), so it needs no new question; it departs from the plan's "a `system_constant_maker`": log it as a deviation.

**Checked:** REC item 4 (a) to (k); the code named in the brief; AC 2079-2109, 2401-2420, 5857-5885; PP 212-274, 1030-1043, 2461-2519; EDG macro.c `make_definition_string`; the fixture header and its test as they stand now; Apple's published header. From the brief, unverified: your two probes. No src/ change existed yet when I read.
**Needs:** (i) the SDK's own lines, from a macOS job: `grep -n 'INTMAX_C\|INTMAX_M\|PTRDIFF_M' "$(xcrun --show-sdk-path)/usr/include/stdint.h"`; if they differ from Libc's, the form fails closed and line 36 stays red. (ii) The probe of item 6.
