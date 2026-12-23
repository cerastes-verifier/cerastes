#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
typedef int (*unop)(int);
static int one(int x) CERASTES_ENSURES(r, r > 0) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
struct ent { int k; unop cb; };
int main(void)
{
  struct ent a[2] = {{1, zero}, {2, zero}};
  struct ent *p = a;
  p += 2;
  return p->cb(1); // wrong: past the end
}
