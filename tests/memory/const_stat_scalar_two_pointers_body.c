// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the same pointer read and replaced in the loop's body (record 0078 item 4; Audit G1, should-fix 1)
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;
static const int L = 6;

int largest(int n)
    CERASTES_REQUIRES(0 <= n && n <= 9)
{
  const int *k = &K;
  const int *l = &L;
  const int *best = k;
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (best == k || best == l) && s >= 0 && s <= 6 * i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (*best < *l) {
      best = l;
    }
    s += *best;
    i++;
  }
  return s;
}

int main(void)
{
  int v = largest(3);
  return v - v;
}
