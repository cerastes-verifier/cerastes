// expect: rejected cerastes-unsupported_expression @ L24
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// twin: tests/scalar/template_list_using_declarators.cpp
// Pins: record 0084 C9 (i) (unsound, older, in `main`): the class with a computed list behind a name that a using-declaration with an `=` inside brackets brings, wrapped in `std::pair`: without the rule the program verified it as 5, and the compilers give 2.
#include <utility>
#include <type_traits>
#include <debug/safe_sequence.h>
#include <cerastes.h>
extern "C" int abs(int);
int pick(char (*)[1]);
char pick(char (*)[2]);
typedef __gnu_debug::_Equal_to<int> earlier; typedef __gnu_debug::_Equal_to<char> earlier2;

enum class Shape { square = 3, circle = 5 };
struct Cfg { int k; };
Shape get(Cfg c);
Shape at(int k);
int k;

namespace q
{
using decltype(get(Cfg { .k = 1 }))::square, __gnu_debug::_Equal_to;
struct mine { char a[sizeof(_Equal_to<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; };  // <- here
}

int f()
    CERASTES_ENSURES(r, r == 5)
{
    return (int)sizeof(std::pair<q::mine, char>);
}
