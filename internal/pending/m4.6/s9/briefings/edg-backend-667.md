# edg-backend-667 (M4.6 session 9): design only, question 667 (configuration macros a verified file may not read)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s9`). Role `edg-backend-667`: report
`$S/edg-backend-667-report-<k>.md`, state `$S/edg-backend-667-state.md`, scratch `$S/edg-backend-667/`. **Machine share:
1 run, and no Silicon at all**: the front end (`scripts/cerastes-fe.sh`, the frozen base binaries `$S/frozen/base/`),
native compilers' `-dM -E`, and the regeneration hook (`--cerastes_verify_selftest=silicon_timeout`) only.
**You edit nothing under `$W/src`, `$W/tests`, `$W/scripts`, `$W/doc`, `$W/internal`.** Design only: this session builds
nothing for 667; the design is the input of a later session.

**The question** (the owner's answer (a) to question 667, `internal/questions.md` "M4.6 session 9"; background in record
0075 item 14, the paragraph "macOS (amended in session 8 ...)" and its residuals S2 and S3, and
`internal/pending/m4.6/s8/audits/auditor-report-a-1.md`, `-a-2.md`): since session 8 the driver predefines
`_FORTIFY_SOURCE=0` on macOS, so `#if _FORTIFY_SOURCE > 0` in a program's own text reads 0 under cerastes and 2 in the
native build; on Linux GCC's `-O2` defines 3 there; `#ifdef __EDG__` already verifies a branch the native build never
compiles. What is verified is then not what is compiled: unsound in principle (no instance in the suite). The owner:
"refuse a verified file's own text that reads a configuration macro the two builds define differently, after a design
(which macros; record 0011 item 4's macro tracking exists)".

**Deliver `$S/667/design-667.md`** with [R]/[I] marks:
1. **Which macros.** Compare the predefined macros of cerastes's EDG configuration (C23 and C++20, Linux; macOS from the
   CI profile's evidence in `internal/pending/m4.6/s7/mac/` and `s8/` where it exists) with gcc's and clang's at the
   native profiles' flags (`scripts/ci_toolchains.toml`, the native-ok flags of `scripts/run_tests.py`), with and
   without `-O2`: list every macro defined differently or only on one side (`_FORTIFY_SOURCE`, `__OPTIMIZE__`,
   `__OPTIMIZE_SIZE__`, `__NO_INLINE__`, `__EDG__`, `__EDG_VERSION__`, the compiler-identity and version macros, ...).
   Propose the set to refuse, with the reason for each in or out (a macro the verifier and every native build agree on
   is out; a macro whose value can change a program's meaning is in).
2. **Where and how.** The macro tracking of record 0011 item 4 and the macro channel (`program_macro_in_system_file`,
   the preprocessor rules of `verifying.adoc`'s "Preprocessor operations that change its state"): what EDG reports for a
   read of a macro in `#if`, `#ifdef`, `defined(...)`, `#elif`, and in an expansion in the program's own files (not
   system headers, which must keep reading them); which hook positively identifies such a read; the diagnostic tag
   (new, with its `diagnostics.def` line) and text; where the driver's own `-D` interacts (S3: the driver's define is
   read outside an `#if` line).
3. **What changes.** Grep the suite (tests/, doc examples, vlibc's sources that cerastes verifies) for own-text reads of
   every macro in the set: list each file that would be refused (a flip needs the owner's word), and propose the pins
   and their must-verify neighbours (invariant 2).
4. **The record text** (an amendment of record 0075 item 14 or a new item of record 0011), in the record's style, and
   the page sentence for `verifying.adoc`.
5. Risks: a macro read inside a macro body defined in the program but expanded only in a system header; `__has_include`,
   `__has_builtin`; C++ feature-test macros (`__cpp_*`), which may legitimately differ; `NDEBUG`.
Report 1 when the design is written; hand back. Remove every scratch process before you do.
