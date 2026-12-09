# Audit PL (M4.5f5 session 3): the lint's Part P rules (SNAP 50b6d599 scripts against e3ce20d3)
(saved by the orchestrator from the auditor's hand-back, in substance; mutants and probes in
/tmp/claude-1000/s/204128943183/scratchpad/audit-pl/)

## Verdict
Not acceptable as it stands: two blocking holes in the predicate-body rule (hand-written Viper passes the snapshot lint
and its token check, Silicon verifies it, and the encoder reports `leak` on the C program it reads as; the base lint
refuses every file with a payload entry, so both holes are this round's). The briefing's other weakenings are refused.

## Issues
1. Blocking: a payload entry is admitted over a field type that is a link type of the file (lint_viper.py:5655-5665
   ties an entry to its pointer leaf and member count only; link_table_problem (:5404-5421) builds its table from
   units alone). Same predicate: probe/t2/shallow.vpr (p1's real output for a list with a record payload, struct_1_rec
   renamed struct_0_node): lint clean, Silicon verifies; the C program it reads as (probe/tree.c) gives a leak through
   p1. Across predicates: probe2/t/cross.vpr likewise (cross_true.c: leak). Fix: a payload entry's field type must be
   the field type of no unit of any PL_ predicate of the file (file-wide). Cost on real output: none (114 entries).
2. Blocking: a payload clause may hold a nested unit (a payload structure with an owning member, M8): lint_viper.py:5452
   passes the file's predicates to the user-predicate reader, which admits one nested unit; pred_shape_of reads
   top-level conjuncts only. mut/N13_payload_holds_nested_unit.vpr: lint clean, Silicon verifies; M13 lint clean.
   Fix: pass no predicates at :5452, or refuse any predicate name inside a clause (none of the 114 real entries names
   one).
3. Should fix before any commit: scripts/test_lint_viper.py holds a second copy of 22,973 lines (snapshot lines
   27487-50459 byte-identical to base 4504-27476; `class PayloadTests` at 27477 over HeapViewTests' body; the real
   class at 50460); 140 classes defined twice (Python binds the later); SelfTestHygieneTests does not check a class
   defined twice in a module. The main worktree's copy too (2 `class PayloadTests`, 50,715 lines).
4. Should fix: the twin "a member that is a link" (test_lint_viper.py:50653-50659) is refused only by "each member
   once"; four PayloadTests assertions assert no fragment (:50666 among them).
5. Note: two entries of one field type with two cell layouts in one predicate lint clean (Q1; M09, M10): Silicon's
   resolver refuses M09 and Q1 (undeclared field): fail closed; a cheap tie: entries of one field type have one clause.
6. Note (pre-existing class, S9): dropping a structure payload's entry whole lints clean (6 of 135 mutants on real
   output; the base admits 3).
7. Note: a payload structure with plain pointer members has no test (p1 builds it; shallow.c accepted, lints clean,
   verifies).

## Reproduced / not run
The 12 payload fixtures and 4 regroupings clean; the 88 regenerated files clean (text rules); the base lint refuses
every file with a payload entry; the 57 older predicate fixtures identical; 129 of 135 mutants of real output refused.
Not run: the lint's suites, check-headers, the 13 weakening kills, old vs new over the 382 base files, the token check
over the 88 files.
