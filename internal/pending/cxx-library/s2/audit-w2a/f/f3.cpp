#include <stdlib.h>
#define CAT(a, b) a##b
int CAT(vlibc_, abs)(long x) [[cerastes::ensures(r, r == 7)]] { return x == 0 ? 7 : 7; }
int arm(void) [[cerastes::ensures(r, r == 1)]] { return CAT(vlibc_, abs)(1); }
#include <vlibc/stdlib.h>
int other(int vlibc, int _abs, int vlibc_a, int bs) { return vlibc < _abs ? vlibc_a : bs; }
int main() { return arm(); }
