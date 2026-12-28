**Proceed after the changes.** I found no wrong program that would verify. Questions: 4 answered, 0 sent back. The changes are to text only: page, message, record, questions. `src` at the commit is identical to snapshot h2g, so the audit and the running proof stay valid if you change only those files.

I ran nothing. [R] = read in the sources; [I] = inferred. V = `doc/modules/ROOT/pages/verifying.adoc`, 0076 = `internal/decisions/0076-function-pointers.md`, both at `refs/tmp/s18-s1-c2`. S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1`.

## 1. The page (all of it fails closed)

1. **Blocking: the macro's way out changes the contract** (V:1858-1859, "use `cerastes_owns_block(p)`").
   - `cerastes_owns_block` means a whole allocation, "everything `free` needs" (`annotations.adoc`, `owns_block(p)`; `memory.adoc`, "Handing an allocation over"). It is no substitute for `cerastes_owns(*p)`: a caller with a local structure could no longer call the function [I].
   - `own_text_structure_owned_macro.c` does not show this, because its `main` never calls `widget_set`.
   - Likely better way out, since the `*` is then the file's own text: "let the macro take the place (`+#define OWNS(x) CERASTES_REQUIRES(cerastes_owns(x))+`, used as `+OWNS(*w)+`), or write the contract out". This needs run A. Without it, write only "write the contract out".
   - The same advice stands in 0076 item 30 (`OWNS_ALL`) and in the diagnostic (`report()`: "for a permission over the whole object, `cerastes_owns_block(p)` does"). Correct item 30 now. Leave the diagnostic for the next code change and add it to `m8-s18.md`'s list of texts.
2. **Blocking: "for a union"** (V, first bullet of "The same holds").
   - Every union is refused already as `unsupported_declaration` (0012, M8), and a private header does not help. See `old.h2r.g.out:101` (`bo_union`) and `old.h2r2.g.out:85` (`c_union`).
   - No `own_text_*` test holds a union. Delete the words.
3. **Blocking: "the type of a variable that is not the header's"** (V:1860).
   - As written, it says that `int t[5];` for the header's `extern int t[];` is rejected. That is accepted where no contract owns the array: `same_variable_type` leaves the outermost bound aside, and `own_text_redeclared_same.c` pins it.
   - Add "(the length of an array variable apart)".
4. **Should fix: the last sentence of that paragraph.** It says "declare one function". h2g also refuses a variable (`own_text_redeclared_headers_disagree_variable.c`), and the rule applies in C only. Write: "In C, two headers of yours that declare one function or variable with two such types are rejected at the `#include` of the later one."
5. **Should fix: V:1754, "one that a header's contract uses must be defined in a header".** A contract may compare a pointer to such a structure (`own_text_structure_opaque.c`). Write "one that a header's contract owns or reads, or that a function in a header takes or returns by value".

The other sentences hold:

| Sentence | Evidence |
|---|---|
| Each way to name the permission | One rejected test each: block, range, reads, live, predicate; `owning` on a parameter, result, global, member |
| By value, with a contract or without | `by_value_*`, `noreturn_*`, `function_typedef`, `pointer_variable` |
| "copy it" | `s1_eq` holds `*x == cerastes_old(*y)`; accepted on h2g by the hook |
| The out parameter | `own_text_structure_out_pointer.c` |
| `enum e : int;` and `enum class e;` | `own_text_enumeration_fixed_base.c`, `_scoped.cpp` |
| `memory.adoc`'s sentence | `own_text_structure_contract_type.c`, and the two tests of 1730 |

**Runs for you (h2g):**
- **A.** In c23 and c++20, with Silicon. I expect `verified`.
```c
/* place.h */
#ifndef PLACE_H
#define PLACE_H
#include <cerastes.h>
#define OWNS_PLACE(x) CERASTES_REQUIRES(cerastes_owns(x)) CERASTES_ENSURES(cerastes_owns(x))
#endif
/* place.c */
#include "place.h"
struct widget { int n; };
void widget_set(struct widget *w) OWNS_PLACE(*w) { w->n = 1; }
int main(void) { struct widget v = {0}; widget_set(&v); return 0; }
```
- **B.** The same program with `OWN_TEXT_OWNED(w)` from `own_text_structure_owned.h`. I expect an error at the call, which confirms finding 1.
- **C.** `S/auditor-h2r4/p4/va3/a.c` and `va4/a.c` (a callback member and a typedef that take a `va_list`), with the hook, on `base` and on h2g. Audit 8 says `base` refuses va1 to va9, but I found no recorded output. If `base` accepts either, item 30 must name callbacks too: "declares a function of the C library again" would be too narrow.

