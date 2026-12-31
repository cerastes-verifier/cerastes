#include <cerastes.h>
#include <ranges>
namespace r = std::ranges;
using D = r::range_difference_t<r::iota_view<long, long>>;
long long f0() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(r::range_difference_t<r::iota_view<long, long>>); }
long long f1() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(r::range_difference_t<r::iota_view<long, long>>); }
long long f2() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(D); }
long long f3() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(D); }
long long f4() CERASTES_ENSURES(r, r == 16) { return (long long)sizeof(r::iota_view<long, long>); }
long long f5() CERASTES_ENSURES(r, r == 8) { return (long long)alignof(r::iota_view<long, long>); }
long long f6() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(r::iota_view<D, D>); }
long long f7() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(r::iota_view<D, D>); }
long long f8() CERASTES_ENSURES(r, r == 32) { return (long long)sizeof(std::pair<D, char>); }
long long f9() CERASTES_ENSURES(r, r == 16) { return (long long)alignof(std::pair<D, char>); }
