#include <cerastes.h>
#include <stdexcept>
int toupper(long c) CERASTES_ENSURES(r, r == 7) { return 7; }
int f() CERASTES_ENSURES(r, r == 7) { return toupper(1); }
int main() { return f(); }
