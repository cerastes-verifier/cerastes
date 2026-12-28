# test-mutator (fourth instance), report 9: the #line run, all of c2, and Audit X4's tests
## frozen/x5
header_name_build_line_*: 9 passed; --stdlib=libc++ 5 passed, 2 skipped (tied). No pre-registered line changed.
All of c2-files.txt (70 then): 108 passed, 0 failed; libc++: 42 passed, 0 failed, 8 skipped. --check-headers ok.
## Audit X4: 9 files added, c2-files.txt now 79 (these: S/test-mutator4/x4-files.txt); NOT yet run with F's fix
tests/scalar/noreturn_gnu_type_audit4_*. With frozen/x5: 10 results pass, 3 fail as expected (d1, d5, u11 still VERIFY).
Must fail: d1, d5, u11 (template argument); sizeof (name directly under it; only (8) refuses it).
Pins of older rules, same tag, one error each: noexcept_operand, typeid, requires (each refused first without (8)).
Verified (+_wrong): comparisons beside `int err` with <err.h>. Compilers d1, d5, u11: g++-16/g++ 0, clang++-21 1.
