# edg-backend-m2 report 1 (M4.6 session 3, question 624: the macro channel; built)

## Outcome

**BUILT, no STOP.** GO-M's probe (A) passed on every point before any rule code was hooked in; the rule (design 2, GO-M B, C, D) is built, and the frozen binary is
`build/m4.6/s3/frozen/m/` (`cerastes`, `cerastes-fe`, `cerastes-vir-selftest`, `cerastes-fe.sh`, `README` with sha256 written last). Every claim [R] below was run this session.

- The channel is closed for every shape of the probes: z01 (c23 and c++20), z03, z04, z05, z06 (`-D`), m04, m09, m10, d01 (erased `__nonnull`), a nested macro
  (`#define __attribute__(x)` before `<stdio.h>`: refused at `sys/cdefs.h:79`, a replacement-list invocation), a library file (`#define const` before the fixture's
  `lib_restrict_ok.h`) and vlibc's twin (`string_src_macro_return_twin.c`). Feature macros stay accepted.
- Every existing program's Viper and map is byte-identical (regeneration of the corpus, vs frozen/v2p's regeneration of the same corpus); the VIR self-test, the
  walker goldens (136) and the walker oracle are unchanged; the 9 pins of design 4 (11 runs) give byte-identical output (same single first error); the rejection
  record differs from frozen/v2p's only in 19 new tests of this feature (test-mutator-9's and the `string_*macro*` tests), each now refused with the new tag at its
  expected line, none a test that existed with another verdict.
- One finding on the way, fixed before the freeze: the first cut did not refuse `tests/vlibc/negative/string_src_macro_return_twin.c` (the macro lives in a vlibc source
  file, which my first definition of "program-defined" exempted). Now a macro of a vlibc source file expanded in a *library/system* header is a violation; the file's
  own use of its own macro is not (`is_vlibc_own_use`, in the V2 marked place).

## Step 1: the probe [R] (GO-M A), before any rule code in the build

Built with only `MACRO_INVOCATION_TREE_IN_IL=1` added (`flock ... cmake --build build/cmake -j 6`, 99 objects, 25 s; `build/m4.6/s3/edg-backend-m2-build1.log`; binaries copied to `edg-backend-m2/probe/`).
- records: `cerastes-fe.sh --c23 --il_display` of z01: `num_macro_invocation_records` 683, depth 4, record 633 = `putchar`, `start.seq 4222` (stdio.h), parent 0, `assoc_macro` the program's `#define`; d01: 653 records, 27 of `__nonnull` (the erased attributes); m04: 372. (`edg-backend-m2/*.il`).
- (i) a macro `#define`d, `#undef`ed and `#define`d again: each is its own `a_macro`; `i01_undef_redefine.c` is refused at line 4 (the second define). (ii) the pasted name's `start`: not probed (no program-reachable pasted name exists in a system header at hand; [I] the design's reading). (iii) predefined macros' records (`__has_c_attribute`, `__STDC_VERSION__`, ...) appear; harmless (`is_predefined`). 
- (iv) the 136 walker goldens (`golden_check.py`: frozen/v2p and the new front end both equal the golden, 136/136) and `scripts/walker_oracle.py` (136 goldens, 1924 facts checked, 0 failed): unchanged.
- (v) cost, front end alone, Debug build, a machine under other agents' load: C++20 TU with `<regex> <iostream> <vector> <map> <string> <algorithm> <memory>`, user time: without the option 35.9, 38.7, 39.5 s; with it 34.1, 34.4, 39.3 s (an earlier pair 24.6 vs 34.2 s median of five ran under changing load: the same binary ranges 24.6 to 39.5 s; no cost is distinguishable); peak RSS 429 MB -> 458 MB (+30 MB, +7%). A C TU of 11 system headers plus `tests/scalar/warn_accepted_neighbours.c`: 0.15 s both, 31 -> 33 MB.
- VIR self-test: `cerastes-vir-selftest` is not rebuilt by the option (no EDG header); 4487 lowering, 1205 rejection, 0 problems; output dir identical to `v1d/selftest` (`diff -rq`: 0).
- Regeneration with the probe binary (`m/vpr-probe`, 11323 written) against frozen/v2p's regeneration of the same corpus (`m/vpr-v2p`): `vprdiff`: 11323 identical, 0 differences.

## The rule as built (hunks, file:line)

