// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: "abc" beside "bc" (S61 (b) s61_b_overlap): the two blocks may overlap in a real program, program_start hands write / 3 of each cell of each, both are read, their contents are known, and nothing is proved about p + 1 == q
// Pre-registered from record 0075 items 8 and 9 (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int pq(void)
    CERASTES_ENSURES(r, r == 98 + 98)
{
  const char *p = "abc";
  const char *q = "bc";
  return p[1] + q[0];
}

int main(void)
{
  int s = pq();
  CERASTES_CHECK(s == 196);
  (void)s;
  return 0;
}
