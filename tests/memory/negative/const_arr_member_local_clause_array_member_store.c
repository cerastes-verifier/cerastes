// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/const_arr_member_local_clause_array_member.c
// Pins: record 0078 item 2's clause shape for a frozen local structure's array member of a structure with an array member: a store into the last element's last cell behind a cast that drops `const`
// Pre-registered from record 0078 item 2 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct E {
  int a;
  int v[3];
};

struct W {
  struct E t[2];
};

int use(void)
{
  const struct W w = {{{1, {2, 3, 4}}, {5, {6, 7, 8}}}};
  *(int *)&w.t[1].v[2] = 0;  // <- here
  return w.t[0].a;
}

int main(void)
{
  return 0;
}
