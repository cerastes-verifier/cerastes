# edg-backend, report 1: Part F's code (rule (f) widened; rule (d)'s allowance for system lists closed)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci. Final binary: sha `42969275c284...`, BUILT
2026-12-25T20:00:19Z (cerastes-fe `44e8ca27...`). Baseline: sha `e1a723ba...` (copy in `build/ci/s1/baseline/bin`).
[R] = run or read by me; [I] = inferred. No counsel call.

## 0. Read first: one condition beyond the record's text

The record's three conditions on a use `M(n)` do not cover a parenthesis that ANOTHER list opens:

```c
#define UL_C(c) c ## UL
#define LEFT(a) Q_ ## a
#define Q_UL_C(x) x
#define LP LEFT(
#define RP )
#define SPLIT (-1 < LP UL_C(9223372036854775808) RP)
```

No parenthesis of SPLIT's own text is a call's, `UL_C` is no parameter and no `##` operand, yet `UL_C` is taken apart.
gcc-16 and clang-21 take `#if SPLIT` false [R: `edg-backend/probe/split.c`]; cerastes would take it true [I: the
tests agent's `apart.c` shows the front end's side; not run end to end, it needs a fixture header]. So the build also
asks what (h) asks: every list that the condition reaches has balanced parentheses (`PpDefined::balanced`, in
`reached_causes`), else no number is exempt. It only narrows. The record needs that sentence, and the fixture wants
the SPLIT shape as a test (no unit row can hold it: it is not a pure function).

## 1. The diff (4 source files of src/, plus one bullet of internal/encoding.md)

`src/backend/annotation_checks.cpp`
- `struct PpMacro`: new field `system_numbers` (constant, name of the macro whose argument it is, or empty).
- `pp_macro_definitions`: a system list's digit-leading constant not above 2^64 - 1 is no longer skipped, it goes to
  `system_numbers`. `d.constant` holds what it held.
- `known_constant_macro` (new): every definition of `M` is a system one, function-like, of the `p ## S` shape, and
  `nS` passes (d).
- `system_constant`: three shapes per definition (parentheses; `M(n)`; one name that `system_constant` accepts, with
  the set of passed names). `system_reach` as before.
- the comment above `refused_paste`.
- `report_evaluated_otherwise`, lambda `reached_causes`: reports a `system_numbers` entry unless every reached list is
  balanced and `known_constant_macro` holds.

`src/backend/pp_scan.cpp` / `.h`
- new in the unnamed namespace: `number_of_use` (conditions (ii) and (iii)), `plain_name_end`, `bare_integer`,
  `integer_suffix`.
- new public: `pp_number_call`, `pp_suffix_paste`, `pp_constant_passes`.
- `read_identifiers`: records `PpHazards::number_calls` for a macro's list (`macro_text`): `kind == Op::ident`
  (condition (i)), no `##` before, `number_of_use`.
- `pp_identifiers`: `number_calls` is intersected over the four readings; the `macro_operands` intersection became the
  lambda `intersect_hz` used by both (same behaviour).
