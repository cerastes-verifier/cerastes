# A1 lint rules (lint-owner, phase A, 2026-12-28; base 155d4237e9; read only; no prover run by me)

## 0. How it was measured
Today's `lint_viper.py` (token check off) over: mutator-ts's `fx/` (hand text; maps rebuilt from `em/` by `remap.py`, so map-only messages are artifacts), my probe `probe/r.vpr` (emitted by frozen m3 with a literal count,
then each scalar read form substituted for the `4` in place, `sub.py`: line-preserving, map valid), `il-analyst-l/probe/p1.vpr` (0), and check-mode faults planted one at a time (`probe/chk.py`, on `fx/k1_two_checks`).
Results: `base/fx3-today.txt`, `base/fx4-today.txt` (the latest: mutator-ts's current 50 files). The map-only messages there, and also `no framing row for hvq_` and `consequent of a framing row of a global array's class` on the `c*`, `e*`, `g*`, `u*`
fixtures, are artifacts of the rebuilt maps (checked on `c1`: the permission entry is one line off its row; on `c5` an overflow row carries it). **None of this is the lowering's real text; re-measure in phase B** [text].

## 1. Refused today (legal A1 text)
| # | text | rule | fix |
|---|---|---|---|
| F1 | a member read as the count (`s->top`, `s->t.top`) with no `cerastes:struct-leaves` head word | `lint_struct_leaves` | the lowering's note (il-analyst-l a1-table §2 has it). No lint change |
| F2 | a global scalar `loc(GB_g(), 0).v_T` in `requires`/`ensures`/`invariant`/a loop row's prior | `_binder_free_receiver_ok` (admits it in rows only) | lint: admit (R1) |
| F3 | a member of a global structure `loc(member(loc(GB_gs(),0),k),0).v_T`, same places | same | lint: admit (R1) |
| F4 | **older, HEAD's own text** (`mutator-ts/em/other.vpr`, a count PARAMETER): member-array `f__wf` framing row lists a global SCALAR's cell `loc(GB_gcnt(),0)==loc(member(p,1),q0)`; refused as "not the test of the slot" | `_block_site_frames` (formal cells only) | lint: admit a global scalar cell atom's exact location test (R2) |
| Q1 | a count through a loaded pointer (`*s->np`, `s->tp->top`): "reads a field at a location the lint cannot read"; no type witness | `address_term_problem`, `_leaf_uses` | **scope question for the orchestrator** (below) |

Honest `check` text (local bound) and honest loop text (guarded chain) are lint-clean today.

## 2. Passes today with NO rule having looked (the list that matters)
Silicon verdicts are mutator-ts's runs of `fx/x_*` ("verified" = the planted fault lets a wrong program through).

| fault | today | Silicon | answer |
|---|---|---|---|
| check: `t__N :=` another field, an element, a literal; never assigned | clean | stale: **verified** | R3 |
| check: stale local (second check reuses the first's) | clean | **verified** (`x_stale_local`) | R3 |
| check: the fact reads the heap again beside the local | clean | not run | R3 |
| check: the argument's permission/flag row dropped | clean | flag: **verified** (`x_noflag`) | R3 |
| check: comparison dropped from a row's reach | clean | fails closed (`x_reach_dropped`) | none (reach only widens) |
| check: local assigned late / before the permission row / twice | refused by accident ("not a check's row": the group breaks) | late: fails closed | R3 says it directly, with a test |
| loop: the argument's framing rows dropped | clean | **verified** (`x_loop_noframe`) | R4 |
| loop: the argument's flag line dropped | clean | **verified** (`x_noflag`) | R4 |
| `f__wf`: the argument's framing row dropped | clean | **verified** (`x_noframe`) | limit L1 |
| `f__wf`: ghost of another structure's count, or of the other state | clean | **verified** (`x_oneghost_counts`, `_states`) | limit L2 |
| contract/return row: the count read in the entry state | clean | **verified** (`x_entry_state`) | limit L3 |
| contract: a chain arm reading another location; the dummy of a held count | clean (formal scalar chains never judged) | not run | R5 |

## 3. Rules (default deny, printed forms only; no verdict of today's text changes; corpus stays 0 refused)
The lint cannot tell an argument's read from a binder-free read of `E` in a contract (record 0082 item 8: the same read). So R1, R2, R5 are rules on binder-free reads; R3 and R4 name the argument's rows.

**R1 receivers.** `_binder_free_receiver_ok` admits, in `requires`, `ensures`, `invariant` and a loop row's prior too: `loc(GB_g(), 0)` with `GB_g` a declared global, and a member chain `loc(member(..loc(GB_g(),0).., k), 0)`
with literal `k`. Nothing else (index 0 only; `GB` arrays keep `_block_receiver_ok`).

**R2 framing row, global scalar cell** (F4): in `_block_site_frames`, a disjunct `loc(GB_g(),0)==SLOT` or `SLOT==..` as printed [text] where the method has `g`'s scalar cell row in the ghost's clause kind, field matching. Exact equality only.

**R3 the `check`'s bound local.** In a `check` group (`check_group_lines`; a C `assert` with a quantifier too [text]), every `t__N` declared `Int` or `Bool` that stands on a user-quantifier line:
1. is assigned exactly once in the method, `t__N := L.v_T` or `t__N := (G ? L.v_T : 0|false)`, `L` an admitted binder-free receiver, `T`'s Viper type the local's;
2. the assignment stands directly before the group (only blank lines and the other such assignments between);
3. before it stand `assert perm(L.v_T) > none` and `assert L.d_T` for the same `L` (guarded form as printed [text]);
4. it stands on the fact row; no line of the group reads `L.v_T` or `L.d_T`;
5. it stands nowhere else.
Call rows are not judged: corpus has one Int temporary on a call row's quantifier (`vlibc/negative/string_src_forms_call_defined`, a `strlen` result as actual). Measured: of 1,288 quantifier files of `m3-v0` (18,896 files), only that one has an `Int`/`Bool` temporary on a `forall q0` line, so R3 changes no old verdict.

**R4 loop presence.** For each `invariant` user-quantifier line and each binder-free location `L` it reads outside `old`: between it and the clause before it stands a flag line over `L` (`.. L.d_T : false`), and each framing run (entry
directly before the loop, end of body) holds a `permission` row whose consequent names `L`. Scalar and member alike; this closes part of item 11's "the framing rows and the flag line of a binder-free `p->m` may be missing" (record text:
orchestrator). If the corpus refuses a legal old loop, narrow to lines whose method the map shows the argument in [text].

**R5 one chain, one location.** On a user-quantifier line, a binder-free guarded chain `(T ? L.v_T : (.. : d))` reads ONE location `L` and one field in every arm, `d` is the type's dummy, and two chains over one `L` and field on one line
are the same text. Measure on the corpus first; drop R5 (and list the limit) if the lowering prints a legal chain that differs.

**Limits** (for item 11's list; each needs a must-fail carrier from the test-mutators, shown by planting):
| limit | carrier asked |
|---|---|
| L1 `f__wf`: the argument's framing row dropped | unframed count (`reads(*p)` missing) alone in its function: `permission` (`x_noframe`'s program) |
| L2 `f__wf`: the argument's ghost is another read's, or another state's | two structures' counts, one clause wrong; `pop` with the `pre` value: `postcondition`/`check` |
| L3 contract, call and return rows: the count in the other state (`old` added/dropped) | `push` writing no element but raising `top` (`e1_grow_nowrite`): `postcondition` |
| L4 the same wrong count (other structure's) in every place of a clause; a constant for it | two structures, the claim false for the right one only |
| L5 a row's reach narrowed by a further conjunct | older (item 11) |

## 4. Battery (`lint_mutate.py`, classes `fq-arg-*`), each over a clause with two counts (`p->top`, `q->top`; `p->top`, `gcnt`) and in both orders
`fq-arg-local-src` (other read/literal), `-local-never`, `-local-twice`, `-local-late`, `-local-early`, `-local-stale`, `-fact-heap`, `-perm-row`, `-flag-row`, `-loop-flag`, `-loop-framing`, `-receiver` (index 1, another
`GB`, undeclared), `-arm` (one arm's location), `-dummy`. No class for L1 to L5: each gets one listed-admission test (as `lint_mutate`'s listed ones) so the limit is visible.

## 5. Size and [text]
`lint_viper.py` about 200 lines (R1 20, R2 15, R3 80, R4 60, R5 30); `lint_mutate.py` 100; tests 250; 4 to 5 fixtures in `testdata/fq/arg_*.vpr` (with maps). Phase B about 3 h, then suites in shards on the final file (30 to 50 min).
[text] wait for the lowering: the `t__N` line and its guard form; the argument's rows before it under a guard; the loop's flag line and framing rows (order, prior); the global scalar chain's test form; whether the leaf word is written for
`gs.top` (type from `program_start`'s witness) and for a caller's call row; whether `cerastes_old(cerastes_forall(..))` over a memory-reading argument exists.

## 6. For the orchestrator
- **Q1 (scope).** `il-analyst-v`'s gate admits any `Deref` chain, so `*s->np` and `s->tp->top` would be accepted by both gates and then turn the lint stage red. No §2 consumer names a loaded pointer. I would refuse a count that reads
  through a loaded pointer in the encoder and `check.cpp` (pin, M8), like the pointer argument. Admitting it in the lint instead needs a type witness for the pointee (new lowering word): about 60 more lines.
- **Q2.** F4 is an older false refusal of HEAD's lint (no corpus file has the shape); A1's `gcnt` consumer can meet it. I fix it in phase B unless told otherwise.
