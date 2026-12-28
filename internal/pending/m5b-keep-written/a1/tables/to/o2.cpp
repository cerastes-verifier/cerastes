struct P { int a, b; };
struct Q { int a; P p; int arr[2]; };
struct R { int a = 1; int b; int c = 2 * 3; };
int take(P p);
int f(int k)
{
    int r = take(P{21, 22});
    Q q {1, {2}, {3}};
    Q q2 = {.a = 1, .arr = {[1] = 3}};
    R r1 {};
    R r2 {5};
    R r3 {5, 6};
    const P cp {1, 2};
    int x = (k > 0) ? 0 : 1;
    int y = true ? 13 : 14;
    constexpr int yc = true ? 13 : 14;
    int e = (1, 0);
    int e2 = 0;
    const int N = 3;
    int u = N;
    int g1[] = {1, 2, 3};
    int rr[100] = {};
    int two[2][3] = {{1}, {2, 3}};
    long long big = 0LL;
    int zz = 0;
    int casted = static_cast<int>(0);
    int functional = int(0);
    float ff = 0.0f;
    double dd = -0.0;
    return u + rr[0];
}
P make() { return {1, 2}; }
P make2() { return {}; }
