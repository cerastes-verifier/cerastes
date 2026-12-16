# edg-backend-b3 report 2: Part B proofs on frozen/b1 (cerastes sha256 1f5a3287..., equal to build/cerastes)

Outcome [R]: **no existing program's Viper or map changes; no existing rejection line or text changes (apart from line numbers inside `include/cerastes.h` that moved); the VIR self-test has 0 problems; format conforms.** Run at `-j 4`, no Silicon, no `run_tests.py`; outputs in `build/m4.6/s2/b1/`.

| Step | Command (frozen/b1/bin) | Result |
|---|---|---|
| Viper | `regen_vpr.py --out b1/vpr --cerastes frozen/b1/bin/cerastes -j 4` (287 s) | exit 0: expected 11029, written 11029, **missing 0** (every `str_*` test now regenerates) |
| vprdiff vs base | `vprdiff.py base/vpr b1/vpr` | compared 11029 (10738 in both): **10738 identical, 0 differences**; 291 only in new (the `char_*` and `str_*` tests); 0 allowed, 0 unexpected |
| vprdiff vs a2 | `vprdiff.py a2/vpr b1/vpr` | compared 11029 (10867 in both): **10867 identical, 0 differences** (Part A's 129 `char_*` entries unchanged); 162 only in new (the `str_*` tests) |
| self-test | `frozen/b1/bin/cerastes-vir-selftest b1/selftest` (31 s) | exit 0: **4474 lowering cases, 1181 rejection cases, 0 problems**. `diff -rq b/selftest b1/selftest`: empty (the il-analyst-b3's run, same binary sha256 07b2db78...); against a2 (4457 + 1170): only 34 files "only in" b1 (the 17 new `str_*` cases, .vpr + .map), no file differs |
| rejections | `rejections.py b1/rejections.txt --base base/rejections.txt --bin-dir frozen/b1/bin -j 4` (138 s) | exit 1 (its DIFFERS exit): 4051 runs, 6164 lines (base 3937 runs / 6048 lines at the same code). **Removed: exactly `array_reject_string_array.c` c23 and c++20** (F2). **Added: 116 lines: 52 `char_*` (Part A) and 64 `str_*`; no other added line, no changed line.** The tool no longer fails on `str_reject_atom_predicate.c` / `str_reject_strlen_in_pure.c` (the test-mutator's pins now name `cerastes-predicate` and have a user) |
| rej-out | `rejtexts.py b1/rej-out frozen/b1/bin -j 4` (109 s), then `edg-backend/rejdiff2.py base/rej-out b1/rej-out` | exit 0: common 3935, only in base 2 (F2), only in new 116; **differing 11, every one a pair that is identical once its digits are replaced** [R: script over `b1/rej-diff.txt`]: the line numbers of declarations in `include/cerastes.h` quoted by EDG ("declared at line 148 of ...cerastes.h", "cerastes.h", line 305 note) moved by the added spellings. No wording changed |
| format | `scripts/format.sh --check` | exit 0, 127 files conform |

## Two things for the orchestrator
1. `rejections.py` MISMATCH with the header in 2 runs, both c++20 and both test-mutator pins, an `unexpected warning` the pin does not list: `tests/memory/negative/str_reject_atom_address_taken.c` L12 `variable "pp" was set but never used` and `str_reject_strlen_local.c` L13 `variable "q" was set but never used`. Tool behaviour, not the encoder: the test-mutator should use the variable (or expect the warning). In c23 they match.
2. The 11 differing rej-out files are line-number drift only; if the base for the next session should not drift, regenerate `base/rej-out` after Commit 1 (the older Part A proof had 0 because Part A did not touch `cerastes.h`).

No process of mine is running (the `java` processes in `ps` are other agents'). Standing by for Audit B's fix requests.
