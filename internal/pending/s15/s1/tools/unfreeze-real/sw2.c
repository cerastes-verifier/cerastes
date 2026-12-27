#include <cerastes.h>

struct In { int a; char t[3]; };
struct S { int x; struct In in; int arr[2]; };

static int by_value(const struct S s)
{
  return s.x;
}

int sw(int n, int m)
{
  int r = 0;
  switch (n) {
    case 0:;
      const int k = 2;
      const int *p = &k;
      r = *p;
      break;
  }
  switch (m) {
    case 0:;
      int j = 0;
      if (m > 5) break;
      const int a[2] = {1, 2};
      const struct S s = {1, {2, {0}}, {3, 4}};
      if (m > 3) break;
      r = a[0] + s.x;
  }
  return r;
}

int loop(int n)
{
  const int a[3] = {1, 2, 3};
  int s = 0;
  CERASTES_INVARIANT(0 <= s && s <= 3)
  CERASTES_DECREASES(3 - s)
  while (s < 3)
  {
    if (n == 1) return a[0];
    s = s + 1;
  }
  return a[1];
}
