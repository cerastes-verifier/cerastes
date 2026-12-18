// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (b): a constant count of 1 keeps the one-object path (`K == 1`): `malloc(1)` and `calloc(1, 1)` give one `char` object (`*p`), exactly as `malloc(sizeof(char))` (own_payload_char.c), not a counted block
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes (as today: these spellings are the one-object path)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int one_malloc(void)
    CERASTES_ENSURES(r, r == 5 || r == -1)
{
  char *p = (char *)malloc(1);
  if (p == NULL) {
    return -1;
  }
  *p = 5;
  int v = *p;
  free(p);
  return v;
}

int one_calloc(void)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  char *p = (char *)calloc(1, 1);
  if (p == NULL) {
    return -1;
  }
  int v = *p;
  CERASTES_CHECK(v == 0);
  free(p);
  return v;
}
