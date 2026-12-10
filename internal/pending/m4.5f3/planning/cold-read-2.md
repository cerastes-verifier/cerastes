# M4.5f3 planning: the second cold read, of the ghost-code and fork parts (2026-12-10)

A fresh Plan agent's attack (Opus) on the second draft, kept verbatim below this line. **Superseded by question 579** (the owner: the series is built on today's pin, the upstream move stays M5b's): BLOCKING 2, SHOULD-FIX 1, 2 and 10, and every mention of F0 and of pinning the merged tip; they are M5b's inputs now (`internal/notes/m5.md`). **Binding for the plan:** SHOULD-FIX 3 (a) to (j) (record item 14's implementer list) and SHOULD-FIX 4 (Part G's checks). Taken: BLOCKING 1 is item 14 (i) and (iv); BLOCKING 3 is Part E's refusal; SHOULD-FIX 5 to 9, 11 and 12 and the notes are in the plan. `edg.md` did not exist when this was written.

---

## Cold read of the ghost-code and fork additions (items 12–18, FP, F0, §0 fork bullet, fork lane, Parts E/G/L, edg-fork, budget rows, size)

I read the draft in full. I checked its claims against the repository, the fork's `cerastes` branch (`git show`/`git grep` only), the side-session and M5 notes, and the planner's probes. `internal/pending/m4.5f3/planning/edg.md` does not exist yet (close-out step 2 creates it), so I could not check claims that cite it.

### BLOCKING

1. **Erasing ghost code can change real behaviour in ways the reader cannot see. Item 18(i) "no code reads one" has no mechanism behind it.**
   - **What the back end collects today.** `annotation_checks.cpp:93-98` collects only `enk_routine` nodes. No variable-use collection exists. The draft gives no route for uses that EDG folds into constants.
   - **Shadowing with a folded use** (a wrong program that verifies):
     ```c
     void f(void) { short x = 0; { CERASTES_GHOST(long long x = 0); char b[sizeof x]; b[5] = 1; } }
     ```
     Under EDG, `b` has 8 bytes and the program verifies. Natively it has 2 bytes and `b[5]` writes out of bounds. The same thing happens through:
     - a `const`/`constexpr` ghost local that shadows an enumerator and then appears in an array bound or a `case`;
     - `_Generic`, `_Alignof`, `static_assert`;
     - in C++, a ghost variable hiding a class name inside `sizeof(S)`.
   - **G that declares no variable but changes lookup.** For example, `CERASTES_GHOST(using N::g); return g(0);` in C++. EDG calls `N::g(int)`; natively the call goes to `::g(long)`. Both are real functions, so nothing is spec-only and nothing is refused. The same applies to `using namespace N`, a typedef or alias, and an `enum` whose enumerators shadow outer ones.
   - **Why item 13 cannot catch it.** Item 13's "any other G is refused" is a rule about syntax, but the reader sees only the IL. A using-declaration leaves no spec-only entity there to refuse.
   - **Lemmas in C++.** Item 16 does not exclude operator functions or overloads. A better-matching lemma overload, or `void operator,(S, int)`, changes what real `noexcept(...)`/`decltype(...)`/`sizeof(...)` operands mean.
   - **Fix: put it in item 14, now.** The fork's argument grammar should accept only item 13's three shapes (a simple-declaration of variables, an expression, a function-definition) and give an EDG error for everything else: using, typedef, alias, `static_assert`, `enum`/class definitions, `asm`, linkage specifications, namespaces. A name lookup that finds a spec-only entity from anywhere except spec-only code or a registered attribute's argument should be an EDG error in every context, unevaluated ones included. This is R7's own wording in `attribute-registration.md:130` ("in name lookup, flagged so a back end never emits them").
   - **If the owner declines the lookup error**, items 15 and 16 must refuse:
     - any ghost or lemma name that names an entity in an enclosing scope, in any name space (members, tags, enumerators, typedefs, overloads);
     - operator, conversion and literal-operator lemmas;
     - `const`/`constexpr`/`static`/`extern`/`thread_local` ghost locals.
     The erasure argument should then add (v): "a real use of an unshadowed ghost name fails to compile natively".
   - **Either way:** add the folded contexts to Audit G and to FP's probes. Deciding this after Commit 4 costs a second fork series, another suite run and another pin move.

