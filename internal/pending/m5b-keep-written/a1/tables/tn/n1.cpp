#include <initializer_list>
template<class T> struct A { T v[sizeof(T)]; };
template<int N> void h() { int a[N * 2]; (void)a; }
struct B { int x : 1 + 2; };
struct alignas(2 * 4) C { char c; };
typedef int V __attribute__((vector_size(4 * 4)));
struct S { explicit(sizeof(int) == 4) S(int) {} };
void n() noexcept(1 == 1);
void m() noexcept(false);
enum E : char { E0 };
int f(int k)
{
    int a[] = {1, 2, 3};
    char s[] = "abc";
    int b[2][3] = {{1}};
    int *p = new int[3]{1};
    int *q = new int[k];
    auto *cl = &(int[]){1, 2}[0];
    decltype(a) a2;
    int sz = sizeof(int[3]);
    _BitInt(4 + 4) bi = 1;
    V vv = {1, 2, 3, 4};
    alignas(2 * 4) int al = 0;
    int __attribute__((aligned(1 << 3))) al2 = 0;
    A<int> x;
    h<3>();
    const char *lit = "hello";
    auto il = {1, 2};
    switch (k) { case 1 ... 3: break; default: break; }
    return a[0] + x.v[0] + (int)bi + al + al2 + sz;
}
