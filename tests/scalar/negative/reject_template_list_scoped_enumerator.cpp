// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L26
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_scoped_enumerators.cpp
// Pins: record 0084 C9 (ii), and its price: inside a function, or a declaration that has a `(`, an enumerator of a scoped enumeration refuses a list that names a class of the same name, since a `using enum` there could bring it: write `struct circle`.
#include <cerastes.h>
#include <vector>

enum class Shape { circle };
struct circle { int r; };

int in_a_body()
    CERASTES_ENSURES(r, r == 8)
{
    typedef std::vector<circle> Local;  // <- here
    return (int)sizeof(Local*);
}

int in_a_cast()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(std::vector<circle>*);  // <- here
}

typedef void (*Callback)(std::vector<circle>*);  // <- here
