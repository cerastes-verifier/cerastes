// expect: error postcondition @ L24
// expect: error postcondition @ L30
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_scoped_enumerators.cpp
// Pins: record 0084 C9 (ii): the class that an accepted list names is the program's class, with the size the compilers give it, not the enumerator of the same name.
#include <cerastes.h>
#include <type_traits>
#include <vector>

enum class Shape { circle, square };
struct circle { int r; int s; };
typedef std::remove_const_t<circle> Circle;

namespace geo
{
enum struct Kind { square, point };
struct square { long a; long b; };
typedef std::remove_const_t<square> Square;
}

int of_a_class()
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(Circle);  // <- here
}

int of_a_class_in_a_namespace()
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(geo::Square);  // <- here
}
