// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/const_mem_kinds.c
// Pins: a store into the last element of the array of `const` pointers
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdbool.h>

typedef const int cint;
enum color { RED, GREEN };

struct rec {
  const bool on;
  const enum color tint;
  const char letter;
  const long big;
  cint via;
  int *const tbl[2];
  int n;
};

int main(void)
{
  int x = 1;
  int y = 2;
  struct rec r = {true, GREEN, 'a', 7L, 8, {&x, &y}, 0};
  *r.tbl[1] = 9;
  *(int **)&r.tbl[1] = &y;  // <- here
  r.n = r.via + r.letter;
  CERASTES_CHECK(r.on && r.tint == GREEN && r.big == 7 && r.via == 8 && y == 9 && r.n == 8 + 'a');
  if (!r.on || r.tint != GREEN || r.big != 7 || r.via != 8 || y != 9 || x != 1 || r.n != 8 + 'a') {
    return 1;
  }
  return 0;  // end
}
