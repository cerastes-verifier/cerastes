// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/owning_field_alloc.c
// Pins: 0065 item 6 and item 18 (il-analyst-3's report 2, finding 9): an owning MEMBER stepped through a pointer, p->q++ with q an owning member of the structure p owns: the step loses the block the member held, so the function returns while it still owns an allocation that its ensures does not hand back: leak, reported at the closing brace where the ending row runs (the frozen binary's probe of the sibling p->q = NULL on the same program shape reports leak at the closing brace, not at the update: a stepped owning member of a structure LOCAL reports leak at the update, il-analyst-3's s.q++); the first run decides which of the two lines, question 160. FIRST RUN (question 160): neither: permission at the update L17 ("owning field p->q receives a pointer that is not the start of a block the function holds"), the designed reason (the step loses the block) in the category the store rule gives, and no leak row
// Pre-registered from record 0065 item 6 and a frozen-binary probe (build/m4.5e2/t9/o2.c), before any run on the joined build
#include <cerastes.h>
#include <stddef.h>
struct buf {
  int *q CERASTES_OWNING;
  int n;
};

void step_member(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q != NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q++;  // <- here
}
