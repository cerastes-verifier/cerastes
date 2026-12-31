// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L18
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_own_namespace_class.cpp
// Pins: record 0084 C9 (i) (unsound): a class that a verified file defines in a namespace of the library's under a qualified name finds that namespace's names unqualified, so the lists in it are judged. `<iosfwd>` only declares `std::ios_base`. The front end reads `noexcept(abs(1))` as false, g++ and clang++ as true: `a` has 4 elements for one and 1 for the others, and without the rule `x.a[3] = 1` verified.
#include <iosfwd>
#include <type_traits>
#include <cerastes.h>
extern "C" int abs(int);
struct SC { const int c; };
typedef std::remove_const_t<int> earlier;
typedef std::remove_const_t<char> earlier2;

struct std::ios_base
{
    // The front end makes one instance of `remove_const_t` for both of these and the typedefs above.
    char a[sizeof(remove_const_t<conditional_t<noexcept(abs(1)), char, int>>)];  // <- here
    remove_const_t<common_type_t<is_trivial<SC>, true_type, char>> b;            // <- here
};

int f()
    CERASTES_ENSURES(r, r == 1)
{
    std::ios_base x;
    x.a[3] = 1;
    return x.a[3];
}