## 2. The message and record items 27 to 30

6. **Should fix, message: "programs that find the earlier holes by themselves".** Audit 8's calibration is on h2e and finds only the third re-read's two holes (B1, B2). Write: "the fourth passed: about 4,400 generated programs, which find the third's two holes by themselves, gave no pair". "Passed over" also reads as "skipped".
7. **Should fix, message: "a structure, a union or an enumeration" under "Now refused".** Unions were refused before. Drop "a union".
8. **Should fix, 0076 item 27, "In C and C++, where it declares a variable of a header again".** This is left from before h2g. The code compares all declarations of a variable, two headers' included. Write: "In C and C++, all declarations of a variable that a user header declares, the same but for the outermost bound of an array".
9. **Should fix, 0076 item 27, "(a scoped one of C++ has one; its range is that of its enumerators, ...)".** "Its" reads as the scoped enumeration's, which would be a hole. By 0018 item 3 a scoped one has its underlying type's range. Write: "(without one, its range follows from its enumerators, 0018 items 3 and 4; a scoped one of C++ has a fixed type)".
10. **Note, the class comment of `CompletedByThisFile` (`encode.cpp`).** It leaves out enumerations and still gives the old array-only rule for parameters. Fix it with the next code change, not now.

Items 28 and 29 match the code I read. The message has no Claude trailer.

## 3. Questions 1731 to 1736

- **1731, 1732, 1733:** 1732 is true. 1731 and 1733 belong to Commit 1; I saw nothing against them but did not check them again.
- **1734:** true but incomplete (should fix). Add two headers that disagree, and variables. Also add the harmless refusals you kept without the owner: a C library function declared again with a `va_list`, and `getrusage`, `bind`, `accept` under `_GNU_SOURCE`. He reviews this list, not item 30.
- **1735:** its reason is too strong (should fix). `ptr_use` also takes a pointer into a global's block as live, without any permission (Re-read H2-R, N2). Add: "or a place in a global's block, which another file cannot use today (M8)".
- **1736:** true. Its way out changes with finding 1.

## 4. What the plan asks

- **Must-fail forms:** all present. `owning(N)` on a result is refused by an older rule (`range_owning_reject_function.c`), so it needs no test here.
- **Must-verify forms:** all five present.
- **The two tests of 1730:** only the structure moved. No `expect:` line is removed or changed anywhere in the commit's tests, and `contract_incomplete_in_header_defined_here.c` holds the old form.
- **No `inhale`, `assume` or axiom** in the `src` diff.
- **Harness:** 268 passed, 0 failed, native-ok 47 + 47 (`S/orch/harness-h2.log`).

11. **Blocking: the proof.** At 14:47 New York only the self-test step was done. Compare with `S/base` as for Commit 1. The only differences may be the new tests and examples, and the two tests of 1730.
12. **Blocking: `run_contracts.py` at levels 1 and 2** over the new verified programs with a `main` (plan section 5, "each commit"). The state log says "see S/orch", but I found no output there. Run it, or name the file.
13. **Should fix before the close: `S/orch/m8-s18.md`, last bullet.** It says an enumeration that only the `.c` file completes "is accepted (item 27 leaves enumerations out)". That is false since rule (T). Delete it.

After the text changes, cut the commit object again. Check that `git diff refs/tmp/s18-s1-c2 <new> -- src tests` is empty, then rerun `build_docs.sh` and `check_doc_examples.py`.

**On your recommendation:** I agree with landing once findings 1, 2, 3, 11 and 12 are closed; the "should fix" texts are cheap in the same cut. The alternative is to land now and correct the page in session 2, but that publishes a way out that changes the user's contract.

## Checked

- **Read:** the whole page, record, questions and message diffs; most of the new `encode.cpp` walk; audit reports 7 and 8 whole, and the findings of 2, 5 and 6; the tests behind the page's sentences.
- **Compared:** `src` and `include` at the commit against snapshot `9fa93861d2` (no difference), and the working tree's `src`, `doc` and `tests/memory` against the commit (the same).
- **Taken unverified:** the linked results of the audits' pairs, "docs green", and the frozen binary's checksum.

## Needs

Runs A, B and C; the `run_contracts.py` output; the finished proof with its comparison.

I wrote no file, as you asked, so this report exists only here.
