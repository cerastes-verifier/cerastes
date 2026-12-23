// probe j10_struct_cell_cast_local_table.c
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
  unop const lt[2] = {inc, dec};
  struct S s = { (unop *)lt };
  s.p[0] = dec;
  CERASTES_CHECK(lt[0] == inc); // WRONG
  return 0;
}
