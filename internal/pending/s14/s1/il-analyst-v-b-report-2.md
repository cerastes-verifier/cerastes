# il-analyst-v-b, report 2: placement, checks, record item 1 as widened, Part C's slot, table T-K

**Outcome:** Steps 2 and 3 stand in the side tree; nothing of mine is in $W. **T-K: the same five loops** (the three test files and the two self-test cases); Commit Q's new tests and the 44 lint fixtures have none.
All placements compared by hand match record item 7. Counsel calls: none. Processes: none left.

## Patches (`il-analyst-v-b/`, apply in this order; `patches.md` there says what each caller does) [R]
1. `iface.patch` (accepted). 2. `partc-vir.patch` (Part C's slot: `Stmt::at_head`, `Builder::with_head_unfolds`/`with_step_unfolds`; edg-backend-b's `KeepsClause`, `Stmt::keeps`, `with_keeps`, `KeptReject::keeps_clause`; check.cpp's rules for them).
3. `place.patch` (`plan_give_backs`, `give_back_loc`, `place_give_backs`; check_program recomputes and compares; record item 1's call and store clauses over "a pointer to a node", `holds_node` or a pointer to `I`'s structure).
4. `selftest-kit.patch`: one line in `src/viper/selftest.cpp` (il-analyst-l-b's): the lowering cases call `place_give_backs` before `check_program`.
The side tree's `src/` equals HEAD + the four [R: rebuilt from `git archive` and compared]. -Werror build rc 0; `format.sh --check`: 163 files conform.

## Checks run [R]
- Self-test with all four: 5282 + 1642; 2 problems, both `listpc_walk_*`: "a give-back reached lowering before it is built" (my placeholder in lower.cpp); every other file identical to `base0/st`.
- Corpus, debug build (encoder calls `place_give_backs`; Q's three test files copied in): `regen_vpr.py` over tests, tests/long, doc examples: 16086 expected, 16080 written; the 6 missing are the three kept-walk tests in both modes (the placeholder).
  Every other `.vpr` is identical to `base0/vpr` (only Q's two new tests are extra): placement and the new rules change nothing else and refuse nothing.
- Placement dumps of the planning's programs, the test-mutator's drafts and five probes (`dump/`, `probes/`): append (mark `break`: Step; G behind the write), two walks with one variable and two `for (p = h; ...)` (G0 before the second), a walk under an `if` without braces (new Block), a walk as a loop's
  whole body, a walk in a loop, a `return` in an ordinary loop inside a walk (Step, Give), a walk inside a walk (inner Step, Give, then outer), a `switch` around and after a walk, `do ... while (0)`, a `continue` of the enclosing loop past the place (Give). K2 programs: no walk.

## For the orchestrator
1. **Ruling (b) has a counterexample.** A nested walk whose cursor is declared outside the enclosing loop IS accepted when that loop's own invariant holds it: `own_walk_limit_inner_advance.c` L23 is a kept walk (W0, G inside the outer body) [R: dump]; `probes/loop_nonblock.c` likewise.
   The place still stays in `B`, but the record's "so no use of it lies beyond `B`" is false for this form. [I] It fails closed: the outer back edge needs `I(v)`, which is inside what `G` gave back.
   [I] That test's pre-registered lines (today's `leak @ L26`, `termination @ L19`) will likely change once the lowering stands; not run (no lowering yet). test-mutator should know.
2. Reading of "a statement that assigns the cursor without reading it": the first statement inside it that names the cursor is such an assignment. So `for (k = 0, p = h; ...)` starts over too.
3. "Every `return` that stands between where `L` begins and its place" is textual: a `return` in the `else` of the `if` that holds `L` also carries the give-back (guarded, so it does nothing there).
4. A walk whose loop body has no braces reports the give-back's rows at the loop's keyword line (there is no closing brace).

## For il-analyst-l-b
`Stmt::Kind::GiveBack`: `walk` is the loop, `loc` is where G's rows stand. `Break`/`Continue`/`Return::kept_actions` are in execution order (Step = the walk's step, GiveBack = G); the back edge and the normal exit carry none. Head unfolds (`at_head`) go before the condition's test (item 10).

## Not run / open
- No Silicon run over a kept walk (no lowering). Part C's slot is compiled and neutral, but no program has used it (the reader is edg-backend-b's).
- Part F: no walker visits `Stmt::keeps`' expressions (check_program refuses the loop); they must be added there.
