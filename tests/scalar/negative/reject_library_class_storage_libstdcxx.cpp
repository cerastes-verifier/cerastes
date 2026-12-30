// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L41
// mode: c++20; platform: linux
// twin: tests/scalar/library_class_size_optional_libstdcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 7 (f): a class of the library can take the size of a type that does not stand in it, and then the type arguments are asked: the node of a list and of a set and `__gnu_cxx::__aligned_membuf` (outside `std`) hold `unsigned char[sizeof(T)]`, so that with `T` a result nested in itself g++ and clang give other sizes (24 and 32, 40 and 48, 8 and 12), and the front end has one of them. The last two lines are the write behind an array of that size, and a pointer to such a type as a type argument, whose own size is the same for all: a price of the rule.
#include <cerastes.h>
#include <algorithm>
#include <list>
#include <set>
#include <vector>

using Inner = std::ranges::in_found_result<int>;
using Outer = std::ranges::in_found_result<Inner>;

int of_the_storage()
    CERASTES_ENSURES(r, r == 12)
{ return (int)sizeof(__gnu_cxx::__aligned_membuf<std::ranges::in_found_result<std::ranges::in_found_result<int>>>); }  // <- here

int of_a_list_node()
    CERASTES_ENSURES(r, r == 32)
{ return (int)sizeof(std::_List_node<std::ranges::in_found_result<std::ranges::in_found_result<int>>>); }  // <- here

int of_a_tree_node()
    CERASTES_ENSURES(r, r == 48)
{ return (int)sizeof(std::_Rb_tree_node<std::ranges::in_found_result<std::ranges::in_found_result<int>>>); }  // <- here

int write_behind()
    CERASTES_ENSURES(r, r == 7)
{
    char a[sizeof(std::_List_node<Outer>)] = {};  // <- here
    a[31] = 7;
    return a[31];
}

int behind_a_pointer()
    CERASTES_ENSURES(r, r == 24)
{ return (int)sizeof(std::vector<Outer*>); }  // <- here
