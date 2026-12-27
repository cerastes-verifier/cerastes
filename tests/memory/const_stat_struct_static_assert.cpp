// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 5 (S15): a C++ constant expression at namespace scope folds a member of a `constexpr` structure to its leaf's value (a `static_assert`, a named constant, an enumerator, an array bound), as it folds a `const` array's element
#include <cerastes.h>

int cell = 1;

struct point {
  int x;
  int y;
};

struct box {
  point in;
  int arr[3];
  int *to;
};

constexpr point P = {3, 4};
constexpr box B = {{1, 2}, {5, 6, 7}, &cell};
static_assert(P.x == 3 && P.y == 4);
static_assert(B.in.y == 2);
static_assert(B.arr[2] == 7);
constexpr int N = P.x;
static_assert(N == 3);
enum { K = B.in.x };
static_assert(K == 1);
int sizes[P.y];

int main(void)
{
  const int *p = &P.y;
  sizes[3] = N + K;
  CERASTES_CHECK(*p == 4 && N == 3 && K == 1 && B.arr[0] == 5);
  return (P.x - 3) + (sizes[3] - 4) + (*p - 4);
}
