# edg-backend-e, report 3: the probe rows at the tip 9a224d16f2 (cerastes 6be6ba957d)

[R] read or run in this session; [I] inferred. Lists: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/edg-backend-e/lists/ (tip-row*-*.txt and .diff, tip-row*-probe-classes.txt, row*-rejections.log, rowPcA-rejection-files.txt). Probe patch as run: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/edg-backend-e/scripts/probe-as-run.diff.

## The event log
**Path:** /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/edg-backend-e/out/evlog-log/<step>/ (670 MB). Steps: regen/ (17220 files: every verified and error test, tests/long and the doc examples included, per mode), rejections/ (6031: the rejected and front-end tests of the negative directories), extra/ (161: the other rejected and front-end runs), probes/<group__...__file>/ev-* (1837 programs; one directory per program). A file exists only for a run that reaches the back end (EDG reported no error). One file per run: ev-XXXXXX. It was made by a run with no refusal (CERASTES_PROBE unset): its .vpr, rejection record and probe outputs are identical to the plain tip's [R], so logging perturbs nothing.
Tab-separated lines. **pos8** = file, line, seq, column, orig_seq, orig_column, the front end's system flag (0/1), class. **class**: verified | vlibc (vlibc's include/) | vlibc-src | cerastes.h | system | none (no position) | walk (the walker's runs). "verified" excludes vlibc and cerastes.h here.
- `F <primary source as named to the front end> <verify|walk>` (tests: repository path; probes: file name, the directory says which). The mode (c23, c++20) is not written.
- `A <family> <namespace> <name> <attribute kind> pos8`: every attribute entry of the IL.
- `E <index> <event kind> <family|-1> <namespace> <name> pos8 <has_entry 0/1> <number of chain members>`: one per front-end event. has_entry: some IL entry has the same name (__x__ read as x) at the same seq, column, orig_seq, orig_column.
- `M <event index> <member index, 0 outermost> <macro name> pos8(invocation) pos8(definition)`: a definition of class "none" (file "-") is the command line's or the front end's.
- `K <why> <family> <namespace> <name> <attribute kind> pos8`: every entry the encoder's check_attributes looked at. why: cerastes (registered), empty, noreturn, allowed, rejected, skipped_system (entry not in a verified file), skipped_unplaced. **Accepted in rule (b)'s sense: cerastes, noreturn, allowed.** The same entry appears once per call: dedupe. K lines exist only when the encoder ran (no annotation-check report) and may stop early in a rejected run.
- Numbers: event kind 0 __COUNTER__, 1 pragma operator, 2 __pragma, 3 unregistered attribute. family (il_def.h:2849): 0 internal, 1 std, 2 gnu, 3 declspec, 4 alignas, 5 has_attribute. attribute kind: an_attribute_kind (il_def.h ~2900).
Totals [R]: event kinds in regen 3: 1096411, 1: 22046, no 0; K there: allowed 2303, noreturn 102, cerastes 368291, rejected 0, skipped_system 1740719. rejections: rejected 45.

## What each row changes over the corpus [R], against the plain tip
| | rowPcA (rehearsal's Pc and A) | rowQ (RAF_FIRST_DECLARATION: predicate, pure) | rowT (RAF_INCOMPLETE_PLACE_OPERANDS: requires, ensures, decreases) |
|---|---|---|---|
| .vpr (17220) | identical | identical | identical |
| rejections record and raw texts (6402 runs) | 43 runs in 26 files, the rehearsal's set: Pc on 21 pp_* files, A on 5 (lemma_reject_local_attribute_alignas.c, reject_attribute.cpp, reject_fallthrough_clang.c, reject_label_attribute.c, _unrecognized.c) | none | 1 run: annotations/negative/fn_type_contract_owns_incomplete.c (c23): frontend-error incomplete_type_not_allowed @ L12 -> accepted (745's flip, Commit 2) |
| other rejected runs (189) | none | none | none |
| walker listing (12982) | none | none | that one file |
| probes (2384) | 64, all refused at both; new report edg::r_* test attributes, using_if_exists (2), one preprocessing event from CERASTES_REQUIRES | 1: s1b/audit-1010/w1.c, refused at both (EDG #1846 instead of cerastes-pure_returns_void) | s1/fork-asks/orch/inc1.c, inc2.c: #70 gone, the front end accepts ("nothing to verify"); c6.c only the known timeout race |
| new refusal of a verified or error test | none | none | none |

No test or page beyond these. No expect: line beyond Commit 2's known one.

## Notes
- Rows ran with no Silicon (java = /bin/false). Their regen logs list about 210-240 "MISSING": the known race (/bin/false ends before the 0 s limit, another message); every .vpr is there and identical [R: vprdiff].
- Each row had one probe time limit (audit-pa/internal_CC_2719.c), as at both builds.
- The machine was shared with the auditor and il-analyst-2 (load up to 45); no other timeout [R].
- Not run: Silicon, lint, full check.
- Lane: build/override is the probe build; the frozen copies are untouched.
