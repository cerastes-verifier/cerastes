constexpr int lib(int n) { int s = 0; for (int i = 0; i < n; ++i) s++; return s; }
int f(int n)
{
  int x = (int)sizeof(((int (*)[__builtin_is_constant_evaluated() ? lib(77) : n++])0)[0][0]);
  return n + x;
}
