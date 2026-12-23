#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
unop gt[2] = {inc, inc};
struct ops { int n; unop tab[2]; };
ops go = {0, {inc, inc}};
struct ent { int k; unop cb; };
ent ge[2] = {{1, inc}, {2, inc}};
unop gm[2][2] = {{inc, inc}, {inc, inc}};
int main()
{
  int a = gt[0] != nullptr;
  int b = go.tab[1] != nullptr;
  int c = ge[1].cb != nullptr;
  int d = gm[1][1] != nullptr;
  CERASTES_CHECK(a + b + c + d == 4); // wrong in C++: another unit's initializer may have written them
  return 0;
}
