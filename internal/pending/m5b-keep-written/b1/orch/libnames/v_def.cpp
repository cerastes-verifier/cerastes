#include <cerastes.h>
#include <string>
#ifdef LC_ALL
#define V 1
#else
#define V 2
#endif
int f() CERASTES_ENSURES(r, r == 2) { return V; }
int main() { return f(); }
