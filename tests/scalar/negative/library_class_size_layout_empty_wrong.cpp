// expect: error postcondition @ L10
// expect: error postcondition @ L15
// mode: c++20; platform: linux
// twin: tests/scalar/library_class_size_layout.cpp
// Pins: record 0083 item 7 (f): an empty `[[no_unique_address]]` member takes no storage of its own: each function claims that it does.
#include <cerastes.h>
#include <algorithm>
#include <utility>

int an_empty_member() CERASTES_ENSURES(r, r == 2) { return (int)sizeof(std::ranges::in_found_result<std::piecewise_construct_t>); }  // <- here

int an_empty_member_beside_another()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(std::ranges::in_out_result<std::piecewise_construct_t, int>);  // <- here
}
