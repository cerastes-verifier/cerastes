#include <cerastes.h>
int __popcountdi2(int x) CERASTES_ENSURES(r, r == 0) { (void)x; return 0; }
int main(void) { return __popcountdi2(1); }
