#include <cerastes.h>
#include <cmath>
char labs(short c);
int f() CERASTES_ENSURES(r, r == 1) { char b[sizeof(labs(1L))] = {}; return (int)sizeof(b); }
int main() { return f(); }
