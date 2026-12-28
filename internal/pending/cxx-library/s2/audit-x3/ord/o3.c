#include <cerastes.h>
#include <stdio.h>
#include <limits.h>
#define LOG(fmt, ...) printf(fmt, ##__VA_ARGS__)
#define LOG2(fmt, ...) printf(fmt __VA_OPT__(,) __VA_ARGS__)
int main(void)
{
    int x = 3;
    LOG("%d\n", INT_MAX);
    LOG2("%d %d\n", x, INT_MAX);
    LOG("hi\n");
    return 0;
}
