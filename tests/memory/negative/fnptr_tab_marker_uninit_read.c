// expect: error uninitialized @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_marker_uninit.c
// Pins: S3: an initialization marker on a table of function pointers, as on a table of enumerations: `uninit` promises no value, an unwritten element is not read
// From Audit R's probes (M4.7 session 5, S2 to S4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int zero(int x)
{
  (void)x;
  return 0;
}

int main(void)
{
  CERASTES_UNINIT unop t[2];
  t[0] = zero;
  return t[1] != NULL;  // <- here
}
