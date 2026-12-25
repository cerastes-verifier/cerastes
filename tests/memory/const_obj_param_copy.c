// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2: the copy of a `const` parameter whose address is taken is frozen after the copy-in, and whether it is `const` is read from the DEFINITION's declaration: `declared_plain` has a prototype without `const`; `defined_plain` has a prototype with `const` and a definition without it, so its copy stays writable
// Pre-registered from record 0078 item 2 (Part L), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static int scalar(const int x)
    CERASTES_ENSURES(r, r == x)
{
  return get(&x);
}

static int through(int *const *pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && cerastes_reads(**pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp) && cerastes_reads(**pp) && r == **pp)
{
  return **pp;
}

static int pointer(int *const p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return through(&p);
}

static int declared_plain(int x);

static int declared_plain(const int x)
    CERASTES_ENSURES(r, r == x)
{
  return get(&x);
}

static int defined_plain(const int x);

static int defined_plain(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == 1)
{
  int *p = &x;
  *p = 1;
  return get(&x);
}

int use(void)
    CERASTES_ENSURES(r, r == 13)
{
  int y = 4;
  int a = scalar(3);
  int b = pointer(&y);
  int c = declared_plain(5);
  int d = defined_plain(9);
  return a + b + c + d;
}
