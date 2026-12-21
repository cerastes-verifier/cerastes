// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): Audit M0's note 1 (internal/notes/m8.md, `main(argc, argv)`; record 0075 item 17's amendment, premise (ii)): a trusted `ensures(a == b)` between a heap block `q` and `argv[0]` hands the entry the equality from which `ARGV_LIVE(block_of(q))` follows for another block: with it, a use of `q` after `free(q)` passes the `lifetime` row (control without the call: `lifetime` at the use). Refused at the comparison, so the premise holds
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdlib.h>

void same_block(char *a, char *b)
    CERASTES_ENSURES(a == b);  // <- here

int main(int argc, char **argv)
{
  if (argc < 1) {
    return 0;
  }
  char *q = (char *)malloc(1);
  if (q == NULL) {
    return 0;
  }
  same_block(q, argv[0]);
  free(q);
  if (q != NULL) {
    return 1;
  }
  return 0;
}
