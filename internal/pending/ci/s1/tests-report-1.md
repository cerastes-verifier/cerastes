# tests agent, report 1 (CI side session: Part C and the tests of Part F), 2026-12-25

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci. Old binary: sha e1a723ba... (copy in W/build/ci/s1/baseline/bin).
New binary: sha a4f9ac1c... (BUILT 19:47:40Z). All claims [R] unless marked [I].

## 0. To read first: rule (d) still has a hole after 1708 (unsound, needs a shaped system header)

System header: `#define UL_C(c) c ## UL`, `#define LEFT(a) Q_ ## a`, `#define Q_UL_C(x) x`,
`#define APART (-1 < LEFT(UL_C(9223372036854775808)))`. A program with `#if APART` selecting `return 1` or `return 0`:
cerastes verifies `r == 1` in c23 and c++20; gcc-16, clang-21, g++-16, clang++-21 build a program that returns 0. The old binary
verifies it too. Cause [I]: the number is exempt as "n of a use M(n) of a known constant macro", but the use is taken apart by a
left paste before M is expanded; the parenthesized form of (f) does not forbid a left paste (only the line form does).
Files: build/ci/s1/tests/probe/apart.c and probe/hdr/sysfix_probe_doubt.h (names there are SYSFIX_P_*; copy the header into the
fixture directory to rerun; it is removed now). Possible closes [I], not mine to choose: exempt n only where nothing the object-like
macro reaches pastes written text onto the left; or only where `M(n)` is the whole list, or the whole list but for parentheses and
operators (no other macro's argument). No test written: it would fail today.

## 1. Files written (all mine; `add -N` done)

Part C:
- tests/memory/negative/register_asm_label.c: `; platform: linux` on the `c-only:` line, nothing else.
- tests/memory/negative/register_asm_label_macos.c (new): `x19`, `; platform: macos`, same three expect lines at L13/L14, same twin.
  Here: `SKIP  tests/memory/negative/register_asm_label_macos.c: runs on macos only (decision 0031)`. First run in CI (question 160).
- tests/README.md: one Edit on the platform paragraph (two more tagged tests).

Part F:
- scripts/testdata/system_fixture/include/sysfix_stdint_shapes.h (new; every macro commented).
- tests/scalar/pp_paste_system_constant_use_ok.c (verified, native-ok; 15 terms: the accepted makers and numbers, both list shapes,
  two good definitions, chains of one and two links and to a parenthesized list, a no-paste maker, the unsigned paren shape, and a
  system header's condition over `#define SYSFIX_CFG SYSFIX_UMAX`); negative/pp_paste_system_constant_use_ok_wrong.c (L90).
  It includes the fixture, whose big constants are defined and unreached: unreached ones are not reported.
- tests/scalar/pp_system_limits_ok.c (real <stdint.h>: UINTMAX_MAX, UINT64_MAX, INTMAX_MAX, SIZE_MAX) and
  negative/pp_system_limits_ok_wrong.c (L34). Before this: pp_value_wraps_ok.c held only UINTMAX_MAX,
  source_system_paste_in_condition.c (twin-exempt) holds UINT64_MAX and SIZE_MAX, INTMAX_MAX was held by none.
- tests/scalar/negative/, all `rejected cerastes-ambiguous_source_text`, one refusal per line:
  - pp_paste_system_constant_list.c (4: sign before, text after, two uses, first of two definitions of no shape)
  - pp_paste_system_constant_argument.c (3: a name, 1+1, digit separator)
  - pp_paste_system_constant_maker.c (12: left paste, via a two-parameter paster, one definition pastes left, one pastes nothing,
    name not function-like, maker uses another macro, `+ 0` after the suffix, a function-like name after the suffix, two
    parameters, variadic, `## 0`, `## lL`)
  - pp_paste_system_constant_signed.c (2: signed suffix on 2^64-1 and 2^63; the message is (d)'s constant, not a paste)
  - pp_paste_system_constant_chain.c (3: chain ending in a signed-before list, a self-closing chain with a paste reached through a
    removed definition, a chain the program starts: `#define MINE SYSFIX_IMAX`, `#if MINE > 0`)
  - pp_paste_system_constant_system_condition.c (1: `#define SYSFIX_CFG SYSFIX_UMAX_C(5)`, at the #define)
  - pp_paste_program_constant.c (MYMAX with UINTMAX_C), pp_paste_program_constant_redefined.c (program redefines a system name with
    the same text), pp_paste_command_line_constant.c (-DMYMAX=UINTMAX_C(5); reported at the condition's line, not `@ none`)
  - pp_system_constant_big.c (5: question 1708)
- Not tracked: build/ci/s1/tests/ (gen.py writes the generated tests, run.py runs files directly, logs).

## 2. Results

Old binary, first drafts: every accepted shape refused for the paste (8 lines in each positive and twin, both modes); every refused
neighbour refused for the paste at its line, both modes, except the two shapes dropped below.
New binary (tests/new-*.log): positives verify (c23, c++20); twins give `postcondition` at L90 / L34; every refused file gives
exactly its expected lines, both modes, each naming the pasting macro (the signed and big files name the constant);
the system_condition file says "a condition of a system header expands the macro ... which reaches the pasting macro SYSFIX_UMAX_C".
pp_value_wraps_ok.c verifies and all pp_value_wraps_* behave as their expect lines say; source_system_paste_in_condition.c verifies,
source_paste_reached_from_if.c, source_system_paste_{of_parameters,on_the_left}.c, source_system_condition_paste.c refuse as before.
Harness: `MEM_ONE=24G memrun python3 scripts/run_tests.py -v -j 1` over all new tests, both register tests and pp_value_wraps*:
`96 passed, 0 failed, 1 skipped, native-ok runs: clang 21, GCC 21`, exit 0 (tests/run_tests.log).
`run_tests.py --check-headers`: `14066 of 14066 headers ok, 0 orphan golden files, 1 skipped`.

Question 1708, before and after:
| test line | old binary | new binary |
| SYSFIX_BIG (bare) | probe: `r == 1` verified, gcc/clang return 0 | refused, names 9223372036854775808 |
| SYSFIX_BIG_PAREN | same | refused, same |
| SYSFIX_BIG_PASTED (`c ## L`, parens) | same | refused, names 18446744073709551615 |
| SYSFIX_BIG_SECOND, SYSFIX_BIG_INNER | the whole five-line file verified (r == 5) while a native build returns 0 | refused |
| glibc limits, SYSFIX_UL_PAREN | (not run on the old binary for the limits) | verified |
The probe itself: build/ci/s1/tests/probe-1708.md.

## 3. Changes after a first run (question 160); no expect tag changed

- SYSFIX_BIG_INNER: `1 + 9223372036854775808` -> `0 | 9223372036854775808`. With `1 +` the front end's own diagnostic fires on the
  system macro (#3634 in c23, #61 in c++20) and hides the four other lines of the file. It is refused either way.
- Dropped "a constant macro / chain link that is the PROGRAM's, named from a system list": refused first, alone, as
  `cerastes-program_macro_in_system_file` (it masked the other lines). A redefinition of SYSFIX_IMAX_C by the program likewise.
- Dropped floating (1.5, 0x1p3), `## LLL`, `## _x`, `5u` with `UL`: the front end refuses the constant itself (#31/#847, #19/#2486),
  in both modes, and cerastes's paste message does not appear. GCC and Clang refuse them too.
- "Two parameters" has no valid use `M(n)`, so that line (`M(5, 6)`) has two reasons; the variadic `(v, ...)` pins condition (1) alone.
- The positive's `-X < 0` uses a signed constant: on an unsigned one it wraps and is refused by pp_value_wraps.

## 4. Outside my files

scripts/test_run_tests.py, `SystemFixtureTests` (class at L19247): only
`test_the_fixture_headers_exist_and_each_is_used_by_a_test` fails now (ran the class: 5 tests, 1 failure). Change (the check below was
tried in Python against the tree and holds):

        self.assertEqual(names, ["sysfix_has_alias.h", "sysfix_has_args.h", "sysfix_has_cfg.h", "sysfix_has_operand.h",
                                 "sysfix_has_own.h", "sysfix_has_param.h", "sysfix_has_tail.h", "sysfix_has_wrapper.h",
                                 "sysfix_stdint_shapes.h"])
        self.assertEqual(sorted(p.name for p in SYSTEM_FIXTURE_DIR.iterdir()), names)
        # record 0011 item 4 (d) and (f) are scalar rules: their fixture header is used in tests/scalar
        for name in names:
            area = "scalar" if name == "sysfix_stdint_shapes.h" else "memory"
            tests = "".join(p.read_text() for p in (REAL_ROOT / "tests" / area).rglob("*.c"))
            with self.subTest(name):
                self.assertIn(f"<{name}>", tests, f"{name} is used by no test")

and in the class docstring "so that tests/memory holds" -> "so that tests/memory and tests/scalar hold".
tests/README.md line 431 (system fixture section): "(each fixture header used by a test of `tests/memory/`, nothing else in the
directory)" -> "(each fixture header used by a test of `tests/memory/`, `sysfix_stdint_shapes.h`, for record 0011 item 4 (d) and
(f), by one of `tests/scalar/`; nothing else in the directory)".
Platform tests: nothing counts or lists them. PlatformTagTests/PlatformTagRunTests (test_run_tests.py L14246-14285) and L21362 use
temporary files; regen_vpr.py, rejections.py, run_contracts.py read `header.platform` generically. No change needed.

## 5. Other findings about the rule's text and behaviour (none unsound)

- `#define X M(0x8000000000000000)` with `(v ## L)` is accepted (`X != 0` verifies) although (3) says "not from 2^63 on without a
  `u`". (d)'s own test concerns decimals; with `-1 < X` the front end reports #3634. No wrong value seen. Wording of (3).
- (2) says S is "letters u, U, l, L"; the build requires a real suffix (`lL` refused). (3)/"one plain number" does not say n has no
  suffix; the build refuses `M(5u)` in a list and accepts it written on a line. Both fail closed; wording.
- The front end takes `5lL` in a condition without a word; GCC and Clang refuse it. No wrong build; not this change.
- A ring of system macros with no paste verifies and reads 0: rule (f) says nothing (matches the text).
- `#define MINE UINT64_MAX` then `#if MINE > 0` on a program's line is refused (paste), with glibc, as before this change, while
  `ID(UINT64_MAX)` and the system-condition route (`#define SYSFIX_CFG UINT64_MAX`) are accepted. Over-refusal a user can meet.

## 6. Not run, owed, unsure

- macOS: register_asm_label_macos.c's lines and pp_system_limits_ok.c on Apple's <stdint.h> first run in CI.
- Not run: SystemFixtureTests with the proposed change; the rest of test_run_tests.py; check.sh. No run_tests.py run is owed.
- No counsel call. Probe headers removed; the fixture directory holds the eight old headers and sysfix_stdint_shapes.h.
- I started and stopped one probe run of my own (process group 475282); none of my processes is left.
