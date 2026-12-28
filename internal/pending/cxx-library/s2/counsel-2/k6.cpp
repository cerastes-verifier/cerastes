#include <stdlib.h>
#ifndef CERASTES_H
#include <cerastes.h>
#endif
int f(int x) CERASTES_ENSURES(r, r == x) { return x; }
int main() { return f(1); }
