#include <cstdlib>
#include <cstring>
#include <vlibc/cstdlib>
#include <vlibc/string.h>
#ifdef VLIBC_CSTDLIB
#define ARM 1
#else
#define ARM 2
#endif
int arm(void) [[cerastes::ensures(r, r == 1)]] { return ARM; }
int main() { return arm(); }
