// expect: verified
// expect: native-ok
// Pins: 0075 item 17, the C++ spelling: nullptr in the loop's test and in the check of argv[argc]
// Pre-registered from record 0075 item 17 (Part M), before any run: verifies in c++20
#include <cerastes.h>

int main(int argc, char **argv)
{
  int count = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc && count == i)
  CERASTES_DECREASES(argc - i)
  while (i < argc) {
    if (argv[i] != nullptr) {
      count++;
    }
    i++;
  }
  CERASTES_CHECK(count == argc && argv[argc] == nullptr);
  return count != argc;
}
