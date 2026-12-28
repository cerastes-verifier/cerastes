# 0049 — A line splice with white space in a raw string literal is restored with the newline before the blanks

- **Labels:** `bug`
- **Found:** cerastes M5b keep-written, half B (2026-12-28), a comparison of the lengths of string literals with GCC 16 and Clang 21.
  Reproduced on unmodified upstream `6c9d69db9f` (`main`, 2026-12-23), `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`,
  Linux x86-64
- **Status:** open
- **Upstream issue:** not filed

## Summary

In Clang and GNU emulation a backslash followed by white space and a newline splices lines, and in a raw string literal the three
are restored. Where the literal is a macro argument (and in `--preprocess` output) they are restored in the order backslash,
newline, white space. The literal has the right length and the wrong contents, without an error.

## Reproducer

The first line of each literal ends in a backslash and one space:

```cpp
#define IDENTITY(x) x
constexpr char d[] = R"(a\ 
b)";
constexpr char a[] = IDENTITY(R"(a\ 
b)");
static_assert(sizeof(d) == 6 && d[2] == ' ' && d[3] == '\n', "direct");
static_assert(a[2] == ' ' && a[3] == '\n', "argument: blank, then newline");
```

Command: `cpfe --c++20 --clang --clang_version=210000 u.cpp` (the same with `--g++ --gnu_version=160000`; without an emulation
both assertions hold).

**Actual:** `"u.cpp", line 8: error: static assertion failed with "argument: blank, then newline"`; `a[2]` is the newline and
`a[3]` the space. `--preprocess` writes both literals as `R"(a\<newline> b)"`, the space after the newline.

**Expected:** no diagnostic. `clang++-21 -std=c++20` and `g++-16 -std=c++20` accept the file (GCC drops the white space, Clang
keeps it before the newline).

## Confirmation

The assertions above, on the upstream build named in the header. From reading `src/lexical.c` and `src/macro.c` at that commit
(not tried with a patch): the scan adds the `olm_line_splice` entry first and then one `olm_splice_whitespace` entry for each
white-space character, all at the backslash. `revert_raw_string_adjustments` (`src/macro.c`), and the preprocessing output in
`src/lexical.c`, write the backslash and the newline at the first entry and each white-space character after them.

## Suggested fix

At an `olm_line_splice` entry that is followed by `olm_splice_whitespace` entries at the same place, write the backslash, the
white-space characters, then the newline, in both places. A test: the reproducer, with a tab and several blanks.

## Impact on cerastes

No wrong value through this order today: what reads the contents of a raw literal is refused. The same source has a second,
separate hazard that is not an EDG bug: GCC drops the white space and Clang keeps it, so `sizeof` differs between the compilers
(record 0084 C3 (ii); cerastes refuses it in its own scan).
