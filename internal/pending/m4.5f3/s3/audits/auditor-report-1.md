# Audit E (M4.5f3 session 3): the EDG pin move and the interim refusal of ghost code, auditor report 1

Snapshot `b5fc164f` (refs/tmp/f3-s3-snap-e) against `99aa3ed7`, in /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit. Read-only; about 25 minutes. No verifier run (no Silicon started; every `cerastes verify` I ran was a refused program). Nothing left running. Probes and notes: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s3/audit-e/ (`run.sh <file> [mode]` reruns any probe).

## Verdict

**No blocking finding.** I found no program, in C23 or C++20, whose spec-only routine, variable or statement reaches the encoder, or changes what the encoder makes of real code, without a `ghost` refusal or an EDG error. Every refused run ends with exit 2 and no verdict. The pin move changes nothing I could find for programs without ghost code.
**2 should-fix** (one test gap, one Part G hand-off). **5 notes.**

[R] = I saw it in code or in output I produced. [I] = inferred.

## Findings

1. **should fix: one route of the sweep has no must-fail pin.** src/backend/annotation_checks.cpp:140 (the IL entry walk's `iek_statement` branch) and :2048 (the body walk).
   - The two routes find the same entities in every pinned program, so either route can be deleted without failing a pin [I: from the code and the 7 pins' contents].
   - A ghost statement in a body that `check_body` does not walk is found only by route 1 (:140). One such body is a `static inline` function in a `#pragma GCC system_header` header. Probe `audit-e/h04_sys_stmt.c` with `audit-e/usr/ps.h`: refused at usr/ps.h line 3 [R].
   - `ghost_e_global.c` covers route 1's variable half [I]. Nothing covers its statement half.
   - The comment at :3015 and encoding.md:2316-2320 claim "a system header too", but no test pins that claim.
   - Fix: add a `ghost_e_*` pin with a ghost statement and a ghost local in a system header (user header with the pragma) and one in a `--sys_include` header. Probes `audit-e/h02_sys.c` and `audit-e/h03_pragma.c` are both refused today [R].

2. **should fix (hand-off to Part G): EDG accepts ghost code that record 0074 item 13 (b) does not allow, and Part E tells the user Part G will build it.** Item 13 (b) allows a ghost statement only "directly in a block of a function's body". EDG accepts ghost locals in these places, and the sweep refuses all of them today [R]:
   - inside a GNU statement expression in a real function, unevaluated contexts included: `sizeof(({ CERASTES_GHOST(int g = 0); 0; }))`, an unselected `_Generic` arm, `typeof`/`decltype`, a `case` label, an array bound, a `static` local's initializer (probes `audit-e/u01_sizeof.c`/`.cpp`, `k03`, `k04`, `k05`, `a04`, `a06`);
   - in the discarded branch of `if constexpr` in a non-template (`audit-e/u02_ifconstexpr.cpp`).
   The refusal message for these is the "local" text, which says the form "is built with M4.5f3 Part G" (annotation_checks.cpp:3045 and :3047). Part G must refuse every one of them, with a must-fail pin for each. Otherwise Part G would encode ghost code that never runs at that point.

3. **note: the driver and the back end disagree on whether `ghost` is protected.** `is_protected_macro_name` has `ghost` (annotation_checks.cpp:1683). The driver's `is_cerastes_name` (src/driver/edg_args.cpp:110-128) does not.
   - The result is fail-closed [R]: `build/cerastes verify audit-e/m01_noghost.c --std=c23 -Dghost=x` exits 2 with the back end's `annotation_macro_changed` error, which has no source position. With `-Drequires=x` the driver refuses up front with its own message.
   - This divergence predates the diff: the driver also lacks `decreases`, `live`, `owning`, `uninit`, `not_invalidating`, ... (`-Ddecreases=x` behaves the same as `-Dghost=x` [R]).
   - The two comments ("CERASTES_GHOST and CERASTES_LEMMA are protected by their prefix") now differ in meaning. Add `ghost` to the driver's list if the two lists are meant to stay equal.

4. **note: some ghost locals are classified as globals.** annotation_checks.cpp:3045 picks the message by `enclosing_routine == nullptr`. Ghost locals inside a statement expression outside any function body therefore get the "ghost global, M8" text. Cases: a contract's argument, a file-scope `sizeof`/`enum`/`_Static_assert`/`typeof`/bit-field/`alignas`/template argument, a parameter's array bound (probes `audit-e/a01*`, `a02*`, `k01`-`k09`) [R].
   - All are refused. The contract cases also get "a statement expression is not allowed in an annotation".
   - The text is wrong, but this stays fail-closed after Part G, because that branch is never lifted.

5. **note: inside a lemma, ghost locals and ghost statements are treated differently.** annotation_checks.cpp:3042 skips a lemma's ghost local. A ghost statement inside a lemma is still reported, with the Part G text. Probe `audit-e/l02_lemma_stmt.c`: lemma `l2` is reported twice at line 3 [R]. No pin covers the `continue` at :3042, so deleting it fails nothing [I]. Harmless.

6. **note: GNU spellings and unknown namespaces drop ghost code silently.** This behaviour predates the diff.
   - `__attribute__((ghost(int a = 0)));` gives exit 0 and no output in C23 and C++20; the walker shows a `stmk_empty` with an unknown attribute and no variable (`audit-e/s06_gnu.c`/`.cpp`).
   - `[[__cerastes__::__ghost__(...)]]` and `[[edg::r_ghost(...)]]` give only a warning (`s08`, `t01`) [R].
   - `__attribute__((requires(x > 0)))` is silently dropped in the same way (`audit-e/s13_gnu3.c`) [R]. So this applies to every cerastes attribute, not only ghost.
   - For ghost code the drop is fail-closed [I]: dropped ghost code cannot change real code, and a proof that needs it fails. For the other attributes (a dropped `decreases`, `owning`, `not_invalidating`): **not determined**. A must-fail probe per attribute through `cerastes verify` would settle it; that is outside this diff.

7. **note: same-position duplicates are merged.** `report_at` deduplicates by (tag, file, line, column, message). Two ghost things at one position give one error, which still refuses the run. Two locals from one macro use land at different columns and are both reported (`audit-e/b03_twomacro.c`) [R].

## The attack list (all [R]; output from scripts/cerastes-fe.sh in the audit worktree unless marked)

- **Refused by the sweep (`ghost`), C23 and C++20 where both apply:**
  - lemma never called; a lemma calling a lemma; a lemma with locals;
  - ghost local in a `switch` arm, a nested block, a `do` body, `if (0)`, after a label;
  - ghost local in a `pure` and in a `predicate` body (C and C++);
  - member function, constructor and destructor bodies; an unused `inline` function; an unused `static` function;
  - `main`; `extern "C" {}` lemma; namespace, anonymous-namespace and inline-namespace ghost globals; `extern` ghost global;
  - a ghost write to a real local (`x = 5`, `x++`); a ghost reference to a real local;
  - forms written through another macro, `_Pragma`, and `[[using cerastes: ghost(...)]]`;
  - ghost code in a user header, a `--sys_include` header and a `#pragma GCC system_header` header;
  - the statement-expression and constant-folded forms of findings 2 and 4.
- **EDG error, so the back end never runs:**
  - templates: function template, class template member, abbreviated template, local class in a template (#3620);
  - `constexpr`, `consteval`, a plain lambda, a generic lambda, a lambda inside `forall` in a contract (#3622);
  - `[[cerastes::ghost]]` with no argument; two arguments; two declarators; two ghost attributes in one list;
  - the GNU `cerastes::` spelling;
  - attached to a non-null statement, a declaration, a function, or a parameter ("does not apply here"); at class scope;
  - a block `static`; a lemma declaration without a body; a function definition in a block; a structured binding;
  - redeclaring a real entity, in either order; naming a lemma from real code (#3628).
  - #3620, #3622 and #3628 are not downgraded by `#pragma diag_suppress`/`diag_warning`/`diag_remark` from a system header (`audit-e/d01_tmpl.cpp`, `d02_name.c`).
- **Every path refuses before encoding:**
  - `back_end()` calls `check_annotations()` (the sweep is last) and calls `verify_encode()` only when `reported_count() == 0` (back_end.cpp).
  - verify: exit 2, empty stdout, no `.vpr` (`audit-e/p01_blocks.c`, and `ghost_e_local_macro.c` and `ghost_e_lemma.c` in both modes).
  - the regeneration hook `--cerastes_verify_selftest=silicon_timeout --keep-vpr`: exit 2, no `.vpr` (`ghost_e_assign.c`, C++20).
  - walk mode: exit 2 with the errors.

## Claims I reproduced, and claims I could not

Reproduced [R]:
- The audit binaries equal frozen/e (sha256 ea6c9e93741b, 0c76080f5f0a). frozen/base's binaries differ and contain none of the series' messages, so F4 compared two different front ends.
- F4's Viper half: `diff -rq base/vpr e/vpr` lists only MANIFEST and .regen.lock; 10308 `.vpr` files each side, none empty.
- Walker spot check, frozen/base against frozen/e, `--cerastes_walk` on 5 golden inputs (walker/basic.cpp, m3/p13_attributes.c, contracts/template_fn.cpp, inventory/attr_null_stmt.c, statements/fold_unfold.cpp): identical and non-empty.
- `--dump_configuration`: DO_IL_LOWERING 0, DEFAULT_REMOVE_UNNEEDED_ENTITIES 0. fe_wrapup.c's use of `ignore_*_in_back_end` lies inside `#if DO_IL_LOWERING`, and cerastes's src uses neither macro.
- The 33 commits f0ed5525af..f6ef17b29e are all the spec-only series; there is no upstream merge.
- `il_def.h` is unchanged. `decls.h` gains one bit-field. Both the back end and EDG compile with `edg_config` (src/backend/CMakeLists.txt:40).
- `EDG_SPEC_ONLY_ATTRIBUTES` is defined in EDG's attribute.h.
- run-e.log reads 287 passed, 0 failed, 0 skipped. All 7 `ghost_e_*` pins pass in both modes, with native-ok where expected. I read this log; I did not rerun it.

Not reproduced:
- The full walker-corpus compare (7211 files).
- `rejections.py` and `rejtexts.py`.
- The VIR self-test diff.
- Native compilers on the pins.
