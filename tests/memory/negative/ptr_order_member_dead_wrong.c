// expect: error lifetime @ L24
// expect: error lifetime @ L37
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_dead.c
// Pins: 0088 item 1b and question 2344: whatever is decided there for a check, CODE that orders two members of a structure that was freed, or whose scope has ended, is reported
// Pre-registered from record 0088 item 1 (M4.8 session 1, test-mutator-H-4), before any run of the file: one lifetime error in each function
#include <cerastes.h>
#include <stdlib.h>

struct S {
  int x;
  int y;
};

void freed(void)
{
  struct S *h = (struct S *)malloc(sizeof(struct S));
  if (h == NULL) {
    return;
  }
  int *a = &h->x;
  int *b = &h->y;
  free(h);
  int r = a < b;  // <- here
  (void)!r;
}

void scope_ended(void)
{
  int *a = NULL;
  int *b = NULL;
  {
    struct S s = {1, 2};
    a = &s.x;
    b = &s.y;
  }
  int r = a < b;  // <- here
  (void)!r;
}
