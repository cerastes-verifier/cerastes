#include <ranges>
#include <cstdio>
#include <type_traits>
#include <numeric>
#include <format>
#include <limits>
namespace r = std::ranges;
int main() { std::printf("iota_view<long>::iterator diff %zu  iota_view<long,long> %zu iterator %zu  is_integral<__int128> %d  numeric_limits<__int128>::digits %d  iota_view<long long> diff is_class %d\n",
  sizeof(r::range_difference_t<r::iota_view<long, long>>), sizeof(r::iota_view<long, long>), sizeof(r::iterator_t<r::iota_view<long, long>>), (int)std::is_integral_v<__int128>, std::numeric_limits<__int128>::digits, (int)std::is_class_v<r::range_difference_t<r::iota_view<long long>>>); }
