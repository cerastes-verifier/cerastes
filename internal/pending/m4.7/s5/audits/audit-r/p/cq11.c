#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop c1 = inc;
static unop c2 = NULL;
int main(void)
{
  unop *const cp = &c1;
  unop *const *pp = &cp;
  return *pp != NULL;
}
