struct S { int a, b; };
int ga[3] = {};
S gs = {};
int f()
{
    int a[3] = {};
    S s = {};
    S t{};
    S *p = new S{};
    return a[0] + s.a + t.a + p->a;
}
