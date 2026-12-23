#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop const t1[2] = {inc, dec};
static unop const t2[2] = {dec, inc};
static int use(int i) CERASTES_REQUIRES(0 <= i && i < 2)
{
  CERASTES_CHECK(t1[i] != NULL && t2[i] != NULL);
  CERASTES_CHECK(t1[i] == t2[i]); // wrong
  return 0;
}
int main(void) { return use(1); }
