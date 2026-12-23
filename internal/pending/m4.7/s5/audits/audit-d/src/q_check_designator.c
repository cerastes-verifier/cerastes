#include <cerastes.h>
#include <stddef.h>

typedef int step_fn(int x) CERASTES_REQUIRES(0 <= x) CERASTES_ENSURES(r, r >= 0);
int neg(int x) CERASTES_ENSURES(r, r == -1) { (void)x; return -1; }
bool is_neg(step_fn *f)
{
  return f == neg;
}
int main(void) { return 0; }
