#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop const table[3] = {inc, NULL, inc};
int main(void)
{
  int a = sizeof(table) / sizeof(table[0]) == 3;
  bool b = table[1];
  CERASTES_CHECK(b); // wrong
  return a;
}
