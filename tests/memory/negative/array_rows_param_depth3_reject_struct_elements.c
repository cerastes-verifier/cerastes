// expect: rejected cerastes-unsupported_type @ L21
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_type @ L33
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L35
// expect: rejected cerastes-unsupported_annotation @ L39
// expect: rejected cerastes-unsupported_expression @ L41
// expect: rejected cerastes-unsupported_expression @ L42
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member.c
// Pins: 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l] is built for an automatic local array of structures only): a global array of structures with a matrix member, a `static` local one and a range over such structures (owns_range(p, n) with p[e].m[j][l]) stay rejected: each gives the declaration (or the atom) and then the two uses of the element (a write and a read), the rows the encoder printed for each form alone (unsupported_type then two unsupported_expression; unsupported_annotation then two unsupported_expression for the range)
// Pre-registered from edg-backend report 10 Part B (probes bn4, bn8 and bn2, each alone, both modes, snapshot edg4), before any run on the joined build j3: the tags and lines are the MEASURED ones, none is from the record alone; the three forms are combined in one file here, which was not measured
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

struct W gv[2];  // <- here

int use_global(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
{
  gv[i].m[j][l] = 2;  // <- here
  return gv[i].m[j][l];  // <- here
}

int use_static(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
{
  static struct W v[2];  // <- here
  v[i].m[j][l] = 2;  // <- here
  return v[i].m[j][l];  // <- here
}

int use_range(struct W* p, int n, int e, int j, int l)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= e && e < n && 0 <= j && j < 2 && 0 <= l && l < 2)  // <- here
{
  p[e].m[j][l] = 1;  // <- here
  return p[e].m[j][l];  // <- here
}
