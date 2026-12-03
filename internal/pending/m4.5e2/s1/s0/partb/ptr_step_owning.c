// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/owning_local_free.c
// Pins: 0065 item 6 and item 18: an owning pointer cannot be stepped: p++ gives the owner a pointer that is not the start of a block the function holds: permission at the update (the owner's value row, 'owning v receives a pointer that is not the start of a block the function holds')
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