- `PpDefined` gained `in_call` (set by `pp_defined_uses`, which (iii) reuses on the list's text before `M`).

`src/driver/selftest.cpp`: rows for the three public functions and for `number_calls`.
`internal/encoding.md`: the (f) bullet (the three shapes). NOT changed, not mine: the **(c), (d)** bullet (line 2916)
still says a system file's unsuffixed decimals are paste arguments; it needs 1708's rule.

`paste_cause`'s text is unchanged.

## 2. What `d.list` can hold, and how the new functions take it [R: EDG macro.c 8833, make_definition_string]

The IL's text after name and parameters, trimmed: tokens as written (end-of-token marks dropped), parameter names,
` ## ` for `##` and `%:%:`, `#` / `#@`, `__VA_OPT__(`, literals as written, universal character names for letters
outside ASCII; comments and splices do not occur. A variadic parameter is `...` or `p...`. A macro with no stored text
(`__LINE__` and the like) has an empty list. The new readers accept only plain ASCII identifiers (`$`, `\u`, bytes from
0x80 fail), blanks (and closed block comments, as `plain_number_call` does), and an `n` that is the digits of its base
alone (`5u`, `1e5`, `1.0`, `0x1p3`, `09`, `1'000`, `1_0` fail). `S` is one of the 22 suffixes of `u` and `l`/`ll`.

`integer_kind` answers `none` for text that is no integer constant (`1e5UL`, `09L`), so `pp_constant_passes` checks
both halves itself. `integer_kind("0x8000000000000000L")` is `none`: base 16 counts as unsigned and the suffix is
plain, which is right (a non-decimal constant takes an unsigned type where the signed one cannot hold it). Run [R]:
gcc-16, clang-21 and cerastes all take `0x8000000000000000L > 0` true (`cerastes verify`: verified `r == 1`);
`-1 < 0x8000000000000000L` in a program's line is refused by `pp_value_wraps` (#3634). The record's parenthetical
"not from 2^63 on without a `u`" is looser than (d), which says decimal.

## 3. Uses of `system_constant` [R: grep]

Only `refused_paste`, twice: for `bare` names and for `numbered` names. It is right there in all three shapes: the name
is replaced by a list that is complete in itself, so nothing that follows becomes an argument. `refused_paste` has two
callers: a condition line, and a program macro that a system condition expands (its `raw_body` as `bare`), so
`#define P UINTMAX_MAX` is accepted on that route too, as the record says. `system_constant_maker` is untouched.

## 4. Proofs on the final binary [R]

- Viper: `regen_vpr.py`, 33,624 files (16,812 `.vpr` + maps) byte-identical to the baseline, 0 differing, 0 missing
  (`edg-backend/vpr2`, `cmpvpr.py`). 16 files only new (four new tests, two modes); the eight of
  `pp_system_limits_ok{,_wrong}.c` are also identical under the baseline binary.
- Refusals: `rejtexts.py`, 6,380 runs: 6,372 identical; the 8 that differ are new test files of this session that were
  edited after the baseline (`edg-backend/rej2` against `baseline/rej`).
- Same files with both binaries (`cmp2.py` over the 17 new or changed test files, 31 runs): 10 differ in output, 8 in
  outcome. The list: `build/ci/s1/edg-backend-flips.md`. No existing test changes outcome or output.

## 5. Tests run [R]

- `build/cerastes --selftest`: 1153 checks passed (one of my rows was wrong on the first build: `F(1)` is itself a use).
- Direct runs of the 134 files of `tests/scalar` that are `pp_*` or name `ambiguous_source_text` (`direct.py`,
  `silicon_timeout`): every accepted one reaches Silicon; `check.py` flags 25 runs, all an artefact of its tag parser
  (`pp_value_wraps` is an EDG-numbered error; command-line refusals have no line), and those are identical to the
  baseline in the refusal proof.
- With Silicon, both modes, one at a time (`silicon2.tsv`): `pp_value_wraps_ok`, `pp_system_limits_ok`,
  `pp_paste_system_constant_use_ok` verify; their three `_wrong` twins give `postcondition` at their line.
- `scripts/format.sh --check`: 167 files conform. Build: no warning.

## 6. Not run, unsure

- Not run: `run_tests.py`, `SystemFixtureTests`, `run_selftests.py`, `check.sh`, `lint_viper`, anything on macOS.
- Apple's real `<stdint.h>` lines are not seen by me; if they differ from Libc's, the form refuses (fail closed).
- New refusals a user could meet, all fail closed: a system macro reached by a condition that holds an unsuffixed
  decimal from 2^63 anywhere but in a clean `M(n)` (also `W(M(n))` with a pass-through `W`, and any reached list with
  unbalanced parentheses). Where such a number is the argument of a macro that is not known, the message at that line is
  now (d)'s constant instead of (f)'s paste (same category, same line).
- glibc's `__UINT64_C` has two definitions here, the front end's and `<stdint.h>`'s, both `c ## UL` [R: `--il_display`];
  `UINT64_MAX`, `UINTMAX_MAX`, `SIZE_MAX` and the rest of `probe/c.c`, `probe/cpp.cpp` are accepted.
- My stopped runs (the proofs of the earlier binary) left no process. The verifier processes alive at hand-back are
  not mine (`cases.cpp`, `perturb_folded`).
