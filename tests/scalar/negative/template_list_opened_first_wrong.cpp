// expect: error postcondition @ L20
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// twin: tests/scalar/template_list_opened_first.cpp
// Pins: record 0084 C9 (i): the sizes of the classes that the accepted lists build are those of the compilers, `_Equal_to<T>` holding a `T`, and not 1, 2 and 3 as for empty classes.
namespace __gnu_debug { struct fwd; struct fwd2; }
#include <debug/safe_sequence.h>
#include <cerastes.h>

struct __gnu_debug::fwd { char a[sizeof(_Equal_to<int>)]; };

namespace __gnu_debug { struct fwd2 { char a[sizeof(_Equal_to<char>) + 1]; }; }

using namespace __gnu_debug;
struct box { char a[sizeof(_Equal_to<long>) + 2]; };

int of_the_sizes()
    CERASTES_ENSURES(r, r == 321)
{
    return (int)sizeof(__gnu_debug::fwd) + 10 * (int)sizeof(__gnu_debug::fwd2) + 100 * (int)sizeof(box);  // <- here
}
