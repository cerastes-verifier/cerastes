# internal/notes — notes for later sessions

One file per session (or group of sessions) that will consume the notes, so that no session starts by reading
what belongs to another (owner, 2026-12-04). Created by the re-plan of 2026-12-04
(`.claude/plans/m4-replan-2-efficiency.md`) from `internal/handoff.md` §3 to §6 and from `plan.md`'s long rows,
moved verbatim; the files before the move are `git show 2bd31a32:internal/handoff.md` and `git show 2bd31a32:plan.md`.

**Who reads what.** A planning session reads its own row's file in full and cites what its plan needs. An
execution session's orchestrator reads a note only where its plan cites it. A session that leaves a note for a
later one appends it to that session's file, with its origin in brackets (session, audit item); it never adds it
to the handoff.

| File | For |
|---|---|
| `m4.5e2.md` | M4.5e2's sessions (the row closed on 2026-12-05; kept for its notes on Parts C and D) |
| `m4.5e1f.md` | M4.5e1f Range call rows |
| `m4.5f1.md` | M4.5f1's session 2 (the row closed on 2026-12-06; kept for its history) |
| `m4.5f.md` | where each note of M4.5f3's old block went (its plan, S14, M4.6, M8) and Part M's input (the unmapped Silicon error); M4.5f2, M4.5f4 and M4.5f5 are done |
| `m4.5e3.md` | M4.5e3 (closed 2026-12-28; quantifiers over structure members, record 0082): what a change of a quantifier's code needs to know |
| `m4.5f3.md` | M4.5f3's notes for its later sessions: Audit B's unread walkers, Part D's page items (contract applications, reserved names, two message and page items), S9's unpinned default |
| `m4.6.md`, `m4.7.md` | M4.6 Chars and strings (rewritten at its planning, 2026-12-15: the facts behind its plan), M4.7 Function pointers (its planned parts closed on 2026-12-23; the input of its sessions 6 and 7, and how it is built, by session; written at its planning: the facts behind its plan; the full reports in `internal/pending/m4.7/planning/`) |
| `s10.md` | S10 Security evaluation and S23 Live pointers in annotations (both planned 2026-12-31: `.claude/plans/s10-security-evaluation.md`): what the plan cites and does not restate |
| `s10-fixes.md` | S10's fix list (2027-01-01): 14 parts over the bug files 0001 to 0018, in order, with holders, traps and the ledgers' totals; read whole by S10 session 2 |
| `m4.8.md` | M4.8 C parity close-out: its full list of internal errors, false alarms and deferred forms |
| `s19.md` | S19 Repairs at calls (closed 2026-12-30; record 0086): what the join of M4.8 needs: the inverse tool, the conflicts, the edits outside its column |
| `m4.8-triage.md` | the triage of `m4.8.md` (2026-12-24, by reading only): each entry done, M4.8, M8, S9 or the owner's to say; what to run again; read it first when M4.8 is planned |
| `m5.md`, `m6-m7.md` | M5.0, M5 (the session designs of 2026-10-20), M6, M7 |
| `m5b.md` | M5b The EDG fork and the pin move (both done, 2026-12-26): the open audit findings with their homes, what the fork's events carry, M8's list of EDG differences, what M5 owes |
| [formalizations.md](formalizations.md) | MF decisions, component triggers U1–U20 and parked work. [Research archive](../pending/formalizations/README.md) · [cerastes bugs](../cerastes_bugs/README.md) |
| `ma.md` | MA, the assembly lane (planned 2026-12-26): its rules beside the critical path, the hooks in shared files, and for each row A1 to A8 the scope, what is trusted, the spikes of its planning (A1 and A2 are planned: each section points at its plan, and section 1 holds what the plannings read); its references are `references.md` section 12 |
| `m8.md` | M8: the known entries, the forms deferred from M4.5e2, M4.5e3 and M4.5e4 (moved by decision 2), known gaps |
| `s13.md` | S13 Deeper automatic folds: done (2026-12-24) but for the joint full check; a pointer to its plan and record |
| `s14.md` | S14 Walks that keep their structure (built, 2026-12-25): where its rule, reports and leftovers are, and what a session that touches the code should know |
| `s15.md` | S15 `const` objects (done 2026-12-30; cut at its close): what later sessions that read constants, addresses or amounts should know |
| `s21.md` | S21 Loop owners: what its session 2 starts from (F3's repair, F5, the join's notes) |
| `s22.md` | S22 Tests for lost checks (beside M5; the owner's 2348, 2026-12-30): the rule, the numbers, what its planning needs first |
| `s9.md` | the Viper lint's open list (S9 as planned before record 0067) |
| `side-sessions.md` | the EDG box session, the vlibc shim session, the claims audit |
| `standard-contracts.md` | C++26 contracts (`pre`, `post`, `contract_assert`) beside the attributes: what g++ 16 and EDG do, measured; Part A is S17 (done 2026-12-24), Part B, reading them in `cerastes verify`, stands beside M6 |
| `vlibc-more.md` | a vlibc session for `<ctype.h>` and `<stdbit.h>` (question 1030, answered (a)), and what the last contracts taught |
| `m4.5.md` | M4.5's design pointers, the port inventory, sizes against estimates (for planners) |
| `standing.md` | notes for any session and notes to act on when the code is next touched |
| `process.md` | operational know-how (the box's lanes, builds and baselines, snapshots, doc pitfalls, tool pitfalls) and the session rules as they stood before 2026-12-04 |
| `owner-review.md` | the answers taken without the owner, for his review (the handoff's owner step 7) |
| `done.md` | `plan.md`'s Done table in full |
| `references.md` | the assessment of the references in `plan.md` (2026-12-04): BRiCk, Krebbers' thesis (CH2O), FloatLib, Vermilion; and of the owner's reference for recursive heap structures (2026-12-06: DiVincenzo's thesis, section 7); the owner's references of 2026-12-08 on fold and unfold synthesis, magic wands and buffers of unknown length, with their survey (section 8; the reports: `internal/pending/m4.5f3/planning/`); the owner's references of 2026-12-17 on Rocq and C++ (Crane, OxCaml's Lean back end, Ramananandro's thesis) and the readings of a Rocq add-in (section 9); Safe C (2026-12-24, section 10); Prusti, Gobra and Nagini by milestone, M5 to M8 (2026-12-24, section 11); the assembly lane's references (section 12); corrections and additions of 2026-12-27 (section 14: BRiCk's operational model, the holes Ramananandro's thesis states, licences, FloatLib, EDG's lowering, Silicon's open reports) |
