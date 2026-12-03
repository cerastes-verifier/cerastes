#include <cerastes.h>

static int g = 0;
static int h = 0;

long globals_diff(void)
{
  return &g - &h;
}

int globals_lt(void)
{
  return &g < &h;
}

int globals_cmp_one_past(void)
{
  return &g + 1 == &h;
}
