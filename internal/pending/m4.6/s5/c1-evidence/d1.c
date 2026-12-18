#define M "abc"
int use(const char *p);
int f(int n)
{
    const char *p = "abc";
    const char *q = "abc";
    for (int i = 0; i < n; i++)
    {
        use("abc");
    }
    use(M);
    use(M);
    return use(p) + use(q);
}
int g(void)
{
    const char *p = "abc";
    return use(p) + use("abc" + 1) + use(&"abc"[1]);
}
int h(void)
{
    int a = "abc"[1];
    return a + "abc"[1];
}
