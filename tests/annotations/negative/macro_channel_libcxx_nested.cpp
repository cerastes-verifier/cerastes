// expect: rejected cerastes-program_macro_in_system_file @ L9
// mode: c++20; platform: linux
// twin: tests/annotations/macro_channel_libcxx_nested_ok.cpp
// verify-options: --stdlib=libc++
// Pins: 0011 item 4 (question 624; Audit M item 5 (f)): `_LIBCPP_HARDENING_MODE` (a feature macro: exempt where libc++ reads it in a directive) set to the debug mode, and `_LIBCPP_VERBOSE_ABORT(...)` defined as a call of the program's function: libc++'s <__assertion_handler> names the second in the replacement list of its assertion macro, which <vector> then expands inside libc++'s code, so the program's macro rewrites libc++'s hardening abort. The feature macro stays accepted; the refusal is at the second `#define`, once. Linux: the pinned libc++'s text. The twin is macro_channel_libcxx_nested_ok.cpp. Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" (question 624) and Audit M item 5 ((f)), before any run on frozen/m2: refused at the line marked, once, with `program_macro_in_system_file`. Tied to libc++ (record 0083 item 9): `_LIBCPP_HARDENING_MODE` and `_LIBCPP_VERBOSE_ABORT` are libc++'s.
#include <cerastes.h>
void evil();
#define _LIBCPP_HARDENING_MODE _LIBCPP_HARDENING_MODE_DEBUG
#define _LIBCPP_VERBOSE_ABORT(...) evil()  // <- here
#include <vector>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
