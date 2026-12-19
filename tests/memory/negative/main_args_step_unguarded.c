// expect: error out-of-bounds @ L13
// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/main_args_step.c
// Pins: 0075 item 17 (advisor's pin argv++; home M8): argv++ then argv[0] without the argc > 0 guard reads the cell argv[1], outside the share when argc is 0: out-of-bounds and permission at the read
// Pre-registered from record 0075 item 17 (Part M), before any run: out-of-bounds and permission at the marked line (prediction: argv++ itself forms an address inside the block, no error)
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  argv++;
  char *rest = argv[0];  // <- here
  return rest == NULL;
}
