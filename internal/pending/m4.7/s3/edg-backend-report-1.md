# edg-backend report 1 (M4.7 s3): P94 (d) done

## Outcome
**Does Part B's reader need anything more from the fork? No, provided cerastes refuses one case itself (C++ lookup merge of typedefs). If that case is to be refused by the front end instead, that is the one fork change, and it has to be decided before the merge.** [R] for the facts, [I] for the recommendation.

- [R] The list is on the typedef's `tk_routine`, `al_post_func`, in written order. Record 0007 item 6's table holds: `requires` {k,0}; `ensures` {k,1}; result {1,0}. `interpret_param_ref` works without change; names are in `a_param_type.name`; no `a_variable`.
- [R] Every single-declaration spelling of P94 (d) row 2 reaches the list through typerefs (and pointers/references).
- [R] **One spelling loses the contract silently: C++ lookup merging two typedefs of the same name and type** (using-declaration after a typedef or using-declaration; two using-directives). Order-dependent, no diagnostic: `using b::F; using a::F; F *p` reads b's plain `F` although `a::F` has a `requires`; today's cerastes with the flag set sends that program to Silicon (`p94d/six/merge_m2.cpp`, `_m3`, `_m5`). Report 2 of s1 had noted it "not compared". By the plan's table this is "a spelling that loses the contract": it must be refused.
- [R] Orchestrator addition (1): the probe edit now has its own flag set for `requires`/`ensures`; `decreases` on a typedef stays `#1835 wrong_entity_for_attribute` (C, C++, and after a `requires`).
- [R] Orchestrator addition (2): **no contract is accepted on any non-typedef declarator** (63 programs, both modes where relevant): `#1835` everywhere, except `X g requires(..);` / C++ member `X m requires(..);` = `cerastes-contract_not_after_parameters`, and a C member of function type = `#168` (language error). `requires_on_alias.cpp`, `requires_on_function_pointer.cpp`: `#1835` at L8, as their `expect:` lines say.

## Decision needed: how the lookup merge is refused
- (A, recommended [I]) cerastes, in Part B's commit, C++: if a function typedef/alias name carries a contract anywhere in the unit, every function typedef/alias of that unqualified name (any namespace or block scope) must reach the same `tk_routine` entry, else a diagnostic. [R] the IL keeps unused and block-scope typedefs, so all candidates of any lookup are visible. Fail-closed; over-refuses two unrelated namespaces using one name for different contract types. No fork change.
- (B) fork: compare the lists where name lookup merges typedefs (using-declaration, and the lookup that resolves through using-directives). Exact, but new front-end work, tests and audit before the merge.

## Part B's fence: what the flag's commit must cover or refuse
[R] Today's Part A guard (`fn_type_attributes`, `encode.cpp:25750`) already refuses a contract wherever `fn_type_of` reads a type (parameters, locals, C auto, typeof, casts of a `T *` value, redeclared parameters in both orders, unused prototypes). Members, globals, arrays, `T **`, results are refused earlier. Not covered by anything:
1. **A function declared through `T`** (`T f;`): silently ignored: `call_without_contract` when only declared, and no contract at all beside its own prototype, a plain definition, or as `M main;`. Recognition: `routine->type`, `declared_type` or any secondary `declared_type` is a typeref chain to a contract routine.
2. **The C++ lookup merge** (above).

The fence must be in `register_attributes.cpp`'s commit: the flag alone, on today's tree, accepts both.

## Rules for the reader [R facts, I rules]
- Read each declaration's own `declared_type` (primary and every secondary, block-scope included): the composite type drops the typedef or takes the last typedef's routine. `IlEntities::variable_secondary_decls` has no `declared_type` (Part C must add it).
- But C++ `auto`: `declared_type` is `template_param`; read `type` there. [R] Also, already today (Part A): a C++ `auto` function-pointer local is refused even when plain (`six/auto_plain.cpp`, "a way this version does not read"); fail-closed, C `auto` works. Tell me if Part B should read it.
- A routine with a contract that no function typedef names (attribute copies: `typedef T *PVN __attribute__((noreturn));`) must be refused, never taken as plain. `typedef T VN __attribute__((noreturn));` makes a second entry with the same list (a second K). cerastes refuses these attributes today.
- K by the `tk_routine` entry works: `typedef T U;`, `typeof`, `decltype`, aliases reach the same entry; a redeclared typedef keeps the first.
- Redeclared typedef with another list or none: error "does not match the attributes of an earlier declaration" in both orders [R], incl. `(F)` spelling and typedef after using-declaration.

## Evidence and state
- Fork tip **59c521cb6e** (worktree clean at the end). il-inventory sub-section "P94 (d)" names it.
- `$W/internal/il-inventory.md`: +1 sub-section (my only edit in W outside `build/`).
- Probes, readers (`ildump.py`: gdb at `back_end()`; `ilread.py`), outputs, `build.sh`: `$S/p94d/`.
- Worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7-edg` (detached `d38b89dc`) stays, with the uncommitted probe edit of `src/backend/register_attributes.cpp` and the override build in `build/override/`; `third_party/*`, `build/edg`, `build/tools` are symlinks to W's. The stock EDG and cerastes were built from the fork with `-j 4`, nice 19: exit 0, so the series compiles in cerastes's macro configuration.
- Not run: no Silicon, no `run_tests.py`, no lint. Modules (IFC) and templates not probed. No process of mine is running.
