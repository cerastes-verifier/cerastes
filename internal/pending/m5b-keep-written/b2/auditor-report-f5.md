# Re-read F5: the fork's final commits (62ca67cbd3..161b5db60e)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written; S = W/build/m5b-keep-written/b2; F = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/keep-written-fork; A = S/auditor-F5 (probes and scripts, 1.6 GB).

**Builds used**
- **Tip:** stock `cpfe` and `cpfe-cp` from S/edg-backend-F/edg/bin, linked 12:36. The newest source file is from 12:31, F was clean, and HEAD was 161b5db60e.
- **cerastes:** S/edg-backend-C3/bin5. Its fork source is identical to the tip's in `src`, except for the pending-changes text.
- **Before:** S/edg-backend-F3/cpfe.before (11:06), and the pin's S/edg-backend-F/edg-pin/bin/cpfe.
- **My own build:** an export of 161b5db60e with two trial fixes (A/trial-fix.diff).

**F moved while I read.** HEAD is now ed566dd154 (12:57). It changes only recorded test outputs, not `src`, so everything below holds for it too.

## Verdict

**Do not move the pin to 161b5db60e or ed566dd154 yet.** The new list works for every declaration form I tried at file, class and namespace scope. But it adds a use-after-free to the front end (item 1) and changes the C that `cpfe` generates (item 2). Two small fixes remove both in my scratch build.

I found no wrong `verified` caused by the fork. With items 1 and 2 fixed and the outputs recorded again, the pin may move.

**Question 2039 is not closed.** The typedef road still ends in a wrong `verified` on bin5 (item 3). The fork keeps what is needed there; cerastes does not read it. That does not hold the pin, but it does hold closing 2039.

## Blocking

**1. Use after free: a repeated contract on a block-scope declaration** (F/src/attribute.c, `keep_unattached_contract_attribute`). Program A/w/m2.c, run with `cpfe --c23 -w`:
```c
[[edg::r_pre(1 < 2)]] int v(int n);
void u(void) {
  [[edg::r_pre(1 < 2)]] int v(int n);
  v(1);
}
```
- **Result:** signal 11 (exit 139). Without the call (m1.c, m1.cpp) it is the assertion `mem_manage.c:1982`, exit 134. `cpfe-cp` crashes the same way. The pin's build exits 0. r1, r1c, r2, r2c and r3 in A/w crash too.
- **Cause:** the attribute lies in file scope, but its argument expressions lie in the function's region, which is freed. An attached attribute gets references for this in `make_local_expr_node_refs_for_args`; a kept one skips that step. gdb shows the needed walk and the keep-in-IL walk reading freed memory (0xdb). `--il_display` prints `**NON FILE SCOPE PTR**`.
- **Wrong comment:** the function says only a member of a local class could have such an attribute. The guard tests the attribute's region, not that of its arguments. If the guard ever failed, it would drop the contract without a word.
- **Fix, built and run:** call `make_local_expr_node_refs_for_args(ap)` before linking the attribute. All the crashing programs then exit 0, with no such pointer left. A test with a block-scope declaration is missing.
- **In cerastes:** I saw no crash. `verify` refuses these programs with "this kind of declaration" or `contract_not_after_parameters` (A/w/d1 to d3, g1). `cerastes-fe` alone accepts A/w/c2.c.

**2. A repeated contract changes the generated C** (F/src/walk_entry.h:1586).
- **Cause:** the needed walk skips the `attributes` of every entity, but it does walk the new list. Whatever a later contract names is therefore marked needed.
- **Effect:** in A/w/n1.c the static `helper`, named only in contracts, is now emitted. In n2.cpp an inline function is emitted and a template instance is declared. GH-incomplete-place-c-ok gains declarations.
- **The texts are wrong:** the commit message and ext_intf.rst say that nothing in the front end reads the list.
- **Fix, built and run:** put the `walk_list` under `#if !NEEDED_FLAG_WALK`. The output of n1, n2 and GH-incomplete-place-c-ok is then the same as before.
- **Recorded outputs:** ed566dd154 records the side effect (`needed:` lines change), so record those outputs again after the fix.

