# 0048 — A raw string literal in a macro's replacement list keeps the line buffer's adjustments: a newline becomes `\n`, a line splice and a trigraph stay replaced

- **Labels:** `bug`
- **Found:** cerastes M5b keep-written, half B (2026-12-28), a comparison of the lengths of string literals with GCC 16 and Clang 21.
  Reproduced on unmodified upstream `6c9d69db9f` (`main`, 2026-12-23), `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`,
  Linux x86-64
- **Status:** open
- **Upstream issue:** not filed

## Summary

A raw string literal in the replacement list of a `#define` does not have the characters that were written. A newline in it
becomes the two characters `\` `n`, a backslash-newline in it is deleted, and with trigraphs enabled a trigraph in it stays
replaced. Its length and contents are then other than GCC's and Clang's, without a diagnostic. The same literal written directly,
or passed to a macro as an argument, is right (except where a line splice has white space: 0049).

## Reproducer

```cpp
#define NEWLINE R"(a
b)"
#define SPLICE R"(a\
b)"
#define IDENTITY(x) x

static_assert(sizeof(NEWLINE) == 4, "newline in a replacement list");
static_assert(NEWLINE[1] == '\n', "newline in a replacement list, contents");
static_assert(sizeof(SPLICE) == 5, "line splice in a replacement list");
static_assert(SPLICE[1] == '\\', "line splice in a replacement list, contents");

// The same literals written directly, or passed as a macro argument, are right.
static_assert(sizeof(R"(a
b)") == 4, "direct");
static_assert(sizeof(IDENTITY(R"(a
b)")) == 4, "argument");
static_assert(sizeof(IDENTITY(R"(a\
b)")) == 5, "argument, splice");
```

Command: `cpfe --c++20 r.cpp` (the same with `--clang --clang_version=210000`).

**Actual:** the four assertions on `NEWLINE` and `SPLICE` fail:

```
"r.cpp", line 7: note: the final comparison was 5 == 4
"r.cpp", line 8: note: the final comparison was 92 == 10
"r.cpp", line 9: note: the final comparison was 3 == 5
"r.cpp", line 10: note: the final comparison was 98 == 92
4 errors detected in the compilation of "r.cpp".
```

**Expected:** no diagnostic. `g++-16 -std=c++20` and `clang++-21 -std=c++20` accept the file.

Also wrong, by the same path:

- with `--trigraphs`, `#define TRI R"(??=)"` gives `sizeof(TRI) == 2` (`g++ -trigraphs` and `clang++ -trigraphs`: 4);
- `#define F(x) x R"(a<newline>b)"`: `sizeof(F("q"))` is 6 (both compilers: 5);
- `--preprocess` writes `const char *p = R"(a\nb)";` for a `p` initialized with `NEWLINE`, so the preprocessed file has another
  literal than the source;
- GNU C (`--gcc --gnu_version=160000`, file `.c`) has the same with its raw strings.

## Confirmation

The static assertions above, on the upstream build named in the header. From reading `src/macro.c` at that commit (not tried
with a patch): the scan of a line records what it changed in `orig_line_modif_list` (`olm_line_splice`,
`olm_multiline_string_splice`, `olm_trigraph`, `olm_splice_whitespace`), and `revert_raw_string_adjustments` undoes those
changes for a raw string literal "at the point of copying text from the current source line into macro buffers". The argument
path does so (`add_curr_token_text_to_buffer`); the replacement list of a definition does not: `proc_define`, at
`process_ordinary_token`, copies `start_of_curr_token` for `len_of_curr_token` characters with `put_text_to_macro_buffer`.

## Suggested fix

In `proc_define`'s copy of an ordinary token, do what `length_for_curr_token_save` and `add_curr_token_text_to_buffer` do: when
the token is a string literal with the raw prefix and `orig_line_modif_list` is not empty, copy the reverted text
(`revert_raw_string_adjustments`). A test: the reproducer, with the trigraph case under `--trigraphs`.

## Impact on cerastes

**Unsound** in `main` (`5ce420dd50`), C++20: a bound that takes `sizeof` of such a macro has the front end's length.
`#define M R"(a<newline>b)"`, then `char b[sizeof(M)]; return sizeof(b);` verifies with the postcondition `result == 5`;
g++ 16 and clang++ 21 return 4 (with a backslash-newline: 3 against 5). The other readers that were tried refuse raw literals
(their bytes, an array from one, `sizeof` outside a bound). cerastes reads C as C23, where a raw string is an error. Closed in
cerastes by a scan of the source text that refuses a raw string literal over a line's end inside a directive (M5b keep-written,
half B).
