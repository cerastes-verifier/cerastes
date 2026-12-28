#include <stdlib.h>
#define CAT3(a, b, c) a##b##c
int CAT3(vl, ibc_, abs)(long x) [[cerastes::ensures(r, r == 7)]] { return x == 0 ? 7 : 7; }
int arm(void) [[cerastes::ensures(r, r == 1)]] { return CAT3(vl, ibc_, abs)(1); }
#include <vlibc/stdlib.h>
int other(int vlibc, int _abs) { return vlibc < _abs ? 1 : 0; }
int main() { return arm(); }
