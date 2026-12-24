#include <cerastes.h>
int memcmp(int x) CERASTES_ENSURES(r, r == 0) { (void)x; return 0; }
int main(void) { return memcmp(1); }
