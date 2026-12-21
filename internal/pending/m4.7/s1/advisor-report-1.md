# Advisor report 1 (M4.7 session 1): the checkpoint before record 0076 is filed

**Verdict: proceed after the changes.** Item 8 is unsound as drafted (finding 1) and has a fail-closed fix inside the item, so no stop. Of 8 questions: 6 settled, 2 the owner's (Q2; Q8's first file), neither blocking this session.

## Questions

**Q1. Unsound as drafted; fails closed with the rule below. Settled:** (a), with `fnptr_ext_<k>` in it, for every K.
- Why: (a) closes O1, but the first bullet still gives `fnptr_ext_<k>` only K-compatible targets. Two programs verify wrongly with every unit verified and no trust assumption broken: (i) `static void cb(void)` (type K2, `static` local `n`) registered by `set_hook(cb)`; `cb` writes `n`, calls `p(0)` through a K; the foreign target calls the hook. (ii) exported `int g(K *p, int x)` (not K-compatible) with `n = x; p(0); check(n == x)`; the foreign target calls `g(foreign, 0)` by name. So the compatibility test is the wrong criterion: a foreign function reaches this unit by name or by any pointer it was given.
- Complete with these, all needed in the text: a conversion counts wherever the value goes (argument, cell, initializer, contract): **the set is the functions that have a number** (item 2), so no later part can add a site without it; "atoms of X" means X's whole implicit set (its own `static` locals and those of all it reaches); `main` is excluded (0041 item 3 (d)), else every `static` local is carried; the carriers are the trusted functions that are neither `pure`, a predicate nor a lemma (0037 item 12's class), vlibc's apart (`is_library_routine`, `encode.cpp:29712`; today only `abort`, `exit`, `_Exit`, the allocators and `<string.h>`: none that returns calls program code).
- Alternative: (b) or the draft's first bullet: a wrong program verifies. Agrees: yes, with the additions.

