#include <cerastes.h>
#include <stddef.h>

int same(int x) { return x; }
int call(int (*f)(int)) CERASTES_REQUIRES(f != NULL)
{
  int r = f(3);
  CERASTES_CHECK(r == 3); /* BAD */
  return r;
}
int main(void) { return call(same); }
