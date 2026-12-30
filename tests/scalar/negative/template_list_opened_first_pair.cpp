// expect: rejected cerastes-unsupported_expression @ L16
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// twin: tests/scalar/template_list_opened_first.cpp
// Pins: record 0084 C9 (i) (unsound, older, in `main`): a namespace is the library's if anything in it is declared outside the verified files, so one that the program opens in front of the header is still the library's. The class is wrapped in `std::pair`, whose size record 0083 item 7 reads: the list inside its member decides the pair's size, and without the rule the program verified it as 5, and the compilers give 2.
namespace __gnu_debug { struct fwd; }
#include <utility>
#include <type_traits>
#include <debug/safe_sequence.h>
#include <cerastes.h>
extern "C" int abs(int);
int pick(char (*)[1]);
char pick(char (*)[2]);
typedef __gnu_debug::_Equal_to<int> earlier; typedef __gnu_debug::_Equal_to<char> earlier2;

struct __gnu_debug::fwd { char a[sizeof(_Equal_to<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; };  // <- here

int f()
    CERASTES_ENSURES(r, r == 5)
{
    return (int)sizeof(std::pair<__gnu_debug::fwd, char>);
}
