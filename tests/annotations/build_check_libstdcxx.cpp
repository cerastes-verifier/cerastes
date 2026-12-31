// expect: verified
// expect: native-ok
// mode: c++20
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6: the build's check of the library that the run reads is accepted wherever the text holds the name and one decimal number: after a tab, after characters of more than one byte, with blanks, comments and a spliced line inside the parentheses, over several lines, twice on a line, in a namespace, in a body, and as the first line of a header of the program that begins with a byte order mark.
#include <cstddef>
#include <cerastes.h>
#include "headers/build_check_line.h"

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
    return n + 1;
}

int main() CERASTES_ENSURES(r, r == 0) { return f(1) == 2 ? 0 : 1; }
