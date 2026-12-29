#include <cerastes.h>
#include <limits.h>
struct opt { int lo; int hi; };
#define FIELD_ID(n) ID_##n
enum { ID_x, ID_y };
#define ROW(n, lo, hi) [FIELD_ID(n)] = { lo, hi }
static const struct opt opts[2] = { ROW(x, 0, INT_MAX), ROW(y, INT_MIN, 0) };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
