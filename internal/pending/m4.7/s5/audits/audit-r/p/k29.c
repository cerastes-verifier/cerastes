#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
static any_fn *const ct2[1] = {zero};
struct hh { pos_fn *cb; };
static struct hh so = {ct2[0]};
int main(void)
{
  int r = so.cb(1);
  CERASTES_CHECK(r > 0);
  return r;
}
