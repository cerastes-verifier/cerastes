// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R8 advisor (c): the owner of a `static` local is in no table: a global array of structures
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef void (*hook)(void);

void fire(void)
    CERASTES_ENSURES(true);

struct entry
{
  int id;
  hook run;
};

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

static void other(void)
{
}

static struct entry entries[1] = {{1, other}};

int main(void)
{
  entries[0].run();
  cb();
  return 0;
}
