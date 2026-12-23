// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: S4: a function that no code makes a pointer cannot be called back
// From Audit R's probes (M4.7 session 5, S2 to S4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef void (*hook)(void);

void fire(void)
    CERASTES_ENSURES(true);

static void cb(void)
{
  static int n = 0;
  n = 1;
  fire();
  CERASTES_CHECK(n == 1);
  if (n > 1)
  {
    n = 0;
  }
}

int unused(void)
{
  hook t[2] = {NULL, NULL};
  return t[1] == NULL;
}

int main(void)
{
  cb();
  return 0;
}
