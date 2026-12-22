# edg-backend-667 report 1 (phase 1: plan only; no file under src/ edited; no verifier run; no process left)

Plan: `$S/edg-backend-667/plan.md` (S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10). State: `$S/edg-backend-667-state.md`.
`$S/go-667.md` does not exist yet: I wait for it before phase 2.

## The four answers
1. **Splices: yes [R].** `splice_lines` (src/backend/pp_scan.cpp:56-92) joins backslash, optional blanks, newline before tokenizing; an identifier takes the
   (line, col) of its first character (`sp.line[start]`, `sp.col[start]`). Probe `$S/edg-backend-667/probe_splice.cpp` (g++ over pp_scan.cpp): `#if __ED\<nl>G__` gives
   `__EDG__ @1:5`; `__EDG\<blanks><nl>__` gives `__EDG__ @3:9`; `#undef __OPTIMIZE__` gives `__OPTIMIZE__ @5:8`.
2. **Predicate [R].** Files: `own_source_file` (annotation_checks.cpp:1990-2003, = `!is_system_file(full_name)`; library dirs first, `<cerastes.h>` and system dirs true;
   vlibc `src` is not a system dir, verify_main.cpp:728). Positions: `seq_in_verified_file` (il_query.cpp:124-149), same decision. **The design's `!seq_is_protected` goes**
   (macro_channel.cpp:54-61 = system || library || vlibc source: it would exempt in D2 what D1 refuses). A root with no position is reported with no position (fail closed), and the differential will show whether that fires.
3. **Taint [R/I].** `pp_tainted_macros` (annotation_checks.cpp:2168) is parameterized by a `targets` set (+ optional `reaches` map for "which listed name"); the old call passes
   `kPpTargets` and behaves identically. This rule feeds it the **non-own** definitions only. A second `PpPool` (not the existing one with more triggers: that could change the old
   rule's verdicts) with triggers = listed + tainted. `#define`/`#undef` operands are exempt before both lookups (new `PpHazards::macro_operands`, immediate-next identifier only, the two readings intersected).
   Today's tainted names [R, taint.py over `--list_macros` of 19 C / 20 C++ headers]: C: `__GNUC_PREREQ __bos __glibc_clang_prereq __glibc_has_attribute __glibc_has_builtin __glibc_has_extension __glibc_objsize`;
   C++ adds `_LIBCPP_CLANG_VER _LIBCPP_HIDE_FROM_ABI _LIBCPP_HIDE_FROM_ABI_AFTER_V1 _LIBCPP_ODR_SIGNATURE __has_keyword`. In the suite only three tests name one (all refused earlier by 0074 item 18).
4. **Texts**: plan.md §5 (one tag, one `%s`: `"%s: cerastes would verify another program than the one that is built (decision 0011 item 4, question 667). Test a macro of your own instead, and give the same -D to cerastes and to your build"`,
   with five forms of the `%s`: direct, reached, formed, expansion record, command-line body, each ending in the listed name's group clause).

## Things for the orchestrator (decisions or notes)
* **The list has 86 names, not 88**: the design's table sums to 86 (A 20, B 33, C 4, D 18, E 11). The record gives no count. I build 86.
* **Reports per line.** I add to the record's "once per line and name": the records pass (c) skips a root on a line the text routes already reported (else `#if __GNUC_PREREQ(4, 0)` is 3 errors on one line). Tell me if you want otherwise.
* **Two errors for one cause, literally as the record is written** (test authors should know): `-DX=__EDG_VERSION__` + `#if X` = command-line body (no position) + tainted read of `X` at the `#if` line; a used `#define M __EDG__` = the body line + the use line.
* **Fail closed beyond the record:** a listed name inside a raw string, a character literal or a pp-number is a direct read (the reader reports those runs for the paste rule); an ordinary string and comments are not. `#define F(__EDG__)`: the parameter is a read.
* Design: no static deferral list; the new scan runs at the gate (re-reads the own files), so the "last, only when nothing else was reported" order is by construction. `check_preprocessor_operators` is not touched except through the parameterized `pp_tainted_macros`.
* Files phase 2 touches: src/backend/{config_macros.h,config_macros.cpp (new), pp_scan.h, pp_scan.cpp, annotation_checks.h, annotation_checks.cpp, macro_channel.h, macro_channel.cpp, diagnostics.def, encode.cpp, CMakeLists.txt}, src/driver/selftest.cpp, internal/encoding.md.
