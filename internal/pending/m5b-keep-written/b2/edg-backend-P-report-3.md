# edg-backend-P report 3: additions to 2029, question 2034, Audit Q's should-fixes; the frozen build

**Outcome.** `frozen/p3all` = 89aeba1843 + `drafts/2029.diff` + `drafts/c5.diff` + `drafts/2034.diff`.
`cerastes --selftest` 1694 passed, `format.sh --check` clean.

| Diff | Commit | Against | Holds |
|---|---|---|---|
| `drafts/2029.diff` | 2029's own (question 2029) | 9fd3af1a70, fuzz 0 on 89aeba1843 | `pp_scan.cpp`, `pp_scan.h`, `selftest.cpp` |
| `drafts/c5.diff` | Commit 3 (record 0084 C5) | 9fd3af1a70, fuzz 0 on 89aeba1843 | `pp_events.cpp` |
| `drafts/2034.diff` | record 0084 C6 as amended (with Commit 3 or its own) | 89aeba1843 | `two_readings.cpp`, `selftest.cpp` |

## Needs you
The expect line above. (a) the owner lets it become `ambiguous_source_text @ L7` (recommended); (b) the test's program
changes so that its `#define` holds the raw literal on one line; (c) the finding is reported by the driver after its own
checks (`annotation_checks.cpp`, `verify_main.cpp`). Exempting such a line in the scan would leave a hole.

## Added to 2029.diff since pp5 (all `ambiguous_source_text`)
- **(4'') A raw string over a line's end on a directive's line** (C++). Compared (`raw/`, 74 shapes): the front end
  differs from g++ and clang in `#define` (object-like, function-like, digraph, through `#`), in every prefix and
  delimiter, for a newline, a backslash-newline, CR LF; alike in code, in a macro's argument and in skipped groups;
  `#pragma` has no value, `#include`, `#error`, `#if` are errors. Refused on every directive's line but `#warning`
  and `#error` (text only; the existing self-test keeps its cause there).
- **(4''') A backslash, blanks and a line's end in a raw literal** (C++), anywhere.
- **(4a'') Bytes that are no UTF-8 in any literal**, C and C++, `-D` and system macro texts included. Compared
  (`utf/`, 13 sequences in 17 forms): an ordinary literal alone agrees or is an error of the front end, but one that
  is joined to a prefixed one (`u8"" "\xC0\xAF"`, also through a macro) is converted, and the spelling cannot show
  it. So every literal is refused, `orch/badutf8/plain.c` too. No file under tests/, doc/, include/ or vlibc holds
  such a byte.

## 2034
`__real__`, `__real`, `__imag__`, `__imag` by exact name in the annotated reading, not in system files; 25 lines of
self-test. a, b, c.cpp, d.c, e.c, a paste (C and C++), `-DR=__real__` and a program macro are refused; strings,
comments, `real`, `__real_x` and `<complex>` are not.

## C5 after Audit Q
The new text asks only the written places (`orig_seq`) of the operand, and for a file of the program, so a system
header's own `#define QFULL _Pragma("...")` keeps the old text. The two comments are added (`pragma` lines and
`pp_accepted_pragma`; the three-header form that only the driver refuses). The refusals are as in pp5.

## 2036 (B)
No diff: 89aeba1843 has `--incl_suffixes=::` (commit 120f214fec) and a test; checked with `orch/passedby/sfx`.

## Proof
- System headers: all libc++ and C headers, p3all: no `ambiguous_source_text`, the event lists identical to pp4's.
- `cmp4` (p3base = 89aeba1843 against p3all, `silicon_timeout`, status, output and Viper): the 908 test and doc files
  with a raw string, a byte outside ASCII, a pragma or `__COUNTER__`, `__real`, one of the two categories or a name
  after a quote (1,026 listed): 1,141 runs, complete (366 accepted, 775 refused), three differ. Two are C5's text on
  `system_pragma_macro_tail.c` (C23 and C++20). **One moves an existing expect line:**
  `tests/annotations/negative/own_text_false_include_raw_string.cpp` (`unsupported_annotation @ L8` is now
  `ambiguous_source_text @ L7`, by rule (4'')). With the owner as question 2037. My STOP message was sent while
  the run was still going; the complete run shows the same three.
- Earlier, on 9fd3af1a70: `cmp1` 1,776 accepted C++ runs (2029 alone), no difference; `cmp2` 460 pragma runs (both
  parts), C5's text only; `cmp3` 1,573 refused C++ runs, no difference.
- **Not run:** the whole regeneration and every refusal text (the orchestrator's baseline), run_tests.py, the self-test
  suites of scripts/ other than `EventsReaderTests` on pp5 with the draft diff.

## For the page (verifying.adoc; not my file)
In the list under `ambiguous_source_text`:
* in pass:[C++], a name right after the closing quote of a string or character literal (`+"%"PRId64+`), unless it begins
  with one `+_+`: GCC ends the literal there where the name is a macro, cerastes reads a user-defined literal's suffix.
  Put a space between them;
* in pass:[C++], a raw string literal that goes over a line's end on a directive's line (`+#define+` above all): write
  it on one line, or outside the macro;
* in pass:[C++], a raw string literal that holds a backslash, blanks and a line's end: remove the blanks or the
  backslash;
* a byte that is no UTF-8 character in a string or character literal, with or without a prefix: write it as a `+\x+`
  escape.

Where `+__generic+` is named as refused: "`+__real__+`, `+__real+`, `+__imag__+` and `+__imag+` are refused too: over an
operand that is not complex the front end drops the word, and GCC and Clang do not treat `+__real__ x+` as the plain
name. Write the operand without it."

C5 needs no new sentence: a pragma operator that the program has a part in was refused before.

## Files
- Diffs: `drafts/2029.diff`, `drafts/c5.diff`, `drafts/2034.diff`. Build: `frozen/p3all` (worktree `S/p3`, keep while
  the build is used). Base of the merged tree: `frozen/p3base`.
- `frozen/p3final` is superseded: p3all without rule (4'''). It holds nothing beyond p3all.
- Comparisons and scripts: `edg-backend-P/` (`cmp/`, `raw/`, `utf/`, `tcmp2.py`, `cmp4.files`, `cmp4.diff`).

Counsel calls: none.
