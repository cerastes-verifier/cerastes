# Audit F: Commit 2, the two registration flags (snapshot `8b8cce916d`, frozen build c2a)

**Verdict: no blocking item.** I found no program that is wrong within one translation unit and verifies. One should-fix (a page) and five notes. All claims are [R] unless marked. Probes and outputs are in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/auditor-f/`. I wrote no report file, so this text is yours to save as `auditor-report-9.md`.

The `src` diff changes registration flags and comments only. It adds no inhale, assume or axiom, and nothing under `src/vir` or `src/viper`. The frozen binaries match their `SHA256SUMS`.

## Blocking
None.

## Should fix
1. **`doc/modules/ROOT/pages/verifying.adoc:1726-1732` (the single-unit assumption) does not say that a structure must have the same definition in every file.**
   - Program: `two/w.h` holds `struct w;` and `f`'s contract `owns(*p)`. `lib.c` completes `struct w { int n; int m; }` and writes `p->m = 77`. `use.c` completes `struct w { int n; }`, places an `int guard` behind it and checks that `guard` is unchanged.
   - Result: both files give "verified". Linked with gcc-16, the program exits 1 because the guard is overwritten.
   - This is undefined in C, and it is not new. With the structure and contract written out in each file, the build before the flags verifies both too (`two/lib_old.c`, `use_old.c`).
   - The flag makes it easy, though: a header can now carry the contract without the definition. That is the pattern `tests/memory/contract_incomplete_in_header.c` pins.
   - Fix: one sentence there, and one at `memory.adoc`, "callback-owns-its-structure": put the definition in a header that all the files share.

## Notes
2. **The flag on `decreases` opens nothing I could find.** `cerastes_reads(*p)`, `cerastes_strlen(*p)` and plain `*p` in a measure are all still refused (`c18`, `c19`, `dec_star`, `loop_dec_star`). For `c18` only the text changes, from #70 to cerastes's own. None of the new `contract_*` or `fnptr_own*` tests has a `decreases`. Pin one refusal, or say in the record that the flag is there for uniformity.
3. **The snapshot is not the whole commit.** `memory.adoc` includes `callback_owns_its_structure.c`, which is only in `W`. The old `fn_type_contract_owns_incomplete.c` still lists c23 in the snapshot, where it now gives "nothing to verify". `W`'s version changes the mode line and the `Pins` comment, not the `expect:` line, and gives #70 at L12 in C++. Both files must be in the commit.
4. A header with such a contract refuses every client that leaves the structure opaque (#70 in the header, `x5`). This fails closed, as before the flag, and the page says so.
5. A mark on `template <> int S<long>::f()` is refused even where `S<long>` was not used before (`q10`). This fails closed, and cerastes verifies no template.
6. `cerastes_owns(*&g)` over an `extern` structure completed later is accepted in C (`c12`). A wrong claim about `g` fails (`c11`).

## Attack 1: structures completed later
- **47 before/after pairs beyond T-F's.** 26 give byte-equal Viper. 21 are refused in both orders, with the same first error in the 19 I compared.
- The pairs cover results, function types, tables, lemmas, loops, bodies before the completion, conditional atoms, `**t`, qualified pointers, nested structures completed in another order, and casts. That includes the two casts T-F left open, which are refused in both orders.
- **52 single C programs:**
  - Function and typedef redeclarations, one before and one after the completion: equal contracts are accepted and still checked. Different, dropped or added contracts are #3607.
  - Two contract types with equal text, one read before and one after, are not interchangeable (refused). Two such types on one variable or parameter are `annotation_mismatch`.
  - Completion in a prototype, a `sizeof` in an attribute, or ghost code: #70 at the contract, next to the other error. A second definition of the tag or a definition in a block is refused.
  - `#pragma diag_suppress 70` does not hide the end-of-unit error.
- **C++ is not reached:** `cerastes_owns(*p)` is #70, also under `extern "C"`. `cerastes::owns(*p)` is accepted as before, and a wrong check on it fails.

## Attack 2: a layout read too early
None found. `back_end()` runs only after the front end, when it reported no error, and the operand check runs in `attribute_trans_unit_wrapup` before that. I read the encoder's uses of `incomplete`; the ones that bear on a structure run in the encoder, after the unit, and no `src` code hooks into parsing that I found.

## Attack 3: first declaration
**54 programs; every one is refused, none verifies.**
- Late marks give #1846 in all these forms: friend, block scope (C and C++), `extern "C"` in two namespaces or through `using`, a function typedef, a macro, all three attribute positions, `[[using cerastes: pure]]`, a second declarator, an unnamed namespace, a class member, a hidden friend of a template, builtins, `operator new`, an implicit C declaration, and `predicate` after `pure`.
- An explicit specialization after its use is EDG's #1449.
- Marks on the first declaration (friend, block scope, member, primary template) stop constant evaluation (#28).
- cerastes's own checks stay behind it: `spec_call_in_code`, and every `constexpr` function I tried was refused. So this flag is a second net today.

## Attack 4: regeneration
I compared 115 random tests and page examples with the build before the flags. 90 `.vpr` files are identical and 24 refusals have identical output. One refusal differs only in the path of `cerastes.h`. The sample was drawn from 249; I stopped it early (below).

## Tests
I ran nine of the new or changed tests and page examples on the frozen build. All give what their `expect:` lines say, with `fn_type_contract_owns_incomplete.c` run in its remaining mode, C++. I read the snapshot's other tests and the newer 745 ones. Each flag has must-verify and must-fail tests.

## Deviation
My regeneration batch used 3 workers, and the frozen build ignored my `CERASTES_JAVA=/bin/false`, so it ran real Silicon. With my other batches that was up to 5 runs at once instead of 2, for about 4 minutes. I stopped that scope, and nothing of mine is running.

## Not run / not determined
The full suites and lint; `--strict-init` and `--strict-owner` with the flag; the remaining 134 sampled files. I reviewed the fork's code only where the two flags act.

