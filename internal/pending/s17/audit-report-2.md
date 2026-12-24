# Re-read of S17's fixes (snapshot b, a434e46a78 against 87009fa83c)

**Verdict: no blocking item. Commit 1 can go once the sentences below are in.** 7 should-fix: six are sentences (written out), one is a small gap in a self-test. 6 notes.
Compilers: g++-16 (16.0.1) and 16.1.0. Programs: `audit/q/`, `audit/mix/`.

## Should fix

**1. Record 0008 item 10 and internal/notes/m8.md ("From S17"): `-fcontracts-client-check=pre` does not crash "on any contract with a temporary that has a destructor".** Both compilers crash only when a file *calls a function with
such a contract that the same file defines* (`mix/one.cpp`, `mix/two.cpp`). Where the callee is only declared (`mix/decl.cpp`, `mix/three.cpp`), or the file defines a contracted function that it does not call (`mix/four.cpp`), it
compiles. For the case the sentence is about it works: `mix/main.cpp` with `half` defined in C stops at `half.h:5: CERASTES_REQUIRES` with both. Sentence for the record:
> (`-fcontracts-client-check=pre` checks it in the caller. It works for a file that calls only functions defined elsewhere; both compilers crash where a file calls a function that it also defines, if the contract has a temporary with a
> destructor, as ours has: about a third of our programs, `internal/pending/s17/gcc-client-check-ice.cpp`.)

The same correction in m8.md and in the first comment of the `.cpp`. Whether the page offers the flag is your choice; if so, only for a file that defines no function it calls.

**2. Page, lines 330 and 341: the two pieces of advice contradict each other.** "Build a file that does not compile without the define" gives a program two settings. `mix/odr`: an `inline` function with a precondition, one file built with the
define and one without: linked as `a.o b.o` the violation is not reported (exit 0), linked as `b.o a.o` the program stops, in the call from the file that was built without it. Add at line 330:
> Do that only for a file that shares no `inline` function with a contract with the rest of the program (<<...>>, "One setting for a program").

Record item 10 has the same way out ("that file without the define") beside item 9; "(but item 9)" is enough there.

**3. Page, line 305: `sizeof(cerastes_old(e))` cannot stop a program that verifies,** because `cerastes verify` refuses that form (`side_effect_not_evaluated`). The accepted one goes through the type. Replace by:
> and the type of `cerastes_old(e)` is not that of `e`, so `sizeof(__typeof__(cerastes_old(e)))` is another number.

**4. Page, lines 267-269 and 296-299: two gaps in what an atom and an unknown do.**
- `cerastes_owns(p->second)` with `p` null is *true* unless the member is the first (`q/cost_member.cpp`: exit 0; with the first member it stops). The record says so (item 5), the page does not. Add to the table's row:
  > For a member, `cerastes_owns(p->m)`, a null `p` is noticed only if `m` is the first member.
- Line 297 names reads and divisions; record item 6 also names a pure function outside its `requires`, which may never end. Write:
  > (it reads an object that may have been freed, divides by what may be zero, or calls a pure function outside its precondition)

**5. Page, line 191: the link command needs `-fcontracts` too.** Compiled with it and linked without, the build ends in `undefined reference to handle_contract_violation`. Add:
> If you compile and link in separate steps, give `-fcontracts` to both.

**6. `scripts/test_run_contracts.py`, `foreign_names`: the names of `cerastes.h` are taken from every branch,** also from the attribute branch and the C branch, which a build without the opt-in never reads. So a future parameter named `check`
or `owning` would pass (planted: 0 failures), although a program with `#define check 1` builds without the opt-in. The header has no such name today: I compared with what `g++-16 -E` leaves of `cerastes.h`, and only `pre`, `post`, `GCC` and `system_header`
are outside it. Take the offered names from the text without the `#ifdef CERASTES_ATTRIBUTES_` and C branches, and add `check` as a twin.

**7. The pragma hides one warning that a user must see: `-Wnonnull-compare`.** Without the pragma g++ says "'nonnull' argument 'p' compared to NULL" for `CERASTES_REQUIRES(p != nullptr)` on a parameter marked `__attribute__((nonnull))`, and the same for `&x != nullptr` of a
reference and `this != nullptr`; it stands at the header's `static_cast`, so the system header silences it. (A plain `pre(p != nullptr)` draws it.) It announces a real loss: at -O2 the comparison is taken as true and
`f(nullptr)` is not stopped, with both compilers (`q/nnrun.cpp`; `q/nnref.cpp` for the reference and `this`); at -O0 it is. The loss itself is g++'s and older than the pragma; `cerastes_live(p)` instead of `p != nullptr` is stopped at -O2 too (`q/nnlive.cpp`).
Record item 3, "Warnings about the user's clause still appear", needs "but for `-Wnonnull-compare`", item 10 a fourth form, and the page one more bullet at line 328 (and "four more" at line 322):
> * a comparison with a null pointer that the compiler takes as decided, when you optimize: of a parameter marked `nonnull`, of a reference's address, of `this`. GCC does not warn about it here; `cerastes_live(p)` is checked.

