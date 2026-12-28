#include <cerastes.h>
#define M "À¯"
unsigned long f(void) CERASTES_ENSURES(r, r == 3) { char b[sizeof(M)]; return sizeof(b); }
int main(void) { return (int)f(); }
