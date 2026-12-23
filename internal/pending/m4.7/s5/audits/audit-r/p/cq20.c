#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop c1 = inc;
static unop c2 = NULL;
static unop *const gcp = &c1;
int main(void)
{
  unop *const *pp = &gcp;
  return *pp != NULL;
}
