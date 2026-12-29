#include <cerastes.h>
#include <limits.h>
#define STATES(X) X(IDLE, 0) X(RUN, 1) X(LIMIT, INT_MAX)
#define ST_ENUM(n, v) ST_##n = v,
#define ST_CASE(n, v) case ST_##n:
enum st { STATES(ST_ENUM) };
static int known(enum st s) { switch (s) { STATES(ST_CASE) return 1; } return 0; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
