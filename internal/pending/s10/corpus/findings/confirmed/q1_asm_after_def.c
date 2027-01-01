// EDG drops an asm label on a later declaration of a defined function (#1609, GNU C's rule), so the encoder's refusal of
// asm labels (0046 item 8) has nothing to see. clang applies the label: the call of exit below reaches my_exit.
// "_exit" is the symbol of C's `exit` on macOS; on Linux it is "exit".
#include <cerastes.h>
#include <stdlib.h>
static void my_exit(int s)
    CERASTES_ENSURES(1 == 1)
{
  (void)s;
}
static void my_exit(int s) __asm__("_exit");
int main(void)
{
  int z = 0;
  my_exit(0);
  exit(0);
  return 1 / z;
}
