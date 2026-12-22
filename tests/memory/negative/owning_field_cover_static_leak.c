// expect: error leak @ L31
// mode: c23, c++20
// twin: tests/memory/owning_field_cover.c
// Pins: 0055 item 3 ("Covered atoms"): a function whose output atom owns(*r) is covered on some paths returns a fresh structure on another (return x;): the block of its owning field is a block the caller can no longer receive, so the function leaks it: reported at the closing line (s3_lost2.c)
// Pre-registered from record 0055 item 3 and question 725: the same leak at the closing brace of pick, with no escaped function that reaches `s` (`pick` is `static` and its caller is `main`: a `static` `pick` under an exported caller would still be refused)
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

struct buf *get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

static struct buf *pick(int c)
    CERASTES_ENSURES(r, cerastes_owns(*r))
{
  static struct buf s;
  struct buf *x = get();
  if (x == NULL) {
    return &s;
  }
  if (c != 0) {
    free(x->data);
    x->data = NULL;
    return &s;
  }
  return x;
}  // <- here

int main(void)
{
  struct buf *p = pick(0);
  return p->n;
}
