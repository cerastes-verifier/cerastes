// expect: verified
// expect: native-ok
// Pins: record 0084 C1 (a) and (e) as built for the merge: the same paths in C++, over `constexpr` and `const` objects, with `nullptr`. Each list has a non-null or
// different neighbour beside the place read. The twins claim the neighbour's value
#include <cerastes.h>

static int g = 0;

struct M { int* p[2]; };
struct X { int* x; int n; };
struct P { int* p; int n; };
struct B { P it[2]; };

enum { MID = 1 };
constexpr int K = 1;

constexpr int* q[4] = {&g, &g, nullptr, &g};
constexpr M m = {{nullptr, &g}};
constexpr X T[3] = {{&g, 10}, {nullptr, 20}, {&g, 30}};
constexpr int* partly[4] = {&g, nullptr, &g};
constexpr P U[3] = {{&g, 10}, {nullptr, 20}, {&g, 30}};
const B b = {{{nullptr, 5}, {&g, 9}}};

int of_an_element()
    CERASTES_ENSURES(r, r == 1)
{
  int* p = q[2];
  return p == nullptr;
}

int of_a_member_array()
    CERASTES_ENSURES(r, r == 1)
{
  int* p = m.p[0];
  return p == nullptr;
}

int of_a_member_of_an_element()
    CERASTES_ENSURES(r, r == 1)
{
  int* p = T[1].x;
  return p == nullptr;
}

int by_an_enumerator()
    CERASTES_ENSURES(r, r == 1)
{
  int* p = T[MID].x;
  return p == nullptr;
}

int by_a_const_object()
    CERASTES_ENSURES(r, r == 1)
{
  int* p = T[K].x;
  return p == nullptr;
}

int of_a_left_out_place()
    CERASTES_ENSURES(r, r == 1)
{
  int* p = partly[3];
  return p == nullptr;
}

int a_copy_of_an_element()
    CERASTES_ENSURES(r, r == 21)
{
  P t = U[1];
  return t.n + (t.p == nullptr);
}

int a_copy_of_a_member_element()
    CERASTES_ENSURES(r, r == 6)
{
  P t = b.it[0];
  return t.n + (t.p == nullptr);
}

int of_automatic_objects()
    CERASTES_ENSURES(r, r == 24)
{
  constexpr int* lq[3] = {&g, nullptr, &g};
  const X lT[2] = {{&g, 1}, {nullptr, 2}};
  const P lU[2] = {{&g, 10}, {nullptr, 20}};
  int* p = lq[1];
  int* s = lT[1].x;
  P t = lU[1];
  return t.n + (p == nullptr) + (s == nullptr) + (t.p == nullptr) + 1;
}
