_LIBCPP_ABI_NO_RANDOM_DEVICE_COMPATIBILITY_LAYOUT added (libc++ now 28): include/cerastes.h, src/driver/cxx_library.cpp, scripts/test_build_check.py PINNED; not committed.
Build: no warnings. format.sh --check: 192 files conform.
--selftest: 6282 checks passed (was 6279, +3). test_build_check.py: 20 OK, 1 skipped. test_compiler_option.py: 23 OK.
build_check tests of tests/annotations (+ negative): 71 passed, 0 failed.
Probe (a): plain compiles; with -D of the switch it fails on the line's static assert, naming the switch.
Probe (b): -D_LIBCPP_ABI_FORCE_MICROSOFT passes the line (clang++-21 -fsyntax-only, exit 0, no diagnostic).
