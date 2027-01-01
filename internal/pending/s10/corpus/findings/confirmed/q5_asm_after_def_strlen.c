// EDG drops an asm label on a later declaration of a defined function in C (#1609), so the encoder's refusal of asm
// labels (0046 item 8) has nothing to see. gcc 16 applies the label: the call of strlen below reaches my_len.
// "_strlen" is the symbol of C's strlen on macOS; on Linux it is "strlen".
#include <cerastes.h>
#include <string.h>
static size_t my_len(const char *s)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
static size_t my_len(const char *s) __asm__("_strlen");
int main(void)
{
  char b[3] = {'a', 'b', '\0'};
  int v[3] = {0, 0, 0};
  size_t z = my_len(b);
  size_t k = strlen(b);
  CERASTES_CHECK(z == 0 && k == 2);
  return v[k - 2];
}
