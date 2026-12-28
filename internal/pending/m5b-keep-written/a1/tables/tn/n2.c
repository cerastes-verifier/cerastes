int g[] = {[5] = 1};
char cs[] = "xy";
char cs2[10] = "xy";
struct F { int n; int d[]; };
struct W { _BitInt(1 + 7) b : 2 * 2; int c : sizeof(int) - 1; };
_Alignas(16) char buf[4];
void f(int p[static 3], int q[4 + 1]);
int f2(void)
{
    int a[] = {1, 2};
    int *cl = (int[]){1, 2, 3};
    int c2 = sizeof((int[]){1, 2});
    int *d = (int[4]){[2 ... 3] = 7};
    return a[0] + cl[0] + c2 + d[0];
}
