// expect: error lifetime @ L21
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_local.c
// Pins: a callee keeps a share of one element: the exit states the const share of every `id` and fails
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

// Another unit defines it: it keeps the share it is given.
void keep(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int main(void)
{
  struct item a[2] = {{1, 2}, {3, 4}};
  keep(&a[1]);
  return 0;  // <- here
}
