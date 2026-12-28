# Re-read H2-R (Opus): the fix round of Part H2, snapshot 1ac8efa2d3, frozen/h2c, 2026-12-27

## VERDICT: BLOCKING, one hole (B1 is not closed as a class). B2, S1 (pointer cells) and the `noreturn` rule held.
P = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1/auditor-h2r/p (h.h, a.*, b.*); beside it run.sh (hook), sil.sh (Silicon, h2c), link.sh (gcc). Code: h2-wt/src/backend/encode.cpp.

**R1 (blocking). A header's `_Noreturn` is a contract, and the signature rules do not see it.** `routine_has_contract` (42595, the test at 42610) counts a user's `noreturn` as `ensures false`, so the call needs no annotation; `signature()` returns at once where `header_annotation()` finds no cerastes attribute. So `struct s; _Noreturn void die(struct s v);` in a header lets each file pass its own `s` by value.
| pair | header | Silicon, a / b | linked |
|---|---|---|---|
| bn_bool | `_Noreturn void die(struct s v);` (a: `long a, b; _Bool c`; b: three `long`) | verified / verified | exit 1: a's proved check `x == 0 or x == 1` is false; UBSan: load of value 7 for `_Bool` |
| bnx_gnu | `void die(val v) __attribute__((noreturn));` through a typedef | verified / verified | the same |
| bnx_cpp | `[[noreturn]] void die(s v);`, C++20 | verified / verified | the same |
bnx_nest (`_Noreturn void run(struct ops *o)`, a by-value function type behind a member) is accepted too [hook only, no wrong program built]. With any cerastes clause on `die` both files are refused (bo_nrc).
Fix (fails closed): in `signature()`, a `noreturn` that a user header writes counts as the header's annotation (`noreturn_writings` has the positions), or drop the annotation condition for a function that a user header declares. Item 27 should say that such a `noreturn` is a contract. Must-fail tests: keyword, GNU attribute, C++. Expected flips: none (no header under tests/ or the doc examples has a `noreturn` in any spelling [grep -i]).

## Should fix
**R2. A `noreturn` that only the .c file gives to a header's function WITHOUT a contract is accepted.** nr_nocontract: header `void f(int x);`; a defines it and returns; b: `_Noreturn void f(int x);`, `f(1); CHECK(1 == 0)`. Both verified; linked exit 139. By the record this is the file's own contract (item 29's third entry; 0015 item 4: the callee's method gets `ensures false`), so not counted as a break; but it is the fix round's own pair less one clause. Name it in item 29 and on the page, or let R1's second fix refuse it.
**R3. The definer is refused with an untrue reason.** nr_definer: the header writes `f`'s contract, the .c file that DEFINES `f` writes `_Noreturn` and proves it: refused, fails closed, no pair in that direction. The text says that "the file that defines it proves a function that does" return. Reword, or name it in item 30, which does not list it.

## Notes
- N1. `completed_signature` refuses where one declaration in the header leaves the length open and another one in the header gives it (ar_2ndhdr, ar_2ndhdr2); `completed_array` accepts that for variables. Fails closed; the text names the open line, so it can be followed.
- N2. The argument for S1 is short by one source: `ptr_use` (lower.cpp:7967) also takes a pointer into a GLOBAL's block, or an argv string's, as live without any atom. No pair: `*out == &g` in a header is refused for a completed `s` (gl_addr/a), and a global of another unit is M8 (gl_addr/b). The row that lifts that M8 limit owes this check.
- N3. `[static 5]` added by a bodiless redeclaration is accepted and the calls are not checked against it (ar_static5: `put(a, 2)` with `int a[2]`): verified by Silicon, undefined behaviour within one file; older than S18 (the implementer reports it too), no header's meaning. It needs a row.
- N4. `_Noreturn void g(int x), f(int x);` ends in exit 3, "internal error in the front end" (x/ice1.c, t_multinr), on frozen/base too: old, fails closed, cause not determined. The attribute spelling with two declarators works.
- N5. No `inhale`, `assume` or axiom in the diff. The tests for the new rules are not in this snapshot's diff as I was given it (src only): not judged.

## Attacked and not broken
- B1 with an annotation: typedef, macro of the header, second declaration, nested members and arrays, C++ alias and `const` (bv_*, bo_*). A contract that each .c file writes itself is accepted (bo_own, bo_macb): item 29 trusts it.
- The reports cannot be lost: every insertion into `rejected_` is followed by a report, and `report_at` drops only two preprocessor tags (read).
- B2: a header's macro that writes the declaration, `typeof`, a caller that only redeclares: refused by the rule (ar_decl5, ar_typeofb, ar_mainonly). My probes of a redeclaration followed by an open definition stop at front-end error #852 (ar_third, ar_typeof2, ar_typeofdef), so they do not test the rule. Block-scope declarations, typedefs of `[]`, members and globals of row type, `int (**)[]`, contract types with rows are refused by older rules. Ordinary shapes accepted: `[5]` or a macro bound in the header, `[][3][4]`, `argv[]`, a function parameter.
- S1: swap, `*out == in`, `*out != nullptr` with two layouts (s1_eq, s1_id, s1_notnull: no pair verifies on both sides; the b files of the first two verify and are right when linked); `owning` on a member, a slot, a parameter; `cerastes_live`; a whole array of pointers: refused.
- `noreturn` only in the .c file, beside a header's contract: `typeof` and `decltype` of a noreturn function, third and later redeclarations, after the call, several declarators, <stdnoreturn.h>, a header's `DECL(f)` macro: refused. `static inline` in the header: accepted by the hook, Silicon reports `noreturn`.
- Second declarations, 48 forms (sd_*, sp_*) and 16 more (t_*): accepted are only `nodiscard`, `deprecated`, a top-level `const`, `register`, `p[]`, `[static 1]`, an unnamed parameter, a second declarator, C++'s default argument, C++ `inline`, an overload, C23's identical enumeration. None gives a header's contract two meanings [judged by reading]. Not tested: a differing `ensures` (sd_3 is malformed). An enumeration that the .c file completes cannot be read in a contract (#70); passed by value it stays 4 bytes.

## Claims reproduced / not
- Reproduced on h2c by the hook: Audit H2's byval*, mm5, fpmem, fpparam, row1, 8, 9, rows3, 4, rowr refused; outp, cell, cellarr, gcell, td5, byval9, 10, rowfix, rowmac accepted.
- Not reproduced: drafts.py, corpus.py, the self-tests, the implementer's `live/` runs (read `ptr_use` instead), the emitted Viper of `cellvpr/`.
- Not reached: `--strict-*`, costs, library and vlibc fixtures, mutants, encoding.md against the code.
