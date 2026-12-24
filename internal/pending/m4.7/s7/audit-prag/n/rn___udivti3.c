#include <cerastes.h>
int __udivti3(int x) CERASTES_ENSURES(r, r == 0) { (void)x; return 0; }
int main(void) { return __udivti3(1); }
