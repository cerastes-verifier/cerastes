// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 1b and question 2344: code orders two members of a structure while it lives, before free and before the scope ends, and may keep the result
// Pre-registered from record 0088 item 1 (M4.8 session 1, test-mutator-H-4), before any run of the file: verifies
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
  int r = a < b;
  free(h);
  CERASTES_CHECK(r == 1);
  (void)!r;
}

void scope_ended(void)
{
  int r = 0;
  {
    struct S s = {1, 2};
    int *a = &s.x;
    int *b = &s.y;
    r = a < b;
  }
  CERASTES_CHECK(r == 1);
  (void)!r;
}
