typedef int A3[1 + 2];
template<class T, int N> struct S { T a[N]; };
void f()
{
    const A3 c = {1, 2, 3};
    volatile A3 v = {1};
    int (&r)[3] = const_cast<int (&)[3]>(c);
    S<const int, 1 + 2> s {{1}};
    int m[][3] = {{1}, {2}};
    int k = sizeof(int[2 + 1]);
}
