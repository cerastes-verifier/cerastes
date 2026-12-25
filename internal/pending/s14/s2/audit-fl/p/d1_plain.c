#include <cerastes.h>
int f(int a, int b) CERASTES_REQUIRES(b > 0 && a >= 0) CERASTES_ENSURES(r, r <= a) 
{ int i = 0; int x = a / b;
  CERASTES_INVARIANT(0 <= i && i <= 10 && 100 / b >= 0)
  CERASTES_DECREASES(10 - i)
  while (i < 10) { i++; x = a % b; }
  return a / b; }
