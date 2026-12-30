// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L31
// mode: c++20; platform: linux
// twin: tests/scalar/library_class_size_optional_libstdcxx.cpp
// verify-options: --stdlib=libc++
// Pins: record 0083 item 7 (f): two subobjects of one empty type have two addresses, and the front end does not look into a union for this: libc++ nests them in `optional` of an `optional`, a `variant` or a pair of an `optional`, where clang gives 4 for the first and the front end 3. Over libstdc++ all give 3 (library_class_size_optional_libstdcxx.cpp).
#include <cerastes.h>
#include <optional>
#include <utility>
#include <variant>

using Twice = std::optional<std::optional<char>>;

int an_optional_of_an_optional()
    CERASTES_ENSURES(r, r == 3)
{ return (int)sizeof(Twice); }  // <- here

int an_optional_of_a_variant()
    CERASTES_ENSURES(r, r == 0)
{ return (int)sizeof(std::optional<std::variant<char>>); }  // <- here

int an_optional_of_a_pair()
    CERASTES_ENSURES(r, r == 0)
{ return (int)sizeof(std::optional<std::pair<std::optional<char>, char>>); }  // <- here

int write_behind()
    CERASTES_ENSURES(r, r == 7)
{
    char a[sizeof(Twice)] = {};  // <- here
    a[2] = 7;
    return a[2];
}
