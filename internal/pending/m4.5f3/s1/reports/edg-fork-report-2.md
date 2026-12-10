# edg-fork report 2: the clean series on `cerastes-ghost` (record 0074 item 14)

Written 2026-12-10 about 14:35 EST. Claims are marked [R] (read in code, or output I produced this session: the command or
file is named) or [I] (inferred). Nothing pushed, no upstream merge, no rebase, no trailer, nothing under `third_party/`; the
clone `~/Documents/compiler` is untouched (branch `219`, `git status` empty) [R].

## 1. Outcome

**The series is built: six commits on the fork branch `cerastes-ghost`, from the pin `f0ed5525af`, locally only.** Each commit
has tests in C23 and C++20 under the test attribute `edg::r_ghost`, and each commit's tests pass on it and fail on its parent,
except the accepting tests that guard against over-rejection (listed in section 3). Everything runs on the stock `cpfe` and
`cpfe-cp` builds out of tree; the box suites, the `.rto` recordings (they need `edgy -W` in the container), the merge into
`cerastes` and Audit F are not done (section 7).

| # | SHA | Subject | src+doc files, lines (incl. the pending entry) | test files |
|---|---|---|---|---|
| 1 | `15af2b5ec6` | A registered attribute can have spec-only code as its argument (signature code D) | 4, +165 -1 | 2 |
| 2 | `3510e8a8c8` | The spec-only code of a registered attribute is scanned at file and namespace scope | 6, +305 -7 | 4 |
| 3 | `70d2d27ea0` | The spec-only code of a registered attribute is scanned in a block | 8, +353 -15 | 4 |
| 4 | `d9496832c3` | The name of a spec-only entity can only be used in spec-only code | 9, +144 -1 | 3 |
| 5 | `6870aec6d5` | No unreferenced or jump diagnostics for spec-only variables | 4, +45 -1 | 3 |
| 6 | `142bd33bd4` | Spec-only code is left out of the code that the back ends generate | 11, +217 -7 | 5 |

Whole series: 40 files, +2545 -18 [R: `git diff --stat f0ed5525af..HEAD`]. `git diff f0ed5525af..HEAD -- src/il_def.h src/il_display.c`
is empty: no IL layout, enumeration or `il_display` change [R]. No `cerastes` string in any added line [R: `git diff f0ed5525af..HEAD | grep -i '^+.*cerastes'` is empty].
Commit hygiene: `[GH #?]` in every subject; a `src/pending_changes/gh-spec-only-N-*.txt` entry each (the entries replace `src/Changes`
edits in this tree: `Changes` is collected nightly from `pending_changes/`); the feature macro `EDG_SPEC_ONLY_ATTRIBUTES`
(`attribute.h`); `ext_intf.rst` documents each step; `internal/upstream/attribute-registration.md` has the new §5.15 (I own it; it is in the
main worktree, modified, not committed: the orchestrator commits). `edg-collect-changes --check` passes for my entries except for the tag
`[GH #?]`, which it rejects as "use GH #N" (the existing `gh-diag-suppress-note.txt` fails the same way) [R].
Messages of c3, c4 and c6 were amended once each right after committing (a wrong count, a stray word, and one added test file); local only.

## 2. What each commit does (the mechanism is FP's approach 1: the argument's tokens kept, scanned once by the ordinary parsers)

1. **Signature `D`.** `registered_sig_is_valid` accepts `D` only as the sole, non-optional code (`"(D)"`, not `"?(D)"`);
   `scan_attr_spec_only_arg` keeps the tokens up to the closing `)` in a persistent `a_token_cache` (real tokens with positions), appends `;` and the
   end-of-source token, lists the attribute as pending; the IL argument is an `aak_empty` with the first token's position. A pending
   attribute is refused by `check_target_entity_match` (the error "does not apply here"). Test attribute `edg::r_ghost`, `"(D)"`, `"r|v|s"`.
2. **File and namespace scope** (C23 and C++): `check_special_declaration_form` takes the case only for an attribute with kept tokens (the C23
   "expected a declaration" warning and the error of every other attribute are unchanged); `queue_spec_only_code` queues the cache on the scope's
   `injections` (the list `queue_injection` of reflection uses); `scan_namespace_declaration_list` scans it with `declaration()`;
   `attach_spec_only_attribute` requires one function definition or one variable, of a name not declared before (see section 4 for how it is positive).
   Specific errors: `ec_spec_only_bad_form`, `ec_spec_only_redeclares`, `ec_spec_only_two_attributes` (two such attributes on one attribute-declaration).
