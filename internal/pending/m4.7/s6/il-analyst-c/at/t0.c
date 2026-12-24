int *f(void)
{
    static int n;
    static int m;
    m = 1;
    return &n;
}
