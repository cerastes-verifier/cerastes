// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: advisor report 1 Q1 (i) with the owner not registered: the operation got from outside cannot reach its `static` local
#include <cerastes.h>
#include <stddef.h>

typedef int (*unop)(int);

void set_hook(void (*h)(void))
    CERASTES_ENSURES(true);

unop get_op(void)
    CERASTES_ENSURES(true);

static void cb(void)
{
  static int n = 0;
  unop p = get_op();
  n = 1;
  if (p != NULL)
  {
    p(0);
  }
  CERASTES_CHECK(n == 1);
  if (n > 1)
  {
    n = 0;
  }
}

static void other(void)
{
}

int main(void)
{
  set_hook(other);
  cb();
  return 0;
}
