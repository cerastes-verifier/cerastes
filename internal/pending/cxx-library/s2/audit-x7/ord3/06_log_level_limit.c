#include <cerastes.h>
#include <limits.h>
#define LOG_LEVEL_ERROR 0
#define LOG_LEVEL_DEBUG 3
static void sink(int l, int a) { (void)l; (void)a; }
#define LOG(lvl, ...) sink(LOG_LEVEL_##lvl, __VA_ARGS__)
#define LOGE(...) LOG(ERROR, __VA_ARGS__)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    LOGE(INT_MAX);
    LOG(DEBUG, INT_MIN);
    return 1;
}
