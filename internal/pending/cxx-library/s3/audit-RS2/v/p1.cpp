#include <algorithm>
#include <atomic>
#include <type_traits>
#include <cstdio>
#include <functional>
using R1 = std::ranges::in_found_result<int>; using R2 = std::ranges::in_found_result<R1>;
int main(){ std::printf("alf %d ref %zu uniq %d empty %d sl %d\n", std::atomic<R2>::is_always_lock_free, std::atomic_ref<R2>::required_alignment, std::has_unique_object_representations_v<R2>, std::is_empty_v<std::ranges::in_in_result<std::less<>, std::greater<>>>, std::is_standard_layout_v<R2>); }
