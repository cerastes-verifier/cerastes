
#include <string>
#include <utility>
#include <tuple>
#include <algorithm>
struct P { int i; char c; };
struct Q { [[no_unique_address]] P p; char d; };
struct E {};
struct NE { [[no_unique_address]] E e; };
struct NE2 { [[no_unique_address]] E e; [[no_unique_address]] E f; };
#include <cstdio>
int main(){
  std::printf("%lld\n", (long long)sizeof(std::string));
  std::printf("%lld\n", (long long)alignof(std::string));
  std::printf("%lld\n", (long long)sizeof(std::pair<int, char>));
  std::printf("%lld\n", (long long)alignof(std::pair<int, char>));
  std::printf("%lld\n", (long long)sizeof(std::pair<Q, char>));
  std::printf("%lld\n", (long long)alignof(std::pair<Q, char>));
  std::printf("%lld\n", (long long)sizeof(std::pair<P, char>));
  std::printf("%lld\n", (long long)alignof(std::pair<P, char>));
  std::printf("%lld\n", (long long)sizeof(std::ranges::in_found_result<P>));
  std::printf("%lld\n", (long long)alignof(std::ranges::in_found_result<P>));
  std::printf("%lld\n", (long long)sizeof(std::ranges::in_found_result<P*>));
  std::printf("%lld\n", (long long)alignof(std::ranges::in_found_result<P*>));
  std::printf("%lld\n", (long long)sizeof(std::ranges::in_in_result<P, char>));
  std::printf("%lld\n", (long long)alignof(std::ranges::in_in_result<P, char>));
  std::printf("%lld\n", (long long)sizeof(std::ranges::min_max_result<P>));
  std::printf("%lld\n", (long long)alignof(std::ranges::min_max_result<P>));
  std::printf("%lld\n", (long long)sizeof(std::tuple<NE, char>));
  std::printf("%lld\n", (long long)alignof(std::tuple<NE, char>));
  std::printf("%lld\n", (long long)sizeof(std::tuple<E, char>));
  std::printf("%lld\n", (long long)alignof(std::tuple<E, char>));
  std::printf("%lld\n", (long long)sizeof(std::tuple<E, E>));
  std::printf("%lld\n", (long long)alignof(std::tuple<E, E>));
  std::printf("%lld\n", (long long)sizeof(std::tuple<E, E, E, char>));
  std::printf("%lld\n", (long long)alignof(std::tuple<E, E, E, char>));
  std::printf("%lld\n", (long long)sizeof(std::pair<E, E>));
  std::printf("%lld\n", (long long)alignof(std::pair<E, E>));
  std::printf("%lld\n", (long long)sizeof(std::tuple<NE2, char>));
  std::printf("%lld\n", (long long)alignof(std::tuple<NE2, char>));
  std::printf("%lld\n", (long long)sizeof(std::ranges::in_in_result<E, E>));
  std::printf("%lld\n", (long long)alignof(std::ranges::in_in_result<E, E>));
  std::printf("%lld\n", (long long)sizeof(std::ranges::in_in_result<NE2, E>));
  std::printf("%lld\n", (long long)alignof(std::ranges::in_in_result<NE2, E>));
  std::printf("%lld\n", (long long)(__is_empty(NE)));
  std::printf("%lld\n", (long long)(__is_empty(NE2)));
}
