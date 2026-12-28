#include <stdlib.h>
#define CAT(a, b) a##b
#define G(...) (1 __VA_OPT__(+ 1))
#define GG(x) G(x)
int arm(void) [[cerastes::ensures(r, r == 1)]] { return GG(CAT(CERASTES, _H)); }
int main() { return arm(); }
