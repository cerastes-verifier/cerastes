// expect: rejected cerastes-unsupported_expression @ L16
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// twin: tests/scalar/template_list_opened_first.cpp
// Pins: record 0084 C9 (i) (unsound, older, in `main`): a namespace is the library's if anything in it is declared outside the verified files, so one that the program opens in front of the header is still the library's. Here the class is then defined under a qualified name, where `_Equal_to` is found unqualified. The front end reads `noexcept(abs(0))` as false and g++ and clang++ as true: without the rule the program verified `sizeof` as 4, and the compilers give 1.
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
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(__gnu_debug::fwd);
}
