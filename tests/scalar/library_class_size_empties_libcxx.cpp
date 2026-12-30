// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libc++
// Pins: record 0083 item 7 (f): under libc++ tuples and a pair of empty classes and an `in_out_result` with a formatter are laid out as clang has them, where libstdc++ is refused (reject_library_tuple_of_empties_libstdcxx.cpp, reject_library_class_member_bits_libstdcxx.cpp).
#include <cerastes.h>
#include <algorithm>
#include <format>
#include <functional>
#include <tuple>
#include <utility>

int two_kinds()
    CERASTES_ENSURES(r, r == 2)
{
    return (int)sizeof(std::tuple<std::less<int>, std::greater<int>>);
}

int one_kind_twice()
    CERASTES_ENSURES(r, r == 2)
{
    return (int)sizeof(std::tuple<std::less<int>, std::less<int>>);
}

int with_an_int()
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(std::tuple<std::less<int>, std::greater<int>, int>);
}

int a_formatter_in_a_result()
    CERASTES_ENSURES(r, r == 20)
{
    return (int)sizeof(std::ranges::in_out_result<char, std::formatter<int>>);
}

int in_an_array_bound()
    CERASTES_ENSURES(r, r == 7)
{
    char a[sizeof(std::tuple<std::less<int>, std::greater<int>>)] = {};
    a[1] = 7;
    return a[1];
}
