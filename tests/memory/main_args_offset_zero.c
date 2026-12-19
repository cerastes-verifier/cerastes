// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 17 (the well-formedness row of each argv[i], Audit M0 note 3): argv[0] + k with k == 0 stays inside the block argv[0] points to: the place row 0 <= offset + k <= len holds only from program_start's row `offset <= len` of the loaded pointer (`argv[i]` is a well-formed pointer); drop that row and this verdict flips to out-of-bounds
// Pre-registered from record 0075 item 17 (Part M), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  if (argc > 0) {
    int k = 0;
    char *q = argv[0] + k;
    return q != NULL;
  }
  return argv[argc] != NULL;
}
