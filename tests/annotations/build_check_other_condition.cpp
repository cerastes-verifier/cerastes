// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6 (Audit B): a group on a condition that does not name `__CERASTES__` keeps the exemption; a program for two platforms keeps the other library's line in a header that the other branch includes.
#include <cstddef>
#include <cerastes.h>

#ifdef __linux__
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#else
#include "headers/build_check_other_platform.h"
#endif

int f(int n)
    CERASTES_REQUIRES(n >= 0 && n < 100)
    CERASTES_ENSURES(r, r == n + 1)
{
    return n + 1;
}

int main() CERASTES_ENSURES(r, r == 0) { return f(1) == 2 ? 0 : 1; }
