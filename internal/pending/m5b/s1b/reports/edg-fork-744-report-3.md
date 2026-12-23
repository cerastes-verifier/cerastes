# edg-fork-744, report 3: the three follow-ups of audit 744 (branch `m5b-744`, tip `990070e2dd`, not pushed) -- 2026-12-23 15:02Z

All three are done. No IL change, no trailer, no `cerastes` string [R grep].

## Commits (on `1c84f4d9fc`)
- `46630466e3` tests only (item 3). Each error case now pins its line, the note's line (two `match_regex` lines: the
  harness wants every one to match) and `1 error detected`. New case: a class against a struct in the walk.
- `86a19a1bf5` (item 1) `check_alias_template_redecl` calls `check_typedef_function_type_attributes` after
  `identical_types` succeeds: a call and its positions, `src/templates.c` +8 lines. Tests
  `GH-typedef-ptr-redecl-alias-err` (12: both orders, two contracts, function types, dependent, three declarations,
  reopened namespace, member alias template, in an instantiated class template, constrained, non-type parameter) and
  `-alias-ok`.
- `990070e2dd` (item 2) documentation only: `ext_intf.rst`, `attribute.h`, the pending note name what stays silent;
  `$S/744/upstream-section.md` too (and P5, P6).

## One thing to decide (fail-closed, not changed)
`template<class U> using A = W<U, F *>;` declared **twice, spelled alike**, is now error 3607 (also `W<U, F *> *`
against `W<U, H *> *`). Each declaration has its own template parameters, so the two specializations are two entries,
which the walk cannot go into ("cannot be walked: error if either has a list"). This breaks "two spellings of one entry
are no error" for that one shape. Accepting it needs more than the call: in `typedef_function_types_differ`, two class
types that are specializations of one class template get their template argument lists walked pairwise (packs and
non-type arguments falling back to the error), **about 30 to 40 lines in `src/attribute.c` plus 3 or 4 test cases,
about 20 minutes** [I]. I did not build it. What I would do: leave it until templates are verified (M5); without
flagged attributes nothing changes [R `-alias-ok`, `B1`].

## Proofs [R]
- The 12 alias cases are all accepted by `1c84f4d9fc`'s binary and each gives exactly one error, error and note on the
  expected lines, at the tip (`$S/744/gen/check.py`). All `GH-typedef-ptr-redecl*`: 0 failures at the tip.
  The class-against-struct case holds on `1c84f4d9fc` already (a test of what holds).
- The C23 redefinition and `TT<F *>` / `TT<int (*)(int)>` cases I ran at the tip: silent, as the audit said.
- Differential, `1c84f4d9fc` against `86a19a1bf5`, 12211 `tests/tests` files with `typedef` or `using` (14570 cases,
  alias templates among them): differences only in the 12 new cases; `ctad.sft.cpp` hits the same internal assertion
  with both, at a `templates.c` line 8 further down; the two coroutine files crash at random with both.
- `GH-*` files naming `r_` attributes (147): same summaries and outputs but for compilation time stamps.
- Build: 0 warnings. Not run: `edgy`, gcc build, generated C++ (box).

## Not done
The audit's other test gap, the `tk_error` exit of the walk, has no case (not asked).
