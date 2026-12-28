int f()
{
    int a[3] = {1, 2, 3};
    int t = 0;
    for (int v : a) { t += v; }
    return t;
}
