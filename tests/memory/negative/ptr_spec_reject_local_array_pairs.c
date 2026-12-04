// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_expression @ L36
// mode: c23, c++20
// twin: tests/memory/ptr_spec_static_neighbours.c
// Pins: 0065 items 1 and 7, question 478 (the orchestrator's correction, item 8 finding 3): the local-array shape of ptr_spec_reject_static_pairs.c: a difference and an ordering of two element addresses of ONE local `int a[4]` at constant offsets, alone and as a later conjunct (four rows), in C23
// CORRECTED by the second end-to-end probe (edg-backend report 8; question 160): REFUSED in C23 AND in C++ (one verdict across modes: the encoder refuses an ordering or a difference of two addresses of one object at constant offsets; the earlier .cpp positive and its twin are deleted, this file is renamed from ptr_spec_local_array_pairs_c.c and now runs in both modes; the C++ rows are the .cpp probe's L11, 18, 25, 33 = this file's four lines).
// (the earlier note:) the orchestrator's note is that whether these end refused or accepted is decided by what the front end folds. Pre-registered as refused (unsupported_expression is the folded form's tag in encode.cpp's `reject_static_address_pair`; that function reads a GLOBAL or `static` object, so a local array may instead be read by the unfolded path and ACCEPTED: then each row is a `verified` check and the file becomes a positive (question 160: correct with the advisor, do not weaken))
#include <cerastes.h>

int alone_diff(void)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(&a[3] - &a[1] == 2);  // <- here
  return a[0];
}

int alone_less(void)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(&a[1] < &a[3]);  // <- here
  return a[0];
}

int later_diff(int i)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(0 <= i && &a[3] - &a[1] == 2);  // <- here
  return a[0];
}

int later_less(int i)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(0 <= i && &a[1] < &a[3]);  // <- here
  return a[0];
}