**3. For 2039, on the cerastes side: the later contract of a typedef is not judged.** A/v/td1.c (F4's typedefens.c):
- **Result on bin5, with Silicon:** `verified`, exit 0. The second `sizeof` is 1 for gcc 16 and clang 21.
- **More roads:** h3.c (typedef repeated after its use), h4.c (as a parameter's type) and h7.cpp (C++) also reach Silicon. I did not prove those three.
- **Where the text is:** the secondary entry's `declared_type` points to a function type of its own, whose `attributes` hold the later contract with its position.
- **Fix I suggest (not built):** for each secondary declaration whose entity is a type, walk `declared_type` and run `judge_later_contract` on its attributes.

## Should fix

**4. Seven fork tests failed on 161b5db60e with "OUTPUT MISMATCH"** in the running suite: GH-postfunc, -c, -cls, -inherit, -inst, GH-result-name and GH-typedef-fn. ed566dd154 records them again. The six4 run is on 161b5db60e, so it does not cover the final tip.

**5. ext_intf.rst has a wrong example.** It says `4` is equivalent to `sizeof(int)`. `cpfe` reports a mismatch for that pair, and for `n < 4` against `n < (int)sizeof(int)`. `4ul` is taken as equivalent.

## Notes

6. **Several translation units in one run:** after the merge, the display shows no later contracts from the second file (A/w/tu1.cpp, tu2.cpp). `verify` reads one unit.
7. **GNU inline replacement:** the old and the new routine entry can share one list (A/w/inl.c), so a consumer may meet an entry twice. That is harmless.
8. **Function multiversioning** copies the attributes to the representative but not the new list. I only read this code (decls.c, about line 11020).

## Your questions

**1. The mark.** Yes, it can be TRUE over a type that was not written in full, in one case: an array without a count.
- **Completed arrays:** `sizeof (int[]){1, 2}`, `(T){..}` behind a typedef, `(char[]){u8"abc"}`, `(int[]){[sizeof(..)] = 1}` and `(X[]){..}` in an instance are TRUE with the completed type. Where the display shows that type, it has no bound. A reader must refuse an array without a bound. bin5 does so in all eight programs I tried, designators included.
- **Computed types:** `(__typeof__(e)){0}` and `(decltype(e)){0}` are TRUE, and the computed type stays visible. bin5 refuses them in contracts, constants, array bounds and static assertions.
- **Postfix operators:** `sizeof (struct s){1}.b` and `sizeof (int[2]){1, 2}[0]` are errors in the tip, so no wrong type is recorded. In parentheses the operand is kept as an expression.
- **Template instances:** `sizeof(decltype(x)){0}` becomes a plain `short` marked TRUE. `sizeof(decltype(x))` without braces does the same, so this is not new. It belongs on M5's list.

**2. The list.** Every form I tried is kept in declaration order, with its own position:
- redeclarations, definitions, and declarations after the definition
- members, constructors, destructors, conversion and virtual functions defined outside the class
- friends defined in the class and declared again outside; a friend that is not a definition cannot carry a contract
- several contracts, prefix and suffix mixed, one prefix for two declarators
- `extern "C"`, also in two namespaces; static, inline and constexpr functions; C23 array parameters
- templates (declaration against definition), members of class templates, member templates, `auto` parameters
- explicit specializations, both declarations

A contract that differs is still the error. Block-scope declarations: item 1. An explicit specialization of a member template that carries a contract is an error, as in the pin.

**3. The IL.**
- **Regions:** no file-scope pointer into a function, except in item 1.
- **Writing:** both generating back ends write the IL and the C without error, except in item 1.
- **Reading back: not determined.** I built `cdisp`; it aborts on any program with an attribute, even `[[nodiscard]] int f(int n);`. A `cdisp` built from the pin would show whether that is older.
- **The fork's tests:** 302 test files, 597 runs with their own options. No exit status changed. The only differences are the kept attributes, the marks, item 2, and one path line in GH-character-device-embed that I did not look into.

**4. Typedefs.** Yes, the later contract is reachable through `declared_type`; see item 3. A redeclared pointer typedef cannot name the result (#3610).

## Not reached

- The six suites on the final tip: not finished when I stopped. Of six3 I read only `cmp.txt`: 6 and 5 differences.
- K&R definitions: `cerastes-fe` refuses C before C23, and `cpfe --c17` rejected my probe's attribute.
- Modules, precompiled headers, macOS.
- cerastes built over my trial fixes: I tested them in stock `cpfe` only.

I ran one verification with Silicon, through memrun. No process of mine is left. I called neither `advisor` nor `counsel`.

