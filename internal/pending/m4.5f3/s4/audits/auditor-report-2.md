# Audit L (M4.5f3 session 4, Part L: lemmas): auditor report 2

Written 2026-12-14, 14:46 to 15:25 UTC. Read-only: I wrote only under `build/m4.5f3/s4/audit-l/` and this file. No process of
mine is running. [R] = code I read or output I produced this session (probe named); [I] = inferred.
All paths below are under `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/` unless they start with `/`;
probes are `build/m4.5f3/s4/audit-l/p/<dir>/<name>`, each with its output beside it (`<name>.out`, last line `exit=<status>`).

## Verdict

**NOT CLEAN: 1 blocking (a wrong verification, proved with gcc-16 and clang-21), 4 should-fix, notes.**
The blocking finding is not in the lemma reader, the VIR or the lowering: it is the erasure of `CERASTES_LEMMA` itself.
Everything else I attacked held: 443 verifier runs of the frozen `l1` binary, 57 verified, each accounted for below
(21 right or harmless: findings 7 to 9, `b17.c`, `d34.cpp`, `e25.c`, `g12.c`, `l05.c`, `m07.c`, `q01.c`; 36 are the blocking
finding's family, `p/j/` and `p/k/`). 5 runs ended in exit 3 (finding 2: `m06.cpp`, `m10.cpp`, `m12.c`, `m14.c`, `m15.c`); none timed out.

## 1. BLOCKING. Tokens written before `CERASTES_LEMMA(...)` belong to the lemma for cerastes and to the NEXT real declaration for another compiler

**Program** (`build/m4.5f3/s4/audit-l/p/k/k01.c`, C23; `k01x.cpp` is the same text as C++20):

```c
#include <cerastes.h>
static int g = 3;
__attribute__((constructor)) CERASTES_LEMMA(void lem(int n) CERASTES_ENSURES(n <= 2147483647) { })
void init(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  g = 5;
}
int main(void)
    CERASTES_ENSURES(r, r == 0)
{
  CERASTES_GHOST(lem(g));
  CERASTES_CHECK(g == 3);
  return g - 3;
}
```

- cerastes (frozen `l1`): `k01.c: verified (3 functions; ...)`, exit 0; `k01x.cpp` the same [R].
- Native, `gcc-16 -std=c23 -Wall -Wextra -pedantic` and `clang-21` alike, and `g++-16`/`clang++-21 -std=c++20`: compiles with
  **0 warnings**, the program exits with status **2** (`main` promised 0) [R: `p/k/k01.gcc-16`, `k01.clang-21`, `k01x.g++-16`,
  `k01x.clang++-21`].
- The same with the standard spelling `[[gnu::constructor]] CERASTES_LEMMA(...)`: `k02.c`, `k02x.cpp` verified; native exit 2 [R].
- Control: the attribute written on `init` itself (`k03.c`) is rejected by cerastes, `unsupported_attribute: "[[constructor]]" ...
  it can change what the code means (decision 0011 item 7)` [R]. So the tool's own rule is what the macro hides.
- The base binary (`frozen/base/cerastes`) refuses `k01.c` ("lemma functions ... are built with M4.5f3 Part L") [R]: before Part L
  no program with a file-scope ghost attribute was accepted, so Part L opens the channel.

**Cause** [R: `include/cerastes.h:219` and `:222`; the probes]. Under cerastes `P CERASTES_LEMMA(G)` is `P [[cerastes::ghost(G)]];`:
the front end takes `P` as part of the attribute-declaration and nothing reads it (rule R8, `src/backend/annotation_checks.cpp:4255`,
reads `r->source_corresp.attributes` of the lemma, where `P` is not). For another compiler the macro and its `;` are nothing, so
`P` is the start of the next declaration. Item 18's sentence "the program another compiler builds is the program without every
ghost attribute" is false for these programs (that program would be `P ;`). It is the file-scope twin of the unbraced `if` body
that the fork refuses with #3621. `CERASTES_GHOST(...)` is not affected: its `;` stays in both readings.

**Prefixes the frozen binary accepts before `CERASTES_LEMMA`** (each program verified, exit 0) [R: `p/j/j04` to `j34`, `p/k/k01` to `k06`; `p/y/` shows which prefixes EDG refuses]:
`__attribute__((constructor))`, `__attribute__((weak))` (a weak function is refused when cerastes sees it), `__attribute__((unused))`,
`__attribute__((mode(QI)))` (`k04.c`: natively `g` is 44, gcc's own warning says so), `__attribute__((assume(0)))`, `[[gnu::constructor]]`,
`[[gnu::const]]`, `[[noreturn]]`, `[[maybe_unused]]`, `[[deprecated]]`, `[[likely]]`, `[[fallthrough]]`, `[[assume(false)]]`, two
specifiers in a row, `alignas(int)`/`alignas(16)`/`_Alignas(8)`, `__extension__` (alone or before an `__attribute__`), and in C++
`extern "C"`, `extern "C++"`, `extern "C" extern "C"` (`j32.cpp`, `j33.cpp`, `j06.cpp`; natively the next `int g;` becomes a
declaration that is not a definition and the next function gets C linkage: no wrong verdict built for these, [I] it needs a second
translation unit). **Refused by EDG** [R: `p/y/`, `p/j/`]: every storage class, type specifier and qualifier (`static`, `extern`,
`typedef`, `unsigned`, `const`, `inline`, `constexpr`, `long`, `volatile`, `thread_local`, ...: #1866/#1835), `template`, `export`,
`struct S`, a cerastes attribute (`[[cerastes::pure]]`, `CERASTES_CHECK(...)`, `[[cerastes::owning]]`).
Other positions of the macro are refused [R: `p/o/`]: in a struct body (#2274), an enumeration, a parameter list, a block (C and
C++), an unbraced `if` (#3621), in the middle of an initializer or between a declarator and its body.

**What would close it** (facts only; the choice is not mine):
(a) the fork: an attribute-declaration that holds spec-only code is refused when it carries anything else (another attribute
specifier, a GNU attribute, an alignment specifier, `__extension__`) or stands directly in a linkage specification without braces;
(b) the header: I measured a native expansion `static_assert(1, "lemma");` in place of nothing [R: `p/fix/`, gcc-16, clang-21,
g++-16, clang++-21]: every harmful prefix above is then a native compile error, and `__extension__` and (C++) `extern "C"` are
absorbed with the program unchanged (exit 0). That changes item 13's "both macros are nothing to another compiler".
**The IL does not record the prefix** [R: `scripts/cerastes-fe.sh --il_display` of `p/k/k01.c` and `p/j/j32.cpp`, displays
`p/il/k01.il`, `p/il/j32.il`]: no attribute entry named `constructor` exists (the word appears only in an echoed source line), and
the braceless `extern "C"` leaves no `linkage-spec-block` (the two blocks of the display are `<cerastes.h>`'s own) while the lemma's
`name_linkage` reads `C++`. So a rule beside R8 in the back end cannot see it: the fix is in the front end (the fork), in the
header, or in the token scan (`pp_scan`), which would have to know what may precede the macro's name. Each prefix kind needs its
must-fail pin.

## 2. Should fix

2. **A lemma's local used in its own initializer is an internal error (exit 3), not a diagnostic.** `int x = x + 1;`, `int x = x;`,
   `int *q = q;` in a lemma body: `error #cerastes-internal_inconsistency: ... a value in a lemma was dropped and nothing was reported`,
   `cerastes: error: internal inconsistency in the encoder` [R: `p/m/m06.cpp`, `m10.cpp`, `m12.c`, `m14.c`, `m15.c`]. In an ordinary function the
   same shape is `unsupported_declaration: a local variable used in its own initializer` [R: `m13.c`, which holds `int y = y + 1;`
   and a ghost local of the same shape on one line and prints that one error]. Fail closed, but a valid C
   program reaches an internal error (invariants 3 and 7). Cause [R]: `src/backend/encode.cpp:29177`, `lemma_local` puts the variable
   in `cx_.rejected_vars` before its initializer is read, so the read inside the initializer is silent.
3. **The arguments of a lemma call in an ordinary function are not scanned by step 1.** `mark_ghost_values`
   (`src/backend/annotation_checks.cpp:4457`) marks every node of the statement exempt from the code rules and `continue`s; a ghost
   initializer, a ghost assignment's value and a call argument inside a lemma body (`scan_lemma_roots`, `:4362`) are scanned. So here the
   encoder's annotation reader is the only net, and the tag differs: `CERASTES_GHOST(int g = x++)` is `annotation_side_effect`,
   `CERASTES_GHOST(lem(x++))` is `unsupported_expression` [R: `p/w/w01.c`, `w02.c`]. The one net held for all 30 effect forms I tried
   (`p/d/d01.c` to `d016.c`, `dp1.cpp` to `dp8.cpp`, `p/e/e10.c` to `e13.c`: assignment, `++`, comma, calls, atomics, `throw`, `new`,
   a lambda, `_Generic`, `sizeof(x++)`); two pure GNU forms are accepted (note 9).
4. **Diagnostics of a lemma written over several lines.** (a) the note of a contract clause ("this is the postcondition", "this is the
   requirement of `pos`") points at the `CERASTES_LEMMA(` line, not at the clause: `b06.c:8` for clauses written at lines 11 and 12,
   while the ordinary function in the same file gets its `ensures` line (`b06.c:25`) [R: `p/b/b06.c`, `b06x.cpp`, `p/c/c20.c`, `c21.c`,
   control `c22.c`]. (b) the row of a lemma call's argument is at the argument's own line (`b06.c:29`, `x + 1`), the precondition row
   at the ghost statement's line (27): item 18 names the precondition rows only, the briefing's attack 6 asks for every row of a
   lemma call at the ghost statement's line (record or rule to be made exact). Rows inside the body are at their
   own lines and the leak and postcondition rows at the closing brace, in C and C++ alike [R].
5. **Invariant 2 at the snapshot.** `git diff 3e70c9cc refs/tmp/f3-s4-snap-l1 --stat` holds no file under `tests/` [R]: Part L's rules
   are pinned only by the self-test (the il-analyst's count: 25 lowering and 48 rejection cases; I counted the 50 `lemma_*` output
   files of the 25) until the drafts land. By file name [I: names only, I did not
   read every draft] I found no draft for: a lemma in a system header (R2; `p/t/t11.c`, `t12.c` refuse); a body outside the verified
   file (R9); a local with an attribute (`p/a/a45.c`, `p/s/s02.c` refuse); an enumeration or bit-precise parameter or local
   (`p/s/s04.c`); a lemma with a reserved library name (`p/e/e01.c`: `annotation_reserved_library`); the address of a parameter taken;
   a lemma's local used in its own initializer (finding 2); every prefix of finding 1.

## 3. Notes

6. **The sweep's routine set is filled before the reader decides anything** (`src/backend/encode.cpp:38820`, at the top of the run
   loop): a spec-only routine that a later `continue` of the loop skipped without a report would count as read. I found no program
   that reaches one (a called lemma without a body is refused again by `lemma_rules`, `src/vir/check.cpp:5140`, and by lowering) [R/I].
7. **`sizeof(lem)` is accepted** in a ghost initializer and in a `requires` (`p/a/a01.c`, `a02.c` verified) while `sizeof(lem(1))`,
   `_Generic(lem, ...)`, `noexcept(lem(1))`, `decltype(lem)`, `lem != NULL`, `(*lem)(1)`, `(&lem)(1)`, `V<&lem>`, `id(lem)` are
   refused (`p/n/n01.c`, `n02.c`, `n04.c`, `n06.cpp` to `n09.cpp`, `n10.c`, `n16.c`). Item 16 (a)'s "in every place" does not hold for
   an operand the front end folds to a constant with no node; harmless (a constant, erased).
8. **Accepted and outside item 16's lists** (none changes a verdict): a deduced `auto` return type (`p/b/b03.cpp`); a `register`
   parameter (`b04.c`); a struct tag, a member, a label, a local, a parameter and a namespace's typedef named like the lemma (`p/a/a03.c`,
   `p/w/w03.c`, `w04.cpp`, `w05.c`); a lemma whose contract holds the member atom `cerastes_owns(n->value)` of an owning-field node
   structure, called where the caller holds the instance cerastes writes (`p/l/l07.c`, `l14.c`, `l15.c` verified; the twins `l10.c` to
   `l12.c` and `l16.c` fail as they should; `owns(n->next)`, `owns(*n)` and the block atom are refused, `l13.c`, `l06.c`, `l01.c`).
   The last is not "a lemma over a node predicate cerastes writes", but it has no pin: accept and pin, or refuse (M8).
9. **Pure GNU forms in a lemma-call argument are accepted**: `x ?: 2` and a compound literal `(int){x}` (`p/d/d07.c`, `d013.c`,
   `p/g/g09.c`). No effect; the literal is an object of the block in cerastes's reading only.
10. **`internal/il-inventory.md`, Part L table, row "`if`/`else`":** "an unbraced arm is the bare statement" does not follow from
    the display I produced: the arm `lem(n - 1);` is a `compiler_generated` `stmk_block` whose one statement is the `stmk_expr`, in
    C23 and in C++20 [R: `p/il/i01.il`, `i02.il`]. The reader handles both shapes (`lemma_sub_statement`).
11. **For M5's list** [I]: a class template instantiated from ghost code can define a friend that real code's lookup then finds
    (state kept by instantiation). Closed today only because every class template of an own file is refused (`p/g/g01.cpp`).
12. Over-refusals met (fail closed): every lemma call whose contract holds an instance inside a loop of a function with a permission
    atom, or over a pointer that is not the invariant's (`p/d/d40.c` to `d42.c`, `p/r/r01.c` to `r04.c`); `_Alignas` on a lemma's
    local (`p/s/s02.c`); an `int` constant for a narrower parameter is accepted, a `char` variable for an `int` one is not.

## 4. The attacks, and what held

| attack | outcome | probes |
|---|---|---|
| 1. termination | a self-call with no measure: `missing_decreases`; a measure that does not descend, is unbounded below, descends the wrong way, a getter-length measure over the same instance (plain and after `unfold`/`fold`): `termination`; a later lemma in C: refused by the name rule (the implicit declaration); a declaration only, the attribute without the macro: #3617; a lemma in a user header is verified there (`t10.h:2: postcondition`); in a system header (pragma or line marker): refused; `while`, `do`, `for`, `goto`, a label, `switch`, a statement expression, `abort()`: refused; `DECREASES()`, `(_)`, `(*)`: EDG errors. No `decreases _` and no `inhale`/`assume` in any lemma Viper I produced | `p/t/t01.c` to `t18.c`, `p/g/g02.c` to `g07.c`, `g11.c` to `g14.c`, `p/v/v01.vpr`, `selftest-out/lemma_*.vpr` |
| 2. no effects | a write through a parameter, an alias local, in an `if`, an initializer, a `check`, a call argument: refused; `free`, `malloc`, any non-lemma call: refused; `lem(x++)`, `lem(x = 5)`, a call in an argument, `errno`, a `volatile`: refused; overflow, conversion, division, shift, uninitialized, lifetime, null and permission rows of an argument and of a lemma's local all drawn; a lemma named `abort`, `exit`, `free`: `annotation_reserved_library`; `_Exit`, `__builtin_unreachable`: #3618 | `p/e/`, `p/d/`, `p/h/h01.c` to `h03.c`, `p/b/b08.c` to `b10.c`, `p/m/m01.c`, `m02.c` |
| 3. forging, dropping | an `ensures` not held, a forged instance, a duplicated one, the same pointer twice, an early `return`: fail or refused; a dropped instance and a dropped block after `unfold`: `leak` at the lemma's closing brace; `lem(n, node_values(n))`: the value is the pre-call one and is known after the call only when the `ensures` says so; a stale value fails the precondition | `p/e/e25.c` to `e31.c`, `p/f/`, `p/q/q01.c` to `q05.c`, `p/h/h12.c` |
| 4. names | every listed place refused (net 2 or EDG #3628/#20/#109/#165); the name rule for a function, a namespace variable, an implicit declaration, a block-scope `extern`; `extern "C" { }` through a macro, a wrapper macro and an `#include` | `p/n/`, `p/d/d30.c` to `d33.cpp`, `p/x/`, `p/w/` |
| 5. traps A1, A2 | 20 attribute forms in the type, declarator, parameter and trailing positions, C and C++, all refused (R8, R5, #1835, #3625, `unrecognized_attribute`); attributes on a local refused; `[[assume]]` refused. **Not closed: an attribute BEFORE the macro (finding 1)** | `p/u/` (40 runs), `p/a/a10.c` to `a48.c`, `p/b/b01.c`, `b02.c`, `p/h/h04.cpp`, `h05.c` |
| 6. positions | finding 4; otherwise each row at its line in C and C++ | `p/b/b06.c`, `b07.c`, `p/c/c20.c` to `c22.c` |

`e25.c` (a lemma takes `cerastes_owns(*p)` and gives nothing back) verifies with no row, as the same ordinary function does
(`p/f/f03.c`); the caller then cannot read `*p` (`f02.c`) and still gets its `leak` row for the allocation (`f01.c`): the existing
meaning of an `owns` atom that is not handed back, not a lemma rule.

**The two tables.** `il-analyst-l2-report-1.md` (the clauses of `instance_call_rules`): Table C's three claims hold in the frozen
binary (`q01.c` verified, `q02.c` and `q05.c` fail at the `check`, `q04.c` fails the precondition); the pointer rule holds for 14
argument shapes (`p/c/c01.c` to `c014.c`: only a parameter or local variable, `(q)`, `&*q` and the null constant pass; a global, a
member, `*qq`, an array, `q + 0`, a cast, `?:`, an address-taken or `owning` variable are refused). I found no clause wrongly dropped.
`edg-backend-l2-report-1.md` (the eight `is_spec_routine` sites): by behaviour, rows 2 to 4 (net 2), row 5 (R8) and row 7 (the
ordinary path: weak, reserved library name, `program_start`, `__assert_fail` all refused or verified as a plain lemma) hold; row 6 is
unreachable from a program as the report says [R: code]; row 7's text ("the lemma branch is placed before this `if`") is not what
was built (the refusal stands inside it, `encode.cpp:38907`), with the same effect. Row 8 (`static_assert`): not run by me.

## 5. Claims reproduced, and not

Reproduced [R]: the binaries of the audit worktree are `frozen/l1` (`sha256sum` equals its `SHA256` file); `build/cerastes-vir-selftest`
prints `4435 lowering cases written ..., 1162 rejection cases checked, 0 problems`, its output differs from `base/selftest` only by
the 50 `lemma_*` files (`diff -rq`, count of other lines 0); the IL facts of the inventory's Part L table that I displayed
(`scripts/cerastes-fe.sh --c23|--c++20 --il_display`): the attribute order `requires`, `ensures`, `decreases`, then one registered
`ghost`; unmarked body statements; `stmk_decl` then `stmk_init`; the compiler's `stmk_return`; the marked `stmk_expr` of the ghost
call; `name_linkage: C++` inside `extern "C" { }` with the `linkage-spec-block` around it; the implicit declaration in C (`t07.c`,
`n26.c`: one error, the name rule). Row "`if`/`else`": note 10.
Not reproduced (not run: time, and the one-runner rule): the regeneration (10,403 written, 10,401 identical), `rejections.py`,
`rejtexts.py`, `cmpwalk.py`, `--check-headers`, the 25 lemma programs through `run_tests.py`, the 141 drafts (I ran two: `q01.c`,
`q02.c`, both as their headers say).
Setup remark: in the audit worktree `scripts/cerastes-fe.sh --il_display` also prints 32 errors "the macro ... cannot be defined
here" for `<cerastes.h>` (the worktree's own `include/` is not the header directory the binary expects in that mode [I]); the
displays are complete all the same. `build/cerastes verify` there has no such problem.

## 6. Not determined

- A wrong verdict through `extern "C" CERASTES_LEMMA(...)` alone (needs two translation units; the prefix is accepted).
- Which drafts pin which rule (finding 5 is by file name).

## Files

Report: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s4/auditor-report-2.md`.
Probes, outputs, native binaries, notes: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s4/audit-l/`
(`p/k/` the blocking finding, `p/j/` and `p/y/` the prefixes, `p/fix/` the measured header expansion, `state.md`, `run.sh`, `show.sh`,
`encode.diff`, `ac.diff`, `vir.diff`, `selftest-out/`). Nothing else was written; nothing committed; no process left.
