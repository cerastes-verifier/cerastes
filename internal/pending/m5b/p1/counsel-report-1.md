# Counsel report 1 (2026-12-26): 1601, 1602, 1603

Two answered (1601, 1603), one sent back with no objection (1602: list and rule text). Part G can start on (B) with the conditions below. `W` = the m5b worktree, `F` = `W/../m5b-fork/src`.

## 1601, the carrier
**Soundness:** (B) fails closed against EDG's reading. It keeps, and does not widen, two known gaps between EDG's reading and a native build (condition 1).
**Settled:** "(B): the text scan finds the pragmas; one off the list is exempt only where EDG's raw listing marks its line `S` in every occurrence, in both readings; anything unknown is refused. A deviation from T-P's 'else (ii)'; the owner is told."
**Why the `S` mark holds** [read, not run]:
- `currently_in_pp_if_skip` is set TRUE in one place only, `skip_to_endif` (F/preproc.c:723); the other writes are 474/479 (off while an `#elif` is evaluated, restored), 810 (restored) and 5663 (init).
- Inside `skip_to_endif` every directive but the conditionals is ignored, so no pragma runs while the flag is TRUE.
- A line is written `S` only if the flag was TRUE when it was read (lexical.c:9847) and still is when it is written (6625). A live pragma's line would have to be read inside the skip and run after it. Only the tail of `#endif /*` over lines gets there; it is forced to `N` (p29, `F-live`), and rule (5) of `ambiguous_source_text` refuses it.
**Attacks tried:**
- *Not found as a directive:* `%:`, comments, splices and macro arguments are found (pp_scan.cpp:879-899, 1140-1155). UCNs, lone CR, NUL, `*/ #` after a token, and texts read two ways are refused already.
- *Header included twice:* p30 shows `S` then `N`; "every occurrence" decides it. A guarded second inclusion prints nothing, and the first decides.
- *Two names:* the scan reads `full_name` (annotation_checks.cpp:2719), the `L` record prints `file_name` unescaped (lexical.c:6267). Needs condition 3.
- *Group opened inside a macro's arguments:* same `skip_to_endif`, but no probe has it. Needs condition 6.
- *`#ifndef __CERASTES__`:* exempt it. Ordinary code there is by design not read (0074:789; 0011 item 4), so refusing only the pragma would guarantee nothing.
**Conditions:**
1. **The draft's sentence "A pragma in a skipped group is not judged: no compiler reads it" (records/0017.md, item 3) is false.** A native build reads it under `#ifndef __CERASTES__` (by design) and under `__cpp_*` or `__AVX2__` (0011 item 4's stated residual, question 672 (ii), M8). Write "the front end skips it in both readings", name both gaps, and tell the owner that (A) would have closed the second for pragmas. `__GNUC__`, `__clang__`, `__EDG__`, `__OPTIMIZE__` are refused already.
2. The new list in `PpHazards` is merged as a **union** over the four readings (`merge_hz`, pp_scan.cpp:1435), never intersected as `macro_operands` is.
3. Match listing files to scanned files by file identity (`filesystem::equivalent`, as two_readings.cpp does for the header). A listing name that does not resolve, or holds `"` or a control character: nothing is exempt in that run.
4. Compare the listing's text of the line with the file's (trailing blanks and CR aside); a mismatch is refused. This catches a miscounted line. Count only `N` and `S` lines; `X`, `L` and diagnostic lines (`W ...` in p29) do not count.
5. Both listing runs must exit 0; anything else is exit 3. Register the listing files for the signal cleanup (`g_files` has four slots). Do not require their standard output to equal the first readings': `--list` changes when comments are deleted (lexical.c:11302).
6. Tests. Must-verify: off-list pragma under `#ifdef _MSC_VER`, in a file and in an own header. Must-fail: header twice, live the second time; a symlinked second name; live only in the erased reading; `#if 1` inside a macro's arguments; `%:pragma`; a comment over lines. Probe `#if 0` inside a macro's arguments before the code.
7. The gate stands after `readings.finish()`, beside `refused_pragmas` (verify_main.cpp:860-871), and only when that is empty.
**Alternatives:** (A) is sound and simpler, but drops the plan's must-verify, contradicts G3 ("not judged") and newly refuses programs. It is the fallback if a condition fails, and then `mark` must stay listed (1602). (C): no rule for macro arguments; out.

## 1602, `mark`
**Soundness:** none at this pin; off the list is the closed side if a later merge teaches EDG `mark`.
**To the orchestrator:** it changes the plan's list (G1) and words the owner approved in 1037 (a). I see no objection: put it in the text the advisor reads and name it to the owner with 1601. Leaving it in the message would tell a user that a refused pragma is accepted.
**It depends on 1601:** `tests/scalar/source_warning_comment_closed.c` is `verified` and holds `#pragma mark` in a skipped group. Under (B) it stays verified; under (A) with `mark` off the list it would flip (invariant 1).

## 1603, the builtins
**Soundness:** (A) fails closed.
**Settled:** "(A): the 16 names are refused as identifiers of verified files, C++ only, last gate, home M5.0; the owner is told that 1042's reason ('never accepted at the old pin') was wrong and that programs verified today are newly refused."
**Why:** it is T-B's own "else" in the plan, and 1042 is the planner's, not the owner's. No use in `tests/`, `doc/`, `include/`, or vlibc's `main` and `more-functions` [grep]. C needs no rule: EDG refuses them there (il-analyst).
**Say in the record:** a name formed by a paste is not seen; no wrong program is known from it, since the IL holds the result type. Must-verify twin: `std::remove_pointer_t` in verified code.
**No reason to prefer (B):** it needs a verdict per name and position, and `__remove_extent(int[n++])`, where clang differs from EDG and g++, was tried in one position only (not under `sizeof`).

## Also found
- **should fix:** `briefings/edg-backend-g-1.md` gives G neither `src/backend/pp_scan.{h,cpp}` nor the scan loop in `annotation_checks.cpp` (`check_preprocessor_operators`); (B) edits both. Session s15-15 was told a function split without them (state log, 14:40Z): tell it.
- **note:** Audit G's brief should name the `S` marks as new trust and carry the attacks above.

**Checked:** the plan §2, §3, §6; the fork code cited; listings p05, p07, p08, p13, p28, p29, p30; the scan, readings and driver code; 0011 item 4, 0074 item 18; the pragmas in `tests/` and `doc/`. **From the reports, unverified:** the native 4 against 63, T-G, T-B's position tables, the one Silicon run.
**Needs:** the probe of condition 6 (il-analyst-2, no Silicon); the time of a listing run on a file with system headers.
