#include <stdlib.h>
#include H
int arm(void) [[cerastes::ensures(r, r == 1)]] {
#ifdef CERASTES_H
return 1;
#else
return 2;
#endif
}
int main(void) { return arm(); }
