# edg-backend, M4.6 session 1: Part A (record 0075 items 1 and 2)

Read first: `build/m4.6/s1/briefings/common.md`; your state file `build/m4.6/s1/edg-backend-state.md`; **record
0075** (`internal/decisions/0075-chars-and-strings.md`, filed: items 1 and 2 closely, and "Not built"); the P93
report `build/m4.6/s1/edg-backend-report-3.md` §1 (F1), §2 (the literal sites and IL fields). Record 0075 wins over
the plan. **Your files:** `src/backend`, `src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`,
`internal/il-inventory.md`. **Machine share: 1 verifier run.** Builds through `flock build/m4.6/build.lock cmake
--build build/cmake`. The il-analyst (`src/vir`, `src/viper`) does `check.cpp`'s twin of F1 and its self-test cases
in parallel: agree the exact rule with it through the orchestrator (or by writing it into your report), so the two
checks accept exactly the same shapes. The test-mutator writes Part A's tests (`build/m4.6/s1/test-mutator/
part-a-tests.md` lists them).

## 1. Item 2: an array initialized from a string literal

At `encode.cpp`'s string-initializer sites (about 3698 for a local, 16674, 16754, 16854 for a global and a `static`
local; P93 §2's table): for an array whose element is `char`, `signed char` or `unsigned char` and an initializer
that is a `ck_string` of an **ordinary** literal (`literal_kind` "ordinary string literal", `character_kind` `chk_char`;
in C23 also a `u8` literal, whose type is `char [N]`: say what you do with it and why), build exactly what the braced
list of the literal's bytes builds today (0059 item 4, 0063's initializers): element `k` is byte `k` of `value` for `k
< length` (the length counts the terminator when it fits and any embedded zero), zeros for the rest of the array
(`partial_aggr_value`), each byte read as the element type's value (EDG's bytes are unsigned: for plain `char` and
`signed char`, a byte of 128 or more is that value minus 256). Positive identification: anything else at those
sites keeps its refusal, and a wide, `char16_t`, `char32_t` or C++ `char8_t` literal is refused naming M8. `char
s[3] = "abc"` (C, no room for the terminator: length 3) is accepted with no terminator.
- **The too-long case** (C: `char s[2] = "abc"`, EDG warning #1828 "string literal too long -- excess characters
  ignored", the constant already cut): refused by the driver, `--diag_error=1828` in C mode beside `1162`
  (`src/driver/verify_main.cpp` about 574), with a comment in the style of #1162's (record 0075 item 2, record 0020
  item 5's union rule: gcc warns with no option). Check that the refusal points at the C line.
- Update the messages at those sites: a form still refused names its home (M8 for wide/UTF literals; the compound
  literal from a literal stays M8 as Commit R left it).
- `internal/encoding.md`: a short paragraph for item 2 where 0063's initializers are described.

## 2. Item 1's exception (F1): a value-preserving conversion of a later class's read

`forall_later_class_arithmetic` (`encode.cpp` about 20977; called about 21346 to 21353; text about 21359): a
`Convert` over a read of a class other than the first is counted as arithmetic. Change exactly this: a conversion
whose target integer type's range contains its operand's integer type's range (an integer promotion of a character
or `short` read to `int`; `unsigned char` to `int`; any widening that keeps every value) over a **plain element
read** of a later class is not counted; every other conversion (narrowing, sign-changing, to or from a non-integer)
and every unary or binary arithmetic stays refused with today's text. Use the same range predicate the encoder
already uses to decide that a conversion needs no `conversion` row (find it: the lowering emits no row for a
widening conversion; the il-analyst confirms that in `lower.cpp`). Say in your report which function decides "no row
needed", and that the two checks (yours and `check.cpp`'s) now use the same predicate.

## 3. Proofs (with the il-analyst's change in the same build; the orchestrator says when both are in)

Build, freeze to `build/m4.6/s1/frozen/a/` (as `base/bin/`), then: `regen_vpr.py --out build/m4.6/s1/a/vpr` and
`vprdiff.py` against `base/vpr` (only new files; no existing program's Viper or map changes: a change is a STOP);
`rejections.py build/m4.6/s1/a/rejections.txt --base build/m4.6/s1/base/rejections.txt --bin-dir <frozen a>` (the
lines that go: F2's `array_reject_string_array.c` only; the lines added: Part A's pins) and `rejtexts.py` into
`build/m4.6/s1/a/rej-out` with a diff against `commit-r/rej-out`; the VIR self-test into `build/m4.6/s1/a/selftest`
(the old outputs identical; new cases listed); `scripts/format.sh --check`. Report as `edg-backend-report-5.md`
(outcome first; each command, exit, counts). Do not run `run_tests.py` (the test-mutator holds the runner).
