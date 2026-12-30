// expect: error postcondition @ L30
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// twin: tests/scalar/template_list_using_declarators.cpp
// Pins: record 0084 C9 (i): the size of the class that the accepted list builds, with the enumerators that the using-declaration brings, is that of the compilers.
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
using decltype(get(Cfg { .k = 1 }))::square, decltype(get(Cfg { .k = 2 }))::circle, __gnu_debug::_Equal_to;
struct mine { char a[sizeof(_Equal_to<int>) + (int)square + (int)circle]; };
}

int of_the_size()
    CERASTES_ENSURES(r, r == 9)
{
    return (int)sizeof(q::mine);  // <- here
}
