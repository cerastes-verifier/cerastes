#include <cerastes.h>
#include <ranges>
namespace r = std::ranges;
using D = r::range_difference_t<r::iota_view<long, long>>;
static_assert((long long)sizeof(r::range_difference_t<r::iota_view<long, long>>) == 16, "");
static_assert((long long)alignof(r::range_difference_t<r::iota_view<long, long>>) == 16, "");
static_assert((long long)sizeof(D) == 16, "");
static_assert((long long)alignof(D) == 16, "");
static_assert((long long)sizeof(r::iota_view<long, long>) == 16, "");
static_assert((long long)alignof(r::iota_view<long, long>) == 8, "");
static_assert((long long)sizeof(r::iota_view<D, D>) == 32, "");
static_assert((long long)alignof(r::iota_view<D, D>) == 16, "");
static_assert((long long)sizeof(std::pair<D, char>) == 32, "");
static_assert((long long)alignof(std::pair<D, char>) == 16, "");
