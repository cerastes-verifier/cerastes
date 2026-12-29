#include <cerastes.h>
#include <limits.h>
static void sink(const char* f, int a) { (void)f; (void)a; }
#define LOG(lvl, fmt, ...) sink(fmt, __VA_ARGS__ - lvl##_LEVEL)
#define WARN_LEVEL 2
static void g(void) { LOG(WARN, "%d", SHRT_MAX); }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
