#include <cerastes.h>
#include <limits.h>
static void sink(const char* f, int a) { (void)f; (void)a; }
#define LOG_INFO(...) sink(__VA_ARGS__)
#define LOG(lvl, ...) LOG_##lvl(__VA_ARGS__)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    LOG(INFO, "%d", INT_MAX);
    return 1;
}
