// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `const` function pointer of static storage (a global, a `static` local, one that is null) is called and compared
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static unop const hook = inc;
static unop const none = NULL;

int by_local(void)
{
  static unop const h = dec;
  CERASTES_CHECK(h == dec && h != inc);
  return h(1);
}

int main(void)
{
  CERASTES_CHECK(hook == inc && hook != dec && none == NULL);
  int a = hook(1);
  int b = by_local();
  (void)none;
  (void)a;
  (void)b;
  return 0;
}
