#include <limits.h>
#include <cerastes.h>
#define NAME "abc"
#define STR(x) #x
unsigned long a(void) CERASTES_ENSURES(r, r == 4) { return sizeof(NAME); }
unsigned long b(void) CERASTES_ENSURES(r, r == 4) { return sizeof(STR(abc)); }
unsigned long c(void) CERASTES_ENSURES(r, r > 0) { return sizeof(__FILE__); }
unsigned long d(void) CERASTES_ENSURES(r, r == 7) { return sizeof("abc" NAME); }
unsigned long e(void) CERASTES_ENSURES(r, r > 0) { return sizeof(__func__); }
