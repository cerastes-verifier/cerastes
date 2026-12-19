// expect: error check @ L19
// twin: tests/memory/main_args_nullptr.cpp
// Pins: 0075 item 17, C++ spelling: argv[argc] != nullptr is false (argv[argc] == NULL is given): the check fails
// Pre-registered from record 0075 item 17 (Part M), before any run: check at the marked line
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
  CERASTES_CHECK(count == argc && argv[argc] != nullptr);  // <- here
  return count != argc;
}
