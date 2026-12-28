int f()
{
    int *h = new int(3);
    int m = __LINE__ + __INT_MAX__;
    return *h + m;
}
