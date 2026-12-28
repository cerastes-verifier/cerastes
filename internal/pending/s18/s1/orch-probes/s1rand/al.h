#include <cerastes.h>
extern int counter;
int bump(int x) CERASTES_REQUIRES(0 <= x && x < 5) CERASTES_ENSURES(r, r == x + 1);
