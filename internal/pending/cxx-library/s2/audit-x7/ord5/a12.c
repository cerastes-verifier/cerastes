#include <cerastes.h>
#include <limits.h>
static void sink(const char* f, int a) { (void)f; (void)a; }
#define LOGF(...) sink(__VA_ARGS__)
#define ON_ERR(tag, act) static void on_##tag(void) { act; }
ON_ERR(low, LOGF("%d", INT_MIN))
#define TBL(X) X(a, LOGF("%d", INT_MAX)) X(b, LOGF("%d", 1))
TBL(ON_ERR)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
