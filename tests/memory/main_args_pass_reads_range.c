// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 17 (advisor's pin, expected to verify): main passes argv with the count argc to a callee that takes reads_range(argv, n): main holds a read share (write / 2) of argv[0 .. argc], the callee keeps and returns it, and argv[argc] == NULL is still known after the call (home M8 if it fails or is refused)
// Pre-registered from record 0075 item 17 (Part M), before any run: verifies in both modes (prediction: the callee neither loads an argv[i] nor writes)
#include <cerastes.h>
#include <stddef.h>

int pass(char **argv, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(argv, n))
    CERASTES_ENSURES(r, cerastes_reads_range(argv, n) && r == n)
{
  (void)argv;
  return n;
}

int main(int argc, char **argv)
{
  int n = pass(argv, argc);
  CERASTES_CHECK(n == argc && argv[argc] == NULL);
  return n;
}
