#include <cerastes.h>
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(int));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(*(1 ? (void *)(0 && n) : (int *)0))) { return 4; }
int main(void) { return f(3) == 4 ? 0 : 9; }