**Q2. Unsound in principle today, older than this row. The owner's** (an existing program's Viper changes: plan §9, the standing rule).
- Confirmed: `build/m4.7/s1/orch/o1_exported_static_callback.vpr`, `f_fire__1()` carries no atom of `GB_g__n__0`. It needs a cross-unit recursion through the local's owner: 0013 item 5's cycle, which the owner was told is "termination only" (714). It is not.
- Default to put: build it in Part X for every unit (declared-only functions carry the exported functions' implicit atoms): fail closed; a flips list by rule and an audit of its own. At the 15-minute timer the default stands for Viper text only; **an existing `expect:` line it would change is never edited without him** (invariant 1). Options (b) a side session after M4.7, limit stated meanwhile; (c) a stated limit only.
- Two changes to the caller's (a): record 0076 states the hole now (item 8's open cell; 0041 item 12's sentence named as wrong); the page sentence goes with his answer, not in session 1 (no page run is in its budget). Agrees: yes.

**Q3. No soundness content beyond Q1. Settled: one rule, and not the caller's formula:** drop "compatible with K" altogether (O2 and O3 go). Text for item 8:
> **The escaped functions** are (a) every function the unit converts (every function with a number: item 2) and (b) every function with a verified body whose name has no internal linkage, `main` apart. **`fnptr_ext_<k>`, for every K,** counts, for atoms, as calling every escaped function: it, the dispatcher and every caller through K carry their implicit atoms. **A function used only through its contract** (neither `pure`, a predicate nor a lemma; vlibc's apart) counts as calling every function of (a). **Open (question N, the owner's):** (b) for those functions; until answered it is a stated limit, unsound in principle. The implicit atoms of a synthesized or bodiless method are a set; on a bodiless one the atom stands in `requires` and `ensures` alike (`noreturn`: `requires` only).
- Bullets 3 to 5 stay; bullet 3's "carries what `fnptr_call_<k>` carries" then includes (b). Only programs with a function pointer change. 714's "of the type's signature" is widened, not narrowed: log it for his review. Alternative: keep "possible target of K": finding (ii) above. Agrees: partly.

**Q4. No soundness content. Settled: as drafted**, with three additions. (1) Rows of the dispatcher outside a branch (entry, the tail's call of `fnptr_ext_<k>`) are `internal`: they hold by construction and have no C line. (2) "First conversion" is by source order, as item 7 has it. (3) Test mechanics: `expect: error <category> @ L<n>` (`tests/README.md:50`) cannot tell S62 (a)'s 31 twins apart once all are `function-type` at one line; let `expect: error function-type:<row category> @ L<n>` read the bracket (the `.vpr` slot of line 51). The lint anchors on the backticks, not on the first `[`. Agrees: yes.

**Q5. No hole. Settled: accepted as drafted.** C's `==` on functions is identity (no one-past case), so 0037 item 12's reason does not apply; a trusted `r == inc` is the trust every bodiless contract has; numbers never cross units. One sentence for item 2: distinct functions have distinct addresses (a conforming implementation; a linker's identical-code folding breaks `inc != dec`). Agrees: yes.

**Q6. Both fail closed. Settled: refuse both, pinned** (O9: M8, a deviation by §9's last sentence; O15: S15, by §1's letter and 711). Tell the owner at the close with each wider option's cost; for O15 recommend accepting in Part A (711's reason, read-only storage, does not reach a parameter or an automatic local whose address is not taken; 710's list never told him of it). Agrees: yes.

**Q7. Fails closed inside the unit. Settled: as drafted, plus one sentence:** "a declaration whose type reaches a function type through a node the reader does not positively identify is refused". Ways left, neither a wrong proof here (one K per entity, item 3's comparisons): (1) C++ lookup merging two typedefs of one name (a using-declaration after a typedef, two using-directives): the series does not compare them (`edg-fork-report-2.md`, "is not compared"); name it in item 12 and give it to P94 (d). (2) P94's unchecked [I]: the collector reaching block-scope `extern` declarations; a Part A test. Agrees: yes.

**Q8. No soundness content (both stay or become what 700 asked).** `forall_reject_form_pointer_global.c` L17: **the owner's** (outside the Flips); default: F4 gains it, L20 stays; it blocks only Part C's commit; until Part C the interim refusal keeps `unsupported_type @ L17`. `range_reject_function_pointer.c`: **settled**, inside the Flips (F5 names the file; handoff §4 pre-approves "retire or re-expect"); it moves to Part A, a deviation to list; the new line is a `rejected` at the atom, pre-registered from the rule, not copied from the code's output. Agrees: partly (the second is not the owner's).

## Checkpoint: findings

1. **Blocking.** Item 8, first two bullets and the "Consequences" bullet on `static` locals: replace with Q3's text.
2. **Should fix (soundness).** Items 7 and 8: say the implicit atoms of `fnptr_call_<k>` and `fnptr_ext_<k>` are a set. They now come from three sources through a separate code path (il-inventory, P94 (e): "extra rows for the two synthesized functions"); a duplicate `owns(s)` makes the dispatcher's `requires` infeasible and every implementer's proof vacuous (0041 item 12, audit S4). Give Audit A the line.
3. **Should fix.** Item 2: "the lint refuses any range or fact on an `fn_` cell or formal" (`lint-owner-report-1.md` 2a: a bogus range is accepted today, in a bodiless `ensures` too).
4. **Should fix.** Facts, S62 (c): "items 13 to 16 as written" overclaims. Item 16's pair row with a loaded pointer and two places in one contract were not exercised (report 2, "Not exercised"). Mark them: spiked at Part N1's start or refused.
5. **Should fix.** Item 8's last bullet: give the reason (Q1), and "a routine that could call program code gets no contract before this rule covers it".
6. **Note.** Item 6: "`(**e)` with `e` a pointer to K"; `(**pp)(v)` on `K **pp` is a load under one indirection.
7. **Note.** The header lists what the advisor settled; DATE is a placeholder.
8. **Note.** Items 1 to 7 and 9 to 18 otherwise hold against P94, S62 and the fork report; the source-tree rule of item 4 is strictness, not soundness (the routine's own signature and its proof against K carry it).

## Checked
- Read: the brief, the draft, the open points, the state log, the plan (Context, §0 to §2, §4 to §9), the planning's questions 700 to 716, the earlier advisor read, records 0041 items 3 and 12, 0013 items 4 and 5, 0011 items 5 and 6, 0037 item 12, the standing rule (`internal/questions.md:31`), handoff §4 and §8, both probes and the emitted Viper, the P94, S62, fork, lint-owner (decisions, 2a, 2b) and auditor-r reports, il-inventory's M4.7 section, `encode.cpp:10226-10236` and `:29712`, vlibc's `stdlib.h`, both pins of Q8, the Verifying and Memory pages' sections.
- Unverified, from the brief: that both probes ran `verified`; that a `const int` automatic local needs no storage model; the test-mutator's lists; the fork's test counts.

## Needs
- For the owner's question of Q2: the existing tests the fix would change, by rule (an exported function other than `main` that reaches a `static` local, in a unit that calls a declared-only non-vlibc function). The test-mutator, by `grep`; no verifier run.
- Part A: how the harness treats two errors of one category at one line (`tests/README.md:271`, "none twice").
