# Re-read H2-R2 (Opus): the second fix round of Part H2, snapshot 84b7bea6c6, frozen/h2d, 2026-12-27

## VERDICT: BLOCKING, one hole (B1), by the briefing's rule for a pair. R1 is closed for every function that a header declares; R2 and R3 are built.
P = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1/auditor-h2r2/p (h.h, a.*, b.*); beside it run.sh (hook), sil.sh (Silicon), link.sh (gcc), cmp.sh (h2c against h2d). Code: h2-wt/src/backend/encode.cpp.

**B1 (blocking). The implementer's open point is a hole today, not after M8. A plain function type is a contract without an annotation** (the empty one: `f(v)` through it is accepted, record 0076, "every implementer Silicon proves against the empty contract"), and `header_declarations` (13889) reads only functions and contract types. In each pair `s` is `long a, b; _Bool c` in a and three `long` in b. All six files verify by Silicon on h2d; linked, each program exits 3 (a's proved check `x == 0 or x == 1` is false), and UBSan reports a load of 7 for `_Bool`.
| pair | what the header holds | how the pointer crosses |
|---|---|---|
| gi_ptr (C++; gi_td through an alias, hook only) | `struct s; inline void (*cb)(s v) = nullptr;` | the header's own variable; M8 refuses only `extern` ones |
| mb_own (C) | `struct s; struct ops { void (*f)(struct s v); };` | `reg(struct ops *o)`, which only the .c files declare |
| td_own (C) | `struct s; typedef void fn(struct s v);` | `fn *pick(void)`, which only the .c files declare |
*Against counting them:* in all three the crossing function's contract is written by the .c files, alike in both, which item 29's third entry trusts; no_hdr (no function type in the header) is wrong in the same way and is plainly that trust. *For:* no contract that a .c file wrote is false here; what differs is the header's function type, and item 27 refuses the same thing for a function (bo_own) "with a contract or without". gi_ptr is the strongest: the header declares the object itself.
Fix (fails closed): run `signatures` in `header_declarations` also over the type of every variable (each declaration), typedef and structure that a user header declares. C++ structures are read already (F2). Expected flips: not measured, since I cannot build; im_c is one. Must-fail tests: the three pairs. If it is trusted instead: item 27, item 29, the page and encoding.md must say so, and "M8 refuses it" is not a reason.

## Should fix (both fail closed)
**F1. The two wider rules refuse functions with internal linkage, for a reason that is untrue there** (`signature`, 13858). A header's `static struct s mk(int k);` with `s` and `mk` in each .c file (gv_intern), and a header's `static void f(int x);` that one .c file defines as `static _Noreturn` (np_static): all four files verify by Silicon on h2c and the linked programs are right; h2d refuses. No other file can call a `static` function. Skip one that no header contract reaches, or name it in item 30 and on the page.
**F2. A C++ structure is read through its implicit members, and the text names a function that nobody wrote:** "the declaration of `ops::operator=` ("h.h", line 2) reaches a function ..." (im_only/a; the C twin im_c is accepted). B1's fix should name the structure. encoding.md, "Signatures" (a member's function type "is not read"), is true of C only.

## Notes
- N1. R3's text is untrue in one form: the header says it through a type (`extern __typeof__(abort) f;`) and the definer is told that it "does not say so" (hd_typeof/a). Fails closed; writing `_Noreturn` in the header is a way out.
- N2. Item 27's "completed type" leaves out an enumeration: `enum e;` in a header with `cerastes_owns_block(p)`, a range or `owning` over `enum e *` is accepted (ew_*). No pair today, for reasons outside item 27: an enumerator outside `int` (0018 item 2) and `packed` are refused, a fixed base after `enum e;` is #3546, a clause cannot read the value (#70), so only the sign differs (c_enumw: verified, right when linked). The row that lifts 0018 item 2 owes this check.
- N3. Lengths under a header's `_Noreturn` stay unread. No pair: a row parameter can only be indexed (needs a permission), named in an atom or passed on (ln_row*, hd_row). No `inhale`, `assume` or axiom in the diff.

## Attacked and not broken
- By value, refused in both files: a plain, `const` or typedef'd parameter, a header's macro, a pasted name, `typeof`, a second declaration, a function-pointer parameter, an array of them, a result, a member one or two pointers deep, a contract type (C, C++), a namespace with `using N::die`, `extern "C"`, an alias. Refused by older rules: members, friends, constructors, templates, references, unions, variadic and block-scope declarations, `#line`, `system_header`, `void *`, `char *` to a structure.
- `noreturn` only in the .c file: <stdnoreturn.h>, header macros, `typeof` of a noreturn function, any place, a definition, unused, C++ GNU attribute, a default argument, `extern "C"` in another namespace: refused; `[[noreturn]]` is #1846. The .c file cannot declare first (item 25). A header's `_Noreturn` over a body that returns fails in Silicon.
- Other meaning without an annotation: library names (defining `abort`, `_Exit`, `_exit` is refused, calling them without the C header is `call_without_contract`; `quick_exit`, `thrd_exit` too); a header's tentative `int counter;` has an unknown value at `main`; a C++ `inline int` changed before `main` is refused.
- Ordinary programs verify by Silicon: a structure completed by another header, repeated prototypes, `main` in a header, a header over six C library headers, a header's structure inside a .c file's own. vlibc's 9 .c files and 227 test and doc files with a quoted include: same exit code and first two errors on h2c and h2d.

## Reproduced / not
- Reproduced on h2d: R1's five pairs, nr_nocontract/b, nr_definer/a, and the extra refusals bo_own, bo_wrap/a, bv_none/a, nr_static/b. Not run: drafts.py, corpus.py, self-tests, mutants, `--strict-*`. The new must-fail drafts exist in test-mutator-2/; I did not judge them.
