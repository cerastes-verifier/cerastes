#define N 10
#include <cerastes.h>
int a[N];
int f(int n) CERASTES_REQUIRES(0 <= n && n < N) { return n; }
int main() { return f(0); }
