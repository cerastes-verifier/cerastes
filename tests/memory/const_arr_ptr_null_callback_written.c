// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a written null is null as a cell of a `const` matrix of function pointers and as an element's callback member, static and local
// Pre-registered from record 0078 item 7 (Part A), before edg-backend-b's build
#include <cerastes.h>
#include <stddef.h>

static int same(int x)
{
  return x;
}

struct ops {
  int (*f)(int);
  int n;
};

static int (*const F[1][4])(int) = {{NULL, 0, nullptr, same}};
static const struct ops O[4] = {{NULL, 1}, {0, 2}, {nullptr, 3}, {same, 4}};

static void nullf(int (*f)(int))
    CERASTES_REQUIRES(f == NULL)
{
  (void)f;
}

static void files(void)
{
  nullf(F[0][0]);
  nullf(F[0][1]);
  nullf(F[0][2]);
  nullf(O[0].f);
  nullf(O[1].f);
  nullf(O[2].f);
}

static void locals(int i)
    CERASTES_REQUIRES(i == 0)
{
  int (*const L[1][4])(int) = {{NULL, 0, nullptr, same}};
  const struct ops P[4] = {{NULL, 1}, {0, 2}, {nullptr, 3}, {same, 4}};
  nullf(L[0][i]);
  nullf(L[0][i + 1]);
  nullf(L[0][i + 2]);
  nullf(P[0].f);
  nullf(P[1].f);
  nullf(P[2].f);
}

int main(void)
{
  files();
  locals(0);
  return 0;
}
