// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 11 (a): C++ `constexpr` and namespace-scope `const` pointers to a `constexpr` array, scalar and structure
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: verified
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

static constexpr int K[3] = {1, 2, 3};
static constexpr int N = 5;
static constexpr S V = {3, 4};

constexpr const int *pk = K;
static constexpr const int *pn = &N;
static constexpr const S *pv = &V;

static int in_contract()
    CERASTES_ENSURES(r, r == pk[2] && r == 3)
{
  return pk[2];
}

int main()
{
  int a = pk[1];
  int b = *pn;
  int c = pv->y;
  int d = in_contract();
  CERASTES_CHECK(a == 2 && b == 5 && c == 4 && d == 3);
  return a + b + c + d - 14;
}
