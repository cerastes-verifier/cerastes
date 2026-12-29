// expect: error permission @ L17
// expect: frontend-warning var_with_uninitialized_field @ L16
// c-only: C++ has no default constructor for a `const` member
// twin: tests/memory/const_mem_arr_local_noinit.c
// Pins: C: a store through a cast into `id` of an array that has no initializer
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

int main(void)
{
  struct item a[2];
  *(int *)&a[0].id = 9;  // <- here
  return a[0].count;
}
