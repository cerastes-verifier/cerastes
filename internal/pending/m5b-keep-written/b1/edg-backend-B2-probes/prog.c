#define B2_STR(x) #x
int f(void)
{
  _Pragma(B2_STR(GCC diagnostic push))
  return 0;
}
