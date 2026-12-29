// expect: error lifetime @ L26
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_member.c
// Pins: a callee keeps a share of an element of a member array: the exit states the const share of every `id` and fails
// Record 0078 item 10 (clarified in session 6)
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

struct shelf {
  int n;
  struct item stock[2];
};

// Another unit defines it: it keeps the share it is given.
void keep(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int main(void)
{
  struct shelf s = {2, {{1, 2}, {3, 4}}};
  keep(&s.stock[1]);
  return 0;  // <- here
}
