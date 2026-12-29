// expect: rejected cerastes-unsupported_declaration @ L19
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_member.c
// Pins: a `const` member that holds an array of such structures stays refused (M8)
// Pre-registered from record 0078 item 10 (clarified in session 6); the tag and the line are the first run's to confirm
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

struct shelf {
  struct item stock[2];
};

struct shop {
  const struct shelf k;  // <- here
  int n;
};

int f(const struct shop *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(cerastes_reads(*s))
{
  return s->n;
}
