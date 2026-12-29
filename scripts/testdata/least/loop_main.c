#include <cerastes.h>
#include <stddef.h>

int take(char **v, int n)
    CERASTES_REQUIRES(0 <= n && n < 1000 && cerastes_reads_range(v, n + 1))
{
  (void)v;
  return n;
}

int main(int argc, char **argv)
{
  if (argc < 2 || argc >= 1000) {
    return 0;
  }
  int r = take(argv, argc);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc)
  CERASTES_DECREASES(argc - i)
  while (i < argc) {
    if (argv[i] != NULL) {
      r = 1;
    }
    CERASTES_CHECK(argv[1] != NULL);
    i++;
  }
  CERASTES_CHECK(argv[1] != NULL);
  return r;
}
