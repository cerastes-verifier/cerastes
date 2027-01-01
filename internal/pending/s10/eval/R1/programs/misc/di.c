#include <stdio.h>
struct in { int a; int b; };
struct o { struct in in; int c; };
static int n;
static int f(void) { n = n + 1; return 7; }
int main(void)
{
    struct in v = {7, 8};
    struct o x = { .in = v, .in.b = 5 };
    struct o y = { .in = {1, 2}, .in.b = 5 };
    struct o z = { .in.a = 1, .in = {.b = 2} };
    struct in w = { .a = f(), .a = 3 };
    int arr[2] = { [0] = f(), [0] = 4 };
    printf("%d %d | %d %d | %d %d | %d n=%d | %d\n", x.in.a, x.in.b, y.in.a, y.in.b, z.in.a, z.in.b, w.a, n, arr[0]);
    return 0;
}
