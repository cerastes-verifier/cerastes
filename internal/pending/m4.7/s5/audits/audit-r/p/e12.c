#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
typedef int (*unop)(int);
static int one(int x) CERASTES_ENSURES(r, r > 0) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }

int main(void)
{
  unop t[2] = {zero, zero};
  unop *p = &t[1];
  unop *q = p + 1;
  long d = q - t;
  CERASTES_CHECK(d == 2);
  return q[-1](1) + (*(q - 3))(1); // wrong: before the start
}
