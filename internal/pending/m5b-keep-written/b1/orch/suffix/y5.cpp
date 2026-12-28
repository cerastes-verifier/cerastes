#include <cerastes.h>
#define S_(x) #x
#define XS(x) S_(x)
#define s zz9
unsigned long f() CERASTES_ENSURES(r, r == 5) { char b[sizeof(XS("s"s))]; return sizeof(b); }
int main() { return (int)f(); }
