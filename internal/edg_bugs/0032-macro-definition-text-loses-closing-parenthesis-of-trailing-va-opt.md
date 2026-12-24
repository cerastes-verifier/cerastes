# 0032 — The text of a macro definition that ends in `__VA_OPT__(...)` lacks the closing parenthesis

- **Labels:** `bug`
- **Found:** cerastes M5b session 3. Reproduced on unmodified upstream `6c9d69db9f` (`main`, 2026-12-23),
  `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** open, not fixed
- **Upstream issue:** not filed

## Summary

When a macro's replacement list ends with a `__VA_OPT__(...)` operand, the text that the front end rebuilds for the
definition omits the operand's closing parenthesis. `--list_macros` writes such a definition, and the IL macro entry
holds the same text, from which the C++-generating back end writes a `#define` that does not compile (with
`RECORD_MACROS_IN_IL`). The macro itself expands correctly.

## Reproducer

```c++
#define G(...) 0 __VA_OPT__(+ 1)
#define H(...) __VA_OPT__(1) + 0
```

Command: `cpfe --c++20 --list_macros va.cpp` (`EDG_BASE=bases/docker/dev-env/gcc`).

**Actual** (the two lines of the output for these macros):

```
#define G(...) 0 __VA_OPT__(+ 1
#define H(...) __VA_OPT__(1) + 0
```

**Expected:** as `g++ -std=c++20 -dM -E` (15.2.0) and `clang++ -std=c++20 -dM -E` (21.1.8) write them:

```
#define G(...) 0 __VA_OPT__(+ 1)
#define H(...) __VA_OPT__(1) + 0
```

## Confirmation

Upstream `6c9d69db9f`: `#define E(...) 0 __VA_OPT__()` is written `#define E(...) 0 __VA_OPT__(`, and
`#define S(...) #__VA_OPT__(a)` is written `#define S(...) #__VA_OPT__(a`. A `__VA_OPT__` operand that something
follows (`H` above) is right.

With the same upstream built with `-DRECORD_MACROS_IN_IL=1`, `cpfe-cp --c++20 --gnu_version=150000
--gen_c_file_name=va.gen.c` writes `#define VA(__VA_ARGS__...) 0 __VA_OPT__(+ __COUNTER__` for
`#define VA(...) 0 __VA_OPT__(+ __COUNTER__)`, and `cpfe` on `va.gen.c` reports "missing closing parenthesis for
__VA_OPT__".

## Suggested fix

`src/macro.c`, `make_definition_string` (line 8762 at `6c9d69db9f`): the closing parenthesis is put out at the top of
the loop over the sections of the replacement text (`if (ptr == end_of_optional_text)`, after line 8809), so it is
never reached when the operand's last section is the last one, because the loop ends at `rt_end`. Repeat the test
after the loop:

```c
    if (ptr == end_of_optional_text) put_ch_to_temp_text_buffer(')');
```

Not built or tested.

## Impact on cerastes

None known: cerastes reads this text in `annotation_checks.cpp` (the hazards of a macro's replacement list, the comparison of two
definitions of one macro, the GNU comma form), and a missing last `)` hides nothing from any of them (read, 2026-12-24).
