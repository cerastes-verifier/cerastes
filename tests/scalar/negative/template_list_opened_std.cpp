// expect: rejected cerastes-unsupported_expression @ L11
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_everyday.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0084 C9 (i) (Audit X, unsound): a namespace that a library header declares is opened by every word between `namespace` and its `{`, an attribute included, so that the unqualified names inside are judged. This program verified as 1 and is 4 for the compilers.
#include <cerastes.h>
#include <type_traits>
extern "C" int abs(int);
typedef std::remove_const_t<int> earlier;
typedef std::remove_const_t<char> earlier2;
namespace [[]] std { typedef remove_const_t<conditional_t<noexcept(abs(1)), int, char>> T; }  // <- here

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
    return (int)sizeof(std::T);
}
