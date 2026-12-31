#include <cerastes.h>
#include <algorithm>
#include <atomic>
#include <type_traits>
#include <memory>
#include <limits>
using R1 = std::ranges::in_found_result<int>;
using R2 = std::ranges::in_found_result<R1>;
bool a01() { return std::atomic<R2>::is_always_lock_free; }
unsigned long a02() { return std::atomic_ref<R2>::required_alignment; }
bool a03() { return std::has_unique_object_representations_v<R2>; }
unsigned long a04() { return std::alignment_of_v<R2>; }
unsigned long a05() { return std::alignment_of<R2>::value; }
unsigned long a06() { return std::integral_constant<unsigned long, sizeof(R2)>::value; }
bool a07() { return std::is_same_v<std::conditional_t<sizeof(R2) == 8, int, char>, int>; }
bool a08() { return std::atomic<R1>::is_always_lock_free; }
unsigned long a09() { return std::extent_v<char[sizeof(R2)]>; }
bool a10() { return std::is_trivially_copyable_v<R2>; }
unsigned long a11() { return std::tuple_size<std::pair<int, R2>>::value; }
bool a12() { return std::is_empty_v<std::ranges::in_in_result<std::less<>, std::greater<>>>; }
bool a13() { return std::is_standard_layout_v<R2>; }
bool a14() { return std::atomic<R2*>::is_always_lock_free; }
unsigned long a15() { return sizeof(std::atomic<R2>); }
unsigned long a16() { return alignof(std::atomic<R2>); }
unsigned long a17() { return sizeof(R2*); }
