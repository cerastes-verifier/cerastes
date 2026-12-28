#include <cerastes.h>
#define M R"(a
b)"
unsigned long f() CERASTES_ENSURES(r, r == 5) { char b[sizeof(M)]; return sizeof(b); }
int main() { return (int)f(); }
