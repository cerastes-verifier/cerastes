# il-analyst-667ev (M4.6 session 10): the evidence for question 667's list of configuration macros

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s10`), then the design
`internal/pending/m4.6/s9/667/design-667.md` §1 (which macros, how they were compared, §1.6 the commands) and §2.1
(what the front end records). Role `il-analyst-667ev`: report `$S/il-analyst-667ev-report-<k>.md`, state
`$S/il-analyst-667ev-state.md`, scratch and outputs `$S/667/evidence/`. **Machine share: 1 run, no Silicon at all**:
the front end (`cerastes-fe`, the driver's `--cerastes_print_edg_command`), the native compilers' `-dM -E`, greps. Use
the frozen base binaries `$S/frozen/base/` when its `README` exists (wait for it; until then `$W/build/cerastes` and
`$W/build/cerastes-fe` are the tip's and may be read, as nobody rebuilds them before the go). **You edit nothing under
`$W/src`, `$W/tests`, `$W/scripts`, `$W/doc`, `$W/internal`.**

**Why.** The record (decision 0011 item 4, new sub-item) refuses a program's own reads of a **closed list of exact
names** (the design's groups A to E, 88 names). A name that the two builds define differently and that is not on the
list is accepted, and a program that reads it can verify a branch the native build does not compile: that is an
unsound residual, so the list's completeness is a soundness question. The design's probes and tables were deleted
with `build/m4.6/s9`; the record cites evidence that must be on disk again.

**Deliver** (each claim [R] with the command or file, or [I]):
1. **The comparison, regenerated** (design §1.1, §1.6): cerastes's EDG configuration (C23 and C++20, Linux:
   `$S/frozen/base/cerastes --cerastes_print_edg_command c23|c++20` and `cerastes-fe --list_macros` with `EDG_BASE`
   set as `src/driver/verify_main.cpp` sets it) against gcc-16 and clang-21 (the CI profile `ubuntu-26.04` of
   `scripts/ci_toolchains.toml`; the harness's `native_command` flags in `scripts/run_tests.py`) at `-std=c23` /
   `-std=c++20`, at `-O0` to `-Og`, and the design's flag matrix; over an empty file and over a header set (C: the C
   headers the suite includes; C++: the library headers the suite includes). Scripts and tables under
   `$S/667/evidence/`.
2. **The classification of every name whose value or presence differs** after normalizing spellings of the same
   value: (a) on the list (group A to E); (b) group F or G (deferred by the owner); (c) the same value spelled
   differently; (d) user-controlled (`_GNU_SOURCE`, `NDEBUG`, ...); (e) **anything else**: list each such name with its
   values on each side and say whether a program could read it to change what it means (for instance
   `__STDC_IEC_559__`, `__STDC_ISO_10646__` and the rest of glibc's `<stdc-predef.h>`, which gcc and clang include
   implicitly; `__GCC_IEC_559`, `__FLT_EVAL_METHOD__`, `__GCC_ATOMIC_*`, `__GCC_HAVE_SYNC_COMPARE_AND_SWAP_*`,
   `__SIZEOF_FLOAT128__`, `__STDCPP_DEFAULT_NEW_ALIGNMENT__`, `__GXX_WEAK__`, `__DEPRECATED`, `__gnu_linux__`, the
   `_LIBCPP_*` names that libc++ defines and libstdc++ does not, such as `_LIBCPP_STD_VER`). Recommend for each class
   (e): add to the list (which group, with the reason) or leave off (with the reason, in the design's §1.3 terms).
3. **System macros whose replacement list names a listed name that is undefined under cerastes** (for instance
   `__OPTIMIZE__`, `_FORTIFY_SOURCE` on Linux, `__SSP_STRONG__`, `__PIC__`, `__GLIBCXX__`, `__EXCEPTIONS`): grep the
   driver's system include directories (glibc, libc++, the clang resource directory, as the driver passes them) for
   `#define` lines whose replacement list names one; name two or three that a program could invoke from its own text
   (an object-like or function-like macro a program may reasonably write), C and C++. The test-mutator-667 needs one
   for its test (E1): message the orchestrator as soon as you have one.
4. **The taint prediction:** with the front end's macro table over the header sets (`--list_macros`), compute the
   system and predefined macros whose replacement list names, directly or through other macros' replacement lists, a
   listed name; and say whether any macro a program ordinarily writes is among them (`assert`, `NULL`, `INT_MAX`,
   `SIZE_MAX`, `bool`, `true`, `errno`, `EOF`, `offsetof`, `va_arg`, `CERASTES_*`, `static_assert`, the `<ctype.h>`
   macros, ...). Then grep `tests/` and `doc/modules/ROOT/examples/` for own-text uses of every tainted name: each
   use is a predicted flip if the build refuses tainted reads. Report the list.

Report 1 when 3 is done (short: the macro names for E1); report 2 with 1, 2 and 4. Hand back after report 2. Remove
every process you started before you hand back.
