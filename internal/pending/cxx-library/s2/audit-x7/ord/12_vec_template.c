#include <cerastes.h>
#include <stddef.h>
#include <string.h>
#include <stdint.h>
#define T int
#define PASTE3_(a, b, c) a##b##c
#define PASTE3(a, b, c) PASTE3_(a, b, c)
#define NAME(n) PASTE3(T, _, n)
static size_t NAME(size)(size_t n) CERASTES_ENSURES(r, r == n) { return n; }
static T NAME(max)(T a, T b) CERASTES_ENSURES(r, r >= a && r >= b) { return a > b ? a : b; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return NAME(max)(1, 1);
}
