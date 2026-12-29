// expect: error postcondition @ L33
// mode: c23, c++20
// twin: tests/scalar/config_differ_ordinary_paste_pair.c
// Pins: the twin of config_differ_ordinary_paste_pair: the claim is false, so the accepted program is really verified as written.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>
#include <stddef.h>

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

size_t count(size_t n)
    CERASTES_ENSURES(r, r == n)
{
  return n;
}

int main(void)
    CERASTES_ENSURES(r, r == 4)
{
  return ipair_sum(1, 2);  // <- fails
}
