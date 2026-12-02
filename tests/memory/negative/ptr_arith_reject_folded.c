// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L31
// mode: c23, c++20
// twin: tests/memory/ptr_arith_global.c
// Pins: 0065 item 2 ('Folded forms', question 474): the front end folds an ordering or a difference of two addresses inside one global object to an integer constant (&ga[1] < &ga[2], &ga[3] - ga, &gs.x < &gs.y); the encoder reads the constant's original expression inside the fold, where the address and difference forms stay closed, so each keeps today's rejection and text, fail closed (M8): measured with the frozen binaries at b9a35f5c, both modes, the same three lines (the first and third say 'taking an address in a contract, an invariant or a measure, or in an expression the compiler folded to a constant', the second 'a difference of pointers'); the tag is unsupported_expression; Part A may reword the text but not the tag; C also folds the difference of two addresses inside a LOCAL array (&a[3] - &a[1]), which is rejected the same way in C only: that row is local_fold in ptr_arith_reject_pointee.c (a C-only file; this file's mode list is both modes)
// Pre-registered from record 0065 item 2 and the frozen-binary measurement (build/m4.5e2/s0/folded/ptr_arith_folded_all.c), before any run on the joined build
#include <cerastes.h>

static int ga[4] = {1, 2, 3, 4};

struct GS {
  int x;
  int y;
};

static struct GS gs = {1, 2};

int lt(void)
{
  return &ga[1] < &ga[2];  // <- here
}

long diff(void)
{
  return &ga[3] - ga;  // <- here
}

int members(void)
{
  return &gs.x < &gs.y;  // <- here
}
