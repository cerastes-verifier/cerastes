#include <cerastes.h>
int stpcpy(int x) CERASTES_ENSURES(r, r == 0) { (void)x; return 0; }
int main(void) { return stpcpy(1); }
