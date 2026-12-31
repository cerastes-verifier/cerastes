// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L22
// mode: c++20; platform: linux
// twin: tests/scalar/library_class_size_empties_libcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 7 (f), the price of it over libstdc++: a `std::tuple` of two empty classes is refused although g++ and clang agree (2 for two of them, 8 for two of them and an `int`, where libc++ has 4): the library puts one empty class behind another. Over libc++ the same tuples are accepted (library_class_size_empties_libcxx.cpp).
#include <cerastes.h>
#include <functional>
#include <tuple>

int two_kinds()
    CERASTES_ENSURES(r, r == 2)
{ return (int)sizeof(std::tuple<std::less<int>, std::greater<int>>); }  // <- here

int one_kind_twice()
    CERASTES_ENSURES(r, r == 2)
{ return (int)sizeof(std::tuple<std::less<int>, std::less<int>>); }  // <- here

int with_an_int()
    CERASTES_ENSURES(r, r == 8)
{ return (int)sizeof(std::tuple<std::less<int>, std::greater<int>, int>); }  // <- here
