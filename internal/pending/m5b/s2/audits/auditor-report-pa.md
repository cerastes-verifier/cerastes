# Audit P + A (joint round), 2026-12-23 18:41Z to 19:22Z

**Verdict: no blocking finding in `c759f65083` (P), `4ba2fda06e` (A1), `33a35afff8` (A2), `d6434cd7b6`.**
One condition for the pin move (item 1), six should-fix, the rest notes. [R] = I ran it here; paths under
`/tmp/claude-1000/s/459125290560/scratchpad/audit-pa/` (`probes/`, `fuzz/`).

**My own mistake, disclosed:** one direct `cpfe --dump_configuration` call ran with the m5b worktree as its working
directory and without `--no_code_gen`; it wrote `x.int.c` into the worktree root (19:06Z). I removed that one file
(it named my probe path); `git status` shows nothing of mine. Nothing else was written outside my directory.

## Blocking
None.

## Condition for the pin move
1. **The events do not close the reverse channel, and the fork gives the reader no data to close it; it rests on
   question 1020's comparison.** [R] `probes/p/rev1.c`: `#define F(p) _Pragma("pack(1)") F(p)`,
   `ID(void F ANN(1) (int x);)`. Erased reading: clang 21.1.8 compiles it with `sizeof(struct S) == 5` (the pragma
   runs, tokens `void F(int x);`). Annotated reading in the fork build: `sizeof == 8`, static assertion on 8 passes,
   rc 0, **no `_Pragma` event** (only the attribute's). Tokens of the two readings are equal once the annotation is
   taken away. It is inside the class `ext_intf.rst` names ("expanded while the arguments of another invocation are
   being expanded"), so P is as documented; but a reader built on events alone verifies the wrong layout.
   What saves it: EDG's `-E` text keeps an executed operator as `_Pragma("pack(1)")` [R: erased `-E` has it, annotated
   has not; the same on the tree-on build], so 0011 item 4's comparison refuses. **If the pin move adopts P's events before that comparison exists,
   this is blocking.** (gcc 15.2 rejects this placement of the pragma; clang accepts.)

## Should fix
2. **`doc/source/ext_intf.rst:5816-5821`, the "only" sentence is false as written.** [R] `probes/p/rev3.c`, gcc 15.2,
   clang 21.1.8, fork: `#define M(e) e`, `#define F(x)`, `int a[] = { 7 M(F) (__COUNTER__) , __COUNTER__ };` at top
   level (no enclosing invocation, no replacement list, no directive). With M: `{ 7 , 0 }`, one event, chain empty.
   M empty: `{ 7 (0) , 1 }`. Third place: the rescan with the text after the invocation, when the expansion ends in
   the name of a function-like macro. Not reachable with `<cerastes.h>`: every expansion there ends in `)`, `]]`,
   `;` or is empty [R grep of `include/cerastes.h`]. Fix: add the bullet and the clause "or its expansion ends with
   the name of a function-like macro, which takes the text after the invocation as its arguments"; add the row to
   T-P's reverse table.
3. **Per-event chain copies: quadratic memory and time** (`macro.c` `collect_event_chain`, every event allocates its
   own array in file-scope IL memory, never freed). [R] `fuzz/internal_CC_2719.c` (17 lines): parent 4.35 s, 397 MB;
   with events 46.4 s, 1.76 GB; 46,327 events, average chain 432 entries. The lane's memory figures cover the nodes
   only. Fail closed (slow, or killed), but an OOM risk on this machine. Fix: reuse the previous event's
   `invocations` pointer when (lexical parent, argument parent, node count, base) are unchanged, or keep one entry
   table per outermost expansion and per event an index list. Realistic code has short chains (an X-macro list is
   object-like: chain of 2).
4. **A2, Microsoft mode: three positions consume attributes with no event; `ext_intf.rst` ("no position of the
   grammar ... hides one") is wrong there.** `attribute.c:5535 skip_over_attributes`, consuming callers
   `decl_spec.c:684` (from `declarator.c:5689`, `templates.c:29586`) and `decl_spec.c:11390`. [R] `probes/a2/ms1.cpp`
   `--microsoft --c++20`: `int i1, __declspec(thread) j1;`, `int i2, alignas(16) j2;`, `int * __declspec(noalias) p5;`
   accepted with warnings, no event. Not cerastes's mode (`__declspec` is no keyword there [R]). Fix: scan and
   discard (`scan_attributes(al_implicit)`) in those two places; two lines in `GH-pp-events-attributes-ms.sft.cpp`.
5. **A1 as a rule that "must hold without the header's anchor" (plan §2): a GNU attribute between a label's colon and
   the ghost statement is accepted in C++** (pinned in `GH-spec-only-alone-ok.sft.cpp`, `L3:`). [R]
   `probes/a1c/lab.cpp`: g++ 15.2 and clang++ 21 give `L: __attribute__((cleanup(cl))) int x = 1;` the cleanup on `x`
   (it prints), and on the label only when `;` follows; C: the label's either way. So with the whole `[[...]];`
   erased the attribute moves to the next declaration. Not reachable through `<cerastes.h>` (`CERASTES_GHOST` leaves
   the user's `;`; `CERASTES_LEMMA` has the anchor). Fix: in C++ refuse it (`ec_spec_only_not_alone`), keep it in
   `-ok-c`; test: `L: __attribute__((unused)) [[edg::r_ghost(int g = 1)]];` as case 28.
6. **Fail-closed properties that are `check_assertion`s** (`macro.c` `first_preprocessing_event`,
   `pp_invocation_node`): compiled out with `CHECKING 0`; then an unrequested read returns NULL ("nothing happened")
   and a stale node is read out of bounds. cerastes's configuration has `CHECKING 1` [R `--dump_configuration`].
   Fix: an unconditional test in the getter, or say "in a checking build" in `macro.h:189` and the doc.
7. **Test gaps** (the lanes' own statements, confirmed by reading): computed `#include`, `#line __COUNTER__`,
   `--preinclude`: probes only; A1's `state->ms_attributes != NULL` (`decls.c`, `spec_only_attribute_stands_alone`):
   no test reaches it; PCH: by hand only.

## Notes
8. A's report 2 says cerastes does not scan an uninstantiated function template's body. **Not reproduced: the
   opposite.** [R] `cerastes-fe.sh --c++20 probes/a2/tmpl.cpp` at today's pin reports the undeclared names in an
   uninstantiated function template and class template member. So that limit does not apply to cerastes.
9. For the reader: an allow-list by name is not enough (il-analyst's `al` rows: `using T = int * alignas(16);`, g++
   applies, EDG drops). Each event must be matched to an IL attribute entry at its position; an event without one
   is refused whatever its name. The event takes `&ap->position` of the same `an_attribute` (`attribute.c:4404`,
   `4763`), so equal by construction; **not determined** by `--il_display` (one listing of attribute entries in
   cerastes's configuration against the events settles it). The event carries no arguments.
10. `__builtin_has_attribute(e, a)` (`expr.c:17204`) scans with `scan_attribute`: an event for a query (gcc mode;
    undefined in clang 21 mode [R]). Over-refusal only.
11. T-P (a), "a `#pragma` inside a macro argument is processed by every compiler": gcc 15.2 yes [R, size 5 in both
    readings]; **clang 21 rejects it** [R]; the fork in clang mode accepts. EDG's `-E` prints no line for it in
    either reading [R `rev2.c`], so "`#` lines included" does not see it; the readings do not differ.
12. In C the alignment event is named `_Alignas` for both spellings [R]; the doc says "as written".
13. A chain can hold `__COUNTER__` and `_Pragma` entries (earlier built-ins in a range) [R `p2.c`]: over-approximation.
14. `({ n; [[ghost]]; })` is accepted, on the parent too [R]; gcc documents the `;` reading as void. Which value the
    fork gives it: not determined. cerastes refuses a ghost statement there (`annotation_checks.cpp:4418`, read).
    Older than the lanes.

## Reproduced
- Same patch: `git patch-id` of `c759f65083` and `aa33036529` equal. No trailer, no `cerastes` string (0 hits in
  both diffs), no `il_def.h` change.
- Fails on parent, passes on itself (`sft2.py`): P 6 cases (rc 4 on base); A1 44 of 44 (41 were rc 0 on base);
  A2 4 files on `a2-parent-bin`; `-ok` files pass on both. P's 11 cases pass on the tree-on build and on `cpfe-cp`
  with code generation. 153 other test files with test attributes: identical on base and P+A (3 old failures).
- Chain rule, own fuzzer (`fuzz/fz.py`: pastes that form names, `_Pra ## gma`, bare names with operands later,
  inert names, `#if __COUNTER__` inside arguments; oracle per (kind, line, column), plus event count = final counter):
  P+A build `-E` 2000 seeds, compile C23 2000, compile C++20 1200; tree-on (`FULLY_RESOLVED_MACRO_POSITIONS 1`, as
  cerastes) `-E` 2500, C23 1200, C++20 1500. 4,689 error-free runs, 107,969 events: **0 chain violations,
  0 count mismatches, 0 internal errors**; 3 time-outs (item 3). The lane's saved `viol_*.c` are all programs with
  errors (9) or pass today (2).
- A1: about 250 probes (`probes/a1`, `a1b`, `a1c`), C23 and C++20: every accepted form is a complete construct before the ghost, a label,
  `case`, `[[]]`, `[[using x:]]`, an empty GNU list, or a pragma. `if/else/while/for/do/switch` with a label or
  `case` before the ghost: refused.
- A2: 357 accepted C++ and 186 accepted C attribute positions (standard, GNU, alignment), each with its event; 29
  template and deferred positions, 9 contract-argument positions, spec-only code: all raise. Names: `using` prefix,
  `__gnu__::__unused__`, macro-made and pasted names, packs: as written.

## Not looked at
PCH, modules, Microsoft traditional preprocessor and `__pragma` beyond the lane's test, pcc mode, cerastes's own
configuration with P+A (no such build exists: Part E), the full EDG suites, `#pragma STDC` at a block start after
a ghost statement, `ext_intf.rst` beyond the sentences cited.
