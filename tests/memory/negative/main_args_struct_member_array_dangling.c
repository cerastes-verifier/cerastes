// expect: error lifetime @ L25
// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/main_args_local.c
// Pins: 0075 item 17 (M4.6 session 8, the mutation lane test-mutator-m), the scope-exit exhale of a block-scope array of structures that holds a member array (`char a[3]` of `v[1]`, the nested two-index forall over `member(loc(block_of(v), k), 1), j`) in an entry with arguments: the address `v[1].a` outlives the block, so the read `q[0]` is a lifetime error (the use of `q`) and has no permission once the exhale has taken the member cells; without that exhale the permission error is lost (the mutant of the lane: its `v_schar` exhale dropped). Two errors at the marked line, as the harness's merged-errors rule has them
// Pre-registered from the probe of the session (build/m4.6/s8/test-mutator-m/twin/d3.c on frozen/a, both modes, before this file's first run): `lifetime` and `permission`, both at the marked line, and no other error
#include <cerastes.h>
#include <stddef.h>

struct P
{
  int n;
  char a[3];
};

int main(int argc, char **argv)
{
  char *q = NULL;
  (void)argc;
  (void)argv;
  {
    struct P v[2] = {{0, {1, 1, 1}}, {0, {1, 1, 1}}};
    q = v[1].a;
  }
  return q[0];  // <- here
}
