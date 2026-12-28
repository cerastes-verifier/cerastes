// expect: rejected cerastes-byte_range @ L19
// mode: c23, c++20
// twin: tests/memory/const_mem_local_list.c
// Pins: `memcpy` over a whole structure with a `const` member
// Pre-registered from record 0078 item 10 (Part M), before any run: a structure's address has no known bytes whether or not a member is `const` (record 0075 item 12)
#include <cerastes.h>
#include <stddef.h>
#include <string.h>

struct item {
  const int id;
  int count;
};

int f(void)
{
  struct item a = {1, 2};
  struct item b = {3, 4};
  memcpy(&a, &b, sizeof a);  // <- here
  return 0;
}
