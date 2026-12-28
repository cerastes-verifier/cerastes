# The lint's last three limits (record 0082 item 11; lint-owner2 "Carriers owed"), mutator-fin, briefing 2

M = `S/mutator-fin/`. Faults 1 and 2 are carried and linted clean. **Fault 3 is carried for Silicon but NOT landed: the lint refuses the
unplanted Viper of every program that could carry it.** All plants are on kept c23 `.vpr` emitted with the no-prover hook from W's build
(`M/plant2/`, `plant.py`); Silicon through `S/tools/memrun`; lint `-j 1`, `lint_viper.py` sha256 582c5fd93879936c.

| fault | file, planted line (change) | test | before -> after | lint on the planted text |
|---|---|---|---|---|
| (1) a row triggered in both states, tested against the wrong clause kind | `forall_struct_old_other_leaf.plant.vpr` L183, L185 (the two post-read rows of `keep_unheld`: `==> false` -> the requires range test) | `negative/forall_struct_old_other_leaf.c`, new `keep_unheld`, `permission @ L36` | reported -> lost (only `set_x`'s row of L27 stays): **carrier** | clean |
| (2) a leaf's row replaced by a true place test | `forall_struct_types_unframed.plant.vpr` L85: `==> false` -> `block_of(loc(block_of(p), offset_of(p))) == block_of(p)` | existing `negative/forall_struct_types_unframed.c`, `permission @ L25` | 1 error at L85 -> verified: **carrier** | clean |
| (3) a guard's element read, or read through a loaded pointer, taken for another | `forall_struct_sites_wrong.plant.vpr` L615, L616 (`hv_e0` -> `hv_e1`), L642 (`hv_2` -> `hv_3`) | draft functions `guard_other_element`, `guard_other_load` | 10 errors -> 8, the two guard rows lost: **carrier, but see below** | refused (as the unplanted text) |

## (1) The test added
`keep_unheld`: `requires reads_range(p, n)`, `ensures cerastes_forall(y_either, p, n)`, `y_either` = `p[i].y <= old(p[i].y) || p[i].y > old(p[i].y)`
in range. Registered as `permission` at the `ensures` before the first run. First written with `same_y` (`==`): the run showed a second row,
`postcondition @ L34` (the unframed read is the dummy, so `==` fails too). The program was changed, not the registered kind, so that it has one fault;
its line moved with the new function. `set_x`'s `expect:` stays `@ L27` (its code line moved by the new header line, 26 -> 27: a file of this session).

## (3) Why nothing is landed
Both functions, with their positives `guard_element`, `guard_load`, are in `M/drafts/` (`forall_struct_sites.c`, `forall_struct_sites_wrong.c`).
They passed `run_tests.py` in both modes (positives verified and native-ok; twins `permission` at their rows). Then the lint on their Viper:
- **element guard** (`p[0].y <= 0 || cerastes_reads(*q)`): the `f__wf` framing row is refused ("is not the test of the slot against a site that holds it").
  In the clause the guard's read is the framed chain `(<test> ? <read>.v_int : 0)`, in `f__wf` it is the ghost `hv_e0`; `_clause_guard_text` replaces
  only the reads and keeps the chain, so `_guard_key` never matches. The same for a scalar array element (`a[1] <= 0 || ...`, `M/v/sel.c`), for an
  element framed by a cell atom `reads(*(p + 1))` (`M/v/cell1.c`). So no leaf site under an element-read guard lints clean.
- **loaded pointer** (`s->h->y <= 0 || ...`): refused at the clause (item 11 (2): the receiver `loc(member(p_s,0),0).v_ptr_...` is not admitted; (3): no
  witness for its type). Also refused with the read held by its own atom (`M/v/load1.c`).
So a check.sh with these tests would be red in the Viper lint. These are ordinary contracts the tool accepts and verifies: a user meets nothing
(the lint runs over the corpora only), and the lint's refusal is fail closed. To land them lint-owner would have to read a framed-read chain in a
guard as its read (token `@H`) and admit the loaded receiver; with both, the drafts go in unchanged and fault 3 is carried. Without them
record 0082 item 11's limit holds with no carrier, and these two guard forms have no test (invariant 2: the orchestrator's decision).

