// probe j2_array_cell_cast.c
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop const table[2] = {inc, dec};
struct S { unop *p; };
int main(void)
{
  unop *a[1] = { (unop *)table };
  a[0][0] = dec;
  CERASTES_CHECK(table[0] == inc); // WRONG
  return 0;
}
