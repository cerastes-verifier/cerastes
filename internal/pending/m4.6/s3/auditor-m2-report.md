# Soundness re-read M2 (Audit M's fix round, V2's S1, the V2-free macro channel): report of the soundness-auditor

Round: 2026-12-16 22:29Z to 22:50Z (inside the 40-minute box). Binary: `frozen/m2` through the audit worktree
`build/m4.6/s3/audit-m` (HEAD `622e3a4b` = `refs/tmp/m4.6-s3-m2`; sha256 of `cerastes` `21fd5e80...7be6`, of `cerastes-fe`
`51213d02...b97c`, both equal `frozen/m2/README`; the live `build/cerastes-fe` has the same hash) [R: `sha256sum`]. The live
`src/backend/macro_channel.cpp` is byte-identical to the snapshot's [R: `diff`]. Probes, harnesses and outputs:
`build/m4.6/s3/auditor-m2/` (`p/`, `cls/`, `out/`). [R] = read in code or output I produced this round; [I] = inferred.
No Silicon run except one `cerastes --selftest`; every verify probe went through the regeneration hook.

## Verdict

**BLOCKING: 1** (by the briefing's second criterion: a rule the record states that the code does not keep, in the unsound
direction; the same class as Audit M's B1). 3 should-fix, 6 notes.

I found **no program that verifies though wrong**. B1's two shapes and their `#elif` forms are closed. The blocking item is
what is left of B1: the classifier takes each ambiguous reading for the whole file, but the front end's reading of a quote
after a number depends on where the line is (a digit separator in live text, a character literal in a skipped conditional
group), so a file exists in which every one of the 16 readings calls a line an `#if` directive and the front end reads it as
the tail of a comment followed by code. **No protected file on this machine has the shape** (15,770 files scanned: 0); macOS
is not determined. The repair is a few lines and costs no file here (item B1').

Decisions asked for: (1) not closed, B1' below; (2) the ancestor rule holds, no way found to lead it to program text; (3)
done as stated; (4) the expression search is positive identification, the type search is not (S1, not run: no fixture I may
write); (5) the V2-free form is sound; the record text cut for Commit M must lose two clauses (S2); not built by me.

## Issues

### Blocking

B1'. **The "every reading" rule is taken per file, the front end's reading changes per line: one shape is exempt though it
   is code.** `src/backend/macro_channel.cpp:426-460` (`classify_text`: the AND over 16 whole-file readings) and `:361-364`
   (the digit-separator reading). EDG reads `'` after a number as a digit separator in live text and in live directives
   (`#define`, `#warning`, `#pragma`, `#if`), and as the start of a character literal inside a skipped group [R: `p/r4`,
   `p/x6`-`x9` against `p/r5`, `p/k8`, `p/k9`, `cerastes-fe.sh --c23|--c++20 -E`]. No whole-file reading is that mixture.
   The file `p/x1.c` (5 lines; the same as a header, `p/x1h.h`):
   ```
   #if 0
   0'1 /* '
   #endif
   int z = 0'1 /*/ '
   #if 1 */ ; int MARK5;
   ```
   - The classifier, lines 116-460 of `macro_channel.cpp` copied verbatim with a `main` (`cls/cls2.cpp`): `exempt lines: 1 5`
     [R: `cls/cls2 p/x1.c`]. With separators everywhere, line 2 opens a comment that `*/` inside `/*/` on line 4 closes;
     with character literals everywhere, `'1 /* '` and `'1 /*/ '` are closed literals; both leave line 5 in code.
   - The front end, both languages: preprocessed output `int z = 0'1` / `  ; int MARK5;` / `int after;`, **no error** (a
     real `#if 1 */` gives "expected an expression", as every control does: `p/s_a`...`s_q`) [R: `scripts/cerastes-fe.sh --c23
     -E p/x1.c`, and `--c++20 -E p/x1.cpp`]. Line 2 is skipped text with a closed literal; line 4's `/*` opens a comment
     that line 5's `*/` closes; the rest of line 5 is code.
   - The invocation record: with `#define PROG 7` and the header included, record 1 is `PROG`, parent 0, `start.seq 8`
     (line 5 of the header), columns 20-23: an ordinary top-level invocation on the line the classifier exempts
     [R: `out/x1main--c23.il:53-59`, `cerastes-fe.sh --c23 --il_display p/x1main.c`].
   So a program macro invoked from the code of such a line in a protected file is skipped by the gate, and record 0011
   item 4's "a line that begins `#if` inside a comment or a literal is not a directive ... every reading is taken and a line
   is exempt only if all of them agree; ... any other shape is not exempt (fail closed)" (`0011-verify-driver.md:82-87`)
   does not hold. Not shown end to end: I cannot put a file at a protected path (as in Audit M; on a user path the header is
   refused by another rule, note 5).
   **Reach on this machine: none.** For every regular file under the five platform include directories of the two
   languages, `include/`, vlibc's `include` and `src` and the library fixture (15,770 files), and the 4,500 files reached
   through the 120 symbolic links in them, the line-start state (code, comment, raw string with its delimiter) of every
   logical line is the same with and without the digit-separator reading [R: `cls/cls4`, `cls/cls5` = the classifier with
   the state recorded; `out/usr-include-state-scan.txt`, `out/all-dims-scan.txt`, `out/linked-files.txt`]. Where that
   holds, no line-by-line mixture of the two readings can differ from them (each line starts in the common state and ends
   in the next common state under either reading). Not determined: the macOS SDK, other distributions.
   **Repair** (fail closed, no file lost here): in `classify_text`, compare the line-start states (state, raw delimiter,
   first physical line) of the readings that differ in `digit_separator`, `stray_quote` or `lenient_splice`; if any
   differs, the file has no exempt line (as for a lone CR). Counts of files that would lose their exemptions here: digit 0,
   quote 0, splice 0 [R: the same scans]. **Do not include the raw-string reading in that comparison**: 9 C++ headers
   differ there (multi-line raw strings, e.g. libc++ `__format/write_escaped.h`, `__chrono/exception.h`), and that reading
   showed no dependence on context (below); it is fixed by the language of the run. Add `p/x1.c`'s text to `src/driver/selftest.cpp:1282-1307` (line 5 not exempt), and say in the record
   that the readings are per file and why that is enough.
   Checked and uniform, so not part of the item [R, each by a `-E` probe in both languages]: a lone `'` or `"` swallows the
   rest of its line in a skipped group, `#warning`, `#pragma`, `#ident`, `#define` and trailing text (`p/q1`-`q9`, `x2`), and
   is an error in live code (`p/y2`, `y3`: "missing closing quote"); backslash, blanks, newline splices in live text and
   in a skipped group (`p/r2`, `y1`); backslash CR LF splices (`p/r1`); C++ raw strings are read in live code, a skipped
   group (also `u8R`), `#pragma`, `#warning`, `#define` (`p/r6`, `r7`, `k5`, `x3`-`x5`) and never in C; string and character
   literals with escapes, line and block comments are honoured in a skipped group (`p/s_e`-`s_h`, `k1`-`k3`, `k6`, `k7`) and
   in `#warning`, `#pragma`, `#ident`, `#line`, a macro's argument list and trailing text (`p/s_a`-`s_q`); trigraphs are off
   in both languages ("support for trigraphs is disabled", `p/tri1`, `tri2`) and `--trigraphs` is refused
   (`src/driver/edg_args.cpp:238`); only `--std=c23|c++20` exist (`verify_main.cpp:211`), so `//` is always a comment.

### Should fix

S1. **V2's S1: the search of an expression is positive identification, the search of a type is not.**
   `src/backend/encode.cpp:36948-36979` (`byte_param_in_type`): `default: return false` (`:36975`) for every type kind but a
   typeref, a pointer and an array, and an array is followed through its element type only (`:36973`). So a parameter named
   in a function type's return or parameter types (`sizeof(int (*)(typeof(__s)))`) or in an array bound that the type keeps
   as a number (`sizeof(char[sizeof(__s)])`) is answered "not named" [I: from the code]. `byte_param_in_expr`
   (`:36981-37030`) is fail closed (`default: return true`, depth 32) [R]. Also not shown refused, because no node passes
   through `constant()` (`:14220`) or `expr()` (`:18029`) [I]: a local declaration `char b[sizeof(__s)];`, and
   `typeof(__s) q;` when `q` is never read. **Not run**: the fixture option reads only the compiled-in
   `tests/vlibc/negative` (`verify_main.cpp:516-528`) and I may not write there. Nothing wrong can verify by any of these
   (an unevaluated operand reads neither the pointer nor its pointee) [I]; the defect is the one Audit V2 named: the text
   (`internal/encoding.md:2165-2166`, "any other node kind ... counts as naming one: fail closed") says more than the code
   does for types. Settled by four twins in `tests/vlibc/negative` with those four bodies; fix by `default: return true`
   in `byte_param_in_type` for the kinds that hold other types, or by saying in the text which forms are read.
   The four pins: each exactly one error, `cerastes-byte_range` at line 14, rc 2 on `frozen/m2` [R: command of the
   builder's report, files identical to the snapshot's].
S2. **The record text that goes with the V2-free form.** `build/m4.6/s3/m-only/macro_channel.cpp` differs from the live file
   in `:42-50` only (both functions `return false`) [R: `diff`]. In a tree without V2 that is sound: the functions are
   used at `:60` (one more protected class), `:49` and `:637` (one more exemption); `false` removes a class of file that
   does not exist there and an exemption, and a vlibc source file is then an ordinary verified file whose text is verified
   as the program's own [I]. But `0011-verify-driver.md:66` ("or one of vlibc's own source files (0075 item 15; a
   protected file)") and `:88-90` (the own-use exemption) then state two things the committed code does not do: cut both
   clauses from Commit M's text and restore them with V2. The file's own comments (`:37-41`, `:53`, `:88`) say it already.
   Its three other dependencies exist at the base `31ca9b27` (`seq_in_library_file`, `seq_in_verified_file`,
   `seq_is_in_system_file`) [R: `git grep`]. **Not determined:** that the cut tree builds and that no test of Commit M
   needs the V2 class (`string_macro_while_src.c`, the `zd` probes); a build of the cut tree and its tests settle it.
S3. **Test gap of the accepting half of should-fix 3.** `d02` (`-DONE=1 -DLIMIT=ONE`) and `d03` (`-DLIMIT=ONE`, `#define ONE
   1` in the file) are accepted now [R], and no test pins them: the 36 `macro_channel_*` tests have
   `macro_channel_predefined_text.c` (refused) and its `_undef` twin, and none has a `-D` in its `verify-options`
   [R: `ls`, `grep`]. A regression would be fail closed. The builder's remark on `macro_channel_predefined_text.c`'s header
   comment stands (the program is refused by the ancestor rule at `__stddef_size_t.h:18`, not as "no ancestor") [R].

### Notes

1. **The ancestor rule (question 2).** `deciding_record` (`macro_channel.cpp:522-545`) takes the record's own position, else
   the nearest ancestor's; none is a violation (`:632`). Reproduced on `frozen/m2`: `d01` refused, message
   `...clang/21/include/__stddef_size_t.h" at line 18`; `d02`, `d03` rc 3 under the hook [R]. New probes [R]: `-DSZ=
   __SIZE_TYPE__` with `#define unsigned signed` and `SZ g;` in the program's text is accepted (`p/e1`: the program's own
   text), and refused once `<stddef.h>` follows (`p/e2`); `__SIZE_TYPE__ g;` in the program's text is accepted (`p/e3`);
   `#define unsigned signed` before `<stdint.h>` is refused at `bits/types.h:31` (`p/e6`) and accepted before `<limits.h>`
   alone, which never expands it (`p/e4`). Why it cannot be led astray [I]: under a root in a protected file every record
   up to the first program macro belongs to a predefined, system or library macro, whose names sit in a protected
   `#define` line, in argument text written in the protected file, or nowhere (predefined text); so that first program
   macro's deciding record is protected. An ancestor in the program's text means the root's text is the program's.
2. **Internal errors (question 3)** [R, code]: a missing record (`Tree::at`, `:504-517`), no macro with a non-negative
   parent (`:606-614`), a macro with a negative parent (`:615-619`: more than the record text says), a walk past the
   recorded depth (`:540-543`) set `tree.problem`; the pass then sets `out.internal_inconsistency` and reports
   `internal_inconsistency` (`:664-669`), and the caller returns before the VIR is checked or written
   (`encode.cpp:42944`). `root_is_in_if_directive` answers "not exempt" when its bound runs out (`:561`): a violation, not
   an internal error; fail closed. No input reaches any of them; none is tested.
3. **B1's own shapes** [R]: `cerastes --selftest` on `frozen/m2`: 273 checks passed (the 19 new ones in
   `selftest.cpp:1282-1307`). The classifier answers "not exempt" for an `#if` after a form feed, after a comment on its
   line, with a comment between `#` and `if`, written `%:if`, and after a BOM: all fail closed; `#if/* c */X` is exempt,
   and so is an `#if` after a line comment that holds `/*`, both as the front end reads them [R: `cls/cls2 p/n1.txt` ...
   `n7.txt`]. The line after a file's last newline carries the last line's flag (`:413-421`); no token is there.
