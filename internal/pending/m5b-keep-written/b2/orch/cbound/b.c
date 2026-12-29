#include <cerastes.h>
unsigned long f(void) CERASTES_ENSURES(r, r == 2) { char b[__builtin_types_compatible_p(__typeof__(*u8"a"), char) + 1]; return sizeof(b); }
int main(void) { return (int)f(); }
