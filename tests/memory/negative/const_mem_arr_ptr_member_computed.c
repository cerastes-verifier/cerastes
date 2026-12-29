// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L24
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_ptr_member.c
// Pins: a computed null as the initial value of a `T *const` member of an element is not taken at its word (question 2018; the silent reader of pointer constants)
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

struct slot {
  int *const cell;
  int n;
};

static int x = 1;
static struct slot g[2] = {{(int *)(sizeof(int) - 4), 0}, {&x, 0}};  // <- here

int main(void)
{
  return g[0].cell == NULL;
}
