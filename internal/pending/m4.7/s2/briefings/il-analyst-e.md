# il-analyst-e (M4.7 session 2, Part X, last change before Commit 2): an enumeration and its integer type in rule (C)

Read first: `$S/briefings/common.md`; record 0076 item 8, the bullet "A handed-out local is refused at its declaration" (its (C) and the
sentence in bold on enumerations: the rule); `$S/advisor-report-5.md` finding 2; `src/vir/vir.cpp` about 3855-4125 (`has_sub_object` at
3968, `static_unclear_output`, used at 4083) and `src/vir/vir.h` 160-195 (type equality). Role `il-analyst-e`: report
`$S/il-analyst-e-report-1.md`, scratch `$S/il-analyst-e/`. Your files: `src/vir/*`, `src/viper/selftest_cases75.inc`. 1 verifier run.
**Commit 2 waits for this: aim at 25 minutes.**
1. The type test of (C) alone (what decides "the pointee type of an output is the type of the local or of a sub-object of it")
   reads an enumeration and an integer type of the same width as one type (either direction, at any pointer depth, elements and
   members included; signedness: C lets the enumeration's own compatible or underlying type convert silently, the VIR may not say
   which, so go by width: wider is fail closed). Such a match is never "listed" by the cover, so the handed-out local is refused.
   `Type::==`, `cov_of`, "handed out", (A) and (B) are untouched: this change can only refuse more.
2. `check.cpp` follows by the shared helper: a self-test rejection case for the direct output, one for a loaded one, one for a structure
   with an `enum` leaf beside an `int *` output, and an acceptance where nobody hands the local out.
3. Your check: `$S/audit-x3/p/q09_enum_fixed_this_unit.c`, `q10_enum_fixed_direct.c`, `q09u_enum_plain_this_unit.c`: refused
   (`unsupported_declaration`) by the hook, both modes; the VIR self-test, 0 problems, the files of `$S/base/st` identical;
   `format.sh --check`; the regenerated Viper of tests/memory/{,negative/}static_local_ext_* and fnptr_ext_* against `$S/x3/vpr`: identical but
   for the files the rule now refuses (list them: `static_local_ext_leaf_kinds*` may be among them).
