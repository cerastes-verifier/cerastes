// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 17 (S61 (e), s61_e_main_argvlive): `main(int argc, char **argv)` is the entry: a loop over argc counting the argv[i] that are not NULL; program_start gives 0 <= argc, a read share of argv[0 .. argc], every argv[i] below argc non-null, and the load row of the loaded pointer holds through ARGV_LIVE (question 596), so count == argc
// Pre-registered from record 0075 item 17 (Part M), before any run: verifies in both modes (the encoder's own Viper of the c23 run is tests/viper-smoke/memory/s61_e_main_argvlive.vpr)
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  int count = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc && count == i)
  CERASTES_DECREASES(argc - i)
  while (i < argc) {
    if (argv[i] != NULL) {
      count++;
    }
    i++;
  }
  CERASTES_CHECK(count == argc);
  return count != argc;
}
