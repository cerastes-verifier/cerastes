// expect: error check @ L34
// expect: error check @ L42
// expect: error check @ L50
// expect: error check @ L56
// mode: c23, c++20
// twin: tests/memory/const_arr_member_struct.c
// Pins: vacuity: `CERASTES_CHECK(false)` must fail at the end of each holder of one, two and three such objects and of `main`; `const` structures with array members of each kind
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN, BLUE };

struct item {
  int x;
  int y;
};

struct box {
  bool on[2];
  enum color c[2];
  struct item it[2];
  int g[2][2];
};

static const struct box A = {{true}, {BLUE}, {{1, 2}}, {{3, 4}}};
static const struct box B = {{false, true}, {GREEN}, {{5, 6}, {7, 8}}, {{9}}};
static const struct box C = {{true, true}, {RED}, {{9}}, {{1}}};

int one(void)
{
  int v = 0;
  v = A.it[1].x + A.g[1][1];
  CERASTES_CHECK(false);  // <- here
  return v;
}

int two(void)
{
  int v = 0;
  v = A.it[0].y + B.g[0][0];
  CERASTES_CHECK(false);  // <- here
  return v;
}

int three(void)
{
  int v = 0;
  v = A.g[0][0] + B.it[1].y + (C.on[1] ? 1 : 0);
  CERASTES_CHECK(false);  // <- here
  return v;
}

int main(void)
{
  CERASTES_CHECK(false);  // <- here
  return A.c[0] == B.c[0] && C.it[0].x == 9 ? 0 : 1;
}
