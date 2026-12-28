#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == 2) { enum { N = __builtin_types_compatible_p(__typeof__(*u8"a"), char) + 1 }; return N; }
int main(void) { return f(); }
