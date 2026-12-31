// expect: rejected cerastes-unsupported_expression @ L24
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// twin: tests/scalar/template_list_using_declarators.cpp
// Pins: record 0084 C9 (i) (unsound, older, in `main`): every declarator of a using-declaration is read, also behind an `=` in a braced initializer inside brackets, so the name of the second one is found unqualified and its list is judged. Without the rule the program verified `sizeof` as 4, and the compilers give 1.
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
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(q::mine);
}
