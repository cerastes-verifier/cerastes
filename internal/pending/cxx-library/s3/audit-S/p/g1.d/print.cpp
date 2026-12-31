
#include <ranges>
namespace r = std::ranges;
using D = r::range_difference_t<r::iota_view<long, long>>;
#include <cstdio>
int main(){
  std::printf("%lld\n", (long long)sizeof(r::range_difference_t<r::iota_view<long, long>>));
  std::printf("%lld\n", (long long)alignof(r::range_difference_t<r::iota_view<long, long>>));
  std::printf("%lld\n", (long long)sizeof(D));
  std::printf("%lld\n", (long long)alignof(D));
  std::printf("%lld\n", (long long)sizeof(r::iota_view<long, long>));
  std::printf("%lld\n", (long long)alignof(r::iota_view<long, long>));
  std::printf("%lld\n", (long long)sizeof(r::iota_view<D, D>));
  std::printf("%lld\n", (long long)alignof(r::iota_view<D, D>));
  std::printf("%lld\n", (long long)sizeof(std::pair<D, char>));
  std::printf("%lld\n", (long long)alignof(std::pair<D, char>));
}
