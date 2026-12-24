#include <cerastes.h>
int strlen(int x) CERASTES_ENSURES(r, r == 0) { (void)x; return 0; }
int main(void) { return strlen(1); }
