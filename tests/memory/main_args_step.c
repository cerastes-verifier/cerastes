// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 17 (advisor's pin, expected to verify; home M8 if it fails or is refused): argv++ after argc > 0, then argv[0] (the old argv[1]) is either NULL (argc == 1) or non-null: the cell is inside the share argv[0 .. argc] and its load row holds through ARGV_LIVE or null
// Pre-registered from record 0075 item 17 (Part M), before any run: verifies in both modes (prediction)
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  int r = 0;
  if (argc > 0) {
    argv++;
    char *rest = argv[0];
    CERASTES_CHECK(argc < 2 || rest != NULL);
    CERASTES_CHECK(argc != 1 || rest == NULL);
    r = rest != NULL;
  }
  return r;
}
