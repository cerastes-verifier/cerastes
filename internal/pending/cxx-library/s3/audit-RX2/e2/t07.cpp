#include <ratio>
#include <cerastes.h>
typedef std::ratio<1, 1000> Milli; typedef std::ratio<-1, 3> Neg;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
