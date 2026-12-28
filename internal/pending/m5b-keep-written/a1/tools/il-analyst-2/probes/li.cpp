int x{5};
int y = {6};
struct S{int a; long b;}; S s{7, 8};
long z{9};
int *q{nullptr};
int arr[2]{1,2};
void f(int); void g(){ f({3}); int *r = new int{4}; auto t = new int(5); }
