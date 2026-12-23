// probe j12_nested_cell_cast.c
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop const table[2] = {inc, dec};
struct S { unop *p; };
struct O { int n; struct S in[1]; };
int main(void)
{
  struct O o = { 1, { { (unop *)table } } };
  o.in[0].p[0] = dec;
  CERASTES_CHECK(table[0] == inc); // WRONG
  return 0;
}
