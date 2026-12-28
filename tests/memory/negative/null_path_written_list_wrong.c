// expect: error postcondition @ L37
// expect: error postcondition @ L44
// expect: error postcondition @ L51
// expect: error postcondition @ L58
// expect: error postcondition @ L65
// expect: error postcondition @ L72
// expect: error postcondition @ L79
// expect: error postcondition @ L86
// expect: error postcondition @ L98
// c-only: in C++ an enumerator as the index of an array that is not `constexpr` is refused (an older rule); the `.cpp` file has the C++ forms
// twin: tests/memory/null_path_written_list.c
// Pins: record 0084 C1 (a) and (e) as built for the merge: each function claims the value that the neighbour of the place read would give, so the read is
// of the right place
#include <cerastes.h>

static int g = 0;

struct M { int* p[2]; };
struct X { int* x; int n; };
struct P { int* p; int n; };
struct B { struct P it[2]; };

enum { MID = 1 };
static const int K = 1;

static int* const q[4] = {&g, &g, 0, &g};
static const struct M m = {{0, &g}};
static const struct X T[3] = {{&g, 10}, {0, 20}, {&g, 30}};
static int* const partly[4] = {&g, 0, &g};
static const struct P U[3] = {{&g, 10}, {0, 20}, {&g, 30}};
static const struct B b = {{{0, 5}, {&g, 9}}};

int of_an_element(void)
    CERASTES_ENSURES(r, r == 0)
{
  int* p = q[2];
  return p == 0;  // <- here
}

int of_a_member_array(void)
    CERASTES_ENSURES(r, r == 0)
{
  int* p = m.p[0];
  return p == 0;  // <- here
}

int of_a_member_of_an_element(void)
    CERASTES_ENSURES(r, r == 0)
{
  int* p = T[1].x;
  return p == 0;  // <- here
}

int by_an_enumerator(void)
    CERASTES_ENSURES(r, r == 0)
{
  int* p = T[MID].x;
  return p == 0;  // <- here
}

int by_a_const_object(void)
    CERASTES_ENSURES(r, r == 0)
{
  int* p = T[K].x;
  return p == 0;  // <- here
}

int of_a_left_out_place(void)
    CERASTES_ENSURES(r, r == 0)
{
  int* p = partly[3];
  return p == 0;  // <- here
}

int a_copy_of_an_element(void)
    CERASTES_ENSURES(r, r == 30)
{
  struct P t = U[1];
  return t.n + (t.p == 0);  // <- here
}

int a_copy_of_a_member_element(void)
    CERASTES_ENSURES(r, r == 9)
{
  struct P t = b.it[0];
  return t.n + (t.p == 0);  // <- here
}

int of_automatic_objects(void)
    CERASTES_ENSURES(r, r == 14)
{
  int* const lq[3] = {&g, 0, &g};
  const struct X lT[2] = {{&g, 1}, {0, 2}};
  const struct P lU[2] = {{&g, 10}, {0, 20}};
  int* p = lq[1];
  int* s = lT[1].x;
  struct P t = lU[1];
  return t.n + (p == 0) + (s == 0) + (t.p == 0) + 1;  // <- here
}
