#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

// one path returns
[[noreturn]] void some_bad(int c)
{
  if (c > 0) {
    abort();
  }
}
// the attribute comes by the GNU spelling
__attribute__((noreturn)) void gnu_bad(int c)
{
  if (c > 0) {
    exit(1);
  }
}
[[noreturn]] void always_ok(int c)
{
  if (c > 0) {
    abort();
  }
  exit(2);
}
// returns through a callee that does return
void maybe(int c)
{
  if (c > 0) {
    abort();
  }
}
[[noreturn]] void through_bad(int c)
{
  maybe(c);
}
// "ensures false" proved by nothing
void ens_false_bad(int c)
    CERASTES_ENSURES(1 == 0)
{
  if (c > 0) {
    abort();
  }
}
// a loop that ends
[[noreturn]] void loop_bad(int n)
    CERASTES_REQUIRES(n >= 0)
{
  CERASTES_INVARIANT(n >= 0)
  CERASTES_DECREASES(n)
  while (n > 0) {
    n--;
  }
}
int main(void)
{
  int *p = NULL;
  always_ok(0);
  return *p;
}
