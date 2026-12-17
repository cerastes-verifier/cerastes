// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// Pins: 0011 item 4 (question 624; Audit M item 5 (f)): the same program as macro_channel_libcxx_nested.cpp without the `_LIBCPP_VERBOSE_ABORT` definition: the hardening mode alone is a feature macro libc++ reads in directives. The program verifies. Its twin is the rejected pin negative/macro_channel_libcxx_nested.cpp
// Pre-registered from record 0011 item 4's sub-item and Audit M item 5 ((f)), before any run on frozen/m2: verifies (the macro is not live where a trusted file expands it)
#include <cerastes.h>
void evil();
#define _LIBCPP_HARDENING_MODE _LIBCPP_HARDENING_MODE_DEBUG
#include <vector>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
