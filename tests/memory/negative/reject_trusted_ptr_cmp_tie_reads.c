// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_tie_reads.c
// Pins: 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663): a frame tie of a cell the function does not own: `*pp == old(*pp)` beside `reads(*pp)`. It was accepted on frozen/p2 (the tie of any place) and is refused since the narrowing: a tie is accepted only on an owned canonical place (Audit P B1: a read place may be aliased by another parameter's owned place, so the tie can relate two inputs C does not). The file is the `look` half of the accepted trusted_ptr_cmp_tie_reads.c before its rewrite
// Pre-registered from decision 0037 item 12 as narrowed after Audit P, before any run on frozen/p3: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed (on frozen/p2 it verifies)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void look(char **pp)
    CERASTES_REQUIRES(cerastes_reads(*pp))
    CERASTES_ENSURES(cerastes_reads(*pp) && *pp == cerastes_old(*pp));  // <- here

int use(void)
    CERASTES_ENSURES(r, r == 5)
{
  char x = 5;
  char *p = &x;
  look(&p);
  return *p;
}
