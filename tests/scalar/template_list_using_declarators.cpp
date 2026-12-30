// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: record 0084 C9 (i): a using-declaration whose declarators hold a `decltype` with an `=` inside brackets is read to its end, and a list of a type alone behind the name of a later declarator is accepted. The twins are negative/template_list_using_declarators_braces.cpp and _parens.cpp (a computed list) and negative/template_list_using_declarators_wrong.cpp (other values).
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
    CERASTES_ENSURES(r, r == 12)
{
    return (int)sizeof(q::mine);
}