| file | lines | what |
|---|---|---|
| `cmake/EdgFrontEnd.cmake` | 76-81 | `MACRO_INVOCATION_TREE_IN_IL=1` with its comment |
| `src/backend/edg_il.h` | 47 | `CERASTES_REQUIRE_(MACRO_INVOCATION_TREE_IN_IL, 1)` |
| `src/backend/macro_channel.h` (new, 30 lines) | all | `report_program_macros_in_protected_files()`, `line_is_if_or_elif_directive()` (no EDG header: the driver's self-test uses it) |
| `src/backend/macro_channel.cpp` (new, 330 lines) | 36-60 V2 block (`in_vlibc_source`, `is_vlibc_own_use`, marked `// 0075 item 15 (V2):`), 53 `seq_is_protected`, 88 `is_program_defined`, 113-203 the file reader and directive classifier, 220 `root_is_in_if_directive`, 270 `report_program_macros_in_protected_files` | the pass |
| `src/backend/CMakeLists.txt` | 37 | `macro_channel.cpp` |
| `src/backend/encode.cpp` | 43 (include), 42833 (the call, in `verify_encode`, after `enc.run` and the `reported_count() != 0U` return, before `vir::check_program`) | the last gate |
| `src/backend/diagnostics.def` | 139-141 | `program_macro_in_system_file` |
| `src/driver/selftest.cpp` | 20 (include), 1250-1286 (`test_directive_classifier`), 1288 (the call) | 23 checks of the classifier |
| `internal/il-inventory.md`, `internal/encoding.md` | new sections at the ends ("M4.6: the macro invocation records"; "No program macro inside a trusted file") | the evidence and the as-built rule |

V2 separability (GO-M D): everything that knows vlibc's source files is the one block at `macro_channel.cpp:36-50` (two functions, `return false;` without V2). Everything else is independent of V1/V2; `diagnostics.def` also holds V1's `byte_range` entry (different hunk), `selftest.cpp` and `encoding.md`/`il-inventory.md` hold V2's hunks elsewhere.

Semantics (positive identification): a record whose `assoc_macro` is **program-defined** (not predefined; or command-line except `__CERASTES__`; or defined at a verified position that is not a library file; or no position) and whose `start` (original position of the name) is **protected** (system by path, so `<cerastes.h>`; library; vlibc source) or unknown (`start.seq == 0`), is a violation, unless (a) the macro is a vlibc source file's and expanded in a vlibc source file, or (b) the root of its invocation chain lies in a protected file at a line that, backslash-continuations joined upward, begins `#`, blanks, `if` or `elif` and a non-identifier character. One report per macro (first violation by record index) at its `#define`, at no position for a `-D` macro. Unreadable file, line beyond the end, comment before `#`: not exempt (fail closed).

## Probes [R] (`build/m4.6/s3/edg-backend-m2/`, `runv.sh file std [options]`: `cerastes verify --keep-vpr --cerastes_verify_selftest=silicon_timeout`)

Refused with `program_macro_in_system_file` (rc 2, one error): z01 c23 (`putchar` in `/usr/include/stdio.h:622`), z01 c++20, z03, z04, z05 (`:3`), m09 (`memcmp`, `string.h:75`), m10, d01 (`__nonnull`, `stdio.h:191`), m04 (`return`, vlibc `string.h:36`), l09 (`return` before `<string.h>` then `#undef`), l08 (`#define const` before `<stdio.h>`, `stdio.h:162`), n04 (`#define __attribute__(x)`: `cdefs.h:79`, a replacement-list invocation), i01 (undef/redefine: line 4), l06 (library fixture header, `lib_restrict_ok.h:13`, `library_fixture` hook), z06 (`-D`: message "defined on the command line", no position), `string_src_macro_return_twin.c` (`vlibc_source_fixture`: line 10).
Accepted (reaches Silicon: rc 3 under the zero-timeout hook, and `verified` in a real run for the two I ran fully, `ok_gnu.c` and `ok_hard.cpp`): `ok_gnu.c` (`_GNU_SOURCE`, `_POSIX_C_SOURCE`, `_FILE_OFFSET_BITS` before `<stdio.h> <stdlib.h> <string.h>`, C23), `ok_posix.cpp` (`_POSIX_C_SOURCE`, `_FILE_OFFSET_BITS` before `<cstdio> <cstring> <vector>`), `ok_hard.cpp` (`_LIBCPP_HARDENING_MODE`), `ok_ndebug.c` (`NDEBUG`), `-DNDEBUG`, `i02_undef_before.c` (the repair: `#undef` before the header), `ok_plain.c`, `n05_nested_wur.c` (`#define __warn_unused_result__`: EDG does not expand it in an attribute argument; its one record is in glibc's `#if`, exempt).
Findings for the test owners (design section 5 vs what exists):
- Design 13 (`-D_GNU_SOURCE -D_FILE_OFFSET_BITS=64`): the driver already refuses `-D` of a reserved name (`_GNU_SOURCE`, `_FILE_OFFSET_BITS`, `_FORTIFY_SOURCE`: `edg_args.cpp`, "is not supported: it is a reserved identifier"); only `-DNDEBUG`-like names reach this rule. `#define _GNU_SOURCE` in a C++ program is refused by R4c (`annotation_macro_changed`: EDG predefines it in C++), not by this rule.
- Design 8 (`#define const` before vlibc's `<string.h>`): R4c refuses it first (`annotation_macro_changed`, `l07`), so the pin that exercises this rule uses `<stdio.h>` (l08) or a library fixture header (l06). Design 10's `assert` shape trips `side_effect_not_evaluated` first; n04 is the nested pin.
- A name the existing checks already refuse (`__s`, reserved names in a library header, `strlen` over `lib_restrict_ok.h`) never reaches this gate: by design (last gate).

## Proofs [R]

- `build/cerastes --selftest`: 254 checks passed (231 + 23 of `test_directive_classifier`).
- Regeneration, `scripts/regen_vpr.py -j 4`, `build/m4.6/s3/m/`: `vpr-v2p` (frozen/v2p, 11323 written), `vpr-probe` (option only, 11323), `vpr-final2` (final binary, 11323, 0 missing). `vprdiff vpr-final vpr-final2`: 11323 identical (the first full cut and the twin fix agree). `vprdiff vpr-v2p vpr-final2`: **11313 in both, 11313 identical, 0 differences**; the other 10 entries are 5 tests that test-mutator-7 moved to `tests/long/vlibc/` while I ran (10 entries: 5 files x 2 modes), regenerated there with both binaries (`vpr-long-v2p`, `vpr-long-new`): 18 entries, 18 identical.
- `scripts/rejections.py` (the latest record v1d's is from before the corpus moved: new tests and a vlibc path artefact differ; so the baseline is frozen/v2p on the same corpus, `m/rejections-v2p.txt`, 4265 runs, 6393 lines) against `m/rejections-final2.txt` (6394 lines): the only changed lines are the 19 tests above (verified or `<error:...>` before; `cerastes-program_macro_in_system_file` at the expected line now): the `macro_channel_*` files of `tests/annotations/negative` and the `string_*macro*` files of `tests/vlibc/negative` (test-mutator-9's, all pre-registered with this tag), the twin included. 0 removed lines of a rejection. MISMATCH set (9) identical to the baseline's (5 vlibc path/test-owner items, 4 `string_src_memset_*` of V2 pre-registrations); none of this rule's tests mismatches.
- The 9 pins of design 4 (`pins.py`: 11 runs: `macro_define_{cerastes,requires,must_init,cerastes_h}_before.cpp`, `reject_macro_false_before_stdlib.c` (2 modes), `string_src_macro_over_contract.c`, `string_reject_fortified.c` (2 modes), `lemma_reject_unanchored_define_static_assert{,_cpp}`): full output (stdout+stderr) byte-identical under frozen/v2p and frozen/m, each with its single first error (annotation_macro_changed / annotation_reserved_library / ghost).
- `scripts/format.sh --check`: 128 files conform. `macro_channel.{h,cpp}` are untracked, so the script does not list them: I ran the pinned clang-format on them by hand (the script will list them once added).
- `scripts/check_edg_config.sh`: ok, and the dump shows `MACRO_INVOCATION_TREE_IN_IL 1`.

## For the orchestrator

1. `scripts/check_edg_config.sh` (not mine) should gain `require MACRO_INVOCATION_TREE_IN_IL 1`; the compile-time guard in `edg_il.h` is in.
2. Commit M without V2: make `in_vlibc_source` and `is_vlibc_own_use` (`macro_channel.cpp:36-50`) `return false;`; `il_query` then needs no V2 symbol.
3. The message prints the protected file as the front end names it (`/usr/include/stdio.h`, the vlibc header's absolute path): an `error-messages` doc example should not quote the path.
4. Residual (design 2.4, accepted): a program macro used only in an `#if`/`#elif` of a protected header can select which of the header's own branches the front end reads. It injects no program text; the feature macros need it.
5. Not probed: (ii) the `start` of a pasted name (`##`) and `_Pragma` inside a program macro invoked from a protected file ([I]: the record is made when the formed name is invoked, with `start` at its first piece).
6. No fallback F1, no Silicon sweep: not needed. Time: Silicon-free throughout; two real verify runs of accepted programs (`ok_gnu.c`, `ok_hard.cpp`) under `setsid timeout 300`.

## Processes and state

No process of mine is left (`ps` checked: the `java`/`z3` seen belong to other agents). Scratch: `build/m4.6/s3/edg-backend-m2/` (probes, `golden_check.py`, `pins.py`, `runv.sh`, logs), `build/m4.6/s3/m/`. State: `build/m4.6/s3/edg-backend-m2-state.md`. Builds: `edg-backend-m2-build{1..5}.log`.
