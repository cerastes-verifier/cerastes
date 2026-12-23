#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop const table[2] = {inc, NULL};
static int go(int i) CERASTES_REQUIRES(0 <= i && i < 2 && table[i] != NULL) { return table[i](1); }
int main(void)
{
  return go(1); // wrong: table[1] is null
}
