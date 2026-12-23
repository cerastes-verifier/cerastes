# test-mutator-f (M4.7 session 2, Part X, last change before Commit 2): the tests of the enumeration sentence

Read first: `$S/briefings/common.md`; record 0076 item 8, the bullet "A handed-out local is refused at its declaration" ((C) and its
sentence on enumerations); `$S/advisor-report-5.md` finding 2; `$S/auditor-report-5.md` issue 2 with its programs `$S/audit-x3/p/q09*.c`,
`q10*.c`; the existing `tests/memory/{,negative/}static_local_ext_leaf_kinds*.c` and `static_local_ext_reject_*.c` for the style. Role
`test-mutator-f`: report `$S/test-mutator-f-report-1.md`, scratch `$S/test-mutator-f/`. Your files: new files under `tests/memory/` and the
`leaf_kinds` pair (another agent, test-mutator-e, edits other tests there: touch nothing else). **Commit 2 waits: aim at 25 minutes.**
1. From the rule, before any run: `rejected cerastes-unsupported_declaration` for a handed-out `enum` local (fixed underlying type in both
   modes; a plain C `enum` too) beside a declared-only `int *` output (or `unsigned`, whichever is the compatible type), directly and
   through a load, and for a handed-out structure with an `enum` leaf beside a declared-only `int *`; the must-verify twin where nobody hands
   the local out. Names `static_local_ext_reject_enum_*`, `static_local_ext_enum_not_handed_out*`.
2. `leaf_kinds` holds an `enum` leaf: under the new sentence it may be refused; split it so that each part still pins its leaf cover (the
   enumeration's by an output of the enumeration's own type, in a unit with no `int` output). No unit with a `static` array of scalars
   beside a `static` structure (the lint).
3. When il-analyst-e's build is in ($S/il-analyst-e-report-1.md exists, or `build/cerastes` refuses q10): run each file singly in both
   modes with W's build/cerastes (1 run at a time), compile the native-ok ones, `--check-headers`, and lint their regenerated Viper
   (CERASTES_JOBS=1). Report 1.