4. **The exemption test uses the record's root, the place test its deciding record** (`:637`, `:548-572`): the same tree, so
   a name with no position under an `#if` root is exempt like its ancestors. Right.
5. **An unrelated reading difference, fail closed.** On a user path `p/x1h.h` is refused by decision 0074 item 18: "an
   unterminated character or string literal (')" at line 4, for the `'` that the front end reads inside the comment
   (`out/x1main--c23.err`) [R]. That scan (`annotation_checks.cpp:2413`, `collect_own_files`) reads the program's own files
   only, so it does not cover B1' in a protected file [I]. Its lexer disagrees with the front end there in the safe
   direction; not examined further (outside this round).
6. **Header-names** (`__has_include(<a"b>)`, `#include <a/*b>`): the classifier reads the quote or `/*`, the front end a
   header-name. Not probed. A comment the front end opens after one continues that directive, so its tail is directive
   text, not code [I]; the other direction leaves the classifier inside a comment (fail closed).

## Reproduced and not reproduced

Reproduced: the binary hashes; the snapshot identity of `macro_channel.cpp`; the diff of the V2-free form; `d01`, `d02`,
`d03`; the four S1 pins; `cerastes --selftest` 273; the classifier's answers through a verbatim copy; the front end's
reading of 53 lexical shapes in both languages (`p/s_*`, `q*`, `r*`, `k*`, `x*`, `y*`, `tri*`), each beside the
classifier's answer for the same file.

Not reproduced / not run: the builder's regeneration (11336 files), `rejections.py`, `rejtexts`, the 56-probe table,
`cerastes-vir-selftest`, `format.sh --check`; any S1 form beyond the four pins; a build of the V2-free tree; anything end
to end at a protected path; anything on macOS.

Not read: `internal/il-inventory.md` and `internal/encoding.md` beyond `:2164-2167` (should-fix 1 and 2 of Audit M not
re-checked), `scripts/`, `doc/`, the tests' texts except the four pins, `pp_scan.cpp`, `byte_return_read` and the rest of
V2's encoder, EDG's `macro.c` and its lexer (observed through probes only).

## Processes

Nothing of mine is running (`ps -u $(id -u) | grep -E "z3|silicon"`: none after the self-test). I wrote only under
`build/m4.6/s3/auditor-m2/`; no repository file and nothing in the vlibc clone was edited. The advisor was not called.
