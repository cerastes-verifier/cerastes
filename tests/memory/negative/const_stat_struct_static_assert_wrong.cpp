// expect: error check @ L35
// mode: c++20
// twin: tests/memory/const_stat_struct_static_assert.cpp
// Pins: `B.arr[0]` is 5, not 6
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
  CERASTES_CHECK(*p == 4 && N == 3 && K == 1 && B.arr[0] == 6);  // <- here
  return (P.x - 3) + (sizes[3] - 4) + (*p - 4);
}
