// probe j6_struct_cell_cast_elem.c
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
  struct S s = { (unop *)&table[1] };
  *s.p = inc;
  CERASTES_CHECK(table[1] == dec); // WRONG
  return 0;
}
