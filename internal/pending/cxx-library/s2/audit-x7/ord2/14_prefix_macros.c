#include <cerastes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <float.h>
#include <stdatomic.h>
#include <stdio.h>
#define P(n) app_##n
#define S(n) n##_s
#define G(a, b) a##_##b
#define H(a, b) a##__##b
#define T(n) struct n##_t
#define E(n) E_##n
static int P(run)(void) CERASTES_ENSURES(r, r == 1) { return 1; }
static int G(app, size)(void) CERASTES_ENSURES(r, r == 1) { return 1; }
static int H(app, step)(void) CERASTES_ENSURES(r, r == 1) { return 1; }
enum { E(NONE), E(MAX), E(LIMITS) };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return P(run)() && G(app, size)() && H(app, step)();
}
