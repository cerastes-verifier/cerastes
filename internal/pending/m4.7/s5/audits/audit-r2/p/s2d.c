#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < 100 ? x + 1 : x; }
struct pp { unop *q[2]; };
int w_pp(void)
{
  unop f = inc;
  struct pp a[2] = {{{&f, NULL}}};
  return (*a[0].q[1])(1); /* L10: q[1] is null */
}
int w_pp_rest(void)
{
  unop f = inc;
  struct pp a[2] = {{{&f, &f}}};
  return (*a[1].q[0])(1); /* L16: the rest is null */
}
int w_pp_val(void)
{
  unop f = NULL;
  struct pp a[2] = {{{&f, &f}}};
  return (*a[0].q[0])(1); /* L22: f is null */
}
int ok_pp(void)
{
  unop f = inc;
  struct pp a[2] = {{{&f, NULL}}};
  CERASTES_CHECK(a[0].q[0] == &f && a[0].q[1] == NULL && a[1].q[0] == NULL);
  return (*a[0].q[0])(1);
}
