// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L34
// mode: c++20; platform: linux
// twin: tests/scalar/library_class_size_libstdcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 7 (a), (b): a `decltype(e)` that the program writes picks its type by the library's overloads, which no row of the check stands behind: the size and alignment of such a class stay refused, through an alias and a reference too.
#include <cerastes.h>
#include <string>
#include <utility>

int of_a_declval() CERASTES_ENSURES(r, r == 32)
{ return (int)sizeof(decltype(std::declval<std::string>())); }  // <- here

using Made = decltype(std::string());

int of_a_construction()
    CERASTES_ENSURES(r, r == 32)
{ return (int)sizeof(Made); }  // <- here

using Returned = decltype(std::declval<std::string>());

int alignment_through_an_alias()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)
        alignof(Returned);  // <- here
}

int alignment_of_a_reference()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)alignof(decltype(*(std::string*)nullptr));  // <- here
}
