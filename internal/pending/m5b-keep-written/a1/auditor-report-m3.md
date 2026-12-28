# Re-read M3 (Opus), final tip 59dcfb6e98, 02:16 to 02:24 EST of a 45-minute box
**Verdict: APPROVE all five items. No blocking finding in the fork.** One finding (S1) is about main today, not this tip: 0045 also closes a wrong VALUE, and nobody has recorded that. My probes are in my scratchpad; S1's program is given in full.

**Should fix**
- **S1. Bug 0045 is unsound in the pin of main (9a224d16f2), not only a wrong position: "a wrong program could verify".** `#define N 1` / `#pragma push_macro("N")` / `#define N 2` / `#undef N` / `#pragma pop_macro("N")` / `int main(void) { return N; }`. The pin (C23) and upstream 6c9d69db9f (C23, C++20) read 2; gcc-16 and clang binaries return 1; m-fin reads 1 [run].
  - Record 0011 item 4 (e) accepts plain push/pop, and 0074's `source_push_macro_plain_literal.c` pins the sibling shape as verified. The driver does not make the redefinition warning an error (`verify_main.cpp` 608-670) [read]. So `ensures r == 2` should verify on main [inferred: no prover allowed]. One `cerastes verify` on the pin settles it.
  - Owed: (a) `internal/edg_bugs/0045-*.md` says only the position is wrong and "No program verifies through it today": correct the title, summary and impact. (b) Half B: a must-fail test (`r == 2`) and a must-verify test (`r == 1`) of this shape. (c) Tell the owner, since main keeps the hole until the pin moves.

**Per item**
1. **Field's last amend: APPROVE.** `arg_op` holds only the token's own string, or the joined text of adjacent literals, as for ordinary literals [run: plain, `"j1" "j2"_t`, `"k1"_t "k2"`, from a macro, pasted suffix, raw, empty, in a template instance]. Numeric and character tokens never get there: `12_z`, `'c'_z`, `1.5_z` are errors [run].
   - `class_con` comes from the interpreter; neither it nor its members have the field, and no constant has both field and expression [run, two files]. Against m-a4 the listings differ only by the new `origin` lines on those strings. The new test GH-constant-origin-literal-operator covers the template form.
2. **Event: APPROVE.** range-diff is `=`.
3. **0044: APPROVE.** Only the note's text changed. For all six merges, the added and removed lines in src and doc equal those of the branch commit [run, compared by script]. In the 0044 merge both sides stand at all five places (three in `expr.c`, two in `folding.c`). A C probe of `_Generic`, `+`, comma and `__extension__` is identical on m-a4 and m-fin.
4. **0045: APPROVE.**
   - *Memory* [read]: `a_macro_def`, its text and its text map come from `alloc_fe` and are never freed or put on a free list; `#undef` only unlinks the symbol. A redefinition clears the block in place; a new definition after `#undef` makes another symbol and block, so nothing is shared. For a macro, a redefinition moves only `decl_position` in the symbol.
   - *Values* [run]: nested pushes, push after a redefinition, push of an undefined macro, pop without a push, function-like and variadic macros, `-D`, `__COUNTER__`, `__LINE__`, `__GNUC__`, `_Pragma` agree with gcc-16 and clang where I compared them (`__GNUC__` is 4, as in clang mode).
   - *Events, the unsound direction: not found* [run]. A pop inside the macro's own arguments (with and without `#undef`) or by a `_Pragma` in its own body: the event names the definition that expanded. The node copies the position before the arguments are read, where the text is taken too. A pop between the name and `(` leaves the name unexpanded, as gcc does.
   - *Audit P's P1 is closed* [run]: t7/pop.c and t8/libcxx.cpp now say "defined at" the program's line (m-a4: the header's).
   - *PCH* [read]: the saved-state list is in front-end memory that a PCH dumps, so the larger struct only makes old PCH files incompatible. cerastes uses neither PCH nor modules; not run.
5. **Merges 0036 to 0039: APPROVE.** remerge-diff is empty for 0036, 0037 and 0038; 0039 adds only recordings and the registered-attribute test. No conflict marker is left in src, doc or expectations.

**Notes (fail closed)**
- N1. [read] With FULLY_RESOLVED, `#undef F` and a pop inside F's own arguments pair the old text with the restored text map, so "written at" can be wrong (a plain pop there did this before 0045). The chain still names the right definition and the program's invocation, so C5 refuses it. Not run: our cerastes-fe has no event listing option.
- N2. [run] `#define N(x) _Pragma("pop_macro(\"N\")") x ...` with `N(N)`: EDG leaves the inner N unexpanded (an error here); gcc and clang expand it. EDG tests the symbol, not the definition. cerastes refuses a program's own `_Pragma` anyway.

**Not reached:** the six suites (running), cerastes end to end, "written at" on the final tip, Microsoft mode, PCH and modules by running.
