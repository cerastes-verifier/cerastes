#include <cerastes.h>
#include <stddef.h>

typedef int (*cb_t)(int);
extern int counter;
int inc(int x);

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(counter) && counter < 100)
    CERASTES_ENSURES(cerastes_owns(counter) && counter == cerastes_old(counter) + 1);

cb_t pick(void)
    CERASTES_ENSURES(r, r == inc);

int *where(void)
    CERASTES_ENSURES(r, r == &counter);
