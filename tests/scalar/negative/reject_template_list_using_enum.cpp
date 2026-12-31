// expect: rejected cerastes-unsupported_expression @ L16
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_scoped_enumerators.cpp
// Pins: record 0084 C9 (ii): a `using enum` of the enumeration, anywhere in a verified file, brings the enumerator where the name is looked up, so it refuses the list at file scope too.
#include <cerastes.h>
#include <vector>

enum class Shape { circle };
struct circle { int r; };

namespace other
{
using enum Shape;
}

typedef std::vector<circle> Circles;  // <- here

int f()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(Circles*);
}
