// expect: error check @ L20
// expect: error check @ L29
// expect: error check @ L35
// mode: c23, c++20
// twin: tests/memory/matrix_enum_bool.c
// Pins: 0064 items 2, 3 and 9: in each function or listed value one false claim: the cell the write did not reach keeps
// its enumerator or its `false`, and the global enum matrix holds its listed values, not a neighbour's
// Pre-registered before any run (M4.8 session 1, pairs): three errors, `check` at each marked line
#include <cerastes.h>

enum color { RED, GREEN, BLUE };

static enum color ge[2][2] = {{GREEN, RED}, {RED, BLUE}};

int local_enum(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2)
{
  enum color e[2][2] = {{RED, RED}, {RED, RED}};
  e[i][j] = GREEN;
  CERASTES_CHECK(e[1][1] == GREEN);  // <- here
  return e[0][0] == GREEN ? 1 : 0;
}

int local_bool(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2)
{
  bool b[2][2] = {{false, false}, {false, false}};
  b[i][j] = true;
  CERASTES_CHECK(b[1][1]);  // <- here
  return b[0][0] ? 1 : 0;
}

int main(void)
{
  CERASTES_CHECK(ge[1][1] == GREEN);  // <- here
  return ge[0][0] == GREEN ? 0 : 1;
}
