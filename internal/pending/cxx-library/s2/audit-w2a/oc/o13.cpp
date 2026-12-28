#include <cstdlib>
#if defined(__cplusplus)
#include <cerastes.h>
#endif
#ifndef CERASTES_H
#error "need cerastes"
#endif
int id(int x) CERASTES_ENSURES(r, r == x) { return x; }
int main() { return 0; }
