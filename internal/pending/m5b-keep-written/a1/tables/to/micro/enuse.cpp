enum E { RED, GREEN = 5, BIG = 1 + 1 };
int g = GREEN;
int f(int n)
{
    enum E a[3] = {RED, GREEN, BIG};
    enum E y = GREEN;
    int z = BIG;
    switch (n) { case GREEN: return 1; case BIG: return 2; }
    return a[0] + y + z + GREEN;
}
