#include <cerastes.h>
struct S { int m; int a[2]; };
char h(int &);
int h(int &&);
int f()
{
    int n = (int) sizeof(h(S{1, {2, 3}}.a[1]));
    CERASTES_CHECK(n == 1);
    return n;
}
