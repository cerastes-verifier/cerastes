#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE size_t len(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
{
  return cerastes_strlen(s);
}
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  char b[8] = "a";
  CERASTES_CHECK(len(b) == 1);
  b[1] = 98;
  b[2] = 99;
  b[3] = 100;
  b[4] = 101;
  CERASTES_CHECK(len(b) == 1);
  return 5;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
