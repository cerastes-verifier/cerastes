#include <cerastes.h>
int memset(int x) CERASTES_ENSURES(r, r == 0) { (void)x; return 0; }
int main(void) { return memset(1); }
