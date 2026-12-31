// expect: error postcondition @ L29
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, twin: the postcondition fails beside the accepted checks.
#include <cstddef>
#include <cerastes.h>
#include "../headers/build_check_line.h"

CERASTES_BUILT_WITH_LIBSTDCXX(16);
	CERASTES_BUILT_WITH_LIBSTDCXX(16);
/* é 中文 */ CERASTES_BUILT_WITH_LIBSTDCXX(16);
CERASTES_BUILT_WITH_LIBSTDCXX ( 16 /* the major */ ) ;
CERASTES_BUILT_WITH_LIBSTDCXX(16\
);
CERASTES_BUILT_WITH_LIBSTDCXX(
    16 // the major
);
CERASTES_BUILT_WITH_LIBSTDCXX(16); CERASTES_BUILT_WITH_LIBSTDCXX(16);
namespace checks {
CERASTES_BUILT_WITH_LIBSTDCXX(16);
}

int f(int n)
    CERASTES_REQUIRES(n >= 0 && n < 100)
    CERASTES_ENSURES(r, r == n + 1)
{
    CERASTES_BUILT_WITH_LIBSTDCXX(16);
    return n + 2;
}

int main() CERASTES_ENSURES(r, r == 0) { return f(1) == 2 ? 0 : 1; }
