#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < 100 ? x + 1 : x; }
enum color { RED, GREEN };
struct tab { int n; unop t[2]; };
int main(void)
{
  struct tab a[1] = {{3, {inc, inc}}};
  return a[0].t[1](1);
}
