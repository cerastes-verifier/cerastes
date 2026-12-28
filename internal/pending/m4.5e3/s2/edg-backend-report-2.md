# edg-backend report 2 (briefings 2 and 3): Part F1a's encoder gates, snapshot f1, V-0

W = the worktree m4.5e3; S = W/build/m4.5e3/s2. Counsel calls: none. No commit, no expect line of an existing test touched by me.

## Incident: my watchdog killed other agents' z3 runs, 12:44Z to 13:18Z
Session 1's rule, copied: "kill a z3 of this worktree whose parent is not java". It also matches a z3 that a script runs directly. **88 kills**, parents all
`python3` or `timeout` (`S/tools/watchdog-first.log`), PIDs matching the hours of `S/mutator-78/{seeds,timesmt}.py`. **`seeds.py` ignores the exit status, so a
killed z3 is printed as a finished run with its time, not as TIMEOUT:** any local z3 timing or seed result of that window may be wrong (mutator-78's, and any other
agent's direct z3 run). clang4 runs are not affected; neither are runs through cerastes/Silicon (parent java). Fixed 14:15Z: only a z3 whose parent is systemd/init
is killed; watchdog restarted (pid 1463437, 13 h). To do by the orchestrator: check which conclusion of question 1978's repair rests on local direct-z3 runs.

## Accepted (`src/backend/encode.cpp`)
In a `requires`/`ensures` of a function that is no `pure` function and no predicate (`member_reads_under_binder`): a parameter of `f` that points to a structure
`struct_element_pointee_reason` accepts; `p[i ± c].m…`, `p[r].m`, `p->m`, `(*p).m` ending at a leaf (bool, integer, enum, pointer incl. function pointer),
`cerastes_old` of it in an `ensures`. Functions touched: `read_forall_function`, `contract_element_address`, `contract_struct_element_base_ok`,
`forall_body_ok` (+`forall_member_address`, `behind_member_load`), `rooted_at_quantifier_parameter`, `element_base` (text), `reject_marked_read`,
`forall_trigger_sets_ok` (+`forall_leaves_in`), one call in `forall_site_read`. `count_text` unchanged (this part reaches no new argument form).

## Refused, by what
| Form | Tag | Where |
|---|---|---|
| member read in a loop invariant or `check` | unsupported_expression | `element_base` (indexed), `forall_body_ok` (`p->x`) |
| ... in a `pure` function's (getter's) contract | unsupported_annotation | `contract_element_address` |
| `p[i].a[j]`, `p->a[i]` | unsupported_annotation | the array-member branch of `contract_element_address` |
| `&p[i]`, `p + i`, `&p[i].x` | unsupported_expression | existing address and arithmetic texts |
| `p[i].next->x`, `*p[i].q`, `*p->q`, `p->q[0]`, `p[i].q[0]` | existing load texts | `place_pointer`, `contract_element_address` |
| whole element (`?:`), `cerastes_old(p[i])` | unsupported_annotation | existing temporary / whole-structure texts |
| by-value struct, `struct **` parameter; struct with marked member, depth, indirect arrays | forall_function | `read_forall_function` |
| `f` also applied as `pure`; `pure` own contract over one | pure_function | existing `pure_function_rules` |
| more than 8 trigger sets (states not counted) | unsupported_annotation | `forall_trigger_sets_ok` |
| marked argument read through a member, by the argument's root, offset included | unsupported_annotation | `forall_body_ok` for every admitted read; `p->m` also at `contract_member_read` as before |

`behind_member_load` is defensive: no source form reaches it (the place rules refuse first).

**Marked rule (briefing 3, 2a):** the element step now leaves a struct element under a binder to `forall_body_ok`, which names the member (`p[i].x`,
`p[0].t.y`, `old(p[i].t.x)`). Sound by positive identification: every admitted member read passes `forall_body_ok`; every other form is refused.
**Pin texts (2b):** read; none changed. Two are general texts that a user could find indirect (values L40 "taking an address in a contract...", L76 "a member of
a call or a temporary..."): both are older texts shared with other rejections, so changing them would break V-0. A forall_function on a matrix element carries the
range atom's old "...the planning that follows this session decides it" (older text of `struct_element_pointee_reason`).

## Raw texts that change
In the corpus: **only** `negative/forall_reject_member_array_code.c` (F-1, L52's diagnostic gone, "3 errors" to "2 errors"). In the source, all on forms with no
corpus row before: the forall_function parameter text (names M8, not Part F; also by-value and `T **` parameters) and its new structure-reason variant; code
mode's and the pure contract's member-read texts (replace the two "Part F" ones); the member-array, load, 8-set texts (new); the marked rule's member name.

## Proofs
- `-Werror`; `format.sh --check` 177 conform; `shellcheck scripts/check.sh`.
- Self-test on W: **5743 / 1811**, 0 problems. My 5745 of 13:20Z was measured while il-analyst-V's cases were still changing (that report: one pair removed).
  Floors set to 5743/1811.
- **Snapshot f1** 8af7c046ed (`refs/tmp/e3-s2-f1`): src, check.sh, encoding.md, doc, record 0082, F1a tests; no lint, no mutator-78 file. `S/f1-wt` (AUDIT-READY),
  `S/frozen/f1`.
- **V-0, f1 against `S/base`:** 17908 Viper and maps, 0 differ (48 + 48 new); the self-test's 11382 base files, 0 differ (104 new); 6720 base rejection runs: only
  F-1's two rows gone; raw texts differ in that one file (both modes); 8 new runs, and all four `forall_struct_reject_*` pins give exactly their `expect:` rows.
- Every `forall_struct_*` test and both doc examples encode (silicon_timeout hook) in both modes.
- Trial merges of f1: documents only.

## encoding.md, floors
`internal/encoding.md` has the "Member reads of an element" bullet (in f1) and two corrected sentences.

## Not run
`run_tests.py` on the new tests by me (mutator-f1a: 104/104 before my marked-text change, which alters diagnostics only); the lint over f1's new Viper
(lint-owner's); `check_doc_examples.py` is **red**: `doc/.../forall_struct_error.c` is included by no page yet (the orchestrator's pages).

## Left
Running: the watchdog (pid 1463437). Left on disk: `S/base-wt`, `S/f1-wt` (worktrees), `S/frozen/{base,f1}`, ref `refs/tmp/e3-s2-f1`; the box's lane and
container `e3-check` (idle, for the full check; `boxcheck-alone.sh update <commit ref>` then `run`, then `fetch`, `clean`).
