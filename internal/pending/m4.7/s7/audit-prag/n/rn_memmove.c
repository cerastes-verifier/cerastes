#include <cerastes.h>
int memmove(int x) CERASTES_ENSURES(r, r == 0) { (void)x; return 0; }
int main(void) { return memmove(1); }
