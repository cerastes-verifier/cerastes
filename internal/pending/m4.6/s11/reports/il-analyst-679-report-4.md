# il-analyst-679 report 4 (M4.6 session 11): H10 (new hole), generator done, -D matrix, X1/X2 upstream, the __VA_OPT__ answer

A = build/m4.6/s11/il-analyst-679. All [R] unless marked. EDG = compile mode. "Viper" = frozen/base + no-Silicon hook.

## 1. H10: GCC reads every literal of an include-family line without escapes. Unsound.
A/probe/h9.c:
    #include <stddef.h> '\'' /*
    #define SEEN 1
    //*/
    #ifndef SEEN
    #define SEEN 0
    #endif
    int f(void) [[cerastes::ensures(r, r == 0)]] { return SEEN; }
EDG and clang-21 read `'\''` with an escape and then open a comment; for gcc-16 `'\'` is complete and `' /*` an
unterminated literal. Reaches Viper with r == 0; gcc returns 1. Same for `L'\''`, `u8'\''`, and after `#include`,
`#include_next`, `#import` (any position on the line), C and C++, skipped groups too; not on `#define`, `#line`,
`#warning`, `#pragma GCC dependency` lines (hq.py). The quoted forms with prefixes (`L"a\"`) are already refused by
rule (2) in the model. Found by gen2 (seed 3, file 34764).
Proposed: in GCC's reading of an include-family line a `'...'` literal has no escapes (model.py now does this and
refuses h9.c, h10.c); or wider and simpler, rule (2) refuses a backslash in ANY literal on an include-family line.
pp_scan.cpp `read_line_ends` reads `'` with escapes there, as far as I read it (edg-backend to check) [I].

## 2. Generator: done, one hole (H10)
gen2.py seed 3: 40,461 files; accepted by EDG, a native and the model: C 3,200, C++ 3,312; 1 hole = H10.
The character table used is Latin U+00C0..U+024F (the frozen c1 table did not exist).

## 3. `-D` bodies: no hole
ddm.py seed 11: 6,168 one-line and multi-line bodies built from the pieces (comments, CR, newline, quotes, raw strings,
UCN, high bytes, splices) around `__OPTIMIZE__`, both languages. 617 (C) and 599 (C++) bodies per language keep the name
live in gcc or clang; frozen/base refuses every one of them. ddn.py: 32 hand bodies (newline, CR, NUL-free controls,
`#`, `##`, unterminated comment and literal) with EDG's value against both natives: no difference reaches Viper.

## 4. `#pragma once`, `#include_next`, `#import` (matrix closed)
 - F (contrived, silent): two byte-identical copies of a `#pragma once` header WITH THE SAME MTIME: gcc takes them for
   one file, EDG and clang include both. A header whose content tells the second inclusion apart verifies `r == 2`,
   gcc returns 1 (A/dm/oncev.c). Depends on file times. Symlinks, hard links, `./` paths and different mtimes agree.
 - `#import` and `#pragma once extra` are rejected by the front end (#11-D for `#import`): fail closed.
 - `#include_next`: no difference in six layouts (clang rejects one).

## 5. A: the replacement, and `F(0)`
dm6.py, token compare of -E output, EDG/gcc/clang, c23 and c++20:
 - `__VA_OPT__(,) __VA_ARGS__`, `__VA_OPT__(, __VA_ARGS__)`, `__VA_OPT__(y)` and `#__VA_OPT__(z __VA_ARGS__)`, over
   no, one and two named parameters with empty, expands-to-nothing, function-like-empty, forwarded and nested
   arguments: 306 (invocation, language) comparisons, ALL three agree.
 - `F(0)` with `F(a, ...)` / `F(a, x...)` and `, ## __VA_ARGS__`: all three agree in both languages (the comma is
   deleted). Correction to report 3's table: `F(0, E)` agrees only when written directly; through a forwarder
   (`#define O(...) F(__VA_ARGS__)`, `O(0, E)`) the natives keep the comma and EDG deletes it.

## 6. Upstream check: X1 AND X2 ARE BOTH SHARED with unmodified upstream EDG
Upstream `fffa9555cd1a` (edgcpp/main as fetched 2026-12-18), `linux-clang-debug`, clang 21, `EDG_CPFE_USE_ASAN=OFF`,
`EDG_BUILD_LIB=OFF`, the clang dev-env base. q07v_value.c and cr2s_assert.c without the cerastes lines: the static
assertions fail as on the fork, in c23 and c++20; gcc-16 and clang-21 accept. Minimal reproducers fail in every mode
tried (X1: c23, c++20, c++23; X2: also c11; with and without `--clang`); gcc and clang accept them.
Drafts for internal/edg_bugs (numbers 0024 and 0025 by this worktree's index; check the other worktrees):
A/edg-bug-draft.md (X1, digit separator in a skipped group; `lexical.c` `skip_digit_separator`'s
`!currently_in_pp_if_skip`) and A/edg-bug-draft-2.md (X2, lone carriage return). Suggested fixes not built or tested.
The upstream worktree and build are removed (`git worktree list` shows the two that were there).

## Not done
Phase 2 (frozen/c1 did not exist when I finished). No repository file edited; no process of mine is left.
