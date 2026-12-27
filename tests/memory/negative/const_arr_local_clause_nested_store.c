// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/const_arr_local_clause_nested.c
// Pins: record 0078 item 2's clause shape for a frozen local array of a structure with a nested structure: a store into the last element's last cell behind a cast that drops `const`
// Pre-registered from record 0078 item 2 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct In {
  int b;
  int c;
};

struct E {
  int a;
  struct In in;
};

int use(void)
{
  const struct E t[2] = {{1, {2, 3}}, {4, {5, 6}}};
  *(int *)&t[1].in.c = 0;  // <- here
  return t[0].a;
}

int main(void)
{
  return 0;
}
