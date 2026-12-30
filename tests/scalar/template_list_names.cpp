// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// Pins: record 0084 C9 (ii): ordinary arguments are accepted: a signature with parameter names, `...` or a reference parameter, a function pointer, a pointer to a member function, and a class of the program that is named like a constant of the library (`data`). The twin claims other values.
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
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(std::function<int(int count, const char* s)>*);
}

int of_a_reference_parameter()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(std::function<void(const std::string&)>*);
}

int of_an_ellipsis()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(std::function<int(const char*, ...)>*);
}

int of_a_const_signature()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(std::function<void() const&>*);
}

int of_a_function_pointer()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(std::remove_const_t<void (*)(int)>);
}

int of_a_member_pointer()
    CERASTES_ENSURES(r, r == 16)
{
    return (int)sizeof(std::remove_const_t<int (app::Node::*)(int) const>);
}

int of_a_class_named_like_a_constant()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(std::add_pointer_t<std::vector<data>>);
}
