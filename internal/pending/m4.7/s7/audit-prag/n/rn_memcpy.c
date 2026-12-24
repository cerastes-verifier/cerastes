#include <cerastes.h>
int memcpy(int x) CERASTES_ENSURES(r, r == 0) { (void)x; return 0; }
int main(void) { return memcpy(1); }
