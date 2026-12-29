// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_ptr_member.c
// Pins: the same in a global array (`program_start`)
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
static int y = 2;
static struct slot g[2] = {{&x, 0}, {&y, 0}};

int main(void)
{
  *(int **)&g[1].cell = &x;  // <- here
  return 0;
}
