// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libc++
// Pins: record 0083 item 6: the check of libc++. `platform: linux`: the major is that of the pinned toolchain's libc++.
#include <cstddef>
#include <cerastes.h>

CERASTES_BUILT_WITH_LIBCXX(21);

int f(int n)
    CERASTES_REQUIRES(n >= 0 && n < 100)
    CERASTES_ENSURES(r, r == n + 1)
{
    return n + 1;
}

int main() CERASTES_ENSURES(r, r == 0) { return f(1) == 2 ? 0 : 1; }
