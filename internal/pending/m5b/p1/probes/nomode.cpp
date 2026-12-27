#include <numeric>
#include <cstdio>
constexpr char big[300000] {};
int main() { int n = 1;
  (void)sizeof(((int (*)[true ? std::accumulate(big, big + 300000, 3) : n++])0)[0][0]);
  int a = n;
  (void)sizeof(((int (*)[({ int q = 3; int m = 1; m++; for (int i = 0; i < 10; ++i) { q += 0 * m; } q; })])0)[0][0]);
  std::printf("%d %d\n", a, n); return 0; }
