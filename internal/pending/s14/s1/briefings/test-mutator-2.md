# test-mutator, second instance, briefing 2 (role name `test-mutator-b`)

You take over from test-mutator (state `$S/test-mutator-state.md`, reports 1 and 2; his drafts under `$S/test-mutator/{K,C,KEEPS}/tests/memory/`). Read `$S/briefings/common.md` first; then his briefing `$S/briefings/test-mutator-1.md` (your files and shares are his), `tests/README.md`, the record's draft `$S/rec/0077-draft.md` (filed within the hour as record 0077; its difference to the plan's §2: `$S/rec/0077-diff-1-2.txt`), `$S/advisor-report-1.md` (Q1, Q7) and `$S/audit-q/report.md` (issue 3).

**Step 1, at once (Commit Q waits for it):** one must-verify test of the payload row at a CALL at depth 1 with a node open: `tests/memory/own_deep_root_payload_site_call.c`, from `$S/audit-q/p/good1.c` (`fresh`, `taken_out`; the int payload `ints` if it stays small), both modes, its must-fail twin is the existing pin `own_deep_limit_root_payload_site.c`. Run it through the runner on `$W/build` in both modes (it holds Commit Q's row; its `cerastes` equals `$S/frozen/base`'s in behaviour), `run_tests.py --check-headers`. Hand back at once (report 1).

**Step 2, the drafts brought to the record's new text** (report 2):
- **two nodes in one iteration** is `leak` at the closing brace by the link row; say so in its `Pins:`.
- **new twin, the most important one** (question 1416): a walk whose body clears the link through its address (`$S/orch/cut/x1_cut.c`) and goes on along a saved pointer: item 1 refuses it as a kept walk now, so today's `leak` stands; pin it, and a second one with a nested walk over a NULL local in front (which leaves a spare empty instance). Also: a store through an alias (`struct node **pp = &n->next; *pp = NULL;`), a whole-structure store (`*n = other;`) if the front end takes it.
- **item 8's two ordinary forms**, each a pin beside its mended positive: `if (p == NULL) insert(s, k);` after a search (mended: `bool found = p != NULL;` first), `return h;` inside the walk (mended: `break`, return after the loop).
- the K1 leak row's text is new (item 6); the give-back's rows stand at the statement the give-back follows.
- "Not built" gains a walk through a pointer to the link (`pp = &(*pp)->next`): a pin if none exists.
Expect lines are guesses until a build has the feature: il-analyst-l-b's side tree (`$S/il-analyst-l-b-wt`) will have it first; I say when to run. Move nothing into `$W/tests` before I say so (but Step 1's file).
