// expect: rejected cerastes-byte_range @ L22
// expect: rejected cerastes-byte_range @ L30
// expect: rejected cerastes-byte_range @ L37
// expect: rejected cerastes-byte_range @ L44
// expect: rejected cerastes-byte_range @ L51
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_struct_copy.c
// Pins: record 0076 Not built with record 0075 item 12 (C6): `memset`, `memcpy` and `memcmp` over a function-pointer cell and over a structure that holds one
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <string.h>

struct ops {
  int (*cb)(int);
  int k;
};

int set_cell(void)
{
  int (*p)(int) = NULL;
  memset(&p, 0, sizeof p);  // <- here
  return p == NULL;
}

void set_struct(struct ops *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  memset(s, 0, sizeof *s);  // <- here
}

void copy_cell(struct ops *a, struct ops *b)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*b))
{
  memcpy(&a->cb, &b->cb, sizeof a->cb);  // <- here
}

void copy_struct(struct ops *a, struct ops *b)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*b))
{
  memcpy(a, b, sizeof *a);  // <- here
}

int compare_cell(struct ops *a, struct ops *b)
    CERASTES_REQUIRES(cerastes_reads(*a) && cerastes_reads(*b))
    CERASTES_ENSURES(r, cerastes_reads(*a) && cerastes_reads(*b))
{
  return memcmp(&a->cb, &b->cb, sizeof a->cb);  // <- here
}
