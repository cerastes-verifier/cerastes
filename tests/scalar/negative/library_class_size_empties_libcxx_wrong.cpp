// expect: error postcondition @ L19
// expect: error postcondition @ L23
// expect: error postcondition @ L27
// expect: error postcondition @ L31
// expect: error postcondition @ L38
// mode: c++20; platform: linux
// twin: tests/scalar/library_class_size_empties_libcxx.cpp
// verify-options: --stdlib=libc++
// Pins: record 0083 item 7 (f), libc++: each function claims the size that libstdc++ or another layout would give; the bound's one writes into the last byte and claims another value.
#include <cerastes.h>
#include <algorithm>
#include <format>
#include <functional>
#include <tuple>
#include <utility>

int two_kinds()
    CERASTES_ENSURES(r, r == 1)
{ return (int)sizeof(std::tuple<std::less<int>, std::greater<int>>); }  // <- here

int one_kind_twice()
    CERASTES_ENSURES(r, r == 1)
{ return (int)sizeof(std::tuple<std::less<int>, std::less<int>>); }  // <- here

int with_an_int()
    CERASTES_ENSURES(r, r == 8)
{ return (int)sizeof(std::tuple<std::less<int>, std::greater<int>, int>); }  // <- here

int a_formatter_in_a_result()
    CERASTES_ENSURES(r, r == 16)
{ return (int)sizeof(std::ranges::in_out_result<char, std::formatter<int>>); }  // <- here

int in_an_array_bound()
    CERASTES_ENSURES(r, r == 0)
{
    char a[sizeof(std::tuple<std::less<int>, std::greater<int>>)] = {};
    a[1] = 7;
    return a[1];  // <- here
}
