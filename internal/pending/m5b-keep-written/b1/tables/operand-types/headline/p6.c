#include <cerastes.h>
unsigned long f(int c) CERASTES_ENSURES(r, r == 4) { return sizeof(*(c ? (int *)0 : "abc")); }
int main(void) CERASTES_ENSURES(r, r == 4) { return (int)f(0); }
