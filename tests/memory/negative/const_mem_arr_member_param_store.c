// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_member.c
// Pins: the same in a by-value parameter's copy
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

struct shelf {
  struct item stock[2];
  int n;
};

int f(struct shelf s)
{
  *(int *)&s.stock[1].id = 9;  // <- here
  return s.n;
}
