#include <cerastes.h>
unsigned long f(void) CERASTES_ENSURES(r, r == 1) { return __alignof__(void); }
int main(void) { return (int)f(); }
