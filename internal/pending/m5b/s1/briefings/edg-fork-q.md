# edg-fork-q: lane Q (table T-Q, fork commit Q: `RAF_FIRST_DECLARATION`)

Read first: `$S/briefings/common.md` (`S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1`). Role
`edg-fork-q`; worktree `Q=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-q` (branch `m5b-q`, at `c7c4769bca`); build
`$S/q/stock`; scratch `$S/q/`; table `$S/q/table-TQ.md`.

**Read:** the plan §2 "Q", §3 "Lane Q"; `$W/internal/notes/m5b.md` F3; `$W/internal/upstream/attribute-registration.md` §5.3, §5.6, §5.7, §5.9,
§5.11, §5.14 (registration, entity attachment, must-match, the class-template and specialization paths, no constant evaluation), §6;
`src/attribute.h` 300 to 470; `attach_decl_attributes_to_entity` (`src/decls.c` 771 to 822) and `reconcile_must_match_attributes`
(`src/attribute.c` 4769 to 4868); `$W/src/backend/register_attributes.cpp` 55 to 105 (why cerastes wants it).

**Why.** cerastes marks specification functions with `[[cerastes::predicate]]` and `[[cerastes::pure]]`, which carry
`RAF_NO_CONSTANT_EVALUATION`: the front end refuses to evaluate a call of such a function at compile time. But the check reads the attributes a function
has *when it is called*: a marker that first appears on a later declaration does not stop an earlier constant evaluation, so a value the
verifier's own model of the function does not share could be in the program.

**The rule.** `RAF_FIRST_DECLARATION` (0x10, requires `RAF_ENTITY_ATTACHED`; feature macro `EDG_FIRST_DECLARATION_ATTRIBUTES`, as the
other feature macros are). An attribute with the flag, written on a declaration of a function whose first declaration has no attribute
of that name, is an error at the attribute and is not attached. A later declaration may repeat it or leave it out. "First" means
before any use. The message: look first at the existing `ec_attr_must_also_appear_in_first_declaration` (`error_msg.txt` 1928); reuse it if it
says the right thing, and say so.

**Step 1, table T-Q (due about 1.5 hours from now, before the code).** Build the stock binary. For each path below: the value of `first_decl` (or what
else tells it) where the attribute is attached, what the rule gives, the test case. Its default, where the path cannot be settled, is the
**error**.
(1) a namespace-scope function, C23 and C++20; (2) a member function declared in its class and defined outside; (3) a function template,
declaration then definition; (4) an explicit specialization and an explicit instantiation, of a template with and without the attribute;
(5) a member of a class template defined outside; (6) a friend declaration as the first declaration; (7) a block-scope declaration (first
or later); (8) a function first declared implicitly by a call in C; (9) a predeclared or builtin entity, with and without a use before
its first written declaration; (10) the flag with `RAF_MUST_MATCH`, and with `RAF_NO_CONSTANT_EVALUATION`: a `constexpr` function called in a
constant expression before a marked later declaration is the error; (11) a function declared through a typedef of its type; (12) an
old-style definition in C17; (13) an explicit specialization of a member template of a class template, for which `decls.c` 789 to 807 skips the
must-match call: the check stands on both branches; (14) the attribute in the leading position, and a prefix shared by several declarators
(`id_attributes` and `prefix_attributes` both). Add any path you find in the code that is not in the list (extern "C" redeclaration in
two namespaces, a using-declaration then a redeclaration, modules, a redeclaration merged by the front end elsewhere than
`attach_decl_attributes_to_entity`): find every caller and every place that attaches a registered attribute to a function.
**The question the audit will ask:** is there a path on which a use of the function can precede its first marked declaration without the error?
Hand back **report 1** with the table; go on at once with step 2 unless the table raises a question.

**Step 2, the code and the tests.** Tests `GH-first-decl*.sft.c[pp]` with `-ok` companions (a later declaration that repeats the attribute, one that
leaves it out, each path's accepted form); a test attribute under `INCLUDE_EDG_TEST_ATTRIBUTES` with the flag (and one with it and `RAF_NO_CONSTANT_EVALUATION`,
and one with `RAF_MUST_MATCH`); the pending-change note; `ext_intf.rst`; the registration check that the flag comes with
`RAF_ENTITY_ATTACHED` (as the other flags do). Existing attributes have no new behaviour: all `GH-*` tests of `tests/tests/changes` that name `r_`
attributes give the same before and after (`sft2.py`; list any change). One commit, or two if the test attributes are better apart; each proved on its
parent (a detached worktree of the parent under `$S/q/`, built once) and on itself.
Also write `$S/q/upstream-section.md`: one or two paragraphs for the upstream draft, in the style of `attribute-registration.md` §5.14, and for §6
a sentence on what an embedding program writes. Hand back **report 2**: the commits, the proofs, every path of T-Q with its test, the paths
you could not test.
