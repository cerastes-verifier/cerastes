#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <limits.h>
#include <stdio.h>
struct S { int a, b; };
int gi;
int ga[4];
static int *gp = &gi;
static int *gq = ga;
static int *gr = &ga[2];
static int *gs = ga + 1;
static int *gn = NULL;
static int *gn2 = 0;
static void (*gfp)(void) = 0;
static struct S gs1 = {1};
static struct S gs2 = {};
static struct S gs3 = {.b = 2};
static int garr[5] = {[3] = 1};
static char gstr[] = "abc";
static char gstr2[8] = "abc";
static const char *gstrp = "abc";
static struct { int x; const char *n; int *p; } gtab = {1, "n", &gi};
static double gd = 1;
static const int gk = 3;
static int gk2 = gk + 1;
enum { EA = 2, EB, EC = EB * 2 };
static const size_t gsz = sizeof(struct S);
_Static_assert(EA == 2, "m");
int f(int n)
{
    int z = {};
    struct S s = {};
    struct S s2 = {0};
    int a[4] = {[1] = 2};
    int *p = NULL;
    void *v = (void *)0;
    static int st;
    static int st2 = 5;
    const int ce = 4;
    int x = INT8_MAX;
    int y = __INT_MAX__ + __LINE__ + INT_MAX + EOF + CHAR_BIT;
    size_t sz = sizeof(int);
    switch (n) { case 1: case EA: case (3): case 'x': break; default: break; }
    int m = ce;
    char cc = 'a';
    int bin = 0b101;
    wchar_t wc = L'a';
    return n + st2 + ce;
}
int main(void)
{
    (void)f(1);
}
