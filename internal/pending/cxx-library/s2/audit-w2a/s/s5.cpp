#define _GLIBCXX_STDLIB_H 1
#include <vlibc/stdlib.h>
#undef _GLIBCXX_STDLIB_H
#include <cstdlib>
int vlibc_abs(long x) [[cerastes::ensures(r, r == 7)]] { return x == 0 ? 7 : 7; }
int arm(void) [[cerastes::ensures(r, r == 1)]] { return vlibc_abs(1); }
int main() { return arm(); }
