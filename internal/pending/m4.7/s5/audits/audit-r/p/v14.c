#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop const table[3] = {inc, dec, inc};
static unop const other[1] = {dec};
static int g(int x) { return table[2](x); }
static int f(int x)
{
  int a = table[0](x);
  int b = g(a);
  int c = other[0](b);
  const char *s = "abc";
  CERASTES_CHECK(0); // vacuity
  return c + (s[0] == 'a');
}
int main(void) { return f(1); }
