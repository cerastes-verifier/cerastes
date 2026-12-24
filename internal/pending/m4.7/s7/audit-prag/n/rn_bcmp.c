#include <cerastes.h>
int bcmp(int x) CERASTES_ENSURES(r, r == 0) { (void)x; return 0; }
int main(void) { return bcmp(1); }
