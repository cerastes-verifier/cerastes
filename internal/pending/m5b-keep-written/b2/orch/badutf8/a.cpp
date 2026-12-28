#include <cerastes.h>
#define M u8"À¯"
unsigned long f(void) CERASTES_ENSURES(r, r == 2) { char b[sizeof(M)]; return sizeof(b); }
int main(void) { return (int)f(); }
