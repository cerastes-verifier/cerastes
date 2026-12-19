// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 17: program_start gives 0 <= argc and argv[argc] == NULL (C23 5.1.2.3.2 (2)); the read of argv[argc] is inside the read share argv[0 .. argc]
// Pre-registered from record 0075 item 17 (Part M), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  CERASTES_CHECK(argc >= 0);
  CERASTES_CHECK(argv[argc] == NULL);
  return argv[argc] != NULL;
}
