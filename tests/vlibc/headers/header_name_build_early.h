#define CAT(a, b) a##b
int CAT(vlibc_, abs)(long x) [[cerastes::ensures(r, r == 7)]]
{
  return x == 0 ? 7 : 7;
}
int arm(void) [[cerastes::ensures(r, r == 1)]]
{
  return CAT(vlibc_, abs)(1);
}
