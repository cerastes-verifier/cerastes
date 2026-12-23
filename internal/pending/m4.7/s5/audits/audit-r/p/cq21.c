#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop c1 = inc;
static unop c2 = NULL;
struct h { unop *const p; };
int main(void)
{
  struct h o = {&c1};
  return o.p != NULL;
}
