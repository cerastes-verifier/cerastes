#include <cstdio>
#include <algorithm>
#include <future>
#include <map>
#include <unordered_map>
#include <forward_list>
#include <list>
#include <type_traits>
#include <functional>
#include <new>
#include <optional>
#include <variant>
#include <deque>
#include <array>
using R1 = std::ranges::in_found_result<int>;
using R2 = std::ranges::in_found_result<R1>;
typedef std::list<R2> L2;
unsigned long a1() { return sizeof(std::_List_node<R2>); }
unsigned long a2() { return sizeof(std::_Fwd_list_node<R2>); }
unsigned long a3() { return sizeof(std::_Rb_tree_node<R2>); }
unsigned long a4() { return sizeof(std::_Rb_tree_node<std::pair<const int, R2>>); }
unsigned long a5() { return sizeof(std::__detail::_Hash_node<R2, true>); }
unsigned long a6() { return sizeof(std::__future_base::_Result<R2>); }
unsigned long a7() { return sizeof(__gnu_cxx::__aligned_membuf<R2>); }
unsigned long a8() { return sizeof(__gnu_cxx::__aligned_buffer<R2>); }
unsigned long a9() { return alignof(std::_List_node<R2>); }
unsigned long a10() { return sizeof(std::allocator_traits<L2::allocator_type>::rebind_alloc<R2>::value_type); }
unsigned long a11() { return sizeof(std::_List_node<std::_List_node<R2>>); }
unsigned long a12() { return sizeof(std::optional<std::_List_node<R2>>); }
unsigned long a13() { return sizeof(std::pair<std::_List_node<R2>, int>); }
unsigned long a14() { return sizeof(std::list<R2>::value_type); }
unsigned long a15() { return sizeof(std::list<R2>::reference); }
unsigned long a16() { return sizeof(std::array<R2, 2>); }
unsigned long a17() { return sizeof(std::aligned_union_t<1, R2>); }
unsigned long a18() { return sizeof(std::make_unsigned_t<std::byte>); }
unsigned long a19() { return sizeof(std::__detail::__variant::_Uninitialized<R2>); }
unsigned long a20() { return sizeof(R2[2]); }
unsigned long a21() { return sizeof(std::remove_extent_t<R2[2]>); }
unsigned long a22() { return sizeof(std::_Deque_iterator<R2, R2&, R2*>); }
unsigned long a23() { return sizeof(std::_Rb_tree_node<std::pair<const int, int>>); }
int a25(char* p) { return (int)sizeof(*(R2*)p); }
int main(){ printf("%lu %lu %lu %lu %lu %lu %lu %lu %lu %lu %lu %lu %lu\n", a1(),a2(),a3(),a4(),a5(),a6(),a7(),a8(),a9(),a11(),a12(),a13(),a19()); }
