// expect: rejected cerastes-unsupported_type @ L17
// expect: rejected cerastes-unsupported_type @ L20
// expect: rejected cerastes-unsupported_declaration @ L23
// expect: rejected cerastes-unsupported_declaration @ L27
// expect: rejected cerastes-unsupported_type @ L44
// mode: c23, c++20
// twin: tests/memory/matrix_depth3.c
// Pins: 0064 item 13 (Three dimensions: "What is built" and "As built in the continuation's fourth session"; "A form whose slice is not reached stays rejected"): a global cube (int g[2][2][2]), the same through a typedef, a `static` local cube, a member that is a cube (struct K { int c[2][2][2]; }) and a member that is an array of structures with a matrix member (struct K2 { struct W w[2]; }) stay rejected: a cube is built as an automatic local and as the row of a parameter only; one row per form, each at its declaration (the encoder's own tag: unsupported_type for a global and a `static` local, unsupported_declaration for a member)
// Pre-registered from edg-backend report 10 Part B (probes bn3, bn9, bn7, bn5 and bn6 of build/m4.5e1e2e/e2e3/src, each rejected alone at the line of its declaration, both modes, snapshot edg4 with the depth-3 gate split by position), before any run on the joined build j3: the tags are the MEASURED ones, none is from the record alone; the five forms are combined in one file here, which was not measured
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int g[2][2][2];  // <- here

typedef int C[2][2][2];
C gt;  // <- here

struct K {
  int c[2][2][2];  // <- here
};

struct K2 {
  struct W w[2];  // <- here
};

int use_global(void)
{
  g[1][1][1] = 2;
  return g[1][1][1];
}

int use_typedef_global(void)
{
  gt[1][1][1] = 2;
  return gt[1][1][1];
}

int use_static(void)
{
  static int c[2][2][2];  // <- here
  c[1][1][1] = 2;
  return c[1][1][1];
}

int use_member(void)
{
  struct K k;
  k.c[1][1][1] = 2;
  return k.c[1][1][1];
}

int use_member_of_structures(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
{
  struct K2 k;
  k.w[i].m[j][l] = 2;
  return k.w[i].m[j][l];
}
