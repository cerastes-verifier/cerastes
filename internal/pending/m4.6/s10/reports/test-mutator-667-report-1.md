# test-mutator-667 report 1: the re-scan at the tip 6e27aaf7 (phase 1)

Outcome: **ONE PREDICTED FLIP** (the design's "no flip" is wrong): `tests/memory/lit_has_paste_not_a_file_query.c`
(`verified`, `mode: c23, c++20`, `native-ok`) forms `__has_c_attribute` (C) / `__has_cpp_attribute` (C++, group E) by `##`
from pieces of its own text and evaluates it in `#if HAS_ATTR(nodiscard)` (line 14). Under the owner's rule it is refused
by both detectors (D1's formable-name pool: `CAT(__has_, c_attribute)`; D2: a record of `__has_c_attribute` rooted in
own text, root `HAS_ATTR`). Its `expect: verified` would flip to `rejected cerastes-config_macro_read`: that is the
owner's (invariant 1). Its negative twin `tests/memory/negative/lit_has_paste_not_a_file_query_wrong.c`
(`error postcondition @ L22`) keeps its verdict (the new rule reports last, after the encoder's error). Seven `rejected`
pins name the positive as their `twin:` (`lit_reject_has_include_pasted{,_code,_header,_operand}.c`,
`lit_reject_has_include_next_pasted.c`, `lit_reject_has_embed_pasted.c`, `lit_reject_has_include_cmdline.c`): they keep
their own verdicts, but their `twin:` target would stop being a positive test. Options for the orchestrator/owner: (a)
re-expect the positive as `rejected` (and re-point the seven twins, or leave them if the harness does not require a
positive twin: not checked here); (b) rewrite the test to paste something that is not a listed name (the pin's point:
a pasted name that is not a file query is accepted: e.g. `__has_` + a non-listed word cannot be written, every other
`__has_*` is either a file query or unknown to the front end); (c) delete it with the pin moved into the new test set.
[R] I wrote nothing to it. The evidence: `build/m4.6/s10/test-mutator-667/scan/paste_scan.py` output (below).

## What was scanned [R] (all under `build/m4.6/s10/test-mutator-667/scan/`)
* `names.txt`: the names of the design's section 1.4 table, groups A to E, parsed from the table (`scan.py` input).
  **The table holds 86 distinct names (A 20, B 33, C 4, D 18, E 11), not 88**: the design's section 1.5 says 88 and
  its own group counts sum to 86. Nothing was left unplaced; the two "missing" names are not in the table (the
  orchestrator may want to know which two the record's list holds).
* `scan.py names.txt <roots>`: comments, string and char literals, raw strings, header names removed, line splices
  joined (the line is the line of the token's start); each hit is `read` or `operand` (the identifier right after
  `#define`/`#undef`). Roots: `tests/`, `doc/modules/ROOT/examples/`, `third_party/vlibc/src`, `third_party/vlibc/include`
  (read only), `scripts/testdata/` (outputs: `scan-out.txt`, `scan-testdata-out.txt`). Files by extension: tests
  8159 .c / 995 .cpp / 34 .h / 1 .inc; examples 416 .c / 108 .cpp; vlibc 4 .c / 3 .h; all scanned.
* `scan-scripts-raw.txt`: a raw word match over every `scripts/*` file (Python, shell, toml: the C text that
  `test_run_tests.py` writes into temp files is inside Python strings, so comments and strings could not be stripped).
* `paste_scan.py`: for each file with `##` (39 files), whether a listed name is a concatenation of 2 or 3 identifier
  tokens of the file's stripped text (the pool, over-approximated).
* `macros/`: the system macros that hold a listed name in their body (`cerastes-fe --list_macros` of the frozen base over
  every header the suite includes; `macros/bodies-with-listed-names.txt`), their closure (`tainted.txt`), and a scan of
  the suite for any use of them in own text.

## Results
* **Reads of a listed name in own text: 2 files, 3 lines**, all refused already by another rule (the design's list):
  `tests/memory/negative/char_reject_macro_version.c:10` and `lit_reject_macro_version_arg.c:23` (`__VERSION__` in code;
  `expect: rejected ...` by the literal rule: see their `expect:` lines), `tests/annotations/negative/pp_has_attr_pragma.cpp:17,20`
  (`__has_cpp_attribute(nodiscard)`; refused by `preprocessor_state_change`). Not re-read: their `expect:` lines name those tags.
* **Operands of `#define`/`#undef`** (exempt): 11 lines in 10 files: `string_reject_fortified.c:7,8` (`_FORTIFY_SOURCE`,
  `__OPTIMIZE__`; `annotation_reserved_library`), `macro_define_has_c_attribute_c.c:7`, `macro_define_has_cpp_attribute_after.cpp:7`,
  `macro_in_active_group.cpp:38`, `macro_not_in_a_string.cpp:38`, `macro_undef_has_c_attribute_c.c:6`,
  `macro_undef_has_cpp_attribute_after.cpp:6`, `macro_predefined_undef_clang_after.cpp:6` (`#undef __clang__`)
  (all `annotation_macro_changed`/predefined-macro refusals), and **`tests/annotations/macros/unrelated_macros.cpp:36`**
  (`#define __has_cpp_attribute(x) 0` inside an `#if 0` group): **not in the design's list** (a `golden` + `native-ok`
  test: the walker run never reports the new rule, an operand is exempt: no effect). Listed here as new to the design.
* **Scripts**: no own-text read. The `linux` hits are prose, paths and Python strings (`ci-linux.sh`, platform names), none
  is C text. The C text with listed names: `scripts/test_run_tests.py:19427-19460` (`#undef __clang_version__ / #define
  __clang_version__ ...`: operands, run through `cerastes-fe` walk mode only, never `verify`), `:19137`
  (`-D__has_cpp_attribute=0` is refused as an option, exit 2), `:3583` (doc text), `scripts/test_object_identity.py:121`
  (`_LIBCPP_VERSION` read from a compiler's `-dM` output), `:20935` and `scripts/vlibc_contracts.py:738` (comments).
  `scripts/testdata/**`: 0 hits.
* **Pools** (`paste_scan.py`): 39 files have `##`; 2 flagged: the positive above and its negative twin (the negative keeps
  its verdict: last gate). The other 37 form no listed name.
* **D2 reach** (expansion through a system macro): the system macros whose bodies hold a listed name, over every header
  the suite includes (C 5565 macros, C++ 3637): `__GNUC_PREREQ`, `__glibc_clang_prereq`, `__glibc_has_attribute`,
  `__glibc_has_builtin`, `__glibc_has_extension`, `__bos`, `_LIBCPP_CLANG_VER`, `_LIBCPP_ODR_SIGNATURE`, and through
  them `_LIBCPP_HIDE_FROM_ABI`, `_LIBCPP_HIDE_FROM_ABI_AFTER_V1`, `__glibc_objsize`: **no suite file mentions any of
  them in own text**. (A header read only under another mode/`-D` was not enumerated: `cerastes-fe --list_macros` shows the macros
  at the end of the translation unit, so a macro `#undef`'d in a header is missing: an under-count, [I].)
* Own-text `-D` options (`verify-options:`): `-DXYZW=__COUNTER__`, `-DCTR=__COUNTER__`, `-DHAVE=__has_include(...)`,
  `-D'X201907L(m)=_Pragma(#m)'` and the like: none names a listed macro.

## Notes for the tests (phase 2)
* The header key for `-D` is **`verify-options:`** (the briefing says `options:`); README's `-D<name>[(<params>)][=<value>]`
  is the open form, and a `-D` test is not `native-ok`-defaulted unless it guards with `#ifndef`.
* Phase 2 goes on now (no runs before the orchestrator's go for a runner).
