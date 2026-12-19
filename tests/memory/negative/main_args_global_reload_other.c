// expect: error lifetime @ L15
// mode: c23, c++20
// twin: tests/memory/main_args_global_reload.c
// Pins: 0075 item 17 (advisor's pin: argv[i] stored in a global and reloaded in another function; home M8): the other function holds reads(saved) but not ARGV_LIVE of what it holds: the use row of the reloaded pointer fails, `lifetime` at the load; main's own reload (previous positive) verifies
// Pre-registered from record 0075 item 17 (Part M), before any run: lifetime at the marked line (in the other function). RE-REGISTERED before any run (audit M0 should-fix 6, m0-decisions 8): first written `permission`; the code's category for the use row of a loaded pointer is `lifetime`
#include <cerastes.h>
#include <stddef.h>

static char *saved;

int is_set(void)
    CERASTES_REQUIRES(cerastes_reads(saved))
    CERASTES_ENSURES(r, cerastes_reads(saved))
{
  return saved != NULL;  // <- here
}

int main(int argc, char **argv)
{
  if (argc > 0) {
    saved = argv[0];
    return is_set();
  }
  return 0;
}
