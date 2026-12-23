# il-analyst report 2: brute-force `#if` comparison (question 1021)

**Outcome: no condition that EDG accepts without an error has a truth or 64-bit value different from clang-21 or gcc-16, apart from `u`/`U`/`u8` character constants.** [R]

Setup: EDG = `i/stock/bin/cpfe` (m5b-i, built 13:50 local; copy in `ila/ppdiff/`), `--clang_version=210108`, `--c23` / `--c++20`, `--diag_error=pp_value_wraps` (#3656); `clang-21`/`clang++-21`, `gcc-16`/`g++-16`, preprocess only. Random expressions of depth <= 4 over your literals, constants, operators and macros; seeds 11/12/13 (u run: 99). Scripts `ila/ppdiff/{ppdiff,vd,over,over2,over3,uconst,uan}.py`, raw `res-*.jsonl`, `u-*.jsonl`.

| | C23 | C++20 |
|---|---|---|
| expressions | 300,000 | 300,000 |
| EDG accepts with no error on the condition (of these unsigned) | 233,803 (73,717) | 231,600 (73,347) |
| other truth or value than clang or gcc | **0** | **0** |
| accepted by EDG, rejected by a compiler | 0 | 0 |
| clang differs from gcc (all flagged by EDG) | 659 | 682 |

Values: each accepted expression was compared through `(E) == <value computed in Python>`; where any tool's bit differed, all 64 bits were compared (1,133 C, 1,163 C++).

**clang against gcc:** only shift counts out of range or negative (undefined behaviour); EDG flags every one.

**The diagnostic is what stands between.** With #3656 at its default severity EDG's own value differs from clang/gcc where it computes in `int`: character constants in both languages (`'a' << 32` is 0 for EDG, 416611827712 for both compilers); in C++ also `true`, comparisons and logical results (`(1 == 1) << 32`, `!0 << 40`). All are flagged.

**`u`/`U`/`u8` constants (cerastes refuses them; count only):** silent differences in 232 of 10,136 accepted expressions (C23) and 230 of 9,855 (C++20) that hold one, e.g. `~U'a'`, `u'a' - 98 > 0` (false for EDG, true for both compilers). This also shows that the harness catches a difference.

**Over-refusals** (flagged, but clang, gcc and EDG's own unraised value are equal):
- most are real 64-bit events: unsigned wrap, signed overflow, shift count out of range, negative value converted to unsigned (by design);
- with no such event: 914 (C23) and 2,106 (C++20) of 300,000 (random inputs; not a rate for real code). Every one is a shift: (a) a left shift of a negative value, even by 0 (`(-2) << 1`, `(-1) << 0`; undefined in C, defined in C++20, so an over-refusal in C++); (b) a shift by 32 or more of an operand EDG computes in `int`, where the result still agrees (`'a' >> 63`, C++ `true >> 63`). Expressions written without parentheses were left out of this count (my classifier does not parse them).

Not covered: `__has_c_attribute` / `__has_cpp_attribute` / `__has_builtin` and predefined macros (they differ by emulation, not by arithmetic); depth above 4; comma; `--c17`/`--c++23`.