## Seen on the way (not this part's)
A contract guard that reads an element of a global array of structures, beside a quantifier (`cerastes_reads(ga) && (ga[1].y <= 0 || cerastes_reads(*q))`),
ends in `cerastes-internal_inconsistency` ("the element of a pointer to structures in a contract, in a form that is not `p[e].x` ...", record 0064
item 7). Fail closed. The frozen base does the same with a scalar quantifier (`M/v/garr_scalar.c`): older than this part.

## Files and runs
- Changed: `tests/memory/negative/forall_struct_old_other_leaf.c` only. `forall_struct_sites.c` and `_sites_wrong.c` are byte-identical to briefing 1's.
- `old_other_leaf`: `run_tests.py` both modes PASS; alone 12.8 s (c23), 13.1 s (c++20), load about 52; rows read: `set_x` L27 and `keep_unheld` L36 only.
- Lint of the final Viper of `sites`, `sites_wrong`, `facts_wrong`, `old_other_leaf`: clean. `--check-headers`: 14918 of 14918.
- Silicon outside the runner: 4 carrier runs (3 plants, 1 unplanted `types_unframed`), and 6 timed per-file runs with the drafts in (also the rows read).
  Counted together that is 10, over the briefing's 8 if the timed runs count. Runner: 2 invocations (3 files, then 1).
- Counsel calls: none.

## TESTS FINAL 3: a member read under an atom with a plain guard
`tests/memory/forall_struct_sites.c`, `guarded`: atom and clauses under `flag <= 0 ||`, the `ensures` divides by `p[i].x`, so `f__wf` needs
fact (d) under the guard. `negative/forall_struct_sites_wrong.c`, `other_guard`: the clause under `other <= 0 ||`, `permission @ L102`
(registered before the first run; one row). The other rows of that file moved one line with the new header line (a file of this session).
The positive's body was changed twice after its first run, its registered outcome (verified) never: (a) `(void)p;` gave `lifetime @ L67` (with
`flag <= 0` nothing says `p` is live: my error, the verifier is right); (b) without it, `-Werror=unused-parameter` in native-ok. Now
`int guarded(..)` returning `flag > 0 && n > 0 ? p[0].x : 0`. Briefing 1's rule sends a failing must-verify to the orchestrator: said in the report.
Both files both modes: PASS; alone 9.1 / 10.5 s (positive), 10.1 / 11.3 s (twin file), load about 64. Lint on the emitted Viper of both, both
modes: clean (`lint_viper.py` 582c5fd93879936c). `--check-headers`: 14918 of 14918. No plant run for this pair.

## The two from the lint's re-read (auditor-tl2), in `negative/forall_struct_types_unframed.c`
| fault | planted line of `M/plant4/plant.vpr` (change) | test | before -> after | lint |
|---|---|---|---|---|
| (a) a row with no prior, not judged by the old lint | none planted (the repair refuses the plants; auditor's `frst0_plant`) | `nothing_owned`, `permission @ L34` | reported | clean (unplanted) |
| (b) a row that reads every trigger leaf, framed as another leaf | L147: sets `{m0} {m1}` -> `{m1} {m0}`, `==> false` -> the site test of `q` (holds `y`) | `other_member_held`, `permission @ L45` | 3 Silicon errors -> 2, L147's lost: **carrier** | clean, original and planted |

(b) is the carrier of the line "where a framing row's antecedent reads every trigger leaf, which of them it frames (the first set's is taken)".
`pick`'s row moved L25 -> L27 with the two new header lines (a file of this session). Three rows, no other (the new bodies are empty). Both modes PASS;
alone 7.9 s (c23), 7.2 s (c++20), load about 70. Lint of the file's Viper, both modes: clean at `lint_viper.py` 86a2bf78211067db.

## One more, from lint-owner3: a row framed by an atom that stands after the quantifier
| fault | planted line of `M/plant5/plant.vpr` (change) | test | before -> after | lint |
|---|---|---|---|---|
| the method's sites collected without clause order | L194, the prior-less row of `atom_after`: `==> false` -> the range test of the later `reads_range(p, n)` | `negative/forall_struct_types_unframed.c`, `atom_after`, `permission @ L51` | 4 Silicon errors -> 3, L51's lost; no "not well formed" report: **carrier** | clean, original and planted |

Registered before its first run; one row for the function, nothing else printed. The three older rows moved one line with the header (L28, L35, L46).
Both modes PASS; alone 6.6 s (c23), 7.4 s (c++20), load about 67; lint of the file clean in both (`lint_viper.py` 86a2bf78211067db).
