#define E
#define F(x) x
#define Z(x)
#define LONGNAME_OBJECT 1
#define S(x) #x
#define A B
#define B
#define P(x) _Pragma(#x)
int f(void)
{
  E _Pragma("GCC diagnostic push")
  E E A _Pragma("GCC diagnostic push")
  F(F(1)) ; _Pragma("GCC diagnostic push")
  int a = LONGNAME_OBJECT; _Pragma("GCC diagnostic push")
  Z(a) Z(bb) _Pragma("GCC diagnostic push")
  int (F) = 0;
  F _Pragma("GCC diagnostic push")
  ;
  ; /* c
  */ _Pragma("GCC diagnostic push")
  _Pra\
gma("GCC diagnostic push")
  \
  _Pragma("GCC diagnostic push")
  F(
    2
  ) ; _Pragma("GCC diagnostic push")
  F(
    2) ; _Pragma("GCC diagnostic push")
  a = __LINE__ + __COUNTER__; _Pragma("GCC diagnostic push")
  LONGNAME_OBJECT; _Pragma(S(GCC diagnostic push))
  E _Pragma /* x */ (S(GCC diagnostic push))
  A _Pragma
  (S(GCC diagnostic push))
  E	_Pragma("GCC diagnostic push")
  char const* u = "é"; E _Pragma("GCC diagnostic push")
  F(E) _Pragma("GCC diagnostic push")
  _Pragma("GCC diagnostic push") _Pragma(S(GCC diagnostic push))
  E Z(1) F(;) _Pragma(S(GCC diagnostic push)) E
  int b = F
  (3); _Pragma("GCC diagnostic push")
  return a + b;
}
