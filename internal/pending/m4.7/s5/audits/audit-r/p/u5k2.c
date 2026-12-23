#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < 100 ? x + 1 : x; }
struct ent { int k; unop cb; };
int main(void)
{
  struct ent a[2] = {{1, inc}, {2, NULL}};
  return a[0].cb(1);
}
