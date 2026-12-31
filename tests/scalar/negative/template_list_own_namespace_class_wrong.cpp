// expect: error postcondition @ L27
// expect: error postcondition @ L34
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_own_namespace_class.cpp
// Pins: record 0084 C9 (i): the values of the positive file are the ones it claims and no others.
#include <cerastes.h>
#include <list>
#include <type_traits>

namespace app
{
struct K;
typedef long word;
}

struct app::K
{
    std::remove_const_t<int> v;
    std::remove_const_t<word> w;
};


bool below(int list, int n)
    CERASTES_ENSURES(r, r == (list < n))
{
    // True for `list < n` with `n <= 0` too: the claim above does not hold.
    return list < n && n > 0;  // <- here
}

int of_the_fields()
    CERASTES_ENSURES(r, r == 8)
{
    app::K k{3, 4};
    return k.v + (int)k.w;  // <- here
}
