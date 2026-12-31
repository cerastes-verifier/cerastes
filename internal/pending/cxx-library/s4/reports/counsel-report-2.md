# counsel, call 2: before Commit B (7af7dc2762), the build's check
**PROCEED AFTER THE CHANGES.** Before the final cut: 1 (one name in both lists) and 2 (texts). No hole in the exemption; nothing goes to the owner. Programs and scripts: S/counsel-2/ (p/, run.sh = hook, cc.sh = compilers).

## Findings
1. **Should fix, in this cut. One ABI switch that changes a size on macOS is missing: `_LIBCPP_ABI_NO_RANDOM_DEVICE_COMPATIBILITY_LAYOUT`.** (Fail-open in the check; cerastes's verdict on the default library is right.)
   - `<__random/random_device.h>:29-38`: on Apple the class keeps `int __padding_` unless the name is defined. The measurement ran on Linux, where the branch is not read.
   - `p/rdapple.cpp` (the Apple branch forced on Linux, line included): clang++-21 compiles it both ways; `sizeof(std::random_device)` is 4, and 1 with the switch. cerastes takes `sizeof(std::random_device)` as far as Silicon (`p/lc_rd.cpp`, hook, Linux). No Mac run.
   - libc++ 21 defines the name only for `_LIBCPP_ABI_VERSION >= 2` (`__configuration/abi.h:86`), so no ordinary build is refused.
   - Record item 6 says "every `_LIBCPP_ABI_*` that changes a header's text when a build sets it": adding it follows the rule.
   - Repair: one line in cerastes.h, one in `library_switches()`, the name in PINNED, "5 names and 28" in the record, with "read from the header, not measured".
2. **Should fix, texts only.**
   a. **msg-b.txt** describes (ii) before the last repair: "beside an #undef of a name that it tests". Say: "in a program that defines or undefines a name that the line reads".
   b. **verifying.adoc, "Let the build check it"**: "or with one of the library's switches that change its classes" is false for `_LIBCPP_ABI_ALTERNATE_STRING_LAYOUT`: `p/lc_plain.cpp` with that -D compiles and runs. Add to the last paragraph: "nor `-D_LIBCPP_ABI_ALTERNATE_STRING_LAYOUT`, which pass:[libc++] sets itself on Apple's 64-bit Arm".
   c. **Same paragraph and the record's stated limits**: "defines a switch as its own name" is too narrow. `p/own_abi_name.cpp` has `constexpr int abi = 1;`; cerastes accepts it with the line (hook), and g++-16 and clang++-21 with `-D_GLIBCXX_USE_CXX11_ABI=abi` compile it, exit 1: the header's `#if` reads 0, the line reads 1. Add "or as another name that your program declares". No code: such a flag is contrived, and it is the limit already stated for the other names.
3. **Note.** The page's list of names leaves out `__builtin_strcmp`, and "a macro of `<cerastes.h>`" is wider than the rule (the check and its helpers). The refusal itself names the directive.
4. **Note.** Every refusal of the line still ends "Test a macro of your own instead, and give the same -D to cerastes and to your build", which is no help there. A later session may drop it; not now.
5. **Note.** libc++ defines `_LIBCPP_DEPRECATED_ABI_DISABLE_PAIR_TRIVIAL_COPY_CTOR` itself on FreeBSD (`abi.h:119-121`): the line refuses every build there. Fail closed, cerastes does not run there; half a sentence in the record.
6. **Note.** `internal/questions.md` has no entry for what this part settled without the owner: (i), (ii), the measured list, the name left out. Log them at the close.
7. **Note, not this commit's.** `sizeof(char[std::string().max_size() % 1000])` ends in EDG's internal error #2656 (exit 3, fails closed), also on frozen/base without the line.

## The questions
1. **(ii) is built as written: settled, fails closed.**
   - *Names:* `build_check_names` takes every token of the lists that is no parameter and follows the header's helpers. The tested names are arguments in the outer list, so they are in it.
   - *Directives:* I found none that `own_macro_change` misses. A digraph `%:define` of a helper in a skipped group is refused; an #undef of the other library's names beside the line is accepted, as it should be. A file that cannot be read refuses.
   - *Empty `candidates`:* `records` and `places` are filled only in the loop over `candidates`, so there is no exemption. A broken record tree stops the loop and is reported by the pass itself (macro_channel.cpp:1362).
   - *Other route:* a program's own `constexpr int _GLIBCXX_RELEASE = 16;` before the include, to satisfy the line under libc++, is refused.
   - *Rest:* a system header that undefines a tested name is not looked at. In /usr/include only assert.h (C only) and c++config.h do so.
2. **No name on the list is defined by an ordinary build here: settled.** From the headers (libstdc++ 15 and 16, libc++ 21) and from builds with the line of its own library: g++-16 and clang++-21 over libstdc++ 16 (-pthread, -fno-exceptions, -fno-rtti, ASan and UBSan, _FORTIFY_SOURCE, _GLIBCXX_ASSERTIONS; -O2 -fhardened and -fopenmp with g++ only), clang++-21 over libc++ (hardening modes, -fexperimental-library, ASan). -Wall -Wextra -Wpedantic -Werror is clean over libstdc++ 16. For g++-15 with its own line I rely on edg-backend-B-3's runs.
   **`_LIBCPP_ABI_ALTERNATE_STRING_LAYOUT`: leave it out, stated (his proposal), with 2b.** `max_size()` does change (606 to 798, modulo 1000), but cerastes accepted none of the 14 programs I wrote to bring it into a verified value (13 refusals, 1 internal error), so no accepted program is known to differ. Owed: a line in internal/notes/m5.md that the session that accepts member calls or objects of library classes adds the name.
   *Alternative:* test it unless `__APPLE__` is defined. It closes the case now, for a platform branch in the header, in the driver's table and in the self-test's strict reader. Not worth it before a value can reach a program.
3. **True but for 2a to 2c and 3.** Confirmed by runs: other library (undeclared version macro, in cerastes and both compilers), other major, the messages quoted, hex number, own macro, skipped group, the other platform's header, -fpack-struct and -fshort-enums unseen.
4. **Nothing of the M4.8 agreement is touched.** No `-Xss`, no new check that expects status 3, DRIVER_SELFTEST_MIN unchanged; the driver's count is 6279 (+166 for the session; finding 1 raises it, report the new number). Both branches edit src/driver/selftest.cpp, encoding.md, annotations.adoc and verifying.adoc: an ordinary merge.

## Checked
In the sources: b3.diff, the candidate's diff of src, include, doc and internal; no existing `expect:` line or golden changed; no inhale or assume. checkb on this very tree: tests 83/0 and 4/0 (second pass), driver 6279, vir, fingerprint, values, compiler, buildcheck, contracts, static 15 of 15, all green.
From the reports, not rerun: the scans (0 differing), the mutants, the audits' runs, g++-15 over the 133 headers.
## Needs
The pool runs now on b5 (c41da90aa6), which lacks finding 1. On the final cut: checkb.sh again with the pool, because cerastes.h and the driver change.
