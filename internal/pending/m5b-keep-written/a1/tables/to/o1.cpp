#include <cstddef>
#include <climits>
#include <cstdint>
struct S { int a; int b = 4; int c; };
struct T { int x, y; };
struct U { int m; int n; };
void g(int);
int gi;
int ga[4];
struct D { int v = 7; D() = default; };
int df(T t = T()) { return t.x; }
struct W { W() {} int v; };
int main()
{
    int z0 {};
    int z1 = int();
    S s1 {1};
    T t1 = {};
    T t2 {};
    int a1[3] = {1};
    int a2[4] = {[2] = 5, [3 ... 3] = 6};
    D d {};
    int r = df();
    int *p = &gi;
    int *q = ga;
    int *o = &ga[2];
    int *o2 = ga + 2;
    void (*fp)(int) = g;
    void (*fp2)(int) = &g;
    enum E { A = 1, B };
    int eb = B;
    const char *s = "ab" "cd";
    const char *s2 = "x";
    decltype(nullptr) n1 = nullptr;
    int *n2 = NULL;
    void *n3 = __null;
    float f1 = 1.5f;
    double f2 = 2;
    double f3 = 1.5f;
    int U::*pm = &U::n;
    int *h = new int(3);
    int *h2 = new int[3]{};
    int m1 = __INT_MAX__;
    int m2 = __LINE__;
    int m3 = INT8_MAX;
    int m4 = INT_MAX;
    long l = 3;
    char c = 65;
    int neg = -1;
    int plus = +6;
    int par = (5);
    int sum = 1 + 0;
    int cst = (int)8;
    unsigned u = 9u;
    bool tr = true;
    char ch = 'a';
    char8_t c8 = u8'a';
    size_t sz = sizeof(int);
    int sw = 0;
    switch (sw) { case 1: break; case 'b': break; case B: break; case (3): break; }
}
