// expect: rejected cerastes-unsupported_expression @ L16
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_scoped_enumerators.cpp
// Pins: record 0084 C9 (ii): a using-declaration of one enumerator of a scoped enumeration refuses a list that names a class of the same name, as `using enum` does.
#include <cerastes.h>
#include <vector>

enum class Shape { circle };
struct circle { int r; };

namespace other
{
using Shape::circle;
}

typedef std::vector<circle> Circles;  // <- here

int f()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(Circles*);
}
