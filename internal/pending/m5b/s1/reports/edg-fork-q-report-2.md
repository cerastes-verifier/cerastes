# edg-fork-q, report 2: the lost leading attribute is fixed and commit Q is made (2026-12-23 ~03:45Z)

Three commits on `m5b-q` (base `c7c4769bca`), to cherry-pick in this order. Worktree clean, nothing pushed, no trailer, no
`cerastes` string, `il_def.h` unchanged.

| commit | what |
|---|---|
| `19d5ffbaba` | the fix asked for: every declarator gets the registered attributes written before the declaration |
| `fe010cf33c` | Q: `RAF_FIRST_DECLARATION` 0x10, `EDG_FIRST_DECLARATION_ATTRIBUTES`, test attributes, note, `ext_intf.rst` |
| `3c2c9532db` | Q follow-up: a hole in `fe010cf33c` that I found after committing it (below) |

## For your decision
1. **A limit of P (commit `b9519388ea`), not fixed [R].** g++ mode: `namespace N1 { extern "C" [[edg::r_noconst]]
   constexpr int e(); } namespace N2 { extern "C" constexpr int e() { return 1; } } static_assert(N2::e() == 1, "");` is
   accepted (`q/p/i7.cpp`), strict C++20 refuses it. The two namespaces have a routine each and N2's has no mark. It is not
   "use before the first mark", so not Q's rule, but it is an evaluation of a marked function. Fix I would make: the
   interpreter's check looks at the other C routines of the name (the walk `3c2c9532db` adds), about 30 minutes. Whether
   cerastes compiles in a mode that splits them, and what it does with two such declarations, I did not check.
2. **For every lane: `$S/tools/sft2.py` does not run `//options:` as EDG's harness does.** It multiplies option sets by
   cases; the harness (`edgtest/runtest/__init__.py`, `traverse_cases`) makes each `//options:` entry a case of its own,
   with `TEST_NUMBER` = its position, and further cases get no options [R]. A test with `//options:A:B` checked by
   `sft2.py` can be empty in Run T. `q/gen/edgyrun.py` runs them the harness's way and writes its recordings (`--record`;
   it reproduces the committed recordings of four neighbouring tests byte for byte).

## 19d5ffbaba
The later declarators' registered attributes now come from copies of the written list that are never attached
(`dps->written_registered_attributes`, made before the first attach; put into the list in `start_secondary_declarator`).
The other attributes are passed on as before.
Every place that edits or marks a list that later declarators copy:
| place | result |
|---|---|
| `reconcile_must_match_attributes` unlinks a duplicate (also after a mismatch) | was the loss: fixed |
| member-template-specialization branch unlinks | one declarator only [I]; covered by the rebuild anyway |
| spec-only branch and friend branch mark attributes unrecognized | error paths; the next declarator gets fresh copies [I] |
| apply functions mark unrecognized (wrong target, noreturn) | with an error; same diagnostics as the base [R: `q/lead/m1.cpp`] |
| Q's own check marks unrecognized | with an error; the next declarator gets fresh copies [R: test case 28] |
| a later declarator appends to an earlier entity's list and the next copies it (a gain) | registered ones no longer come from that list [I] |
| enable_if, type attributes, `__declspec(align)` moves | GNU/MS attributes, not registered; unchanged [I] |
| `attach_param_attributes` clears both lists | one declarator per prototype parameter; on an old-style parameter declaration a registered attribute is an error, base and now [R: `q/lead/l1.c`] |
| fields, static and in-class members, variables, namespace and block functions | all declarators have it (block functions were losing: fixed) [R: `q/lead/l2.cpp`, tests] |
| typedefs | a routine attribute on a typedef is an error [R]; typedef function-type attributes are after the parameter list |
| statement prefix lists (`statements.c`) | not declarator lists [I] |
Tests `GH-decl-list-attrs` (C++20), `-c` (C23, C17 gnu), `-err`, `-ok`. On `c7c4769bca`: 5 of 6 C++ cases, 10 of 12 C
cases, both `-err` cases and one `-ok` form fail; on the commit all pass. The case that passes on the base is the control
(only the LAST declarator was already declared). **Accumulating attributes have no failing test: the base never removes
them** (only `RAF_MUST_MATCH` ones); they are in the `-ok` file. Your `hole.c` shape is case 5 (C and C++); cerastes
itself was not run on it.

## fe010cf33c and 3c2c9532db (Q)
The rule as in the plan, message `ec_attr_must_also_appear_in_first_declaration` reused. Design and every path:
`q/table-TQ.md` (updated; the test for each row). One default taken: a predeclared routine is never first.
The hole `3c2c9532db` closes [R]: in g++ and Microsoft modes a second `extern "C"` declaration in another namespace makes a
new routine, so `fe010cf33c` accepted the flag there after an unmarked first declaration (and after a constant
evaluation). `cerastes` has a mode question here too: the pin move must not take `fe010cf33c` alone.
Proofs [R]:
- the parent of `fe010cf33c` (`19d5ffbaba`) with the three test attributes added WITHOUT the flag: every error case of
  `GH-first-decl*` is accepted (44 of 44) and the `-ok` files pass; without the attributes all fail as unknown attributes;
- on `3c2c9532db`: `GH-first-decl` 32, `-ok` 4, `-c` 8, `-c-ok` 2, `-gnu` 6, `-gnu-ok` 1, all pass (C++ ones also with
  `cpfe-cp`); on `fe010cf33c` the two new `-gnu` cases are accepted, the rest pass;
- registration: the flag without `RAF_ENTITY_ATTACHED` is the internal error (temporary entry, removed);
- the 112 existing `GH-*` tests that name a registered attribute give the same output per case (but the time of
  compilation in IL dumps) before and after each of the three steps. `GH-spec-only-empty-decl-c` fails (rc 4) in my runner
  on the base too; I did not look into it.

## Not run
EDG's harness, expectation logs, x86_32, cerastes (walker or tool), `GH-*` tests that name no registered attribute and the
other suites (Run T). Paths with no test case: lambda (existing "does not apply to any entity", unchanged), GNU
multiversioning (probe only: a later version at namespace scope is refused even when the first is marked, fail closed),
SVR4/Microsoft C superseded external [I], C++20 modules [I], several translation units (no check across them [I]).

## For Audit Q
The question to press: a creation path that sets `declares_new_routine` for a function something declared before (that is
what the GNU `extern "C"` case was: a routine can be new while the function is not). The sites are in `git show
fe010cf33c -- src/decls.c src/templates.c src/class_decl.c`.

Also: I amended `3c2c9532db` once, right after making it, to add its two new recording files (my own unpushed tip; no
other history change). Files: `q/upstream-section.md`, `q/table-TQ.md`, `q/gen/`. No process of mine is running; my
parent worktrees and parent build are removed; `q/stock` (at `3c2c9532db`) stays for the audit.