3. **Block scope**: `spec_only_null_statement` in `statement()`, the C++ and the C compound-statement loops (the C loop did not consume the
   `injections` list at all), `begin_/finish_spec_only_statement` (shape check by counting the statements added at the scan depth),
   `ec_spec_only_in_template`, `ec_spec_only_dependent_statement`, `ec_spec_only_starts_with_attribute`. `il.h` gets `routine_/variable_/statement_is_spec_only`.
4. **Names**: `in_spec_only_code()` (a counter: while the code of an attribute is scanned, and while the arguments of any registered attribute are scanned);
   the error `ec_spec_only_name_in_code` at the primary-expression scan (`expr.c`, `sk_variable`, `sk_routine`) and at the five node builders of `il.c`;
   `ec_spec_only_redeclared_in_code` in `attach_decl_attributes`.
5. **Quiet diagnostics**: `report_unreferenced` (variables and routines), the two jump-bypass sites of `statements.c`.
6. **Generators**: `ignore_routine_/variable_in_back_end` (both definitions), `lower_statement` skips spec-only statements, `statement_is_spec_only` (marked
   statement, or the `stmk_init` of a spec-only variable), `c_gen_be.c` (`dump_statement`), `cp_gen_be.c` (generates spec-only declarations and statements to a
   discarded temporary file, restoring the output position: `begin_/end_discarded_output`; if `tmpfile()` fails it ends with the file write error, never writes the code),
   and the class-type restriction (`ec_spec_only_class_type`).

## 3. Evidence: each commit's tests fail on its parent and pass on itself [R]

Runner: `python3 build/m4.5f3/s1/edg-fork/prove.py bins/c<k-1>/cpfe bins/c<k>/cpfe <tests>` (`sftrun.py`, a minimal copy of what `edgy` does for `fn` and `fp`;
the binaries of each commit are saved as `build/m4.5f3/s1/edg-fork/bins/c0..c6/cpfe`, c5 and c6 also `cpfe-cp`; c0 = the pin).

