// expect: error leak @ L17
// mode: c23, c++20
// twin: tests/memory/owning_local_free.c
// Pins: 0065 item 6 and item 18: an owning pointer cannot be stepped: p++ gives the owner a pointer that is not the start of a block the function holds: leak at the update (the leak ending row comes before the owner's value row, so one fault gives one report: il-analyst-3's finding, record item 6 as amended; the first report of the same update used to be permission, a neighbouring category, question 160) (the owner's value row, 'owning v receives a pointer that is not the start of a block the function holds')
// Pre-registered from record 0065 item 6, before any run
#include <cerastes.h>

#include <stdlib.h>

int stepped_owner(void)
{
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  *p = 7;
  p++;  // <- here
  return 0;
}
