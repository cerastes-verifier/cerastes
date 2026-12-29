// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011 (6), ordinary code that the rule accepts: `name##_##sum` with <cstddef> in C++.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>
#include <cstddef>

#define DEFINE_PAIR(T, name)                                              \
  struct name                                                              \
  {                                                                        \
    T first;                                                               \
    T second;                                                              \
  };                                                                       \
  static T name##_##sum(T a, T b)                                          \
      CERASTES_REQUIRES(a >= 0 && a < 100 && b >= 0 && b < 100)            \
      CERASTES_ENSURES(r, r == a + b)                                      \
  {                                                                        \
    return a + b;                                                          \
  }

DEFINE_PAIR(int, ipair)

std::size_t count(std::size_t n)
    CERASTES_ENSURES(r, r == n)
{
  return n;
}

int main()
    CERASTES_ENSURES(r, r == 3)
{
  return ipair_sum(1, 2);  // <- fails
}
