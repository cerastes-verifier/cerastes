#include <stdlib.h>
#include "tg.h"
int arm(void) [[cerastes::ensures(r, r == 1)]] {
#ifdef CERASTES_H
return 1;
#else
return 2;
#endif
}
#define LATER
#include "tg.h"
int main(void) { return arm(); }