| Commit | Test file (cases) | on itself | on its parent |
|---|---|---|---|
| 1 | `GH-spec-only-signature` (10), `-signature-c` (10) | 20 pass | 0 pass, 20 fail (unknown attribute) |
| 2 | `GH-spec-only-file` (18), `-file-c` (13) | all pass | 3 pass (the in-class case, no tokens, ...), 28 fail |
| 2 | `GH-spec-only-file-ok` (fp), `-file-ok-c` (fp) | pass | fail |
| 3 | `GH-spec-only-block` (24), `-block-c` (19) | all pass | 9 pass, 34 fail |
| 3 | `GH-spec-only-block-ok` (fp), `-block-ok-c` (fp) | pass | fail |
| 4 | `GH-spec-only-names` (28), `-names-c` (21) | all pass | 2 pass (case 15: EDG's own redefinition error), 47 fail |
| 4 | `GH-spec-only-names-ok` (4, accepting) | pass | pass (guards over-rejection) |
| 5 | `GH-spec-only-quiet` (6), `-quiet-c` (6) (no warning, no error) | all pass | 2+2 pass, 8 fail |
| 5 | `GH-spec-only-quiet-ordinary` (3) (ordinary variables keep their warnings) | pass | pass (guards) |
| 6 | `GH-spec-only-gen` (rp, C++20), `-gen-c` (rp, C23): the generated program returns 0 only without the ghost code | pass for both generators (C and C++), by compiling the generated code with clang and running it (`rprun.py`) | all four fail (the lowering builds nodes for the names, or the generated code runs the lemma) |
| 6 | `GH-spec-only-class-type` (6) | pass | 0 pass, 6 fail |
| 6 | `GH-spec-only-class-type-ok` (1), `-empty-decl-c` (3) | pass | pass (guard the scope of the C23 change) |

Every error case of the `fn` tests is anchored to its own line and (when every case has one error) to `1 error detected`. 21 test files, 176 `fn`/`fp` cases plus the 2 `rp` files [R: `sftrun.py`, `rprun.py`].
No test has a recording: `edgy -W` makes `.GH-spec-only-*.rto/` at the tip (section 7).

## 4. Deviations from FP's prototype (all are in the commits)

- **The target string is `"r|v|s"`, not `"0|r|v|s"`** [R: `ext_intf.rst` lists the code `0` among the invalid registrations; the prototype had added it]. **cerastes's registration must be
  `{"ghost", "(D)", "r|v|s", RAF_NO_FLAGS}`.** In `m4.5f3-edg` I guarded the probe row with `#ifdef EDG_SPEC_ONLY_ATTRIBUTES` (a probe edit, never committed).
- **Holes the prototype had, closed** (each is a test): (1) `struct S {int a;} s = {1}` and `enum E {A} e` in the code and `int a = 1, b = 2` were accepted and left a type or an unmarked variable
  that code could name: now the specifiers must not define a type, no friend, no secondary declarator (file scope), and in a block exactly one `stmk_decl` (+ its `stmk_init`)
  with one variable that has the mark (counted at the scan depth; structured bindings refused); (2) code that starts with an attribute (`[[gnu::unused]] int u = 1`) made `statement()` overwrite the mark: refused when the tokens are kept
  (`ec_spec_only_starts_with_attribute`, at every scope); (3) a label in the code was accepted with the mark on the labelled statement: refused; (4) a ghost local of a class type with a constructor or destructor made IL lowering build
  destructor and constructor nodes outside spec-only code (name errors at the scope exits) and an EH frame in the generated function: refused (`is_trivial_class` needed; aggregates fine); (5) the prototype's
  `lower_il.c` was not done and left `__g = (x + 1);` of a ghost local's initialization in the generated C (invalid C): `lower_statement` skips `statement_is_spec_only`.
- **Quieter errors**: an error issued while scanning the code is the only error of the code (no second "must be a declaration of variables ..."); the "extraneous tokens" error is not added to one the shape check issued;
  an attribute-declaration that cannot be queued (for-init, ...) falls through to the ordinary empty-declaration path, so there is no second "this declaration is not valid here".
- **Specific messages** (FP question 4): template (`ec_spec_only_in_template`), two attributes (`ec_spec_only_two_attributes`), dependent statement, starts with an attribute, class type. **Lemma prototypes stay refused** (test `-file`, case 6).
- The ghost local's initialization statement (`stmk_init`) is a separate **unmarked** statement after the unmarked `stmk_decl` (item 14 (iii)'s "the declaration statement carries none" extends to it): **a reader keys on the declared variable**.
  `statement_is_spec_only` (il.h, defined in `attribute.c`) is true for a marked statement and for such a `stmk_init`; a cerastes back end that sweeps statements may call it (not required).

## 5. cold-read-2 should-fix 3 (a) to (j) [R unless marked]

