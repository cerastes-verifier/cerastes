#define E
#define F(x) x
#define G F
#define H(x) F
int f(void)
{
  int (F) = 0;
  F
  _Pragma("GCC diagnostic push")
  ;
  G
  _Pragma("GCC diagnostic push")
  ;
  H(1)
  _Pragma("GCC diagnostic push")
  ;
  H(1) _Pragma("GCC diagnostic push")
  ;
  G _Pragma("GCC diagnostic push")
  ;
#line 3
  E _Pragma("GCC diagnostic push")
#if 1
  E
#endif
  _Pragma("GCC diagnostic push")
  return F
  ;
}
