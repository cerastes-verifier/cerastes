// expect: rejected cerastes-unsupported_expression @ L12
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_own_namespace_class.cpp
// Pins: record 0084 C9 (i) with record 0083 item 7 (unsound): where the size of a library class is a value, the unjudged list in `struct std::ios_base` gave a wrong size: verified as 4, and g++ says 8 (clang++ 4).
#include <utility>
#include <type_traits>
#include <iosfwd>
#include <cerastes.h>
struct SC { const int c; };
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6; typedef std::remove_const_t<char> e7;

struct std::ios_base { char a[sizeof(pair<short, common_type_t<is_trivial<SC>, true_type, char>>)]; };  // <- here

int f()
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(std::ios_base);
}
