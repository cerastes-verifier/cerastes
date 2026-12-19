// expect: rejected cerastes-unsupported_statement @ L35
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17 (edg-backend-m report 2, finding 2; home M8): a predicate loop (an `unfold` in its body) in the entry with arguments is refused: the entry's synthetic `reads_range(argv, argc + 1)` counts as a permission atom, so the loop would carry argv's range beside the instances (record 0071 item 11); diagnosed at the `while`. Probed on frozen/m before registering
// Pre-registered from record 0075 item 17 (Part M), before any run: rejected at the marked line, both modes (probed on frozen/m: `#cerastes-unsupported_statement` at the while)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

struct cell *create_cell(void)
    CERASTES_ENSURES(r, cell(r))
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 0;
  CERASTES_FOLD(cell(c));
  return c;
}

int main(int argc, char **argv)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc)
  CERASTES_DECREASES(argc - i)
  while (i < argc) {  // <- here
    struct cell *c = create_cell();
    CERASTES_UNFOLD(cell(c));
    free(c);
    i++;
  }
  return argv[argc] != NULL;
}
