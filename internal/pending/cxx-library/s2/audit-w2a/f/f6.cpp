#include <stdlib.h>
#define A CERASTES_H
#include <cerastes.h>
#define G(...) (1 __VA_OPT__(+ 1))
#define GG(x) G(x)
int arm(void) [[cerastes::ensures(r, r == 1)]] { return GG(A); }
int main() { return arm(); }
