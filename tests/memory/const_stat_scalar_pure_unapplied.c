// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `pure` function that no annotation applies names `*&K` while no code takes `&K`: accepted, as on the base
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

const int K = 5;

CERASTES_PURE int k_of(void)
{
  return *&K;
}

int by_name(void)
    CERASTES_ENSURES(r, r == 5)
{
  return K;
}

int main(void)
{
  int v = by_name();
  CERASTES_CHECK(v == 5);
  (void)v;
  return 0;
}
