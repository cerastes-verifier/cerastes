// expect: error permission @ L16
// mode: c23, c++20
// twin: tests/memory/const_arr_member_local_clause_rows.c
// Pins: record 0078 item 2's clause shape for a frozen local structure's array member of rows: a store into the last element's last cell behind a cast that drops `const`
// Pre-registered from record 0078 item 2 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct W {
  int t[2][3];
};

int use(void)
{
  const struct W w = {{{1, 2, 3}, {4, 5, 6}}};
  *(int *)&w.t[1][2] = 0;  // <- here
  return w.t[0][0];
}

int main(void)
{
  return 0;
}
