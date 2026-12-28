#include <cerastes.h>
#include <string>
#define S_(x) #x
#define XS(x) S_(x)
unsigned long f() CERASTES_ENSURES(r, r == 49) { char b[sizeof(XS(cerastes_old(LC_ALL)))]; return sizeof(b); }
int main() { return (int)f(); }