## Notes

8. Page, line 257, "a pure function whose own contract names it ends": in a namespace g++ refuses that declaration (record item 3) and `cerastes verify` refuses it everywhere. Truer: "so a contract that comes back to its own function ends".
9. Page, line 319, "the address of a local variable": a global's too (`q/glob.cpp`, same error). "The address of a variable" is enough.
10. Page, "Ghost code and sequences", "none of which a program runs; a call that reached one would end in a link error": not under the opt-in. Add "(but see <<run-contracts>>, where a sequence stands as the empty one)".
11. Page, line 32 of the older text, "cerastes does not detect it" (a defined `CERASTES_H`, a redefined `CERASTES_CHECK`): both are refused today with `annotation_macro_changed`. Older than S17.
12. Header comment, "one that cannot collide (... ending in `_`)": a function-like `#define E_(x) x` before the include still breaks line 362. gettext's `N_(s)` and `_(s)` do not. "One that is unlikely to collide" is the true word.
13. The quoted compile error of `push.cpp` (page, line 230) is right to the column, but no test holds it: a changed quotation there passes `page_problems`.

## What I checked

**Header (1).** The change is a pure renaming: with the pragma taken out, both versions have 4,751 tokens and differ only in 22 names; every remaining ordinary name also stands in the live text of `cerastes.h`. Lane 102 of 102 with both compilers, self-test 67 OK.
The pragma: 18 faulty or doubtful clauses built with and without it. But for item 7, every error and every warning about the user's own text stays (`-Wunused-value`, `-Wparentheses`, `-Wtype-limits`, `-Wdeprecated-declarations`, `-Wmaybe-uninitialized`, `-Wdiv-by-zero`, `-Warray-bounds`, `-Waddress`, `-Wsign-compare`, `-Wuse-after-free` on a read).
Three disappear, all located in the header: `-Wuse-after-free` on a C atom over a freed pointer (false there), `-Wuseless-cast` (the header's own), and `-Wnonnull-compare` (item 7). An error in a clause now names the user's line instead of the header's.

**The ways out (2),** as the page and the record write them, both compilers, both levels, -O0 and -O2, and each accepted by `cerastes verify`: a base case `<= 1`, `cerastes_seq_len(s) == 0 || 100 / ...`, `.empty() || ...` (`q/way_seq.cpp`); `cerastes_old(p->n) == 1 || ...` over a block that is freed, also with ASan and UBSan
(`q/way_old.cpp`); the C spelling with `r` null under `-fsanitize=undefined` (`q/way_ub.cpp`, 16.0.1). A sweep at level 2, -O0, with `-fsanitize=undefined`: 698 programs, 325 same, 0 stopped or different.
Your list of my blocking items 1 to 4 and should-fix 6 and 8 are in the record truthfully, but for item 1 above; on the page but for items 2 to 4.
The other claims of the page's section hold: the table of levels, the two flags, the quoted violation (run by hand and by its test), the `const` error, what is not checked, the warnings, the tail call.

**Pins and lane (3).** Of the 13 mutants that survived last time 12 are now killed, each by the pin that names its rule; the constructor's is equivalent, as the test-mutator says; so are new ones for `cerastes_reads`, `cerastes_owns_block`, a load in `cerastes::owns`, `front` and `back` alone, `forall` false.
The test-mutator's correction of its first report (`forall` false) is right. `@ L<n>` and `@ none` compare the file and the line of the first error; I found no way for one to pass over nothing.
Planted in the page: another line, a missing quotation, a second one: all red. Without a compiler the real-compiler tests skip, exactly where the lane does.

**Examples (4).** Verified by hand: `run_contracts.cpp` verified; `_stop` `precondition` at line 29; `_order` `postcondition` at line 14. Run: exit 0; `pre` at line 15; `post` at line 11, level 2. The page's sentences about each are true.

**Not checked:** clang4's run, `check.sh`, the built documentation, the verifier's verdict on the new `rejected` tests (I ran it on `seq_element.cpp` and `atoms_operand.cpp`: verified), how many of our programs the client-side check crashes on.
