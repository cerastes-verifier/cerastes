// expect: rejected cerastes-unsupported_annotation @ L10
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: Audit M0 should-fix 3 (a refusal with no pinned test; a deviation from the record's list, home M8): an `ensures` atom on the entry (reads_range(argv, argc + 1)): the entry has no `requires` partner for it; an atom in an ensures is refused at its C line (the base prints exactly this rejection today for an ordinary `main`)
// Pre-registered from record 0075 item 17 (Part M), before any run: rejected at the marked line, both modes (probed on frozen/base: `#cerastes-unsupported_annotation` at the ENSURES line)
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
    CERASTES_ENSURES(r, cerastes_reads_range(argv, argc + 1))  // <- here
{
  return argv[argc] != NULL;
}
