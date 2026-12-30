// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 items 2, 3 and 9 (Part E): matrices of an enumeration and of `bool`, local and with static storage: written
// and read at symbolic indexes, and the listed values of the global ones are known in `main`
// Pre-registered before any run (M4.8 session 1, pairs): verifies
#include <cerastes.h>

enum color { RED, GREEN, BLUE };

static enum color ge[2][2] = {{GREEN, RED}, {RED, BLUE}};
static bool gb[2][2] = {{true, false}, {false, true}};

int local_enum(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2)
    CERASTES_ENSURES(r, r == 1)
{
  enum color e[2][2] = {{RED, RED}, {RED, RED}};
  e[i][j] = GREEN;
  return e[i][j] == GREEN ? 1 : 0;
}

int local_bool(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2)
    CERASTES_ENSURES(r, r == 1)
{
  bool b[2][2] = {{false, false}, {false, false}};
  b[i][j] = true;
  CERASTES_CHECK(b[i][j]);
  return b[i][j] ? 1 : 0;
}

int main(void)
{
  CERASTES_CHECK(ge[0][0] == GREEN && ge[1][1] == BLUE && ge[0][1] == RED);
  CERASTES_CHECK(gb[0][0] && !gb[0][1] && gb[1][1]);
  int i = 1;
  int j = 0;
  ge[i][j] = BLUE;
  gb[i][j] = true;
  CERASTES_CHECK(ge[1][0] == BLUE && ge[0][1] == RED);
  CERASTES_CHECK(gb[1][0] && !gb[0][1]);
  return local_enum(0, 1) + local_bool(1, 0) - 2 + (ge[1][0] == BLUE ? 0 : 1) + (gb[1][0] ? 0 : 1);
}
