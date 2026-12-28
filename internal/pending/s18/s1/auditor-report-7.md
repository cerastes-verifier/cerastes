# Re-read H2-R3 (Opus): the third fix round of Part H2, snapshot 99f18f0589, frozen/h2e (sha256 checked), 2026-12-27

## VERDICT: BLOCKING, two holes (B1, B2), both about enumerations. For structures the by-value enumeration held. S1 is a regression of this round.
P = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1/auditor-h2r3/p; beside it run.sh (hook), sil.sh (Silicon), link.sh (gcc), pairs.py, good.py, gen.py. Code: h2-wt/src/backend/encode.cpp.
Every pair below: both files verify by Silicon on h2e; linked, exit 3, plain and with the sanitizers (a's proved `check` is false). `A` = `enum e { A = 0, B = 1 }`, `Z` = `enum e { X = 0, Y = 1, Z = 7 }`.

**B1 (blocking). An enumeration that the .c file completes is a completed type, and no rule sees it.** Header: `enum e;`. An enumeration without a fixed base has the value range of its enumerators (record 0018 items 3 and 4: assumed of a parameter), so A proves `k != 0` after a `switch` over 0 and 1, and Z passes 7. `completed_in` (12401) asks `is_class`, `held` gives nothing for `tk_integer`.
| pair | header, after `enum e;` |
|---|---|
| en_val, en_res | `void take(enum e v) CERASTES_REQUIRES(true);` / the same as a result |
| en_mem, en_td, en_nr | no annotation: `struct ops { void (*f)(enum e v); };` / `typedef void fn(enum e v);` / `_Noreturn void die(enum e v);` |
| en_blk, en_rng | a header's own atoms: `cerastes_owns_block(p)` / `cerastes_owns_range(p, n)` over `enum e *p` |
This refutes "only the sign differs" (Re-read H2-R2, N2), "no pair found: the size stays 4" (Audit H2, N3) and "an enumeration needs none" (advisor report 1).
Fix (fails closed): item 27's completed type includes an enumeration without a fixed base whose definition is in the primary file; `completed_in` and `held` read it (`decl_position` moves to the definition [il_display]). A fixed base (`enum e : int;`) needs nothing: Silicon refuses a (en_fix, en_xfix). Expected flips: none by grep (`enum x;` stands in one test, reject_enum_incomplete.c). C++ has no such declaration.

**B2 (blocking). The .c file redeclares a header's `unsigned` parameter as an enumeration.** C makes them compatible, and the function then has the .c file's type. Header `void take(unsigned v) CERASTES_REQUIRES(true);`, a: `void take(enum e v) { ... }`, b: `take(7U)`.
Pairs: en_compat; en_compath (the enumeration in the header: nothing is completed, so B1's fix does not reach it); en_compatptr (`unsigned *p` under `cerastes_owns(*p)`); en_rngc (`cerastes_owns_range`); en_compatneg (`int` and an enumeration with -1). Item 29 says that the header's contract reads alike in both files; here a adds `0 <= v <= 1`.
Closed already: a result (en_compatres, `conversion`), a function pointer parameter (en_cbmix, `annotation_mismatch`), a call in the same file (one_call), the other direction (en_compatdef/b), a structure's member (#3599).
Fix (fails closed): refuse a declaration that gives a parameter or result, at any level, an enumeration where another declaration has an integer type or another enumeration; `annotation_mismatch` (33521) does so for function types. Flips not measured.
*Both:* record 0018 item 12 trusts C code of other units to keep to the range. That excuse is for unverified code; here both files are verified and share the header. If trusted instead: items 27 and 29 and the page must say so. Both are older than S18 (the a files of en_val, en_compat and en_compatptr are accepted on frozen/base, by the hook).

## Decision owed (ruled "must-verify" at 16:15Z, before Re-read H2-R2 counted mb_own)
**D1. An `owning` member of a header's structure is the by-permission twin of mb_own.** `struct s; struct box { CERASTES_OWNING struct s *p; };`, both .c files declare `void put(struct box *o)` with `cerastes_owns(*o)`. ow_mem: exit 3; ow_size: ASan heap-buffer-overflow; ow_glob (C++, `inline box g` in the header): exit 3. All verified. Item 27's "says nothing to another file" is untrue for it.
*For trust:* the .c files wrote the contract, and ow_ctl (no marker, they own `*o->p` themselves) is wrong in the same way. *Against:* mb_own had both features and was closed, and here the header's marker is an annotation. Either judge the marker under any contract, or correct that sentence and name the case in item 29 and on the page.

## Should fix (fails closed)
**S1. Correct programs without any header are refused, new in h2e.** An unnamed parameter of a definition has no position, and `header_position` (13965) counts that as a header's: `struct s {...}; typedef void fn(struct s v); static int h(fn *, int k) { return k; }`. v_c, v_cx (C++), v_ptr verify by Silicon on h2d; v_res and v_hdr are accepted there by the hook. Item 27 says that a run which opens no user header is not touched. The text is `the declaration of an unnamed variable ("", line 0)`.
Fix: judge a parameter by its function's position (its type is read from the function anyway). Must-verify tests in C and C++. The implementer's 3602 runs had no such program.

## Notes
- N1. `struct s; struct s g;` in a C header is accepted (gt_c): both files verify. Not a pair: gcc refuses two definitions without -fcommon. It belongs to the row that lifts the `extern` limit.
- N2. No `inhale`, `assume` or axiom in the diff. The snapshot's diff holds no tests; new pair drafts lie in test-mutator-2/pairs, not judged.

## Attacked and not broken
- 82 header forms, C and C++ (enum.txt). Refused by the new rule: variables, typedefs, aliases, members (also of an unnamed structure, of one that the header forward-declares and completes, a tag first named in a member), parameters, results, `typeof`, `_Generic`, `decltype`, `auto`, trailing results, `noexcept`, operators, default arguments, namespaces, `extern "C"`, locals and typedefs in a header's inline body. Older rules: `extern` variables that no file here defines (M8), bit-fields, unions, anonymous members, block-scope declarations and structures, nested classes, member functions, friends, bases, templates, `thread_local`, `_Atomic`, variadic. Accepted and harmless: `sizeof` of a function pointer, `static_assert`, unused typedefs over references and pointers to members (their use is refused).
- Other crossings: a structure with an owning member by value (Silicon refuses both files), `void *`, `memcpy` through a header's bytes, flexible arrays, pointers to members, references, exceptions, a second typedef that adds a contract (#3607).
- Ordinary programs accepted: a callback table over a header's structure (k_table), an opaque handle with callbacks by pointer (k_opaque), both also by Silicon in C; a structure completed later in the header; POSIX, `<complex.h>`, `<immintrin.h>` and 19 C++ library headers. `struct tm` or `div_t` by value: older refusal.
- Texts: true and followable in every refusal I read, but S1's.
## Not reached
drafts.py, corpus.py, self-tests, mutants, `--strict-*`, vlibc; B2 in vlibc's own headers; F1's wording in item 30 against the page.
