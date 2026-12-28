// expect: error postcondition @ L24
// expect: error check @ L30
// mode: c++20
// twin: tests/memory/const_ptr_init_constexpr.cpp
// Pins: record 0078 item 11 (a): wrong values read through C++ `constexpr` pointers to a `constexpr` array and structure
// Pre-registered from record 0078 item 11 and audit P's programs, before this file's first run
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

static constexpr int K[3] = {1, 2, 3};
static constexpr S V = {3, 4};

constexpr const int *pk = K;
static constexpr const S *pv = &V;

static int in_contract()
    CERASTES_ENSURES(r, r == pk[1])
{
  return pk[2];  // <- here
}

int main()
{
  int c = pv->y;
  CERASTES_CHECK(c == 3);  // <- here
  return c + in_contract();
}
