// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L30
// mode: c++20; platform: linux
// twin: tests/scalar/library_class_size_layout.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 7 (f): a `[[no_unique_address]]` member whose class ends in bit-fields (the formatters of `<format>`, in an `in_out_result`): the front end makes the result larger than g++ and clang do (20 against 16), so its size is refused, and the write behind the array of that size.
#include <cerastes.h>
#include <algorithm>
#include <format>

using Result = std::ranges::in_out_result<char, std::formatter<int>>;

int formatter_second()
    CERASTES_ENSURES(r, r == 16)
{ return (int)sizeof(Result); }  // <- here

int formatter_first()
    CERASTES_ENSURES(r, r == 16)
{ return (int)sizeof(std::ranges::in_out_result<std::formatter<int>, int>); }  // <- here

int of_a_double()
    CERASTES_ENSURES(r, r == 16)
{ return (int)sizeof(std::ranges::in_out_result<char, std::formatter<double>>); }  // <- here

int write_behind()
    CERASTES_ENSURES(r, r == 7)
{
    char a[sizeof(Result)] = {};  // <- here
    a[19] = 7;
    return a[19];
}
