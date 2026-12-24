# Audit 4: the patch since audit 3

**Two blocking findings are open.** C1 and the `CERASTES_CHECK` hole are fixed. The two below are the same kind of hole one step
further out: names other than `CERASTES_CHECK` that the reader trusts, and comments that end elsewhere than `lex` thinks. In every
program below `cerastes verify` ACCEPTS the original and the wrongly bucketed mutant. No file of the tree has either shape.

Base: W/build/m5-0-locals/audit4/scripts/mutate.py, the same as the current file (sha256 1de32d2837c8f551...).
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/mutate-locals
S = /tmp/claude-1000/s/870702476662/scratchpad/audit1

## Blocking

**D1. The other annotation names are trusted without `macro_of`** (mutate.py:1923 and :1976). C23 and C++20.

    #include <assert.h>
    typedef unsigned CERASTES_OWNING;
    int f(int x) { { CERASTES_OWNING x = 4;  assert(x - 3 <= 1); }  return x; }

Without <cerastes.h> these names are free. The reader skips `CERASTES_OWNING` as an annotation, reads `x = 4` as an assignment and
types the `int` parameter. The mutant `3->4` is bucketed and verifies; over `unsigned` the two clauses are incomparable.
- Same: `typedef unsigned CERASTES_FOLD;` or `CERASTES_GHOST;` with `CERASTES_FOLD(x); x = 4;`, which declares `x`.
- Same with <cerastes.h> and a check: `#pragma push_macro`/`pop_macro("CERASTES_OWNING")` around the include.
- By the same path: UNFOLD, INVARIANT, DECREASES, OWNING_N, UNINIT, NOT_INVALIDATING (not run).
- Main buckets the FOLD and GHOST forms, not the OWNING ones.
- Programs: S/q/a_fold_type, b_owning_type, c_fold_pragma (.c and .cpp each), p_ghost_type.c.
- Fix: the reader trusts a `CERASTES_X` only when `macro_of("CERASTES_X", "cerastes.h")` holds; else the function is unreadable.
  Cost in the tree: no file with a typed clause is lost.

**D2. `lex` ends a comment where the front end does not** (:294 and :298). C23 and C++20, all run.

    int f(unsigned x) CERASTES_REQUIRES(x == 4)
    { { // a note \<space>
        int x = 4;
        CERASTES_CHECK(x - 3 <= 1); }  return 0; }

EDG, clang and gcc take a backslash, blanks and a newline as a line continuation, so `int x = 4;` is part of the comment and the
check reads the unsigned parameter (`--cerastes_walk` agrees). `lex` reads the declaration and types `x`. `3->4` is bucketed and
verifies. Three more spellings:
- a backslash before CR LF, so any file with CRLF line ends;
- `/* a note *\<newline>/ unsigned x = 4; /* b */`: the comment ends at the spliced `*/`, `lex` runs on to the next one and never
  sees the declaration;
- the same with a blank after the backslash.
Main buckets the two `/* */` forms, not the `//` ones.
Programs: S/q/h_splice_space, k_blockend, l_blockend_sp, m_crlf (.c and .cpp each).
Fix, in `file_facts` so that no mutant id changes: the file is unreadable when the source matches
`\\[ \t\r\f\v]+\n` or `\*(\\[ \t\r\f\v]*\n)+/`. Cost in the tree: no file with a typed clause is lost.

## Notes

- **n1.** :945 asks for a trusted name before *any* of the open brackets; *all* of them would be tighter; the signatures of the 42
  verified files that use CERASTES_LEMMA stay the same with it.
- **n2.** `start` (:948) is no longer needed by any test: with `start = u + 1` all pass. Harmless.

## (a) Programs

a.c, b.c and d1 are no longer bucketed. Of my 71 earlier programs the only wrong buckets left are in programs the verifier refuses
(`_Pragma("pop_macro...")`, S/r/d5_Pragma.c; an integer literal that fits no type, S/p/e03).

## (b) What else could change `assert(` or `CERASTES_CHECK(` after `macro_of` says yes

I found nothing that the verifier accepts, D2 aside (a comment that hides the include is the same root). Tried and refused by it:
`#define CERASTES_H` before the include; `#define check(...)` and `#define uninit ...` (annotation_macro_changed);
`#define __assert_fail` and `#define void(z)` (program_macro_in_system_file); an escape in the pragma's string and a lone CR
(ambiguous_source_text). `#define if(c) if (!(c))` does not invert the assert: the verifier reports it. Trigraphs are off in EDG,
clang and gcc in both modes, as `lex` assumes.

## (c) `requires`/`ensures`

As on main: 0 differences over 287,519 mutants in 10,095 files, 0 id differences, 227 in and 2 out in verified tests.

## (d) README rule 7

It matches the code for `assert` and `CERASTES_CHECK`. After D1 it should say the same of every annotation the reader knows; after D2
rule 6 should name the two comment shapes.

## Other runs

Statement fuzzer, new seed: 25,000 programs, 2,253 typed, 1,035 valid, clang finds none mistyped (it generates no comments and no
CERASTES_ type names, so it cannot find D1 or D2). 390 self-tests pass with CERASTES_REQUIRE_E2E=1. Of 12 removals from this patch,
11 fail a test; the other is n2.

## Not checked

The EDG comparison and the verifier over the whole tree.