2. **F4 is false, so Part E will trip its own stop rule.**
   - Upstream `d2a3c083a1` (in the merge; `cerastes:src/preproc.c:4290-4296`) now accepts `#pragma GCC diagnostic` without #1675. It recognises push/pop in clang mode, which cerastes uses in both languages (`verify_main.cpp:470`).
   - Three expect lines flip:
     - `tests/scalar/negative/reject_pragma_gcc_diagnostic.c:1-2` (`rejected unrecognized_gcc_pragma @ L8`, `@ L13`, both modes);
     - `tests/il/m3/p3d_diag_pragmas.cpp:5` (`unrecognized_gcc_pragma @ L17`).
   - What else breaks:
     - Decision 0017 item 2 (lines 79-95) relies on `--diag_error=161,1675` (`verify_main.cpp:544-550`). That rule has to be re-argued: upstream says the pragmas "do not affect the front end's own diagnostics".
     - `doc/modules/ROOT/pages/verifying.adoc:1400` becomes wrong.
     - The 110 walker goldens (they include EDG's stderr) are not addressed. 0009 item 5 and `m5.md:118-121` both expect reviewed golden diffs after this merge.
   - **Fix:**
     - F4 lists these three flips, a 0017 item 2 amendment, the page sentence, and "walker golden diffs reviewed and listed, or a stop".
     - The dry run becomes `CERASTES_EDG_SRC=… scripts/check.sh` (allowed off `main`) in an isolated worktree, not just "regen + rejections". This is what `m5.md:120-121` prescribes.

3. **Commit 4 registers `ghost` before Part G exists, and the result is not fail closed.**
   - After the rescan, a ghost statement is an ordinary IL statement. `encode.cpp`'s statement switch (around 33181) encodes it as code.
   - Example: `CERASTES_GHOST(int g = (counter = 1, 0)); CERASTES_CHECK(counter == 1);` verifies at Commit 4, a split point.
   - **Fix:** Part E's back end refuses every spec-only entity and statement (tag `ghost`, the message naming Part G/L), with a test and an Audit E line.

### SHOULD-FIX

1. **F0 ignores what the notes decided.**
   - `m5.md:107-117` says the three mismatches share a code path with M5b's fork commit R. The options it records are: fix both in one go, or re-record the three cases "with the owner's agreement". The stop rule is "new box mismatch → no pin move" (`m5.md:98`).
   - The bisection points to `e88c89dc43` (47 files, marked IL CHANGE; `side-sessions.md:110-117`). Three hours is realistic only if the fix turns out to be a guard. The box run (bundle, clean build, 11 minutes at `-j 48`) is extra time on top.
   - **Fix:** ask the owner now to pre-approve the re-record fallback, and state what M5b's commit R builds on (update `m5.md`).

2. **The row takes over M5b's upstream pin move without deciding it.**
   - CLAUDE.md (Toolchain) says to merge upstream at every session start. The draft never says "no further upstream merge in this row".
   - **Fix:** state it, and put on offer the option that removes F0 and the whole 150-commit fallout from the critical path. Build the series on a branch from `f0ed5525af` (with `92cf5497f3`'s `.rto` fix as a new commit), merge it into `cerastes`, and pin its tip. The guard needs only containment (`edg_tree.py`; 0009 item 4). The upstream pin move then stays with M5b, as `side-sessions.md:118-121` planned.

3. **Item 14 is under-specified where EDG is concerned.**
   - (a) **Keep real tokens.** Raw-token arguments store only strings (`cerastes:src/attribute.c:2658-2677`, `il_string_for_curr_token`). The series must keep `a_token_cache` tokens; `lexical.h:449-480` keeps positions and sequence numbers.
   - (b) **Parse G once.** G must be parsed exactly once, when the attribute is applied, never during lookahead (`decl_spec.c:10108` `cache_attributes`; `statements.c:275-289`).
   - (c) **Supply a terminator.** G has no `;` of its own, so the series must inject one plus an end-of-source token, as `scan_top_level_generated_code` does with `terminate_token_cache`.
   - (d) **Contain error recovery.** See `decls.c:21719ff`'s own warning that re-caching discarded tokens can loop forever.
   - (e) **Redeclarations.** An ordinary declaration of a spec-only entity, and the reverse, is an error.
   - (f) **EDG's own back ends.** `cp_gen_be`, `c_gen_be` and IL lowering must omit spec-only entities, both for upstreamability (R7; `attribute-registration.md:626`) and for the C-generating ("BADC") suite tests.
   - (g) **Test attribute.** Fork tests need a new `edg::` test attribute next to `r_null` (`attribute.c:12619-12624`).
   - (h) **The C23 file-scope change.** Today `decls.c:21722-21733` gives `ec_exp_declaration` for every `[[…]];`. Scope the change to declaration-argument attributes, or give it its own commit with pre-approved re-recordings.
   - (i) **Commit hygiene** per 0007:38-39: fail on the parent and pass on the commit, a `[GH #?]` tag, and the entry in upstream's new `src/pending_changes/*.txt`. Add a feature macro like `EDG_ATTRIBUTE_REGISTRATION`.
   - (j) **IL representation.** Choose between a new IL bit (layout change, `il_display`, `il.rst`; print it only when set) and the registered attribute kept on the entity (no IL change). Put this choice in FP.

4. **Part G does not name the checks that must move.**
   - Spec-only statements are not under any attribute's argument. So `g_exempt_nodes` (`annotation_checks.cpp:713-716`) won't exempt them, and `spec_call_in_code` (2589-2611) fires on every getter, `pure` or lemma call in ghost code. Meanwhile `annotation_side_effect` (872-881) never scans them, so a real call, `++` or `malloc` in a ghost initializer is not refused.
   - **Fix:** Part G adds:
     - the exemption and the annotation-mode scan for spec-only statements;
     - a positive sweep: every spec-only entity or statement in the IL is one the reader accepted;
     - an `enk_variable` collection.
     Item 16 should also say that a lemma call is allowed only as a ghost call statement or a statement of a lemma body. Today `is_spec_routine` would otherwise exempt it inside contracts, invariants and `check`s.

5. **Lemma cycles cannot be written.**
   - Item 13(a) allows "one function definition". C23 and C++ need a declaration before a call, so Part L's must-fail "a cycle of two lemmas" (draft line 396) and item 18(iii)'s cycle clause cannot be exercised.
   - **Fix:** allow a lemma prototype as G when its definition follows in the file, or drop the test and record mutual lemma recursion as M8.

6. **Where a ghost local may stand, and in what form.**
   - Allow a ghost local only directly in a compound statement. Outside one, C forbids a declaration, C++ gives it a one-statement scope, and a `case` that jumps over it is an EDG error only in C++.
   - Refuse arrays, VLAs and the qualifiers listed in BLOCKING 1.
   - State the target `s:+n!`. Then `if (c) CERASTES_GHOST(f()) x = 1;` is an EDG error rather than different behaviour.

7. **Part E's proof includes something that cannot run here.**
   - `scripts/ci.sh` is the macOS runner setup (`ci.sh:5-9`). It refuses `CERASTES_EDG_SRC` (75-77), needs `pkgutil` and the Command Line Tools, and installs packages.
   - After Commit 4 the box full check cannot fetch an unpushed pin: box lanes keep their own `third_party/edg` and have no `fork-local` (0066 item 7).
   - **Fix:** replace the `ci.sh` item with "the three `every` CI profiles (0053, 0072) green after the owner's push, named in the handoff". Ship a fork bundle to the lane as `fork-local`, or run the full check on the workstation until the owner pushes.

8. **The dry run would break every other lane.**
   - `bootstrap.sh` with `CERASTES_EDG_SRC` rewrites the shared `build/env.sh` to point at `build/override` (233-240, 542-566). Every other agent's `run_tests.py` and `regen_vpr.py` then refuse to run (`run_tests.py:2321-2350`) until someone bootstraps again, which breaks the fork lane in turn.
   - **Fix:** run the dry run in a separate cerastes worktree with its own `build/`.

9. **Box and budget.**
   - The recipe runs `edgy -j 48`, but the box allows 24 jobs outside 21:00–05:00 UTC (`handoff.md:87-88`).
   - The suites must not overlap a box full check.
   - §8 ("No other run") leaves out three runs: the per-commit fail-on-parent targeted runs (0007:38), suite re-runs after Audit F fixes, and the `_cp` recordings of new tests.

10. **Audit F does not cover the merge.**
    - The pin adopts the merge's five unaudited conflict resolutions (`side-sessions.md:90-98`). One of them is `interpret.c process_ctor_work`, where the `RAF_NO_CONSTANT_EVALUATION` check moved; that check is what keeps `pure` and `predicate` out of constant evaluation (0007:297).
    - **Fix:** add these resolutions to Audit F's scope.

11. **Documents the pin move must update are not assigned to anyone.**
    - 0001's pin row and pin history (0001:153-162 step 3).
    - 0007 (its Consequences: "an amendment to this record").
    - 0017 item 2.
    - `verifying.adoc:1400`.
    - `m5.md`'s M5b section.
    - `il-inventory.md`.
    - The fork briefing should be `side-sessions.md` lines **59**-125, not 86-125. That range adds the box recipe (59-67) and the 32-bit gap (77-85), which is still an open owner question for the new `GH-reg-*` tests.

12. **Order.**
    - Parts M and X do not need the fork, yet they sit after it.
    - **Fix:** add a rule: if Audit F is not clean by session 3 hour 2, session 3 runs Part M and P92/Part X instead, and Parts E/G/L follow.

### NOTE

1. **`-Wpedantic` at file scope.** File-scope `CERASTES_GHOST(...);` natively leaves a `;` at file scope, which GCC flags under `-Wpedantic` in C ("ISO C does not allow extra ';' outside of a function"). The native-ok check has no `-Wpedantic` (`run_tests.py:2149`), so tests pass but users' pedantic builds fail. Use the planner's `semi.c` form (the macro carries the `;`) for file scope, or document the limit.
2. **`-Wempty-body`.** `if (c) CERASTES_GHOST(lem(n));` becomes `if (c) ;` natively. GCC's `-Wempty-body` (part of `-Wextra`) then fails native-ok, and the planner's `semi.c` does exactly this. `CERASTES_FOLD` has the same problem today (`cerastes.h:62,80`). Refuse it or document braces.
3. **Macro form.** `CERASTES_GHOST` must be variadic (`__VA_ARGS__`). A preprocessing directive inside its argument is UB; say so.
4. **Worktree location.** The fork worktree under `build/` can be deleted by close-out cleanup along with uncommitted EDG work. Put it outside `build/`.
5. **Audit F time box.** 60 minutes is thin for a parser change on the scale of commit B (+1215 lines).
6. **P92 coverage.** P92 should probe a ghost-local declaration with an initializer and a by-value `cerastes::seq<int>` argument to a lemma (item 12's interplay).
7. **Predicate loops.** State whether a loop that calls a lemma whose contract holds an instance is a predicate loop (0070 item 11).
8. **Size.** Seven sessions is the realistic base case, and eight if FP or F0 stops. The most likely overrun is the session 2 fork series spilling into session 3, where Part E (now carrying the upstream fallout) and Part G (the plumbing in SHOULD-FIX 4) already compete. The parts M4.6 depends on (A, B, P) are independent of the fork lane, except that they share the box and `env.sh` (SHOULD-FIX 8).
9. **Cheapest honest cut** if FP ends in "neither" or F0 fails: pre-agree it with the owner now, since it reverses 577. Move ghost code (items 13–18, Parts E/G/L and their pages) to a follow-up row and close this row with A, B, P, M, X and the sequence pages in about five sessions. The pin then stays at `f0ed5525af` and the upstream move stays with M5b. The wrapping-macro forms need no fork work, but they reopen 577 and the erasure argument; they are not cheaper once those are counted.

### The three things I would change first

1. Add the grammar restriction and the spec-only lookup error to item 14 now (BLOCKING 1), plus Commit 4's interim refusal (BLOCKING 3).
2. Rewrite F4 and Part E around what the merge actually does (BLOCKING 2): the pragma flips, the 0017 amendment, reviewed goldens, the dry run as a full `check.sh` in an isolated worktree (SHOULD-FIX 8), and no `ci.sh`.
3. Get the owner's fallbacks now (SHOULD-FIX 1-2, NOTE 9): re-record F0's three cases, or put the series on `f0ed5525af` and leave the upstream move to M5b, or move ghost code to a follow-up row. Then add the session 3 reorder rule (SHOULD-FIX 12).

### Critical files for implementation
- /home/mborland/.claude/plans/make-a-plan-for-prancy-thacker-of-a90e3705-df88-446c-9089-1ea257823bd6.md (items 13–18, FP, F0, Parts E/G/L)
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5/src/backend/annotation_checks.cpp
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5/src/backend/encode.cpp
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5/internal/decisions/0017-named-constants.md
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5/internal/notes/m5.md
