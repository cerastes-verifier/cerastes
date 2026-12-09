# Audit A1 report (M4.5f5 session 1): loud plumbing, behaviour-neutral
(saved by the orchestrator from the auditor's hand-back, verbatim in substance; auditor instance a4d7a76c558b05dfc, Fable)

Snapshot audited: `abcd3209` in `.claude/worktrees/m4.5f5-audit`, diff `ec3cd5eb..abcd3209 -- src scripts`. The advisor
was not called. Overran the 30-minute box by about 10 minutes to finish the lint differential.

## Verdict
**No blocking issue.** For every program the reader can build today, the diff is behaviour-neutral. A body with two
links cannot reach emitted Viper without an internal error or a refusal first. Four should-fix items and five notes;
none reachable from the reader plus `check_program` in A1.

## Reproduced / read only
Reproduced: frozen binaries' sha256 equal `build/m4.5f5/s1/a1/bin/*` (built-from-SNAP not determined beyond that);
VIR self-test re-run: 4265 lowering, 971 rejection, 0 problems, `diff -rq` vs base/selftest empty (8530 files), base vs
a1 empty; `cmp base/rejections.txt a1/rejections.txt` identical (5210 lines; corpus not re-run); `cerastes verify` on a
copy of `own_list_reject_tree.c`: `unsupported_annotation` L10, unchanged text, exit 2; `own_list_push.c` verifies,
.vpr/.map byte-identical to base and a1; own lint differential (text rules, base lint vs snapshot lint, 1022
predicate-bearing files of a1/vpr with maps): 0 verdict differences, 0 problems (token-level JVM check not run);
audit worktree clean after runs.
Read only: the 9342-file regeneration and vprdiff.log; lint unit tests log (1943 OK; working-tree lint files equal
SNAP's); format.sh --check, check.sh; the whole-regeneration lint with the SNAP lint (not yet run: the differential is
the substitute).

## Q1 (sites against both lists)
Every site of trees.md §1 and cycles.md §2 and §4 has a loop, a loud branch or a reason. Old names
(`PredicateBody::nested`, `self_owning_member`, `vir::type_holds_list`) are gone from src/, so a missed site could not
compile. Sites still reading one link: `lower.cpp:10478` (`inserted_unfold`) and `lint_viper.py:5628` read the first
link (record 0073 item 9's rule; in A1 a two-link body reaches them only after `predicate_decl`'s gate raised or the
declaration is refused); `vir.cpp:3033`, `3052` (`is_nested_link_read`, `is_nested_application`) answer "no" for
several links through `only_link()` (issue 1); `check.cpp:1342`, `1571`, `1942`, `encode.cpp:11104` use `only_link()`
after a refusal or loud branch for several links.

## Q2 (silent paths): none found
`node_predicate_gate` (`lower.cpp:9741`) is called from `predicate_decl` (`:9780`), which runs for every predicate
before any `function()` (`:948-954`); the only returns before the gate are internal errors; any lowering error stops
emission with exit 3 (`encode.cpp:36520-36534`); `fold_on_demand` (`:10065`) and `fold_stmt` (`:10558`) have their own
loud branches with raw-lowering cases; in check.cpp a tree is refused as a structure (`:539`) and its predicate by
`list_predicate_rules` (`:1327`/`:1332`).

## Q3 (is_node and the agreement rule)
Same definition (reader on field lists `pu == t`, compared with `vir::is_node` per accepted structure,
`encode.cpp:35910`; every reader holder/guard calls `vir::is_node`: 7147, 7282, 7384, 7390). No new refusal for
reader-built programs (every `ok = false` path reports; `verify_encode` returns before `check_program` when anything was
reported, `encode.cpp:36485`); new refusals only for hand-built VIR. No lost refusal (each rewritten condition checked
for equivalence: check.cpp:539-540, list_node :1293, list_predicate_rules :1325-1346, value_clause_rules :1571-1580,
getter_measure_rules :1942, predicate_cycle_members). No traversal guard weaker (all seven test `is_node(st)` ==
old `self_owning_member(st) != nullptr`).

## Q4: behaviour-neutral for everything the proofs cover; outside them: issue 9.

## Issues
1. **Should fix: the lowering gate does not cover two shapes only check_program stops** (`lower.cpp:9741-9753`): a
   user's predicate with two links passes the gate, `predicate_decl` emits both units, the getter paths read
   `only_link()` (null) and treat a nested application as ordinary (`vir.cpp:3033`, `3052`, consumed at
   `lower.cpp:31917`, `32189-32193`; the comment there: the Viper function would "silently be 0"); only
   `check.cpp:1449` stands before it. A link with a null callee is dereferenced (`lower.cpp:9788`, `10083`, `10569`;
   raw lowering would crash where `ru` says "must not crash"); only `check.cpp:1463` stands before it. Fix: the gate
   also raises for a non-list predicate with more than one link and for any link with a null callee.
2. **Should fix: new loud branches without a must-fail case** (invariant 2): `check.cpp:1463-1467` "nests an instance
   without a predicate"; `lower.cpp:9792-9799` "has a value clause and not exactly one nested instance to read" (no
   `ru`; at the base a clause without a nested instance was dropped silently in raw lowering); `check.cpp:1332` payload
   arm (reached only through `nodepl_lower_payload`, which does not pin the message); the gate's arm for one link whose
   callee is not the predicate itself; the reader's three internal errors (`encode.cpp:7242-7248`, `11077-11089`,
   `35910-35914`) unreachable in A1, untested (note).
