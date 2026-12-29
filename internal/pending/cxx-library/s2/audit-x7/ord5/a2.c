#include <cerastes.h>
#include <limits.h>
static void sink(const char* f, int a) { (void)f; (void)a; }
#define LOG_WARN(...) sink(__VA_ARGS__)
#define LOG(lvl, ...) LOG_##lvl(__VA_ARGS__)
static void g(void) { LOG(WARN, "%d", INT_MAX); LOG(WARN, "%d", 1); }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
