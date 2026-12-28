// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/const_mem_const_array.c
// Pins: a store into the plain member of an element of the static array
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static const struct item F[2] = {{1, 2}, {3, 4}};

int main(void)
{
  const struct item a[2] = {{5, 6}, {7, 8}};
  const int *w = &F[1].count;
  *(int *)w = 4;  // <- here
  CERASTES_CHECK(F[1].id == 3 && F[1].count == 4 && a[1].id == 7 && a[0].count == 6);
  if (F[1].id != 3 || F[1].count != 4 || a[1].id != 7 || a[0].count != 6) {
    return 1;
  }
  return 0;  // end
}
