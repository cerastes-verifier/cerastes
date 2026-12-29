#include <cerastes.h>
#include <math.h>
#include <stdio.h>
#define log(...) ((void)0)
#define info(fmt, ...) log(fmt __VA_OPT__(,) __VA_ARGS__)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
