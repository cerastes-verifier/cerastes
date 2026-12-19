// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 17 (advisor's pin, expected to verify; home M8 if it fails or is refused): argv[0] stored in a global pointer and reloaded in main: the stored pointer is argv[0], whose block ARGV_LIVE holds of (argc > 0), so the reload's load row holds
// Pre-registered from record 0075 item 17 (Part M), before any run: verifies in both modes (prediction)
#include <cerastes.h>
#include <stddef.h>

static char *saved;

int main(int argc, char **argv)
{
  if (argc > 0) {
    saved = argv[0];
    char *again = saved;
    CERASTES_CHECK(again != NULL);
    return again != NULL;
  }
  return 0;
}
