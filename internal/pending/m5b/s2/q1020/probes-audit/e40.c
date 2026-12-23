#include <cerastes.h>
int f(int a) CERASTES_ENSURES(r, r == a) { [[cerastes::check(a >= 0 ||
#pragma STDC FP_CONTRACT OFF
a < 0)]]; return a; }