3. **Should fix: `lower.cpp` has its own `holds_node` under the VIR's name** (`lower.cpp:4122`, `4138`, member
   functions hiding `vir::holds_node` at `:4210`, `:4308`, `:31263`; one level through `object_leaves`, no array case;
   behaviour as at base). Rename or call `vir::holds_node` before Part C widens `is_node_link`.
4. **Should fix by A2: `node_predicate_rule` keyed on `is_node(st) && list_node(st)`** (`check.cpp:1606-1629`): covers
   a tree only if `list_node` is what A2 widens; checks "at least one" predicate, not "exactly one" (two
   `list_predicate` functions over one node pass; `lower.cpp:5525` `list_predicate_of` takes the first).
5. Note: first-link readers with no branch of their own (`lower.cpp:10478`, `lint_viper.py:5628`): by item 9; when A2
   lifts the gate, A2 needs a test that the guard's cell is the first link and a lint must-fail for a guard on the
   second link's cell.
6. Note: `only_link()` conflates "none" and "several" (`vir.h:1034`); `vir.cpp:3033`, `3052` do not name the several
   case (issue 1).
7. Note: fold rows keyed on the link's callee (`lower.cpp:10087`, `10090`, `10588` use `q` where base used `pred`);
   identical bytes only because `callee == pred` for every list predicate; the lint still spells `{pred}(null)`,
   `perm({pred}(…))` (`lint_viper.py:5554-5577`, `5659`+): Part C must move lint and lowering together.
8. Note: the whole-regeneration lint with the SNAP lint is not in `build/m4.5f5/s1/a1/`; running
   `lint_viper.py build/m4.5f5/s1/a1/vpr` at SNAP would settle it.
9. Note: outside the proofs: `encode.cpp:7384-7389` `close_leaf` internal error text changed (exit 3 either way; no
   reference to the old text anywhere); `lint_viper.py:5331` second-unit message for a `PL_` body changed (user text
   unchanged), `SEVERAL_LINKS` messages new; raw lowering: a clause without a link is now an internal error (was
   dropped), and issue 1's null-callee crash is new; check.cpp's new diagnostics come before the per-link ones
   (hand-built VIR only).

## Test infrastructure
The eight new self-test cases are not vacuous (`ru` requires check_program refuses and the lowering error contains a
branch-specific needle). `predbody_nest` now appends where it overwrote; no case changed verdict. No inhale, assume or
axiom added; emitted Viper byte-identical.