(a) real tokens, positions kept: yes (`a_token_cache`; `GH-spec-only-*-ok` check the positions of the tokens' own lines and columns with `il_display`). (b) parse once, never in lookahead: the cache is consumed by the loop that pops the queue; templates and abbreviated function templates cannot
reach it (template context is refused first; an explicit template as the code is the test `-file` case 16; `[[edg::r_ghost(void l(auto x) { })]]` is refused too, checked by hand, no test); [I] a rescan that never reaches the queue leaves a pending-list entry that is never applied (no diagnostics from it).
(c) terminator: `;` and end-of-source appended, a function definition leaves the `;` which the file-scope loop skips. (d) error recovery: **fuzz: 48,000 mutated programs (seeds 21; 1-3 token deletions, duplications, insertions, swaps of a ghost program with a lemma, a namespace and ghost statements),
each in the front end alone, the C generator and the C++ generator, C23 and C++20: no hang (20 s), no crash from the series**; the only aborts are the upstream bug at the pin (see §6), reproduced with the pin's `cpfe` (`bad-21-5541.c`).
(e) redeclarations both ways: yes (`ec_spec_only_redeclares`, `ec_spec_only_redeclared_in_code`; tests). (f) the generators: section 6 and commit 6. (g) test attribute `edg::r_ghost`. (h) the C23 file-scope change is scoped (`GH-spec-only-empty-decl-c` and the 408 old `fn` cases unchanged). (i) hygiene: section 1. (j) IL: the registered attribute kept on the entity or the expression statement; no layout change.

## 6. Corpus comparisons [R]

- **Fork `fn` cases** (`diffrun.py`, the pin's cpfe against each commit's): `tests/tests/changes` 408 old cases identical at every commit; the only differing outputs are the new tests.
- **Fork `fp` and `fn`** (`fpdiff.py`, pin against the tip, addresses normalized): `changes` 1903 cases (173 differ, all of them the new `GH-spec-only-*` tests), and the top-level files of `cwg edg imported reflections regressions modules sandbox stdlib`: 605 cases, 0 differ.
- **cerastes's walker listings** (`cmpfe2.py`, **both binaries built from the same cerastes tree `m4.5f3-edg` @ `fff1fa2f`**, once against the pin and once against the series; the probe row guarded by `EDG_SPEC_ONLY_ATTRIBUTES`): `--cerastes_walk` over all 6,980 `.c`/`.cpp`
  files of its `tests/`: **0 differ** (listing and diagnostics, rc included; `cmpfe2-full.out`). FP's "4 differ by the include path" no longer occur: both binaries now come from one tree.
- **Upstream bug seen again, not chased** (rule: scope to cerastes): `void f ( :: int x ) { }` in C23 aborts at `decl_spec.c:9029` (`report_bad_type_name`) with the pin's `cpfe` too; the fuzz kept three variants of it (`build/m4.5f3/s1/edg-fork/fuzz/bad-21-5541.c`, `bad-4-1429.c`, `bad-6-90.c`).
- **Generated code** compiles and runs: the C (cpfe) and C++ (cpfe-cp) output of C and C++ programs with ghost code, checked with `clang -fsyntax-only` and by running them (`rprun.py`).
- A known interplay, not a hole: the interpreter runs ghost statements in a `constexpr` function (a non-constexpr lemma call makes the function non-constant: an error; a constexpr lemma is evaluated, harmless; checked by hand, no test).

## 7. Left for session 2 and open items

1. **Recordings**: `edgy -W` in the container for the 21 test files at the tip (`.GH-spec-only-*.rto/`), and the expectations files (`tests/expectations/edg_x86_64_cp/changes.log` etc.) if the `cp`/`rp` configs need lines; the `rp` tests must be run by the real harness (my `rprun.py` links no EH runtime; I removed class destructors from the test for that reason, and the class-type restriction makes them moot).
2. **Box suites** (both 64-bit configurations), the merge into the fork's `cerastes`, the pin move (Part E): not done. The branch is `cerastes-ghost` at `142bd33bd4`; `cerastes-ghost-fp` (the prototype) is untouched.
3. **Audit F's attack list** (what I would try, not done): names that reach no node builder (a concept's requires-expression, `__builtin_*` with a name, `typeid` of a ghost, a template-argument name resolved only at instantiation in a *non-template context*, `using`-declarations followed by uses through ADL); spec-only code in `constexpr`/`consteval` bodies; a ghost `static`/`thread_local`/`extern` variable and arrays/qualifiers/references (the fork does **not** refuse them: cerastes does, item 15); a spec-only lemma with default arguments, `= delete`, `noexcept`, a trailing return type (accepted as definitions); a lambda in ghost code (its closure type is an ordinary type that stays in the generated C++); statement expressions (`({ })`) in ghost code; macro expansion that produces a `;` or a second statement; the pending list (`pending_spec_only_args`) never freed within a TU.
4. **cerastes side**: register `{"ghost", "(D)", "r|v|s", RAF_NO_FLAGS}`; its reader must treat the unmarked `stmk_decl`/`stmk_init` of a ghost local as described (key on the variable, `variable_is_spec_only`); `spec_call_in_code` and `annotation_side_effect` (cold-read-2 #4) still apply to spec-only statements.
5. **Scratch state**: `build/m4.5f3/s1/edg-fork/` (builds `stock`, `stock-c0`, binaries `bins/`, generators `gen2/`, runners `prove.py sftrun.py diffrun.py fpdiff.py cmpfe2.py rprun.py fuzz.py cpcp.sh cp.sh`); `m4.5f3-edg`: `build/override/cerastes-fe` (series), `build/override-pin/cerastes-fe` (pin), probe edits uncommitted in `include/cerastes.h` and `src/backend/register_attributes.cpp` (never to be committed). The two scratch fork worktrees (`wt-c0`, `wt-c5`) are removed.

## 8. Questions and decisions for the orchestrator

None blocks. Please confirm: (a) cerastes registers `"r|v|s"` (not `"0|r|v|s"`); (b) the class-type restriction (non-trivial classes refused) is fine for the fork, as the plan's item 15 allows only integers and sequences anyway; (c) `[GH #?]` stays as the tag until the issues exist (the collection check rejects it).
Processes started: fuzz, `cmpfe2.py`, `fpdiff.py`, builds: all finished; none running [R: `ps` at the end].
