// expect: rejected cerastes-unsupported_expression @ L16
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_own_namespace_class.cpp
// Pins: record 0084 C9 (i) (unsound): the same class defined behind an alias of the namespace (`namespace st = std;`): no token says `std` at the definition, so the back end takes the namespace from the class's scope.
#include <iosfwd>
#include <type_traits>
#include <cerastes.h>
extern "C" int abs(int);
typedef std::remove_const_t<int> earlier;
typedef std::remove_const_t<char> earlier2;
namespace st = std;

class st::ios_base
{
public:
    char a[sizeof(remove_const_t<conditional_t<noexcept(abs(1)), char, int>>)];  // <- here
};

int f()
    CERASTES_ENSURES(r, r == 1)
{
    std::ios_base x;
    x.a[3] = 1;
    return x.a[3];
}
