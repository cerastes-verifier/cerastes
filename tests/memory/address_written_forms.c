// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0084 C1 (a) with question 2020: an initial value written `&v`, `(int*)(&v)` or as the name of an array is read as that address as before: globals, a `static` local, a structure's member, an array's elements, and in code the arguments, returns, comparisons and contracts. Twin: negative/address_written_forms_wrong.c
#include <stddef.h>
#include <cerastes.h>

struct S { int* p; int n; };
static int g;
static int h;
static int arr[3];

static int* G_address = &g;
static int* G_decay = arr;
static int* G_cast = (int*)(&g);
static struct S G_member = {&g, 1};
static int* G_elements[2] = {&g, &h};

int static_local(void)
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]] static int* p = &g;
  return 1;
}

static int* first(void)
    CERASTES_ENSURES(r, r == &g)
{
  return &g;
}

int automatic(void)
    CERASTES_ENSURES(r, r == 2)
{
  int* p = &g;
  struct S s = {&h, 1};
  int n = 0;
  if (p == first()) { n = n + 1; }
  if (s.p == &h) { n = n + 1; }
  return n;
}

int main(void)
{
  CERASTES_CHECK(G_address == &g);
  CERASTES_CHECK(G_decay == arr);
  CERASTES_CHECK(G_cast == &g);
  CERASTES_CHECK(G_member.p == &g);
  CERASTES_CHECK(G_elements[1] == &h);
  if (G_address != &g || G_decay != arr || G_cast != &g || G_member.p != &g || G_elements[1] != &h) {
    return 1;
  }
  return 0;
}
