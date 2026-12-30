// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: record 0084 C9 (i): a namespace of the library's that the program opens in front of the header stays the library's and its lists are judged, and a list of a type alone is accepted there, under a qualified name, in the namespace opened again and behind a using-directive. The twins are negative/template_list_opened_first_qualified.cpp, _reopened.cpp and _directive.cpp (a computed list at the same places) and negative/template_list_opened_first_wrong.cpp (other values).
namespace __gnu_debug { struct fwd; struct fwd2; }
#include <debug/safe_sequence.h>
#include <cerastes.h>

struct __gnu_debug::fwd { char a[sizeof(_Equal_to<int>)]; };

namespace __gnu_debug { struct fwd2 { char a[sizeof(_Equal_to<char>) + 1]; }; }

using namespace __gnu_debug;
struct box { char a[sizeof(_Equal_to<long>) + 2]; };

int of_the_sizes()
    CERASTES_ENSURES(r, r == 1024)
{
    return (int)sizeof(__gnu_debug::fwd) + 10 * (int)sizeof(__gnu_debug::fwd2) + 100 * (int)sizeof(box);
}
