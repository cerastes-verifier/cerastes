#include <cerastes.h>
struct S { int m; int a[2]; };
char h(int &);
int h(int &&);
enum E { k = sizeof(h(S{1, {2, 3}}.a[1])) };
int g[sizeof(h(S{1, {2, 3}}.a[1]))];
int f()
{
    CERASTES_CHECK(k == 1);
    return k;
}
