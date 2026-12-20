// expect: verified
// expect: native-ok
// mode: c23, c++20
// A static const table, read at a variable index under a requires.
// Derived from tests/memory/const_array_table.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>
static const int T[8] = {3, 1, 4, 1, 5, 9, 2, 6};

int get(size_t i)
    CERASTES_REQUIRES(i < 8)
    CERASTES_ENSURES(r, 1 <= r && r <= 9)
{
  return T[i];
}

int main(void)
{
  int v = get(3);
  CERASTES_CHECK(1 <= v && v <= 9);
  (void)v;
  return 0;
}
// end::source[]
