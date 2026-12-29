#include <cerastes.h>
#include <limits.h>
static void sink(const char* f, int a) { (void)f; (void)a; }
#define LOG(fmt, ...) sink(fmt, ##__VA_ARGS__)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    LOG("%d", INT_MAX);
    return 1;
}
