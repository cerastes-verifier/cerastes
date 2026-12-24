#include <cerastes.h>
int __multi3(int x) CERASTES_ENSURES(r, r == 0) { (void)x; return 0; }
int main(void) { return __multi3(1); }
