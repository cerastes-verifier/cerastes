#include <cerastes.h>
#include <stddef.h>

enum { LIMIT = 10 };
static const int cap = 10;
static const int table[3] = {1, 2, 3};

int measure(void)
    CERASTES_ENSURES(r, 0 <= r && r <= LIMIT && r <= cap);

int first(void)
    CERASTES_ENSURES(r, r == table[0]);
