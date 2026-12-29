#include <cerastes.h>
#include <stdio.h>
#define LOG_LEVEL 2
#define LOG(lvl, ...) do { if (LOG_##lvl <= LOG_LEVEL) { sink(__VA_ARGS__); } } while (0)
#define LOG_ERROR 1
#define LOG_DEBUG 3
static void sink(int a, int b) { (void)a; (void)b; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    LOG(ERROR, 1, 2);
    LOG(DEBUG, 3, 4);
    return 1;
}
