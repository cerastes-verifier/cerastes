#include <cerastes.h>
#define S_(x) #x
#define XS(x) S_(x)
#define __e
unsigned long f() CERASTES_ENSURES(r, r == 7) { char b[sizeof(XS("s"__e))]; return sizeof(b); }
int main() { return (int)f(); }
