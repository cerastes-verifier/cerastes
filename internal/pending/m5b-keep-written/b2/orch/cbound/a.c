#include <cerastes.h>
unsigned long f(void) CERASTES_ENSURES(r, r == 1) { char b[_Generic(*u8"a", char: 1, default: 2)]; return sizeof(b); }
int main(void) { return (int)f(); }
