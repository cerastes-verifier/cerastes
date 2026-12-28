struct S { int a, b; };
static struct S gs = {};
int ga[3] = {};
int f(void)
{
    int a[3] = {};
    struct S s = {};
    return a[0] + s.a + gs.a + ga[1];
}
