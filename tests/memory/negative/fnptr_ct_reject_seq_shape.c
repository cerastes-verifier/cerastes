// expect: rejected cerastes-unsupported_declaration @ L9
// expect: rejected cerastes-sequence @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_values.c
// Pins: record 0076 items 1, 12: a contract on a typedef with the shape of `cerastes_seq`'s own type is refused, never dropped
#include <cerastes.h>
#include <stddef.h>

typedef int seq_like_fn(struct cerastes_seq_tag_ *s)
    CERASTES_REQUIRES(s != NULL);

int use(seq_like_fn *f)  // <- here
{
  return f != NULL;
}
