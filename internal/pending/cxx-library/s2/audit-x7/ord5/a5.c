#include <cerastes.h>
#include <limits.h>
#define ERRS(X) X(LOW, INT_MIN, "low") X(HIGH, INT_MAX, "high") X(MID, 0, "mid")
#define E(n, v, s) ERR_##n,
#define CASE(n, v, s) case ERR_##n: return v;
enum err { ERRS(E) ERR_N };
static int value(enum err e) { switch (e) { ERRS(CASE) case ERR_N: return 0; } return 0; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
