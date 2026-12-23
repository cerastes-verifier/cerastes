#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
static pos_fn **get(void);
static any_fn *gt2[1] = {zero};
static any_fn **get(void) { return gt2; }
int main(void)
{
  pos_fn **p = get();
  return p != NULL;
}
