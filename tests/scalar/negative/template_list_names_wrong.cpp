// expect: error postcondition @ L27
// expect: error postcondition @ L33
// expect: error postcondition @ L39
// expect: error postcondition @ L45
// expect: error postcondition @ L51
// expect: error postcondition @ L57
// expect: error postcondition @ L63
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_names.cpp
// Pins: record 0084 C9 (ii): the values of the accepted arguments are the ones claimed by the positive and no others.
#include <cerastes.h>
#include <functional>
#include <string>
#include <type_traits>
#include <vector>

struct data { int v; };

namespace app
{
struct Node { int v; };
}

int of_parameter_names()
    CERASTES_ENSURES(r, r == 32)
{
    return (int)sizeof(std::function<int(int count, const char* s)>*);  // <- here
}

int of_a_reference_parameter()
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(std::function<void(const std::string&)>*);  // <- here
}

int of_an_ellipsis()
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(std::function<int(const char*, ...)>*);  // <- here
}

int of_a_const_signature()
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(std::function<void() const&>*);  // <- here
}

int of_a_function_pointer()
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(std::remove_const_t<void (*)(int)>);  // <- here
}

int of_a_member_pointer()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(std::remove_const_t<int (app::Node::*)(int) const>);  // <- here
}

int of_a_class_named_like_a_constant()
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(std::add_pointer_t<std::vector<data>>);  // <- here
}
