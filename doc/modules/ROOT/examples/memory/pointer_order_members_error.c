// expect: error check @ L19
// expect: error check @ L29
// mode: c23, c++20
// The first check contradicts the order of declaration; the second asks for an order that is left open: one past the end of a member against the next member.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

int reversed(void)
{
  struct point s = {1, 2};
  int *px = &s.x;
  int *py = &s.y;
  CERASTES_CHECK(!(px < py));
  return *px + *py;
}

ptrdiff_t past_the_end(void)
{
  struct point s = {1, 2};
  int *px = &s.x;
  int *end = px + 1;
  int *py = &s.y;
  CERASTES_CHECK(end < py);
  return *py + (end - px);
}
// end::source[]
