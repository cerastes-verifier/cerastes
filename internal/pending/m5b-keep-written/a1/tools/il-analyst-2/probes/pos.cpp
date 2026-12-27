#include "h.h"
#define OBJ 11
#define ARG(x) x
#define OUTER INNER
#define INNER 13
#define PLUS +14
#define PAREN (15)
void g(int);
int f(int d = 7);
void t() {
  int a = 1;
  int b = (2);
  int c = ((3));
  int d = OBJ;
  int e = ARG(12);
  int h = OUTER;
  int i = HMAC;
  int j = HWRAP(16);
  int k = PAREN;
  int l = ARG((17));
  int m = 1\
8;
  g(19);
  int n = f();
  int p = hfun();
  int q = __LINE__;
  long r = 20;
  const char *s = "ab" "cd";
  auto u = nullptr;
  int *v = __null;
  float w = 1.5f;
  double x = 2.5;
  char y = 'y';
  bool z = true;
  int arr[3] = {21, (22), ARG(23)};
}
struct S { int m = 24; void h() { int q1 = 25; } };
template<class T> void tf() { int q2 = 26; }
void use() { tf<int>(); S s; s.h(); }
void sw(int x) { switch (x) { case 27: break; case (28): break; case OBJ: break; } }
