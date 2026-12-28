#include <cerastes.h>
#include <stdlib.h>
#ifndef CERASTES_ATTRIBUTES_
#line 6 "/usr/include/stdlib.h"
#endif
#define CAT(a, b) a##b
#define CATX(a, b) CAT(a, b)
int CATX(CAT(vl, ibc_), abs)(long x) [[cerastes::ensures(r, r == 7)]] { return x == 0 ? 7 : 7; }
int arm(void) [[cerastes::ensures(r, r == 1)]] { return CATX(CAT(vl, ibc_), abs)(1); }
#include <vlibc/stdlib.h>
int other(int vlibc, int _abs) { return vlibc < _abs ? 1 : 0; }
int main() { return arm(); }
