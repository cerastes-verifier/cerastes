# edg-backend, M4.5f5 session 4 (Part D)

Read `build/m4.5f5/s4/briefings/common.md` first. You own `src/backend`, `src/driver`, the build, the baselines,
regenerations and `scripts/rejections.py` runs. Your share of the 12 verifier runs: 1 (the regeneration hook runs no
Silicon). Reports to `build/m4.5f5/s4/edg-backend-report-<k>.md`; state file `build/m4.5f5/s4/edg-backend-state.md`.

## Step 1: build at HEAD and the baseline (now)
- `git status` must be clean at `007d2482`. Session 3 composed its commits from audit-worktree builds, so
  `build/cerastes` may not be HEAD's tree: rebuild (`flock build/m4.5f5/build.lock cmake --build build/cmake`) and
  confirm the build is HEAD's (no stale objects: if in doubt, touch nothing and say so; do not clean the build tree).
- The baseline into `build/m4.5f5/s4/base/`: `scripts/regen_vpr.py` (Viper and maps), the VIR self-test (its output
  directory and counts), `scripts/rejections.py` (`rejections.txt`). Compare with session 3's final counts: the local
  regeneration of Part P's proofs had 9914 Viper files (the box's lint read 9922, with `tests/long/`'s 28: say whether
  your regeneration includes `tests/long/`); VIR self-test 4331 passed. Report "BASELINE IN" with the counts and the
  paths, then copy the binaries you used to `build/m4.5f5/s4/base/bin/` (so later proofs diff against a fixed base).
- **Do not edit `src/` until the orchestrator says "EDIT"** (the il-analyst also edits `src/vir` and `src/viper`;
  one build will carry both changes).

## Step 2: the texts inventory (beside step 3's classification; no build)
For the error-messages page the orchestrator needs every user-visible message text this row added. Derive it
mechanically from `s4/base`: the distinct texts in the `.vpr.map` files and in `rejections.txt` that carry the row's
nouns or rows: "the tree `", "the nodes `", "may not get smaller", "may not get fewer", "point to the same node",
"payload", "folds one node back on demand", "may not terminate", "a tree of `", "nodes of `", and the leak texts "a
list of `" / "a tree of `" / "nodes of `". Group each family into a template (identifiers replaced by `<x>`), with
its category, one test file and line that shows it, and how many files carry it. Cross-check against the string
literals added in `git diff 1ce2d7c1..HEAD -- src/` (`1ce2d7c1` is the row's base): a literal there that no file of
the regeneration shows is listed as "not shown by any test". Write it to `build/m4.5f5/s4/texts-inventory.md`.

## Step 3: classify, then reword, the refusal texts (Audit C note 4)
`grep -n 'list or a tree\|list or tree' src/backend/encode.cpp` shows 36 sites (no test pins a message's text:
`expect:` lines pin tag and line). For a node of a MUTUAL cycle (`struct folder`/`struct item`) or a structure that
holds one, several still say "list or tree". Classify every site: (A) reachable by a node of a mutual cycle or a
structure that holds one (read the condition that guards it; a probe through the regeneration hook settles a doubt;
Audit C named: the by-value structure ~625, the global/local-object forms ~751, ~28121, ~29398, "closed over a
structure that holds a list or a tree" ~7823, the marked-leaf texts ~36358 and the atom backstop ~7882, the loop rule
~27776); (B) reachable only by a list or tree node (keep). Then propose, per (A) site, the new text, as a table
(line, old phrase, new phrase) in your report, and **wait for the orchestrator's approval of the table before you
edit**. The wording rule (item 2's nouns; the Memory page defines a *node* as any structure on a cycle of owning
members, and a list and a tree as kinds of it):
- where the message names one structure whose type is in scope, prefer the existing `node_phrase`/`node_phrase_of`
  (~7389) when it reads right;
- otherwise the generic noun phrase: "a list or a tree" -> "a list, a tree or other nodes"; "list or tree node" ->
  "node"; "the same list or tree" -> "the same nodes";
- each diff is a string literal, or a `node_phrase` call on a type already in scope: no other change of control flow.

## Step 4: the small reader items (after "EDIT")
- the comment of `place_through_element` stands above `place_through_payload` (~1845): put each comment above its own
  function;
- the reader's payload agreement net (~36678-36683) is negative in form (refuses array and struct members); make it
  positive: every member of a payload structure is `is_int() || is_bool() || is_ptr()` (enumerations as VIR has them:
  check). Show in your report that the old and new predicates agree on every kind of `vir::Type` (`src/vir/vir.h`),
  and for any kind where they differ, where the reader refuses it before this net is reached;
- `encode.cpp` ~36284: the dead default home `"M4.5f5"` (every refusing branch sets M8): make it "M8";
- stale comments naming M4.5f5 as future (~8537 "over the result it is M4.5f5"); and report any message string in
  `src/` that still names M4.5f5, "Part A" to "Part P" or "M4.5f5 Part" (`grep -n '"[^"]*\(M4\.5f5\|Part [A-Z]\)'`).
- **Not taken** (a stop rule of the plan: it would change existing maps): the literal NULL argument's map text
  "`NULL->rec`".

## Step 5: the proofs (one build carrying your edits and the il-analyst's; the orchestrator says when)
`regen_vpr.py` into `s4/d1/` and `scripts/vprdiff.py` against `s4/base` (every Viper file and map byte-identical);
`rejections.py` into `s4/d1/` and `--base s4/base` (only the approved texts change); the VIR self-test (unchanged but
for the il-analyst's new cases); `scripts/format.sh --check`; `run_tests.py --check-headers`. Then copy the binaries to
`build/m4.5f5/s4/frozen/` and report "FROZEN" with the build's `git diff --stat`.
