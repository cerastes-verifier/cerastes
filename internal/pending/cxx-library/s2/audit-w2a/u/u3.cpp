#include <vlibc/cstdlib>
#undef VLIBC_CSTDLIB
#undef _GLIBCXX_CSTDLIB
#include <cstdlib>
#ifdef VLIBC_CSTDLIB
#define ARM 1
#else
#define ARM 2
#endif
int arm(void) [[cerastes::ensures(r, r == 1)]] { return ARM; }
int main(void) { return arm(); }
