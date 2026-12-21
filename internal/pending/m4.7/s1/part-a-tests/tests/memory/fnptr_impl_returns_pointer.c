// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 1, 5: implementers with a pointer result that hand back nothing the caller must own
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: `r == NULL` on a returned pointer the caller holds nothing on
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int *none(int *p)
{
  (void)p;
  return NULL;
}

int *same(int *p)
{
  return p;
}

int use(int c)
{
  int *(*f)(int *) = c != 0 ? none : same;
  int *r = f(NULL);
  return r == NULL;
}
