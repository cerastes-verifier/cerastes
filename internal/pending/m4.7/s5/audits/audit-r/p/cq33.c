#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop const ct[2] = {inc, NULL};
static unop *pass(int k)
{
  unop const lt[2] = {inc, NULL};
  unop *w = k > 0 ? NULL : NULL;
  (void)lt;
  return w;
}
static unop *leak(void)
{
  unop const lt[2] = {inc, NULL};
  return lt; // the address of a local, and its const dropped
}
int main(void) { return pass(1) == NULL && leak() != NULL; }
