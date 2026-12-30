// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// Pins: record 0084 C9 (ii): an enumerator of a scoped enumeration is found only behind its enumeration, so it does not refuse a list that names a class of the same name, at file scope and in a namespace. The twins are negative/template_list_scoped_enumerators_wrong.cpp (other values) and negative/reject_template_list_scoped_enumerator.cpp (where the name can find the enumerator).
#include <cerastes.h>
#include <type_traits>
#include <vector>

enum class Shape { circle, square };
struct circle { int r; int s; };
typedef std::vector<circle> Circles;
typedef std::remove_const_t<circle> Circle;

namespace geo
{
enum struct Kind { square, point };
struct square { long a; long b; };
struct point { char x[3]; };
typedef std::vector<square> Squares;
typedef std::remove_const_t<square> Square;
typedef std::remove_const_t<point> Point;
}

int of_the_classes()
    CERASTES_ENSURES(r, r == 3168)
{
    return (int)sizeof(Circle) * 1 + (int)sizeof(geo::Square) * 10 + (int)sizeof(geo::Point) * 1000;
}

int of_the_pointers()
    CERASTES_ENSURES(r, r == 16)
{
    return (int)(sizeof(Circles*) + sizeof(geo::Squares*));
}

// The enumerators are still read behind their enumerations.
int of_the_enumerators()
    CERASTES_ENSURES(r, r == 1)
{
    return (int)Shape::square + (int)geo::Kind::square;
}
